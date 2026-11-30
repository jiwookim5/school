#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pass1.h"
#include "statement.h"
#include "symtab.h"
#include "intfile.h"
#include "optab.h"

/* P1_read_source : 원본 소스 파일에서 한 줄을 읽어 파싱한다.
 * Parameters(table): Return code(O), Source statement(O), Error flag(O) */
static int P1_read_source(FILE *src, Statement *st) {
    char line[MAX_LINE];
    if (!fgets(line, sizeof line, src)) return 0;   /* EOF */
    parse_statement(line, st);
    return 1;
}

/* P1_assign_sym : 라벨이 있으면 심볼테이블에 등록한다 (Access_symtab 호출).
 * Parameters(table): Source statement(I), Error flag(O), Current location counter(I) */
static void P1_assign_sym(const Statement *st, int curr_loc, char *error_msg) {
    if (!st->label[0]) return;
    if (!is_valid_label(st->label)) {
        snprintf(error_msg, 128, "illegal label '%s' (1-6 chars, start alpha)", st->label);
        return;
    }
    int addr = curr_loc;
    int rc = access_symtab(SYM_INSERT, st->label, &addr);
    if (rc == SYM_DUPLICATE)
        snprintf(error_msg, 128, "duplicate label '%s'", st->label);
    else if (rc == SYM_FULL)
        snprintf(error_msg, 128, "symbol table full (max %d labels)", MAX_SYM);
}

/* P1_assign_loc : 현재 location counter 로부터 다음 location counter 를 계산한다.
 * Parameters(table): Source statement(I), Error flag(O), Current loc(I), Next loc(O) */
static void P1_assign_loc(const Statement *st, int curr_loc, int *next_loc, char *error_msg) {
    if (!error_msg[0] && !is_directive(st->opcode)) {
        int dummy;
        if (p2_search_optab(st->opcode, &dummy) != 0)
            snprintf(error_msg, 128, "illegal operation code '%s'", st->opcode);
    }
    int size = error_msg[0] ? 0 : directive_or_inst_size(st);
    if (size < 0) {
        if (!error_msg[0]) snprintf(error_msg, 128, "illegal operand '%s'", st->operand);
        size = 0;
    }
    *next_loc = curr_loc + size;
}

int Pass_1(const char *srcpath, const char *intpath, ProgInfo *pi) {
    FILE *src = fopen(srcpath, "r");
    if (!src) { perror(srcpath); return -1; }
    if (access_int_file(IF_OPEN_WRITE, intpath, NULL, NULL, NULL) != IF_OK) {
        fclose(src);
        return -1;
    }

    symtab_reset();
    memset(pi, 0, sizeof(*pi));

    int locctr = 0, started = 0, errors = 0;
    Statement st;

    while (P1_read_source(src, &st)) {        /* for each source line */
        char error_msg[128] = "";
        int loc = locctr;

        if (st.is_comment) {
            access_int_file(IF_WRITE, NULL, &st, &loc, error_msg);
            continue;
        }

        if (!started) {                        /* 최초 비주석 문장 = START */
            if (strcmp(st.opcode, "START") != 0) {
                strcpy(error_msg, "missing START directive");
            } else {
                char *e; long a = strtol(st.operand, &e, 16);
                if (*e || a < 0 || a > 0xFFFF) { strcpy(error_msg, "invalid START address"); a = 0; }
                locctr = (int)a;
                pi->start_addr = locctr;
                strncpy(pi->name, st.label[0] ? st.label : "NONAME", 6);
            }
            loc = locctr;
            started = 1;
            if (error_msg[0]) errors++;
            access_int_file(IF_WRITE, NULL, &st, &loc, error_msg);
            continue;
        }

        P1_assign_sym(&st, locctr, error_msg);                 /* for each noncomment line */
        int next_loc;
        P1_assign_loc(&st, locctr, &next_loc, error_msg);      /* for each noncomment line */
        if (error_msg[0]) errors++;

        access_int_file(IF_WRITE, NULL, &st, &loc, error_msg);  /* for each source line */

        if (strcmp(st.opcode, "END") == 0) break;

        locctr = next_loc;
        if (locctr > 0x10000) {                /* 명세 8 */
            fprintf(stderr, "error: program exceeds address FFFF\n");
            errors++;
        }
    }

    pi->prog_len = locctr - pi->start_addr;
    fclose(src);
    access_int_file(IF_CLOSE, NULL, NULL, NULL, NULL);
    return errors;
}
