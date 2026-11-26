#ifndef ASSEMBLER_H
#define ASSEMBLER_H

/* Pass_1 과 Pass_2 사이에 공유되는 프로그램 정보 (Figure 8.11 다이어그램 밖의 공유 데이터) */
typedef struct {
    char name[8];      /* START 라벨 = 프로그램 이름 */
    int  start_addr;   /* 시작 주소 */
    int  prog_len;     /* 프로그램 길이(바이트) */
    int  first_exec;   /* 첫 실행 주소 (END 의 피연산자, 없으면 start_addr) */
} ProgInfo;

/* DFD 최상위 모듈 Assembler: User -> Pass_1(1회) -> Pass_2(1회) */
int assembler_run(const char *srcpath);

#endif
