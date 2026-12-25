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
/// @file integral_constant.test.cpp
/// @brief This file contains tests for the `integral_constant` template.
/// compile-time constant wrapper for integral types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <limits>
#include <type_traits>

import mystic.traits.integral_constant;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IntegralConstant;
using mystic::traits::TrueType;

TEST_CASE("IntegralConstant stores its value", "[mystic][traits][integral_constant]") {
  STATIC_REQUIRE(IntegralConstant<int, 42>::Value == 42);
  STATIC_REQUIRE(IntegralConstant<int, 0>::Value == 0);
  STATIC_REQUIRE(IntegralConstant<int, -7>::Value == -7);
  STATIC_REQUIRE(IntegralConstant<char, 'm'>::Value == 'm');

  constexpr int kMin = std::numeric_limits<int>::min();
  constexpr unsigned long long kMax = std::numeric_limits<unsigned long long>::max();  // NOLINT
  STATIC_REQUIRE(IntegralConstant<int, kMin>::Value == kMin);
  STATIC_REQUIRE(IntegralConstant<unsigned long long, kMax>::Value == kMax);
}

TEST_CASE("IntegralConstant exposes its member types", "[mystic][traits][integral_constant]") {
  using Constant = IntegralConstant<short, 3>;  // NOLINT

  STATIC_REQUIRE(std::is_same_v<Constant::ValueType, short>);
  STATIC_REQUIRE(std::is_same_v<Constant::Type, Constant>);
  STATIC_REQUIRE(std::is_same_v<decltype(Constant::Value), const short>);
}

TEST_CASE("IntegralConstant converts and is callable", "[mystic][traits][integral_constant]") {
  constexpr IntegralConstant<int, 5> kFive{};

  STATIC_REQUIRE(static_cast<int>(kFive) == 5);
  STATIC_REQUIRE(kFive() == 5);
  STATIC_REQUIRE(std::is_convertible_v<IntegralConstant<int, 5>, int>);
  STATIC_REQUIRE(std::is_same_v<decltype(kFive()), int>);
  STATIC_REQUIRE(noexcept(static_cast<int>(kFive)));
  STATIC_REQUIRE(noexcept(kFive()));

  // Runtime calls.
  IntegralConstant<int, 5> five{};
  const int converted = five;
  REQUIRE(converted == 5);
  REQUIRE(five() == 5);
}

TEST_CASE("IntegralConstant works in constant expressions", "[mystic][traits][integral_constant]") {
  constexpr IntegralConstant<int, 4> kFour{};

  int buffer[kFour()] = {};  // NOLINT
  STATIC_REQUIRE(sizeof(buffer) == 4 * sizeof(int));
  STATIC_REQUIRE(IntegralConstant<int, kFour>::Value == 4);
}

TEST_CASE("IntegralConstant is an empty, trivial type", "[mystic][traits][integral_constant]") {
  using Constant = IntegralConstant<int, 1>;

  STATIC_REQUIRE(std::is_empty_v<Constant>);
  STATIC_REQUIRE(std::is_trivially_copyable_v<Constant>);
  STATIC_REQUIRE(std::is_trivially_default_constructible_v<Constant>);
}

TEST_CASE("BoolConstant is an alias of IntegralConstant", "[mystic][traits][integral_constant]") {
  STATIC_REQUIRE(std::is_same_v<BoolConstant<true>, IntegralConstant<bool, true>>);
  STATIC_REQUIRE(std::is_same_v<BoolConstant<false>, IntegralConstant<bool, false>>);
}

TEST_CASE("TrueType and FalseType hold boolean values", "[mystic][traits][integral_constant]") {
  STATIC_REQUIRE(TrueType::Value);
  STATIC_REQUIRE_FALSE(FalseType::Value);
  STATIC_REQUIRE(TrueType{}());
  STATIC_REQUIRE_FALSE(FalseType{}());
  STATIC_REQUIRE(std::is_same_v<TrueType::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<TrueType::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseType::Type, FalseType>);
  STATIC_REQUIRE_FALSE(std::is_same_v<TrueType, FalseType>);
}
