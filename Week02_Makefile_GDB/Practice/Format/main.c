#define _POSIX_C_SOURCE 200809L
#include "Header.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror(argv[1]);
        return 1;
    }

    char *line = NULL;
    size_t size = 0;
    int width = 0, join = 0;
    while (getline(&line, &size, fp) >= 0) {
        Remove_Blanks_At_The_End(line);
        if (!line[0] || line[0] == '\n' || line[0] == ' ') {
            if (width) putchar('\n');
            width = 0;
            if (!line[0] || line[0] == '\n') {
                putchar('\n');
                continue;
            }
        }
        join = width != 0;
        Print_Line(line, &width, &join);
    }
    if (width) putchar('\n');
    int failed = ferror(fp);
    free(line);
    fclose(fp);
    return failed != 0;
}
