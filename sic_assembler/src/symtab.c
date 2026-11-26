#include <string.h>
#include "symtab.h"

typedef struct { char name[16]; int addr; } SymEntry;

static SymEntry table[MAX_SYM];
static int count = 0;

void symtab_reset(void) { count = 0; }

static int find(const char *name) {
    for (int i = 0; i < count; i++)
        if (strcmp(table[i].name, name) == 0) return i;
    return -1;
}

int access_symtab(int request, const char *name, int *address) {
    if (request == SYM_SEARCH) {
        int i = find(name);
        if (i < 0) return SYM_NOTFOUND;
        *address = table[i].addr;
        return SYM_OK;
    }
    if (request == SYM_INSERT) {
        if (find(name) >= 0) return SYM_DUPLICATE;
        if (count >= MAX_SYM) return SYM_FULL;
        strncpy(table[count].name, name, sizeof(table[count].name) - 1);
        table[count].addr = *address;
        count++;
        return SYM_OK;
    }
    return SYM_NOTFOUND;
}
