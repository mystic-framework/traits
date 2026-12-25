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
/// @file rank.test.cpp
/// @brief This file contains tests for the `Rank` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.rank;

using mystic::traits::Rank;
using mystic::traits::RankV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

// NOLINTBEGIN(modernize-avoid-c-arrays)

TEST_CASE("Rank returns 0 for non-array types", "[mystic][traits][rank]") {
  STATIC_REQUIRE(RankV<int> == 0);
  STATIC_REQUIRE(RankV<const volatile int> == 0);
  STATIC_REQUIRE(RankV<int&> == 0);
  STATIC_REQUIRE(RankV<int&&> == 0);
  STATIC_REQUIRE(RankV<int*> == 0);
  STATIC_REQUIRE(RankV<Widget> == 0);
  STATIC_REQUIRE(RankV<Incomplete> == 0);
  STATIC_REQUIRE(RankV<void> == 0);
  STATIC_REQUIRE(RankV<void()> == 0);
}

TEST_CASE("Rank returns 1 for 1D arrays", "[mystic][traits][rank]") {
  STATIC_REQUIRE(RankV<int[3]> == 1);
  STATIC_REQUIRE(RankV<const int[3]> == 1);
  STATIC_REQUIRE(RankV<int[]> == 1);
  STATIC_REQUIRE(RankV<const volatile int[]> == 1);
  STATIC_REQUIRE(RankV<Widget[2]> == 1);
  STATIC_REQUIRE(RankV<Incomplete[]> == 1);
}

TEST_CASE("Rank returns dimension count for multi-dimensional arrays", "[mystic][traits][rank]") {
  STATIC_REQUIRE(RankV<int[2][3]> == 2);
  STATIC_REQUIRE(RankV<int[2][3][4]> == 3);
  STATIC_REQUIRE(RankV<int[][3]> == 2);
  STATIC_REQUIRE(RankV<int[][3][4]> == 3);
  STATIC_REQUIRE(RankV<const int[2][3][4]> == 3);
  STATIC_REQUIRE(RankV<Widget[2][5]> == 2);
}

TEST_CASE("Rank returns 0 for references and pointers to arrays", "[mystic][traits][rank]") {
  STATIC_REQUIRE(RankV<int (&)[3]> == 0);
  STATIC_REQUIRE(RankV<int (&&)[3]> == 0);
  STATIC_REQUIRE(RankV<int (&)[]> == 0);
  STATIC_REQUIRE(RankV<int (*)[3]> == 0);
  STATIC_REQUIRE(RankV<int (*)[2][3]> == 0);
}

TEST_CASE("RankV matches Rank::Value", "[mystic][traits][rank]") {
  STATIC_REQUIRE(RankV<int> == Rank<int>::Value);
  STATIC_REQUIRE(RankV<int[2][3]> == Rank<int[2][3]>::Value);
  STATIC_REQUIRE(RankV<int[]> == Rank<int[]>::Value);
}

// NOLINTEND(modernize-avoid-c-arrays)
