#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif

// лічильник виділеної пам'яті через перевантаження глобального new/delete
static size_t g_allocated = 0;
static size_t g_peak = 0;

void* operator new(size_t size) {
    void* p = std::malloc(size + sizeof(size_t));
    if (!p) throw std::bad_alloc();
    *static_cast<size_t*>(p) = size;
    g_allocated += size;
    if (g_allocated > g_peak) g_peak = g_allocated;
    return static_cast<char*>(p) + sizeof(size_t);
}

void operator delete(void* p) noexcept {
    if (!p) return;
    char* real = static_cast<char*>(p) - sizeof(size_t);
    g_allocated -= *reinterpret_cast<size_t*>(real);
    std::free(real);
}

void operator delete(void* p, size_t) noexcept {
    operator delete(p);
}

const int N = 1000;
const int TOP = 10;

// той самий LCG, що й у Rust-реалізації
std::vector<uint32_t> generate(uint64_t seed) {
    uint64_t state = seed;
    std::vector<uint32_t> data;
    data.reserve(N);
    for (int i = 0; i < N; ++i) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        data.push_back(static_cast<uint32_t>((state >> 33) % 101));
    }
    return data;
}

// 10 найбільших через min-heap фіксованого розміру
std::vector<uint32_t> top_largest(const std::vector<uint32_t>& data) {
    std::priority_queue<uint32_t, std::vector<uint32_t>, std::greater<uint32_t>> heap;
    for (uint32_t x : data) {
        if (static_cast<int>(heap.size()) < TOP) {
            heap.push(x);
        } else if (x > heap.top()) {
            heap.pop();
            heap.push(x);
        }
    }
    std::vector<uint32_t> result;
    result.reserve(TOP);
    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }
    std::sort(result.rbegin(), result.rend());
    return result;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::vector<uint32_t> data = generate(123456789ULL);

    auto start = std::chrono::high_resolution_clock::now();
    std::vector<uint32_t> top = top_largest(data);
    auto end = std::chrono::high_resolution_clock::now();

    double micros = std::chrono::duration<double, std::micro>(end - start).count();

    printf("Згенеровано чисел: %d\n", N);
    printf("10 найбільших: ");
    for (uint32_t x : top) printf("%u ", x);
    printf("\n");
    printf("Час пошуку: %.3f мкс\n", micros);
    printf("Пікова виділена пам'ять: %zu байт\n", g_peak);
    return 0;
}
