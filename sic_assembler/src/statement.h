#ifndef STATEMENT_H
#define STATEMENT_H

#define MAX_LINE 256

/*
 * Source statement: 소스 한 줄을 label/opcode/operand 로 분해한 결과.
 * 이것은 Figure 8.11 의 Box 는 아니지만, 각 모듈이 공통으로 주고받는
 * "Source statement" 데이터 객체(DFD 상의 원)를 C 구조체로 표현한 것이다.
 */
typedef struct {
    char label[16];
    char opcode[16];
    char operand[64];
    int  indexed;        /* operand 가 ",X" 인덱스 주소지정이면 1 */
    int  is_comment;      /* 주석 또는 빈 줄이면 1 */
    char raw[MAX_LINE];   /* 원본 소스 라인(개행 제거) */
} Statement;

void parse_statement(const char *line, Statement *st);
int  is_valid_label(const char *s);     /* 명세 2 */
int  is_directive(const char *op);
int  directive_or_inst_size(const Statement *st);  /* 명세 5, 실패시 -1 */

#endif
