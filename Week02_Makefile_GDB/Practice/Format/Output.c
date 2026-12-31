#include "Header.h"

void Print_Line(char *line, int *width, int *join) {
    int start = 0, spaces, chars;
    while (1) {
        Get_Blanks_Chars(line, start, &spaces, &chars);
        if (!chars) break;
        start += spaces;
        if (*join) spaces = 1;
        *join = 0;

        // 한 단어가 제한 폭보다 길어도 중간에서 자르지 않는다.
        if (*width && *width + spaces + chars > LIMIT) {
            putchar('\n');
            *width = spaces = 0;
        }
        for (int i = 0; i < spaces; i++) putchar(' ');
        fwrite(line + start, 1, chars, stdout);
        *width += spaces + chars;
        start += chars;
    }
}
