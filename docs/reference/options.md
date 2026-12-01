# Options

```c++
struct options {
    std::optional<std::size_t> sbo_size{};                              // (1)
    std::optional<std::size_t> sbo_alignment{};                         // (2)
    std::optional<lookup_rule> function_lookup{};                       // (3)
};
```

Declared as a `static constexpr` member of a trait, under any name, along with
an optional allocator:

```c++
struct /* any trait */ {
    static constexpr rjk::options options{.sbo_size = 64};
    using allocator_type = std::allocator<std::byte>;                   // (4)
};
```

Options can also come from a trait's bases. An unset option keeps its default
and doesn't conflict with other traits, but two different values for the same
option are a compile error. See
[05_performance_tuning.md](../ducks/05_performance_tuning.md#performance-options).

1. The size of the buffer objects are stored in without allocating.
   `3 * sizeof(void*)` by default.
2. The alignment of that buffer. `alignof(void*)` by default.
3. How the trait's own member functions are matched. Unlike the other options,
   it applies only to the trait that sets it. `lookup_rule::none` by default.
   See [`lookup_rule`](traits.md#lookup_rule).
4. The allocator for objects that don't fit the buffer, and for constructing
   those that do. `std::allocator<std::byte>` by default.

An object is stored in the buffer if it fits, is aligned to at most
`sbo_alignment`, and can be moved through the allocator without throwing.
