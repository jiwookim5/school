#ifndef PASS1_H
#define PASS1_H

#include "assembler.h"

/* DFD MODULE-1 (PASS 1)
 *   Pass_1 이 호출: P1_read_source, P1_assign_sym, P1_assign_loc, Access_int_file
 *   (Figure 8.11b 의 Calling 열과 동일한 순서)
 * 반환값: 검출된 에러 개수 */
int Pass_1(const char *srcpath, const char *intpath, ProgInfo *pi);

#endif
