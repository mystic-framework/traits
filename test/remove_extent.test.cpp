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
/// @file remove_extent.test.cpp
/// @brief This file contains tests for the `RemoveExtent` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_extent;

using mystic::traits::RemoveExtent;
using mystic::traits::RemoveExtentT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("RemoveExtent removes one dimension from 1D arrays", "[mystic][traits][remove_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[3]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const int[3]>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<volatile int[3]>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const volatile int[3]>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[]>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const int[]>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<volatile int[]>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const volatile int[]>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Widget[2]>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Widget[]>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Incomplete[]>, Incomplete>);
}

TEST_CASE("RemoveExtent removes only the outermost dimension of multi-dimensional arrays",
          "[mystic][traits][remove_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[2][3]>, int[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[2][3][4]>, int[3][4]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[][3]>, int[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[][3][4]>, int[3][4]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const int[2][3][4]>, const int[3][4]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const volatile int[][5]>, const volatile int[5]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Widget[2][5]>, Widget[5]>);
}

TEST_CASE("RemoveExtent leaves non-array types unchanged", "[mystic][traits][remove_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const volatile int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int&&>, int&&>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int (&)[3]>, int (&)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int (&&)[3]>, int (&&)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int (&)[]>, int (&)[]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int (*)[3]>, int (*)[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Widget>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<Incomplete>, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<void()>, void()>);
}

TEST_CASE("RemoveExtentT matches RemoveExtent::Type", "[mystic][traits][remove_extent]") {
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int>, RemoveExtent<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[2][3]>, RemoveExtent<int[2][3]>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveExtentT<int[]>, RemoveExtent<int[]>::Type>);
}

// NOLINTEND(modernize-avoid-c-arrays)
