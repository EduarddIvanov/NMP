#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 10;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        return 1;
    }

    // <= замість <, останній запис виходить за межі масиву
    for (int i = 0; i <= n; i++) {
        arr[i] = i * i;
    }

    long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    printf("sum = %ld\n", sum);

    free(arr);
    return 0;
}
