const std = @import("std");

fn countChar(s: []const u8, c: u8) usize {
    var count: usize = 0;
    for (s) |ch| {
        if (ch == c) count += 1;
    }
    return count;
}

pub fn main() void {
    const text: []const u8 = "hello";

    // кінець зрізу береться з аргументів, тому відомий лише під час виконання
    var end: usize = 20;
    _ = &end;

    // у Debug: panic: index out of bounds (end 20, len 5)
    const part = text[0..end];
    std.debug.print("'l' = {d}\n", .{countChar(part, 'l')});
}
