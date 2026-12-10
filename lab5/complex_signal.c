
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int main(void) {
    int re[N];
    int im[N];

    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        re[i] = -32768 + rand() % 65536;
        im[i] = -32768 + rand() % 65536;
    }

    for (int k = 0; k < N; k++) {
        printf("s[%d] = %d.0 + j*(%d.0)\n", k, re[k], im[k]);
    }

    long long E = 0;
    for (int k = 0; k < N; k++) {
        E += (long long)re[k] * re[k] + (long long)im[k] * im[k];
    }

    printf("Энергия сигнала: %lld\n", E);

    int max_re = re[0];
    int max_i = 0;

    for (int k = 1; k < N; k++) {
        if (re[k] > max_re) {
            max_re = re[k];
            max_i = k;
        }
    }

    printf("Максимум реальной части: %d\n", max_re);
    printf("Индекс: %d\n", max_i);

    return 0;
}
