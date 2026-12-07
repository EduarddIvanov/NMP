const std = @import("std");

fn max(comptime T: type, a: T, b: T) T {
    switch (@typeInfo(T)) {
        .Int, .Float, .ComptimeInt, .ComptimeFloat => {},
        else => @compileError("max працює лише з числовими типами, а не з " ++ @typeName(T)),
    }
    return if (a > b) a else b;
}

pub fn main() void {
    var i: i32 = 5;
    var j: i32 = 3;

    // аргументи обчислюються по одному разу
    const m = max(i32, i, j);
    i += 1;
    j += 1;
    std.debug.print("max = {d}, i = {d}, j = {d}\n", .{ m, i, j });

    std.debug.print("max(u8) = {d}\n", .{max(u8, 200, 17)});
    std.debug.print("max(i64) = {d}\n", .{max(i64, -5, -9)});
    std.debug.print("max(f64) = {d}\n", .{max(f64, 2.5, 1.75)});

    // помилки компіляції:
    // _ = max(i32, 1, 2.5);      // 2.5 не перетворюється на i32
    // _ = max(i32, i, @as(u8, 1)); // різні типи
    // _ = max(bool, true, false);  // @compileError: не числовий тип
}

test "max для різних типів" {
    try std.testing.expectEqual(@as(i32, 7), max(i32, 3, 7));
    try std.testing.expectEqual(@as(u8, 200), max(u8, 200, 17));
    try std.testing.expectEqual(@as(f64, 2.5), max(f64, 2.5, 1.75));
}
