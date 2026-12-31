#include "header.h"
#include <limits.h>

int main(void) {
    int num;
    if (scanf("%d", &num) != 1 || num < 0) return 1;
    for (int i = 0; i < num; i++) {
        long long n;
        if (scanf("%lld", &n) != 1 || n < 0 || n > INT_MAX) return 1;
        int pages = (int)n;
        count(1, &pages);
    }
    return 0;
}
