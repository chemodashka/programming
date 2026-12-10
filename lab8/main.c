
#include <stdio.h>
#include <stdlib.h>

void print(int *a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", a[i * n + j]);
        }
        printf("\n");
    }
}

void turn(int *a, int *b, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            b[j * n + n - 1 - i] = a[i * n + j];
        }
    }
}

int turn2(int *a, int *b, int n) {
    int *t = malloc(n * n * sizeof(int));

    if (t == NULL) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            t[j * n + i] = a[i * n + j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            b[i * n + j] = t[i * n + n - 1 - j];
        }
    }

    free(t);
    return 1;
}

int main() {
    int n, ch;

    printf("Введите размер матрицы: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 1000) {
        printf("Неверный размер!\n");
        return 1;
    }

    int *a = malloc(n * n * sizeof(int));
    int *b = malloc(n * n * sizeof(int));
    int *c = malloc(n * n * sizeof(int));
    int *d = malloc(n * n * sizeof(int));

    if (a == NULL || b == NULL || c == NULL || d == NULL) {
        printf("Ошибка памяти!\n");
        free(a);
        free(b);
        free(c);
        free(d);
        return 1;
    }

    printf("Введите элементы матрицы:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &a[i * n + j]) != 1) {
                printf("Ошибка ввода!\n");
                free(a);
                free(b);
                free(c);
                free(d);
                return 1;
            }
        }
    }

    printf("\nИсходная матрица:\n");
    print(a, n);

    printf("\nВыберите поворот:\n");
    printf("1 - 90 градусов\n");
    printf("2 - 180 градусов\n");
    printf("3 - 270 градусов\n");

    if (scanf("%d", &ch) != 1 || ch < 1 || ch > 3) {
        printf("Неверный выбор!\n");
        free(a);
        free(b);
        free(c);
        free(d);
        return 1;
    }

    int *src = a;
    int *dst = b;

    for (int k = 0; k < ch; k++) {
        turn(src, dst, n);
        src = dst;
        dst = (dst == b) ? c : b;
    }

    if (src != b) {
        for (int i = 0; i < n * n; i++) {
            b[i] = src[i];
        }
    }

    src = a;
    dst = c;

    for (int k = 0; k < ch; k++) {
        if (!turn2(src, dst, n)) {
            printf("Ошибка памяти!\n");
            free(a);
            free(b);
            free(c);
            free(d);
            return 1;
        }

        src = dst;
        dst = (dst == c) ? d : c;
    }

    if (src != c) {
        for (int i = 0; i < n * n; i++) {
            c[i] = src[i];
        }
    }

    printf("\nРезультат:\n");
    print(b, n);

    printf("\nРезультат вторым способом:\n");
    print(c, n);

    int same = 1;

    for (int i = 0; i < n * n; i++) {
        if (b[i] != c[i]) {
            same = 0;
        }
    }

    if (same == 1) {
        printf("\nПроверка пройдена!\n");
    } else {
        printf("\nРезультаты не совпадают!\n");
    }

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}
