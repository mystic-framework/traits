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
/// @file is_unbounded_array.test.cpp
/// @brief This file contains tests for the `IsUnboundedArray` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_unbounded_array;

using mystic::traits::IsUnboundedArray;
using mystic::traits::IsUnboundedArrayV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("IsUnboundedArray returns true for unbounded arrays",
          "[mystic][traits][is_unbounded_array]") {
  STATIC_REQUIRE(IsUnboundedArrayV<int[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<const int[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<volatile int[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<const volatile int[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<Widget[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<Incomplete[]>);
  STATIC_REQUIRE(IsUnboundedArrayV<int[][3]>);
  STATIC_REQUIRE(IsUnboundedArrayV<const int[][3][4]>);
  STATIC_REQUIRE(IsUnboundedArrayV<Widget[][5]>);
}

TEST_CASE("IsUnboundedArray returns false for bounded arrays",
          "[mystic][traits][is_unbounded_array]") {
  STATIC_REQUIRE(!IsUnboundedArrayV<int[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<const int[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<volatile int[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<const volatile int[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<Widget[2]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int[2][3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int[2][3][4]>);
}

TEST_CASE("IsUnboundedArray returns false for non-array types",
          "[mystic][traits][is_unbounded_array]") {
  STATIC_REQUIRE(!IsUnboundedArrayV<int>);
  STATIC_REQUIRE(!IsUnboundedArrayV<const volatile int>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int&>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int&&>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int*>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int (&)[]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int (&&)[]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int (&)[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<int (*)[3]>);
  STATIC_REQUIRE(!IsUnboundedArrayV<Widget>);
  STATIC_REQUIRE(!IsUnboundedArrayV<Incomplete>);
  STATIC_REQUIRE(!IsUnboundedArrayV<void>);
  STATIC_REQUIRE(!IsUnboundedArrayV<void()>);
}

TEST_CASE("IsUnboundedArrayV matches IsUnboundedArray::Value",
          "[mystic][traits][is_unbounded_array]") {
  STATIC_REQUIRE(IsUnboundedArrayV<int> == IsUnboundedArray<int>::Value);
  STATIC_REQUIRE(IsUnboundedArrayV<int[]> == IsUnboundedArray<int[]>::Value);
  STATIC_REQUIRE(IsUnboundedArrayV<int[3]> == IsUnboundedArray<int[3]>::Value);
}

// NOLINTEND(modernize-avoid-c-arrays)
