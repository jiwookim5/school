#include <stdio.h>
#include <string.h>
#include "assembler.h"
#include "pass1.h"
#include "pass2.h"

/* Assembler : DFD 최상위 모듈. User -> Pass_1(1회) -> Pass_2(1회). */
int assembler_run(const char *srcpath) {
    char base[256], intf[260], lstf[260], objf[260];
    strncpy(base, srcpath, sizeof base - 1);
    base[sizeof base - 1] = 0;
    char *dot = strrchr(base, '.');
    if (dot) *dot = 0;
    snprintf(intf, sizeof intf, "%s.int", base);
    snprintf(lstf, sizeof lstf, "%s.lst", base);
    snprintf(objf, sizeof objf, "%s.obj", base);

    ProgInfo pi;
    int e1 = Pass_1(srcpath, intf, &pi);
    if (e1 < 0) return -1;

    int e2 = Pass_2(intf, objf, lstf, &pi);
    if (e2 < 0) return -1;

    printf("ASSEMBLY COMPLETE: %s\n", srcpath);
    printf("  program=%s  start=%04X  length=%04X (%d bytes)\n",
           pi.name, pi.start_addr, pi.prog_len, pi.prog_len);
    printf("  listing=%s\n", lstf);
    if (e2 == 0) printf("  object =%s\n", objf);
    else         printf("  %d error(s); see listing. object NOT generated.\n", e2);
    return e2;
}
