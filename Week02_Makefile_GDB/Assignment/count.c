#include "header.h"

void count(int num, int *books_page) {
    for (int i = 0; i < num; i++) {
        long long n = books_page[i], digits[10] = {0};
        for (long long place = 1; place <= n; place *= 10) {
            long long high = n / place / 10, low = n % place;
            int current = n / place % 10;
            for (int d = 0; d <= 9; d++) {
                digits[d] += high * place;
                if (current > d) digits[d] += place;
                if (current == d) digits[d] += low + 1;
            }
            // 맨 앞자리에 적지 않는 0을 제외한다.
            digits[0] -= place;
        }
        print(digits);
    }
}
