#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define SIZE 10

int find_min_pair(const int *start, size_t count, ptrdiff_t *index, int *min_diff);
void print_array(const int *arr, size_t count);

int main(void)
{
    int data[SIZE] = {15, -4, 23, 8, 42, 39, -10, 7, 30, 12};
    ptrdiff_t index;
    int min_diff;

    printf("Масив: ");
    print_array(data, SIZE);

    if (find_min_pair(data, SIZE, &index, &min_diff) != 0) {
        printf("помилка вхідних даних\n");
        return 1;
    }

    printf("Найменша різниця: %d\n", min_diff);
    printf("Пара: %d і %d (індекси %td і %td)\n",
           *(data + index), *(data + index + 1), index, index + 1);
    printf("Адреси: %p і %p\n", (void *)(data + index), (void *)(data + index + 1));

    printf("Масив з одного елемента, код: %d\n", find_min_pair(data, 1, &index, &min_diff));

    return 0;
}

int find_min_pair(const int *start, size_t count, ptrdiff_t *index, int *min_diff)
{
    const int *end;
    const int *left;
    const int *right;
    int d;

    if (start == NULL || index == NULL || min_diff == NULL || count < 2) {
        return 1;
    }

    end = start + count;
    left = start;
    right = start + 1;

    *min_diff = abs(*right - *left);
    *index = 0;

    while (right < end) {
        d = abs(*right - *left);
        if (d < *min_diff) {
            *min_diff = d;
            *index = left - start;
        }
        left++;
        right++;
    }

    return 0;
}

void print_array(const int *arr, size_t count)
{
    for (size_t i = 0; i < count; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}
