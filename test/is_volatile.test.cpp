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
/// @file is_volatile.test.cpp
/// @brief This file contains tests for the `IsVolatile` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_volatile;

using mystic::traits::FalseType;
using mystic::traits::IsVolatile;
using mystic::traits::IsVolatileV;
using mystic::traits::TrueType;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("IsVolatile is false for non-volatile types", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE_FALSE(IsVolatileV<int>);
  STATIC_REQUIRE_FALSE(IsVolatileV<const int>);
  STATIC_REQUIRE_FALSE(IsVolatileV<void>);
  STATIC_REQUIRE_FALSE(IsVolatileV<Widget>);
}

TEST_CASE("IsVolatile is true for volatile types", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE(IsVolatileV<volatile int>);
  STATIC_REQUIRE(IsVolatileV<const volatile int>);
  STATIC_REQUIRE(IsVolatileV<volatile void>);
  STATIC_REQUIRE(IsVolatileV<volatile Widget>);
}

TEST_CASE("IsVolatile only checks top-level volatile on pointers",
          "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE_FALSE(IsVolatileV<volatile int*>);
  STATIC_REQUIRE(IsVolatileV<int* volatile>);
  STATIC_REQUIRE(IsVolatileV<volatile int* volatile>);
}

TEST_CASE("IsVolatile is false for references", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE_FALSE(IsVolatileV<volatile int&>);
  STATIC_REQUIRE_FALSE(IsVolatileV<volatile int&&>);
}

TEST_CASE("IsVolatile is true for arrays of volatile elements", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE(IsVolatileV<volatile int[3]>);     // NOLINT
  STATIC_REQUIRE(IsVolatileV<volatile int[]>);      // NOLINT
  STATIC_REQUIRE(IsVolatileV<volatile int[2][3]>);  // NOLINT
  STATIC_REQUIRE_FALSE(IsVolatileV<int[3]>);        // NOLINT
}

TEST_CASE("IsVolatile is false for function types", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE_FALSE(IsVolatileV<void()>);
  STATIC_REQUIRE_FALSE(IsVolatileV<void() volatile>);
}

TEST_CASE("IsVolatile derives from TrueType or FalseType", "[mystic][traits][is_volatile]") {
  STATIC_REQUIRE(std::is_base_of_v<TrueType, IsVolatile<volatile int>>);
  STATIC_REQUIRE(std::is_base_of_v<FalseType, IsVolatile<int>>);
  STATIC_REQUIRE(IsVolatileV<volatile int> == IsVolatile<volatile int>::Value);
  STATIC_REQUIRE(IsVolatileV<int> == IsVolatile<int>::Value);
}
