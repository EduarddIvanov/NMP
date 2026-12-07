const std = @import("std");

pub fn main() !void {
    var gpa = std.heap.GeneralPurposeAllocator(.{}){};
    defer _ = gpa.deinit();
    const allocator = gpa.allocator();

    const n = 10;
    const arr = try allocator.alloc(i32, n);
    // defer allocator.free(arr); забули, буде витік

    for (arr, 0..) |*item, i| {
        const idx: i32 = @intCast(i);
        item.* = idx * idx;
    }

    var sum: i32 = 0;
    for (arr) |item| {
        sum += item;
    }
    std.debug.print("sum = {d}\n", .{sum});
}
