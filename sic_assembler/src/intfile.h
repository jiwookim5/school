#ifndef INTFILE_H
#define INTFILE_H

#include "statement.h"

/* DFD 모듈 Access_int_file (Figure 8.11b)
 *   Parameters: Request code(I), Return code(O), Source statement(I/O),
 *               Current location counter(I/O), Error flag(I/O)
 *   Called by : Pass_1 (쓰기), Pass_2 (읽기) — 각 소스 라인마다 */
#define IF_OPEN_WRITE 1
#define IF_OPEN_READ  2
#define IF_WRITE      3
#define IF_READ       4
#define IF_CLOSE      5

#define IF_OK    0
#define IF_EOF   1
#define IF_ERROR (-1)

int access_int_file(int request, const char *path, Statement *st,
                     int *loc, char *error_msg);

#endif
