#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 10;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = i * i;
    }

    long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    printf("sum = %ld\n", sum);

    // free(arr) не викликано - витік пам'яті
    return 0;
}
