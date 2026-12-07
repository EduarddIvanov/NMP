#include <stdio.h>
#include <limits.h>

// 0 - успіх, -1 - ділення на нуль, -2 - переповнення
int safe_div(int a, int b, int *result) {
    if (b == 0) {
        return -1;
    }
    if (a == INT_MIN && b == -1) {
        return -2;
    }
    *result = a / b;
    return 0;
}

int main(void) {
    int res;

    // правильне використання
    if (safe_div(10, 2, &res) == 0) {
        printf("10 / 2 = %d\n", res);
    }

    int code = safe_div(10, 0, &res);
    if (code != 0) {
        printf("помилка, код %d\n", code);
    }

    // програміст забув перевірити код повернення
    int bad;
    safe_div(10, 0, &bad);
    printf("10 / 0 = %d\n", bad); // bad не ініціалізовано, сміття

    return 0;
}
