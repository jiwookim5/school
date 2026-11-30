#ifndef PASS2_H
#define PASS2_H

#include "assembler.h"

/* DFD MODULE-2 (PASS 2)
 *   Pass_2 이 호출: Access_int_file, P2_assemble_inst, P2_write_obj, P2_write_list
 * 반환값: 검출된 에러 개수 */
int Pass_2(const char *intpath, const char *objpath, const char *lstpath, const ProgInfo *pi);

#endif
