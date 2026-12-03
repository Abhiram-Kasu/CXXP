# CXXP

My own fork of llvm to add features that I want. 

[Explore the pipe-operator examples and tests](https://syrup.abhiram-kasu.workers.dev/r/CXXP_code).

So far I want to add range syntax like such:

```cpp
auto range = 0..10;

for ( auto item : 0..10 );

auto vec = std::vector<int>(10);

auto slice = vec[0..5]; 
static_assert(std::is_same<decltype(slice), std::span<int>>())
```


As of right now, this is valid syntax and works: 

```cpp
#include <print>
#include <ranges>

int main() {
  for (auto i : 20..50) {
    std::println("{}", i);
  }
}
```

`..` syntax is sugar for `std::ranges::iota_view`

```cpp

// Slicing syntax: 

auto vector = std::vector{0,1,2,3,4};

auto slice = vector[0..2];
assert(slice[0] == 0);
assert(slice[1] == 1);

```

Right now this is implemented using operator[] and std::span custom overloads for just the std::vector type. Future plan would be to do an bigger AST transformation to convert `vector[0..2]` into a `std::span` directly, and maybe allow user to still define an `operator[](std::ranges::iota_view)` if they want custom behavior instead of the regular transformation that we do.
