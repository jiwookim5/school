#ifndef SYMTAB_H
#define SYMTAB_H

/* DFD 모듈 Access_symtab (Figure 8.11b)
 *   Parameters: Request code(I), Return code(O), Source statement(I), Address(I/O)
 *   Called by : P1_assign_sym, P2_assemble_inst
 * 명세 6: 소스 프로그램은 최대 500개의 distinct label 을 가질 수 있다. */
#define MAX_SYM 500

#define SYM_INSERT 1
#define SYM_SEARCH 2

#define SYM_OK        0
#define SYM_DUPLICATE (-1)
#define SYM_FULL      (-2)
#define SYM_NOTFOUND  (-3)

void symtab_reset(void);

/* request = SYM_INSERT : *address(I) 를 name 에 등록
 * request = SYM_SEARCH : name 의 주소를 *address(O) 에 채움
 * 반환값: SYM_OK / SYM_DUPLICATE / SYM_FULL / SYM_NOTFOUND */
int access_symtab(int request, const char *name, int *address);

#endif
