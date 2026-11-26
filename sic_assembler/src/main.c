#include <stdio.h>
#include "assembler.h"

/* 사용자 진입점. 사용법: ./sicasm <source.asm> */
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <source.asm>\n", argv[0]);
        return 1;
    }
    int errors = assembler_run(argv[1]);
    return errors > 0 ? 2 : (errors < 0 ? 1 : 0);
}
