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
/// @file is_array.test.cpp
/// @brief This file contains tests for the `IsArray` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_array;

using mystic::traits::IsArray;
using mystic::traits::IsArrayV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("IsArray returns true for bounded arrays", "[mystic][traits][is_array]") {
  STATIC_REQUIRE(IsArrayV<int[3]>);
  STATIC_REQUIRE(IsArrayV<const int[3]>);
  STATIC_REQUIRE(IsArrayV<volatile int[3]>);
  STATIC_REQUIRE(IsArrayV<const volatile int[3]>);
  STATIC_REQUIRE(IsArrayV<Widget[2]>);
  STATIC_REQUIRE(IsArrayV<int[2][3]>);
  STATIC_REQUIRE(IsArrayV<int[2][3][4]>);
  STATIC_REQUIRE(IsArrayV<const int[2][5]>);
  STATIC_REQUIRE(IsArrayV<Widget[4][6]>);
}

TEST_CASE("IsArray returns true for unbounded arrays", "[mystic][traits][is_array]") {
  STATIC_REQUIRE(IsArrayV<int[]>);
  STATIC_REQUIRE(IsArrayV<const int[]>);
  STATIC_REQUIRE(IsArrayV<volatile int[]>);
  STATIC_REQUIRE(IsArrayV<const volatile int[]>);
  STATIC_REQUIRE(IsArrayV<Widget[]>);
  STATIC_REQUIRE(IsArrayV<Incomplete[]>);
  STATIC_REQUIRE(IsArrayV<int[][3]>);
  STATIC_REQUIRE(IsArrayV<const int[][3][4]>);
  STATIC_REQUIRE(IsArrayV<Widget[][5]>);
}

TEST_CASE("IsArray returns false for non-array types", "[mystic][traits][is_array]") {
  STATIC_REQUIRE(!IsArrayV<int>);
  STATIC_REQUIRE(!IsArrayV<const volatile int>);
  STATIC_REQUIRE(!IsArrayV<int&>);
  STATIC_REQUIRE(!IsArrayV<int&&>);
  STATIC_REQUIRE(!IsArrayV<int*>);
  STATIC_REQUIRE(!IsArrayV<int (&)[3]>);
  STATIC_REQUIRE(!IsArrayV<int (&&)[3]>);
  STATIC_REQUIRE(!IsArrayV<int (&)[]>);
  STATIC_REQUIRE(!IsArrayV<int (*)[3]>);
  STATIC_REQUIRE(!IsArrayV<Widget>);
  STATIC_REQUIRE(!IsArrayV<Incomplete>);
  STATIC_REQUIRE(!IsArrayV<void>);
  STATIC_REQUIRE(!IsArrayV<void()>);
}

// NOLINTEND(modernize-avoid-c-arrays)

TEST_CASE("IsArrayV matches IsArray::Value", "[mystic][traits][is_array]") {
  STATIC_REQUIRE(IsArrayV<int> == IsArray<int>::Value);
  STATIC_REQUIRE(IsArrayV<int[3]> == IsArray<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(IsArrayV<int[]> == IsArray<int[]>::Value);    // NOLINT
}
