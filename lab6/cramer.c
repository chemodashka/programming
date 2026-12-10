
#include <stdio.h>

double opr(double a[10][10], int n) {
    double d = 0;
    double c[10][10];
    int i, j, k, sign = 1;

    if (n == 1) {
        return a[0][0];
    }

    if (n == 2) {
        return a[0][0] * a[1][1] - a[0][1] * a[1][0];
    }

    for (k = 0; k < n; k++) {
        int p = 0;

        for (i = 1; i < n; i++) {
            int q = 0;

            for (j = 0; j < n; j++) {
                if (j != k) {
                    c[p][q] = a[i][j];
                    q++;
                }
            }
            p++;
        }

        d += sign * a[0][k] * opr(c, n - 1);
        sign = -sign;
    }

    return d;
}

int main() {
    int n, i, j, k;
    double a[10][10], b[10], c[10][10];
    double d, dx, x[10];

    printf("Введите размер системы: ");
    scanf("%d", &n);

    if (n < 1 || n > 10) {
        printf("Неверный размер матрицы");
        return 0;
    }

    printf("Введите коэффициенты и свободные члены:\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%lf", &a[i][j]);
        }
        scanf("%lf", &b[i]);
    }

    d = opr(a, n);

    if (d == 0) {
        printf("Метод Крамера неприменим: определитель равен нулю");
        return 0;
    }

    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                c[i][j] = a[i][j];
            }
            c[i][k] = b[i];
        }

        dx = opr(c, n);
        x[k] = dx / d;
    }

    printf("Решение системы:\n");

    for (i = 0; i < n; i++) {
        printf("x%d = %.3lf\n", i + 1, x[i]);
    }

    return 0;
}
