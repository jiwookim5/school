#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "statement.h"

static const char *skip_ws(const char *p) {
    while (*p == ' ' || *p == '\t') p++;
    return p;
}

static const char *next_field(const char *p, char *out, int cap) {
    int i = 0;
    p = skip_ws(p);
    while (*p && *p != ' ' && *p != '\t') {
        if (i < cap - 1) out[i++] = *p;
        p++;
    }
    out[i] = 0;
    return p;
}

void parse_statement(const char *line, Statement *st) {
    memset(st, 0, sizeof(*st));
    strncpy(st->raw, line, MAX_LINE - 1);
    st->raw[strcspn(st->raw, "\r\n")] = 0;

    if (st->raw[0] == 0 || st->raw[0] == '.' || skip_ws(st->raw)[0] == 0) {
        st->is_comment = 1;
        return;
    }

    const char *p = st->raw;
    char field[64];

    /* 명세 1: 라벨은 반드시 column 1 에서 시작한다 */
    if (st->raw[0] != ' ' && st->raw[0] != '\t') {
        p = next_field(p, field, sizeof field);
        strncpy(st->label, field, sizeof(st->label) - 1);
    }
    p = next_field(p, field, sizeof field);
    strncpy(st->opcode, field, sizeof(st->opcode) - 1);
    p = next_field(p, field, sizeof field);
    strncpy(st->operand, field, sizeof(st->operand) - 1);

    char *x = strstr(st->operand, ",X");
    if (x && x[2] == 0) { st->indexed = 1; *x = 0; }
}

/* 명세 2: 라벨은 1~6자, 첫 글자는 알파벳, 나머지는 영숫자 */
int is_valid_label(const char *s) {
    size_t n = strlen(s);
    if (n < 1 || n > 6) return 0;
    if (!isalpha((unsigned char)s[0])) return 0;
    for (size_t i = 0; i < n; i++)
        if (!isalnum((unsigned char)s[i])) return 0;
    return 1;
}

int is_directive(const char *op) {
    static const char *DIRS[] = {"START", "END", "BYTE", "WORD", "RESB", "RESW", NULL};
    for (int i = 0; DIRS[i]; i++)
        if (strcmp(op, DIRS[i]) == 0) return 1;
    return 0;
}

/* 명세 5: BYTE 의 X'hh..' 는 짝수개 hex, 최대 32자리. C'...' 는 문자열 리터럴. */
static int byte_operand_size(const char *operand) {
    size_t n = strlen(operand);
    if (n < 3 || operand[1] != '\'' || operand[n - 1] != '\'') return -1;
    int inner = (int)n - 3;
    if (operand[0] == 'C') return inner;
    if (operand[0] != 'X') return -1;
    if (inner % 2 != 0 || inner > 32) return -1;
    for (int i = 2; i < (int)n - 1; i++) {
        char c = operand[i];
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))) return -1;
    }
    return inner / 2;
}

int directive_or_inst_size(const Statement *st) {
    const char *op = st->opcode;
    if (!strcmp(op, "START") || !strcmp(op, "END")) return 0;
    if (!strcmp(op, "WORD"))  return 3;
    if (!strcmp(op, "BYTE"))  return byte_operand_size(st->operand);
    if (!strcmp(op, "RESW") || !strcmp(op, "RESB")) {
        char *end;
        long n = strtol(st->operand, &end, 10);
        if (*end != 0 || n < 0) return -1;
        return (int)(n * (!strcmp(op, "RESW") ? 3 : 1));
    }
    return 3;   /* 표준 SIC 명령어는 모두 Format 3 = 3바이트 */
}
