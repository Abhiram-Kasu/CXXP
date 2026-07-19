# CXXP

My own fork of llvm to add features that I want. 

So far I want to add range syntax like such:

```
auto range = 0..10;

for ( auto item : 0..10 );

auto vec = std::vector<int>(10);

auto slice = vec[0..5]; 
static_assert(std::is_same<decltype(slice), std::span<int>>())
```

