#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pass2.h"
#include "statement.h"
#include "symtab.h"
#include "optab.h"
#include "intfile.h"

/* 피연산자를 주소로 해석: 심볼이면 심볼테이블, 아니면 선행 0 hex 상수(명세 4) */
static int resolve_operand(const char *operand, int *addr) {
    if (operand[0] == 0) { *addr = 0; return 0; }
    if (access_symtab(SYM_SEARCH, operand, addr) == SYM_OK) return 0;
    if (operand[0] == '0') {
        char *e; long v = strtol(operand, &e, 16);
        if (*e == 0 && v >= 0 && v <= 0xFFFF) { *addr = (int)v; return 0; }
    }
    return -1;
}

static void byte_to_hex(const char *operand, char *out) {
    size_t n = strlen(operand);
    out[0] = 0;
    if (operand[0] == 'C')
        for (size_t i = 2; i < n - 1; i++) sprintf(out + strlen(out), "%02X", (unsigned char)operand[i]);
    else /* X'...' */
        for (size_t i = 2; i < n - 1; i++) sprintf(out + strlen(out), "%c", operand[i]);
}

/* P2_assemble_inst : 한 문장을 object code 문자열로 변환한다.
 * Parameters(table): Source statement(I), Error flag(I/O), Current loc(I), Object code(O)
 * 내부에서 P2_search_optab(명령어마다), Access_symtab(피연산자 심볼마다) 를 호출한다. */
static void P2_assemble_inst(const Statement *st, char *objcode, char *error_msg, int *end_target) {
    const char *op = st->opcode;
    objcode[0] = 0;

    if (!strcmp(op, "START")) {
        /* 코드 없음 */
    } else if (!strcmp(op, "END")) {
        if (st->operand[0]) {
            int a;
            if (resolve_operand(st->operand, &a) == 0) *end_target = a;
        }
    } else if (!strcmp(op, "WORD")) {
        char *e; long v = strtol(st->operand, &e, 10);
        sprintf(objcode, "%06lX", v & 0xFFFFFF);
    } else if (!strcmp(op, "BYTE")) {
        byte_to_hex(st->operand, objcode);
    } else if (!strcmp(op, "RESW") || !strcmp(op, "RESB")) {
        /* 예약 영역: 생성되는 object code 없음 */
    } else {                                   /* 명령어 (Format 3) */
        int machine_op;
        if (p2_search_optab(op, &machine_op) != 0) {
            snprintf(error_msg, 128, "illegal operation code '%s'", op);
            return;
        }
        int addr;
        if (resolve_operand(st->operand, &addr) != 0) {
            snprintf(error_msg, 128, "undefined symbol '%s'", st->operand);
            return;
        }
        int word = (machine_op << 16) | (st->indexed ? 0x8000 : 0) | (addr & 0x7FFF);
        sprintf(objcode, "%06X", word);
    }
}

/* ----- P2_write_obj : T 레코드(목적코드) 누적 ----- */
static char obj_text[1 << 16];
static int  rec_start = -1, rec_bytes = 0;
static char rec_buf[80];

static void flush_record(void) {
    if (rec_start >= 0 && rec_bytes > 0)
        sprintf(obj_text + strlen(obj_text), "T%06X%02X%s\n", rec_start, rec_bytes, rec_buf);
    rec_start = -1; rec_bytes = 0; rec_buf[0] = 0;
}

/* Parameters(table): Current location counter(I), Object code(I) */
static void P2_write_obj(int loc, const char *objcode) {
    if (!objcode[0]) { flush_record(); return; }   /* RESW/RESB 가 레코드를 끊는다 */
    int nbytes = (int)strlen(objcode) / 2;
    if (rec_start < 0 || rec_bytes + nbytes > 30 || rec_start + rec_bytes != loc) {
        flush_record();
        rec_start = loc;
    }
    strcat(rec_buf, objcode);
    rec_bytes += nbytes;
}

/* P2_write_list : 리스트 한 줄 출력 (명세 7)
 * Parameters(table): Source statement(I), Current loc(I), Error flags(I), Object code(I) */
static void P2_write_list(FILE *lst, const Statement *st, int loc, const char *objcode, const char *error_msg) {
    char locstr[8] = "", objstr[8] = "";
    if (!st->is_comment) snprintf(locstr, sizeof locstr, "%04X", loc & 0xFFFF);
    snprintf(objstr, sizeof objstr, "%.6s", objcode);
    fprintf(lst, "%-5s %-6s %s", locstr, objstr, st->raw);
    if (error_msg[0]) fprintf(lst, "   *** ERROR: %s", error_msg);
    fprintf(lst, "\n");
}

int Pass_2(const char *intpath, const char *objpath, const char *lstpath, const ProgInfo *pi) {
    if (access_int_file(IF_OPEN_READ, intpath, NULL, NULL, NULL) != IF_OK) return -1;
    FILE *lst = fopen(lstpath, "w");
    if (!lst) { access_int_file(IF_CLOSE, NULL, NULL, NULL, NULL); return -1; }

    obj_text[0] = 0; rec_start = -1; rec_bytes = 0; rec_buf[0] = 0;
    int end_target = pi->start_addr;
    int errors = 0;

    fprintf(lst, "%-5s %-6s %s\n", "LOC", "OBJ", "SOURCE STATEMENT");
    fprintf(lst, "-----------------------------------------------------------\n");

    Statement st;
    int loc;
    char error_msg[128];

    while (access_int_file(IF_READ, NULL, &st, &loc, error_msg) == IF_OK) {   /* for each source line */
        char objcode[64] = "";

        if (!st.is_comment && !error_msg[0])
            P2_assemble_inst(&st, objcode, error_msg, &end_target);   /* for each noncomment line */
        if (!st.is_comment && error_msg[0]) errors++;

        if (!st.is_comment) P2_write_obj(loc, objcode);                /* for each noncomment line */
        P2_write_list(lst, &st, loc, objcode, error_msg);               /* for each source line */
    }
    flush_record();
    access_int_file(IF_CLOSE, NULL, NULL, NULL, NULL);

    /* 명세 9: 에러가 하나라도 있으면 목적 프로그램을 생성하지 않는다 */
    if (errors == 0) {
        FILE *obj = fopen(objpath, "w");
        if (obj) {
            fprintf(obj, "H%-6.6s%06X%06X\n", pi->name, pi->start_addr, pi->prog_len);
            fputs(obj_text, obj);
            fprintf(obj, "E%06X\n", end_target);
            fclose(obj);
        }
        fprintf(lst, "\nObject program written: %s\n", objpath);
    } else {
        fprintf(lst, "\n%d error(s) detected; object program NOT generated.\n", errors);
    }
    fclose(lst);
    return errors;
}
