#include <stdio.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main(void) {
    int i = 5, j = 3;

    // розгортається в ((i++) > (j++) ? (i++) : (j++))
    int m = MAX(i++, j++);
    printf("max = %d, i = %d, j = %d\n", m, i, j);
    // очікували max = 5, i = 6, j = 4
    // насправді i збільшилось двічі: max = 6, i = 7, j = 4

    return 0;
}
