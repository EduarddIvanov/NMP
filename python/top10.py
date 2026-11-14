import heapq
import time
import tracemalloc

N = 1000
TOP = 10

# той самий LCG, що й у Julia-реалізації, щоб дані збігалися
def generate(seed):
    state = seed
    data = []
    mask = (1 << 64) - 1
    for _ in range(N):
        state = (state * 6364136223846793005 + 1442695040888963407) & mask
        data.append((state >> 33) % 101)
    return data


# 10 найбільших через min-heap фіксованого розміру - без повного сортування
def top_largest(data):
    heap = []
    for x in data:
        if len(heap) < TOP:
            heapq.heappush(heap, x)
        elif x > heap[0]:
            heapq.heapreplace(heap, x)
    return sorted(heap, reverse=True)


def main():
    data = generate(123456789)

    tracemalloc.start()
    start = time.perf_counter()
    top = top_largest(data)
    elapsed = (time.perf_counter() - start) * 1_000_000.0
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()

    print(f"Згенеровано чисел: {N}")
    print("10 найбільших:", top)
    print(f"Час пошуку: {elapsed:.3f} мкс")
    print(f"Пікова виділена пам'ять: {peak} байт")


if __name__ == "__main__":
    main()
