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
    char text[] = "hello";

    // довжина 20 при буфері у 6 байт, читання за межами масиву
    printf("'l' = %zu\n", count_char(text, 20, 'l'));

    return 0;
}
