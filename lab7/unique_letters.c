#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    char s[200];
    int x = 0;

    printf("Введите текст: ");
    fgets(s, sizeof(s), stdin);

    int p = strlen(s);

    for (int i = 0; i < p; i++) {
        if (s[i] == '\n') {
            s[i] = '\0';
            p = i;
            break;
        }
    }

    printf("Буквы, которые встречаются один раз: ");

    for (int i = 0; i < p; i++) {
        if (!isalpha((unsigned char)s[i])) {
            continue;
        }

        int count = 0;

        for (int j = 0; j < p; j++) {
            if (tolower((unsigned char)s[i]) ==
                tolower((unsigned char)s[j])) {
                count++;
            }
        }

        if (count == 1) {
            printf("%c ", s[i]);
            x++;
        }
    }

    printf("\nКоличество таких букв: %d\n", x);

    return 0;
}