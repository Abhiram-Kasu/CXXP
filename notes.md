Notes for me since I keep forgetting stuff when I come back to work on this

To build the project this is the cmake config that I use : 
```bash
cmake -G Ninja -S runtimes ..   -DLLVM_ENABLE_RUNTIMES="libcxx;libcxxabi;libunwind"   -DCMAKE_BUILD_TYPE=Release   -DCMAKE_C_COMPILER=clang   -DCMAKE_CXX_COMPILER=clang++
``` 

Just build everything in the build dir tbh

To run custom test: 
```bash
./build/bin/llvm-lit -sv build/runtimes/runtimes-bins/libcxx/test/std/containers/sequences/vector/op_index_range.pass.cpp

```

For seeing lexer output
```bash
./bin/clang++ -Xclang -dump-tokens -fsyntax-only /tmp/test.cpp
```
