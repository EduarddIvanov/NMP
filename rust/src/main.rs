use std::alloc::{GlobalAlloc, Layout, System};
use std::collections::BinaryHeap;
use std::cmp::Reverse;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::time::Instant;

// лічильний алокатор для заміру пікової виділеної пам'яті
struct CountingAllocator;

static ALLOCATED: AtomicUsize = AtomicUsize::new(0);
static PEAK: AtomicUsize = AtomicUsize::new(0);

unsafe impl GlobalAlloc for CountingAllocator {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        let ptr = System.alloc(layout);
        if !ptr.is_null() {
            let now = ALLOCATED.fetch_add(layout.size(), Ordering::Relaxed) + layout.size();
            PEAK.fetch_max(now, Ordering::Relaxed);
        }
        ptr
    }

    unsafe fn dealloc(&self, ptr: *mut u8, layout: Layout) {
        ALLOCATED.fetch_sub(layout.size(), Ordering::Relaxed);
        System.dealloc(ptr, layout);
    }
}

#[global_allocator]
static ALLOCATOR: CountingAllocator = CountingAllocator;

const N: usize = 1000;
const TOP: usize = 10;

// простий лінійний конгруентний генератор, щоб алгоритм був ідентичний у C++
fn generate(seed: u64) -> Vec<u32> {
    let mut state = seed;
    let mut data = Vec::with_capacity(N);
    for _ in 0..N {
        state = state.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        data.push(((state >> 33) % 101) as u32);
    }
    data
}

// 10 найбільших через min-heap фіксованого розміру — без повного сортування
fn top_largest(data: &[u32]) -> Vec<u32> {
    let mut heap: BinaryHeap<Reverse<u32>> = BinaryHeap::with_capacity(TOP + 1);
    for &x in data {
        if heap.len() < TOP {
            heap.push(Reverse(x));
        } else if let Some(&Reverse(min)) = heap.peek() {
            if x > min {
                heap.pop();
                heap.push(Reverse(x));
            }
        }
    }
    let mut result: Vec<u32> = heap.into_iter().map(|Reverse(x)| x).collect();
    result.sort_unstable_by(|a, b| b.cmp(a));
    result
}

fn main() {
    let data = generate(123456789);

    let start = Instant::now();
    let top = top_largest(&data);
    let elapsed = start.elapsed();

    println!("Згенеровано чисел: {}", N);
    println!("10 найбільших: {:?}", top);
    println!("Час пошуку: {:.3} мкс", elapsed.as_secs_f64() * 1_000_000.0);
    println!("Пікова виділена пам'ять: {} байт", PEAK.load(Ordering::Relaxed));
}
