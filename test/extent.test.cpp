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
/// @file extent.test.cpp
/// @brief This file contains tests for the `Extent` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.extent;

using mystic::traits::Extent;
using mystic::traits::ExtentV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("Extent returns 0 for non-array types", "[mystic][traits][extent]") {
  STATIC_REQUIRE(ExtentV<int> == 0);
  STATIC_REQUIRE(ExtentV<int, 0> == 0);
  STATIC_REQUIRE(ExtentV<int, 1> == 0);
  STATIC_REQUIRE(ExtentV<const volatile int> == 0);
  STATIC_REQUIRE(ExtentV<int&> == 0);
  STATIC_REQUIRE(ExtentV<int&&> == 0);
  STATIC_REQUIRE(ExtentV<int*> == 0);
  STATIC_REQUIRE(ExtentV<Widget> == 0);
  STATIC_REQUIRE(ExtentV<Incomplete> == 0);
  STATIC_REQUIRE(ExtentV<void> == 0);
  STATIC_REQUIRE(ExtentV<void()> == 0);
}

TEST_CASE("Extent returns size for 1D arrays", "[mystic][traits][extent]") {
  STATIC_REQUIRE(ExtentV<int[3]> == 3);
  STATIC_REQUIRE(ExtentV<int[3], 0> == 3);
  STATIC_REQUIRE(ExtentV<int[3], 1> == 0);
  STATIC_REQUIRE(ExtentV<const int[5]> == 5);
  STATIC_REQUIRE(ExtentV<int[]> == 0);
  STATIC_REQUIRE(ExtentV<int[], 0> == 0);
  STATIC_REQUIRE(ExtentV<int[], 1> == 0);
  STATIC_REQUIRE(ExtentV<const volatile int[]> == 0);
  STATIC_REQUIRE(ExtentV<Widget[2]> == 2);
  STATIC_REQUIRE(ExtentV<Incomplete[]> == 0);
}

TEST_CASE("Extent returns dimension size for multi-dimensional arrays",
          "[mystic][traits][extent]") {
  STATIC_REQUIRE(ExtentV<int[2][3]> == 2);
  STATIC_REQUIRE(ExtentV<int[2][3], 0> == 2);
  STATIC_REQUIRE(ExtentV<int[2][3], 1> == 3);
  STATIC_REQUIRE(ExtentV<int[2][3], 2> == 0);

  STATIC_REQUIRE(ExtentV<int[2][3][4], 0> == 2);
  STATIC_REQUIRE(ExtentV<int[2][3][4], 1> == 3);
  STATIC_REQUIRE(ExtentV<int[2][3][4], 2> == 4);
  STATIC_REQUIRE(ExtentV<int[2][3][4], 3> == 0);

  STATIC_REQUIRE(ExtentV<int[][3], 0> == 0);
  STATIC_REQUIRE(ExtentV<int[][3], 1> == 3);
  STATIC_REQUIRE(ExtentV<int[][3], 2> == 0);

  STATIC_REQUIRE(ExtentV<int[][3][4], 0> == 0);
  STATIC_REQUIRE(ExtentV<int[][3][4], 1> == 3);
  STATIC_REQUIRE(ExtentV<int[][3][4], 2> == 4);

  STATIC_REQUIRE(ExtentV<const int[2][5][7], 1> == 5);
  STATIC_REQUIRE(ExtentV<Widget[4][6], 1> == 6);
}

TEST_CASE("Extent returns 0 for references and pointers to arrays", "[mystic][traits][extent]") {
  STATIC_REQUIRE(ExtentV<int (&)[3]> == 0);
  STATIC_REQUIRE(ExtentV<int (&&)[3]> == 0);
  STATIC_REQUIRE(ExtentV<int (&)[]> == 0);
  STATIC_REQUIRE(ExtentV<int (*)[3]> == 0);
  STATIC_REQUIRE(ExtentV<int (*)[2][3], 0> == 0);
  STATIC_REQUIRE(ExtentV<int (*)[2][3], 1> == 0);
}

TEST_CASE("ExtentV matches Extent::Value", "[mystic][traits][extent]") {
  STATIC_REQUIRE(ExtentV<int> == Extent<int>::Value);
  STATIC_REQUIRE(ExtentV<int[2][3], 1> == Extent<int[2][3], 1>::Value);
  STATIC_REQUIRE(ExtentV<int[], 0> == Extent<int[], 0>::Value);
}

// NOLINTEND(modernize-avoid-c-arrays)
