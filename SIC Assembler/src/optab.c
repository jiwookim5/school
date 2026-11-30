#include <string.h>
#include "optab.h"

/* 표준 SIC 명령어 집합 (Beck, System Software, Appendix A) */
typedef struct { const char *mnemonic; int opcode; } OpEntry;

static const OpEntry OPTAB[] = {
    {"ADD",  0x18}, {"AND",  0x40}, {"COMP", 0x28}, {"DIV",  0x24},
    {"J",    0x3C}, {"JEQ",  0x30}, {"JGT",  0x34}, {"JLT",  0x38},
    {"JSUB", 0x48}, {"LDA",  0x00}, {"LDCH", 0x50}, {"LDL",  0x08},
    {"LDX",  0x04}, {"MUL",  0x20}, {"OR",   0x44}, {"RD",   0xD8},
    {"RSUB", 0x4C}, {"STA",  0x0C}, {"STCH", 0x54}, {"STL",  0x14},
    {"STX",  0x10}, {"SUB",  0x1C}, {"TD",   0xE0}, {"TIX",  0x2C},
    {"WD",   0xDC},
};
#define OPTAB_SIZE (int)(sizeof(OPTAB) / sizeof(OPTAB[0]))

int p2_search_optab(const char *mnemonic, int *machine_opcode) {
    for (int i = 0; i < OPTAB_SIZE; i++) {
        if (strcmp(OPTAB[i].mnemonic, mnemonic) == 0) {
            *machine_opcode = OPTAB[i].opcode;
            return 0;
        }
    }
    return -1;
}
