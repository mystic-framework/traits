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
/// @file remove_all_extent.test.cpp
/// @brief This file contains tests for the `RemoveAllExtent` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_all_extent;

using mystic::traits::RemoveAllExtent;
using mystic::traits::RemoveAllExtentT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("RemoveAllExtent removes all dimensions from 1D arrays",
          "[mystic][traits][remove_all_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[3]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const int[3]>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<volatile int[3]>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const volatile int[3]>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const int[]>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<volatile int[]>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const volatile int[]>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Widget[2]>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Widget[]>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Incomplete[]>, Incomplete>);
}

TEST_CASE("RemoveAllExtent removes all dimensions from multi-dimensional arrays",
          "[mystic][traits][remove_all_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[2][3]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[2][3][4]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[][3]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[][3][4]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const int[2][3][4]>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const volatile int[][5]>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Widget[2][5]>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Widget[][5][6]>, Widget>);
}

TEST_CASE("RemoveAllExtent leaves non-array types unchanged",
          "[mystic][traits][remove_all_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const volatile int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int&&>, int&&>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int (&)[3]>, int (&)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int (&&)[3]>, int (&&)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int (&)[]>, int (&)[]>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int (*)[3]>, int (*)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int (*)[2][3]>, int (*)[2][3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Widget>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<Incomplete>, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<void()>, void()>);
}

TEST_CASE("RemoveAllExtentT matches RemoveAllExtent::Type", "[mystic][traits][remove_all_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int>, RemoveAllExtent<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[2][3]>, RemoveAllExtent<int[2][3]>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveAllExtentT<int[]>, RemoveAllExtent<int[]>::Type>);
}

// NOLINTEND(modernize-avoid-c-arrays)
