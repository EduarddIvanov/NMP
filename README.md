# Порівняння C і Zig
Комп'ютерний практикум №4 з дисципліни «Новітні мови програмування».
Порівняння C і Zig: робота з пам'яттю, обробка помилок, зрізи, метапрограмування.

## Структура
- `c/` - програми мовою C
- `zig/` - програми мовою Zig

| Завдання | C | Zig |
|---|---|---|
| 1. Пам'ять | `task1_leak.c`, `task1_overflow.c` | `task1_leak.zig`, `task1_fixed.zig` |
| 2. Помилки | `task2_div.c` | `task2_div.zig` |
| 3. Рядки і зрізи | `task3_count.c`, `task3_oob.c` | `task3_count.zig`, `task3_oob.zig` |
| 4. Метапрограмування | `task4_max.c` | `task4_max.zig` |

## Запуск
Код розрахований на Zig 0.13 (у новіших версіях `GeneralPurposeAllocator` перейменовано на `DebugAllocator`, а теги `@typeInfo` пишуться з малої літери).

C:
```
gcc -Wall -g c/task1_leak.c -o task1_leak
valgrind --leak-check=full ./task1_leak
```

Zig:
```
zig run zig/task1_leak.zig
zig run zig/task1_fixed.zig
zig test zig/task4_max.zig
```
