#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "intfile.h"

static FILE *fp = NULL;

int access_int_file(int request, const char *path, Statement *st,
                     int *loc, char *error_msg) {
    switch (request) {

    case IF_OPEN_WRITE:
        fp = fopen(path, "w");
        return fp ? IF_OK : IF_ERROR;

    case IF_OPEN_READ:
        fp = fopen(path, "r");
        return fp ? IF_OK : IF_ERROR;

    case IF_CLOSE:
        if (fp) { fclose(fp); fp = NULL; }
        return IF_OK;

    case IF_WRITE:
        /* 한 레코드 = location counter, 에러메시지(없으면 "."), 원본 소스라인 */
        fprintf(fp, "%d\t%s\t%s\n", *loc, error_msg[0] ? error_msg : ".", st->raw);
        return IF_OK;

    case IF_READ: {
        char line[MAX_LINE * 2];
        if (!fgets(line, sizeof line, fp)) return IF_EOF;
        line[strcspn(line, "\r\n")] = 0;

        char *t1 = strchr(line, '\t');
        char *t2 = t1 ? strchr(t1 + 1, '\t') : NULL;
        if (!t1 || !t2) return IF_ERROR;
        *t1 = 0; *t2 = 0;

        *loc = atoi(line);
        const char *err = t1 + 1;
        const char *raw = t2 + 1;

        parse_statement(raw, st);
        error_msg[0] = 0;
        if (strcmp(err, ".") != 0) strncpy(error_msg, err, 127);
        return IF_OK;
    }

    default:
        return IF_ERROR;
    }
}
