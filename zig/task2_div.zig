const std = @import("std");

const DivError = error{ DivisionByZero, Overflow };

fn safeDiv(a: i32, b: i32) DivError!i32 {
    if (b == 0) return error.DivisionByZero;
    if (a == std.math.minInt(i32) and b == -1) return error.Overflow;
    return @divTrunc(a, b);
}

// try передає помилку далі викликачу
fn calc(a: i32, b: i32, c: i32) !i32 {
    const first = try safeDiv(a, b);
    return try safeDiv(first, c);
}

pub fn main() !void {
    // catch зі значенням за замовчуванням
    const x = safeDiv(10, 0) catch 0;
    std.debug.print("10 / 0 (catch 0) = {d}\n", .{x});

    // catch з обробкою кожної помилки
    const y = safeDiv(std.math.minInt(i32), -1) catch |err| switch (err) {
        error.DivisionByZero => blk: {
            std.debug.print("ділення на нуль\n", .{});
            break :blk 0;
        },
        error.Overflow => blk: {
            std.debug.print("переповнення\n", .{});
            break :blk 0;
        },
    };
    std.debug.print("y = {d}\n", .{y});

    // if / else для розгалуження за результатом
    if (safeDiv(20, 4)) |v| {
        std.debug.print("20 / 4 = {d}\n", .{v});
    } else |err| {
        std.debug.print("помилка: {s}\n", .{@errorName(err)});
    }

    const z = try calc(100, 5, 2);
    std.debug.print("100 / 5 / 2 = {d}\n", .{z});

    // ігнорувати результат не можна, це помилка компіляції:
    // safeDiv(10, 0);
    // error: error union is ignored

    // main повертає !void, тому тут помилка завершить програму зі стеком викликів
    const w = try calc(1, 0, 1);
    std.debug.print("w = {d}\n", .{w});
}
