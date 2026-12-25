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
/// @file enable_if.test.cpp
/// @brief This file contains tests for the enable_if utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.enable_if;

using mystic::traits::EnableIf;
using mystic::traits::EnableIfT;

namespace {

template <typename T>
concept HasType = requires { typename T::Type; };

template <typename T, EnableIfT<std::is_integral_v<T>, int> = 0>
constexpr int Classify(T /*value*/) {
  return 1;
}

template <typename T, EnableIfT<!std::is_integral_v<T>, int> = 0>
constexpr int Classify(T /*value*/) {
  return 2;
}

template <typename T>
constexpr EnableIfT<std::is_integral_v<T>, T> Twice(T value) {
  return value * 2;
}

template <typename T>
concept CanTwice = requires(T value) { Twice(value); };

}  // namespace

TEST_CASE("EnableIf defines Type when the condition is true", "[mystic][traits][enable_if]") {
  STATIC_REQUIRE(std::is_same_v<EnableIf<true>::Type, void>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, const int>::Type, const int>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, int&>::Type, int&>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, int&&>::Type, int&&>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, int*>::Type, int*>);
  STATIC_REQUIRE(std::is_same_v<EnableIf<true, int[3]>::Type, int[3]>);  // NOLINT
}

TEST_CASE("EnableIf has no Type when the condition is false", "[mystic][traits][enable_if]") {
  STATIC_REQUIRE(HasType<EnableIf<true, int>>);
  STATIC_REQUIRE_FALSE(HasType<EnableIf<false>>);
  STATIC_REQUIRE_FALSE(HasType<EnableIf<false, int>>);
}

TEST_CASE("EnableIfT aliases the enabled type", "[mystic][traits][enable_if]") {
  STATIC_REQUIRE(std::is_same_v<EnableIfT<true>, void>);
  STATIC_REQUIRE(std::is_same_v<EnableIfT<true, int>, int>);
  STATIC_REQUIRE(std::is_same_v<EnableIfT<true, const int&>, const int&>);
}

TEST_CASE("EnableIfT selects between overloads", "[mystic][traits][enable_if]") {
  STATIC_REQUIRE(Classify(1) == 1);
  STATIC_REQUIRE(Classify('a') == 1);
  STATIC_REQUIRE(Classify(1.5) == 2);
}

TEST_CASE("EnableIfT removes a function from overload resolution", "[mystic][traits][enable_if]") {
  STATIC_REQUIRE(CanTwice<int>);
  STATIC_REQUIRE_FALSE(CanTwice<double>);
  REQUIRE(Twice(21) == 42);
}
