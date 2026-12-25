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
/// @file is_const.test.cpp
/// @brief This file contains tests for the `IsConst` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_const;

using mystic::traits::FalseType;
using mystic::traits::IsConst;
using mystic::traits::IsConstV;
using mystic::traits::TrueType;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("IsConst is false for non-const types", "[mystic][traits][is_const]") {
  STATIC_REQUIRE_FALSE(IsConstV<int>);
  STATIC_REQUIRE_FALSE(IsConstV<volatile int>);
  STATIC_REQUIRE_FALSE(IsConstV<void>);
  STATIC_REQUIRE_FALSE(IsConstV<Widget>);
}

TEST_CASE("IsConst is true for const types", "[mystic][traits][is_const]") {
  STATIC_REQUIRE(IsConstV<const int>);
  STATIC_REQUIRE(IsConstV<const volatile int>);
  STATIC_REQUIRE(IsConstV<const void>);
  STATIC_REQUIRE(IsConstV<const Widget>);
}

TEST_CASE("IsConst only checks top-level const on pointers", "[mystic][traits][is_const]") {
  STATIC_REQUIRE_FALSE(IsConstV<const int*>);
  STATIC_REQUIRE(IsConstV<int* const>);
  STATIC_REQUIRE(IsConstV<const int* const>);
}

TEST_CASE("IsConst is false for references", "[mystic][traits][is_const]") {
  STATIC_REQUIRE_FALSE(IsConstV<const int&>);
  STATIC_REQUIRE_FALSE(IsConstV<const int&&>);
}

TEST_CASE("IsConst is true for arrays of const elements", "[mystic][traits][is_const]") {
  STATIC_REQUIRE(IsConstV<const int[3]>);     // NOLINT
  STATIC_REQUIRE(IsConstV<const int[]>);      // NOLINT
  STATIC_REQUIRE(IsConstV<const int[2][3]>);  // NOLINT
  STATIC_REQUIRE_FALSE(IsConstV<int[3]>);     // NOLINT
}

TEST_CASE("IsConst is false for function types", "[mystic][traits][is_const]") {
  STATIC_REQUIRE_FALSE(IsConstV<void()>);
  STATIC_REQUIRE_FALSE(IsConstV<void() const>);
}

TEST_CASE("IsConst derives from TrueType or FalseType", "[mystic][traits][is_const]") {
  STATIC_REQUIRE(std::is_base_of_v<TrueType, IsConst<const int>>);
  STATIC_REQUIRE(std::is_base_of_v<FalseType, IsConst<int>>);
  STATIC_REQUIRE(IsConstV<const int> == IsConst<const int>::Value);
  STATIC_REQUIRE(IsConstV<int> == IsConst<int>::Value);
}
