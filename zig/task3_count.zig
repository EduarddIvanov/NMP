const std = @import("std");

fn countChar(s: []const u8, c: u8) usize {
    var count: usize = 0;
    for (s) |ch| {
        if (ch == c) count += 1;
    }
    return count;
}

pub fn main() void {
    const text: []const u8 = "hello, world";

    std.debug.print("'l' у всьому рядку: {d}\n", .{countChar(text, 'l')});
    std.debug.print("'l' у підрядку hello: {d}\n", .{countChar(text[0..5], 'l')});
    std.debug.print("'o' у підрядку world: {d}\n", .{countChar(text[7..12], 'o')});
}
