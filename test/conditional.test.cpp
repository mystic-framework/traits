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
/// @file conditional.test.cpp
/// @brief This file contains tests for the conditional utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.conditional;

using mystic::traits::Conditional;
using mystic::traits::ConditionalT;

namespace {

template <typename T, typename U>
using Larger = ConditionalT<(sizeof(T) >= sizeof(U)), T, U>;

template <int N>
using Pick = ConditionalT<N == 0, char, ConditionalT<N == 1, int, double>>;

template <bool Cond, typename T, typename F>
constexpr bool kMatchesAlias =
    std::is_same_v<ConditionalT<Cond, T, F>, typename Conditional<Cond, T, F>::Type>;

}  // namespace

TEST_CASE("Conditional selects a type", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(std::is_same_v<Conditional<true, int, double>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Conditional<false, int, double>::Type, double>);
}

TEST_CASE("Conditional preserves the selected type exactly", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(std::is_same_v<ConditionalT<true, const int, int>, const int>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<false, int, volatile int>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<true, int&, int>, int&>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<false, int, int&&>, int&&>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<true, int*, int>, int*>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<false, int, int[3]>, int[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<ConditionalT<true, int(char), int>, int(char)>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<false, int, void>, void>);
}

TEST_CASE("Conditional with identical types", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(std::is_same_v<ConditionalT<true, int, int>, int>);
  STATIC_REQUIRE(std::is_same_v<ConditionalT<false, int, int>, int>);
}

TEST_CASE("ConditionalT matches Conditional::Type", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(kMatchesAlias<true, char, long>);
  STATIC_REQUIRE(kMatchesAlias<false, char, long>);
}

TEST_CASE("ConditionalT works with computed conditions", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(std::is_same_v<Larger<char, int>, int>);
  STATIC_REQUIRE(std::is_same_v<Larger<double, char>, double>);
}

TEST_CASE("ConditionalT can be nested", "[mystic][traits][conditional]") {
  STATIC_REQUIRE(std::is_same_v<Pick<0>, char>);
  STATIC_REQUIRE(std::is_same_v<Pick<1>, int>);
  STATIC_REQUIRE(std::is_same_v<Pick<2>, double>);
}
