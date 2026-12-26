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
/// @file is_bounded_array.test.cpp
/// @brief This file contains tests for the `IsBoundedArray` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_bounded_array;

using mystic::traits::IsBoundedArray;
using mystic::traits::IsBoundedArrayV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("IsBoundedArray returns true for bounded arrays", "[mystic][traits][is_bounded_array]") {
  STATIC_REQUIRE(IsBoundedArrayV<int[3]>);
  STATIC_REQUIRE(IsBoundedArrayV<const int[3]>);
  STATIC_REQUIRE(IsBoundedArrayV<volatile int[3]>);
  STATIC_REQUIRE(IsBoundedArrayV<const volatile int[3]>);
  STATIC_REQUIRE(IsBoundedArrayV<Widget[2]>);
  STATIC_REQUIRE(IsBoundedArrayV<int[2][3]>);
  STATIC_REQUIRE(IsBoundedArrayV<int[2][3][4]>);
  STATIC_REQUIRE(IsBoundedArrayV<const int[2][5]>);
  STATIC_REQUIRE(IsBoundedArrayV<Widget[4][6]>);
}

TEST_CASE("IsBoundedArray returns false for unbounded arrays",
          "[mystic][traits][is_bounded_array]") {
  STATIC_REQUIRE(!IsBoundedArrayV<int[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<const int[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<volatile int[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<const volatile int[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<Widget[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<Incomplete[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<int[][3]>);
  STATIC_REQUIRE(!IsBoundedArrayV<const int[][3][4]>);
  STATIC_REQUIRE(!IsBoundedArrayV<Widget[][5]>);
}

TEST_CASE("IsBoundedArray returns false for non-array types",
          "[mystic][traits][is_bounded_array]") {
  STATIC_REQUIRE(!IsBoundedArrayV<int>);
  STATIC_REQUIRE(!IsBoundedArrayV<const volatile int>);
  STATIC_REQUIRE(!IsBoundedArrayV<int&>);
  STATIC_REQUIRE(!IsBoundedArrayV<int&&>);
  STATIC_REQUIRE(!IsBoundedArrayV<int*>);
  STATIC_REQUIRE(!IsBoundedArrayV<int (&)[3]>);
  STATIC_REQUIRE(!IsBoundedArrayV<int (&&)[3]>);
  STATIC_REQUIRE(!IsBoundedArrayV<int (&)[]>);
  STATIC_REQUIRE(!IsBoundedArrayV<int (*)[3]>);
  STATIC_REQUIRE(!IsBoundedArrayV<Widget>);
  STATIC_REQUIRE(!IsBoundedArrayV<Incomplete>);
  STATIC_REQUIRE(!IsBoundedArrayV<void>);
  STATIC_REQUIRE(!IsBoundedArrayV<void()>);
}

TEST_CASE("IsBoundedArrayV matches IsBoundedArray::Value", "[mystic][traits][is_bounded_array]") {
  STATIC_REQUIRE(IsBoundedArrayV<int> == IsBoundedArray<int>::Value);
  STATIC_REQUIRE(IsBoundedArrayV<int[3]> == IsBoundedArray<int[3]>::Value);
  STATIC_REQUIRE(IsBoundedArrayV<int[]> == IsBoundedArray<int[]>::Value);
}

// NOLINTEND(modernize-avoid-c-arrays)
