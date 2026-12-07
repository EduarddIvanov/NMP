#include <stdio.h>
#include <stddef.h>

size_t count_char(const char *s, size_t len, char c) {
    size_t count = 0;
    for (size_t i = 0; i < len; i++) {
        if (s[i] == c) {
            count++;
        }
    }
    return count;
}

int main(void) {
    const char *text = "hello, world";

    printf("'l' у всьому рядку: %zu\n", count_char(text, 12, 'l'));
    // підрядок "hello" - вказівник на початок і довжина 5
    printf("'l' у підрядку hello: %zu\n", count_char(text, 5, 'l'));
    // підрядок "world" починається зі зміщення 7
    printf("'o' у підрядку world: %zu\n", count_char(text + 7, 5, 'o'));

    return 0;
}
