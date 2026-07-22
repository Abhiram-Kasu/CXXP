# CXXP

My own fork of llvm to add features that I want. 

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

WIP is getting it work with slicing, maybe will keep the iota_view for even slicing, can optimize later.
