/// ------------------------------------------------------------------------------------------------
/// Copyright 2026-present The Mystic Framework Authors
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.
/// ------------------------------------------------------------------------------------------------
/// @file is_same.test.cpp
/// @brief This file contains tests for the `IsSame` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_same;

using mystic::traits::IsSame;
using mystic::traits::IsSameV;

namespace {

struct Widget {};
struct OtherWidget {};
struct Incomplete;

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

void FreeFuncA();
int FreeFuncB();

}  // namespace

TEST_CASE("IsSame returns true for identical types", "[mystic][traits][is_same]") {
  STATIC_REQUIRE(IsSameV<int, int>);
  STATIC_REQUIRE(IsSameV<const int, const int>);
  STATIC_REQUIRE(IsSameV<volatile int, volatile int>);
  STATIC_REQUIRE(IsSameV<const volatile int, const volatile int>);
  STATIC_REQUIRE(IsSameV<void, void>);
  STATIC_REQUIRE(IsSameV<std::nullptr_t, decltype(nullptr)>);
  STATIC_REQUIRE(IsSameV<Widget, Widget>);
  STATIC_REQUIRE(IsSameV<Incomplete, Incomplete>);
  STATIC_REQUIRE(IsSameV<int&, int&>);
  STATIC_REQUIRE(IsSameV<int&&, int&&>);
  STATIC_REQUIRE(IsSameV<int*, int*>);
  STATIC_REQUIRE(IsSameV<ScopedEnum, ScopedEnum>);
  STATIC_REQUIRE(IsSameV<decltype(FreeFuncA), void()>);
  STATIC_REQUIRE(IsSameV<int[3], int[3]>);  // NOLINT
  STATIC_REQUIRE(IsSameV<int[], int[]>);    // NOLINT
}

TEST_CASE("IsSame returns false for different types", "[mystic][traits][is_same]") {
  STATIC_REQUIRE(!IsSameV<int, const int>);
  STATIC_REQUIRE(!IsSameV<const int, volatile int>);
  STATIC_REQUIRE(!IsSameV<int, unsigned int>);
  STATIC_REQUIRE(!IsSameV<int, long>);
  STATIC_REQUIRE(!IsSameV<void, const void>);
  STATIC_REQUIRE(!IsSameV<Widget, OtherWidget>);
  STATIC_REQUIRE(!IsSameV<int&, int&&>);
  STATIC_REQUIRE(!IsSameV<int&, const int&>);
  STATIC_REQUIRE(!IsSameV<int*, const int*>);
  STATIC_REQUIRE(!IsSameV<ScopedEnum, UnscopedEnum>);
  STATIC_REQUIRE(!IsSameV<decltype(FreeFuncA), decltype(FreeFuncB)>);
  STATIC_REQUIRE(!IsSameV<int[3], int[4]>);  // NOLINT
  STATIC_REQUIRE(!IsSameV<int[3], int[]>);   // NOLINT
}

TEST_CASE("IsSameV matches IsSame::Value", "[mystic][traits][is_same]") {
  STATIC_REQUIRE(IsSameV<int, int> == IsSame<int, int>::Value);
  STATIC_REQUIRE(IsSameV<int, const int> == IsSame<int, const int>::Value);
  STATIC_REQUIRE(IsSameV<Widget, OtherWidget> == IsSame<Widget, OtherWidget>::Value);
}
