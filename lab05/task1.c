#include <stdio.h>
#include <string.h>

int count_letters(const char *text, int *vowels, int *consonants);

int main(void)
{
    char text[101];
    int vowels, consonants;
    int status;

    printf("Введіть текст латиницею: ");
    if (fgets(text, sizeof(text), stdin) == NULL) {
        return 1;
    }

    status = count_letters(text, &vowels, &consonants);
    if (status != 0) {
        printf("помилка: порожній рядок\n");
        return 1;
    }

    printf("Голосних: %d\n", vowels);
    printf("Приголосних: %d\n", consonants);

    status = count_letters(NULL, &vowels, &consonants);
    printf("Виклик з NULL повернув код %d\n", status);

    return 0;
}

int count_letters(const char *text, int *vowels, int *consonants)
{
    if (text == NULL || vowels == NULL || consonants == NULL) {
        return 1;
    }
    if (*text == '\0' || *text == '\n') {
        return 1;
    }

    *vowels = 0;
    *consonants = 0;

    while (*text != '\0') {
        char c = *text;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            if (strchr("AEIOUaeiou", c) != NULL) {
                *vowels = *vowels + 1;
            } else {
                *consonants = *consonants + 1;
            }
        }
        text++;
    }

    return 0;
}
