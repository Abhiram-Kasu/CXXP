//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03, c++11, c++14, c++17

// <vector>

// template <class _Start, class _Bound>
// std::span<value_type> operator[](std::ranges::iota_view<_Start, _Bound> range);

#include <cassert>
#include <ranges>
#include <span>
#include <vector>

#include "test_macros.h"

bool test() {
  // Non-const vector slice test
  {
    std::vector<int> v   = {10, 20, 30, 40, 50};
    std::span<int> slice = v[std::views::iota(1, 4)];

    assert(slice.size() == 3);
    assert(slice[0] == 20);
    assert(slice[1] == 30);
    assert(slice[2] == 40);

    // Verify mutations modify the underlying vector
    slice[0] = 99;
    assert(v[1] == 99);
  }

  // Const vector slice test
  {
    const std::vector<int> v   = {10, 20, 30, 40, 50};
    std::span<const int> slice = v[std::views::iota(0, 2)];

    assert(slice.size() == 2);
    assert(slice[0] == 10);
    assert(slice[1] == 20);
  }

  // Non-const vector slice test with slice literal
  {
    std::vector<int> v   = {10, 20, 30, 40, 50};
    std::span<int> slice = v[1..4];

    assert(slice.size() == 3);
    assert(slice[0] == 20);
    assert(slice[1] == 30);
    assert(slice[2] == 40);

    // Verify mutations modify the underlying vector
    slice[0] = 99;
    assert(v[1] == 99);
  }

  // Const vector slice test with slice literal
  {
    const std::vector<int> v   = {10, 20, 30, 40, 50};
    std::span<const int> slice = v[0..2];

    assert(slice.size() == 2);
    assert(slice[0] == 10);
    assert(slice[1] == 20);
  }

  return true;
}

int main(int, char**) {
  test();
#if TEST_STD_VER >= 20
  assert(test());
#endif
  return 0;
}
