using DataStructures

const N = 1000
const TOP = 10

# той самий LCG, що й у Python-реалізації, щоб дані збігалися
function generate(seed::UInt64)
    state = seed
    data = Vector{UInt32}(undef, N)
    for i in 1:N
        state = state * 0x5851f42d4c957f2d + 0x14057b7ef767814f
        data[i] = UInt32((state >> 33) % 101)
    end
    return data
end

# 10 найбільших через min-heap фіксованого розміру - без повного сортування
function top_largest(data::Vector{UInt32})
    heap = BinaryMinHeap{UInt32}()
    for x in data
        if length(heap) < TOP
            push!(heap, x)
        elseif x > first(heap)
            pop!(heap)
            push!(heap, x)
        end
    end
    return sort(extract_all!(heap); rev=true)
end

function main()
    data = generate(UInt64(123456789))

    # прогрів, щоб прибрати час JIT-компіляції з заміру
    top_largest(data)

    stats = @timed top = top_largest(data)
    micros = stats.time * 1_000_000

    println("Згенеровано чисел: ", N)
    println("10 найбільших: ", top)
    println("Час пошуку: ", round(micros; digits=3), " мкс")
    println("Пікова виділена пам'ять: ", stats.bytes, " байт")
end

main()
