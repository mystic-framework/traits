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
/// @file is_cv.test.cpp
/// @brief This file contains tests for the `IsCv` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_cv;

using mystic::traits::FalseType;
using mystic::traits::IsCv;
using mystic::traits::IsCvV;
using mystic::traits::TrueType;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("IsCv is false for unqualified types", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE_FALSE(IsCvV<int>);
  STATIC_REQUIRE_FALSE(IsCvV<void>);
  STATIC_REQUIRE_FALSE(IsCvV<Widget>);
}

TEST_CASE("IsCv is true for cv-qualified types", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE(IsCvV<const int>);
  STATIC_REQUIRE(IsCvV<volatile int>);
  STATIC_REQUIRE(IsCvV<const volatile int>);
  STATIC_REQUIRE(IsCvV<const void>);
  STATIC_REQUIRE(IsCvV<volatile void>);
  STATIC_REQUIRE(IsCvV<const volatile void>);
  STATIC_REQUIRE(IsCvV<const Widget>);
}

TEST_CASE("IsCv only checks top-level qualifiers on pointers", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE_FALSE(IsCvV<const volatile int*>);
  STATIC_REQUIRE(IsCvV<int* const>);
  STATIC_REQUIRE(IsCvV<int* volatile>);
}

TEST_CASE("IsCv is false for references", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE_FALSE(IsCvV<const volatile int&>);
  STATIC_REQUIRE_FALSE(IsCvV<const volatile int&&>);
}

TEST_CASE("IsCv is true for arrays of cv-qualified elements", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE(IsCvV<const int[3]>);              // NOLINT
  STATIC_REQUIRE(IsCvV<volatile int[]>);            // NOLINT
  STATIC_REQUIRE(IsCvV<const volatile int[2][3]>);  // NOLINT
  STATIC_REQUIRE_FALSE(IsCvV<int[3]>);              // NOLINT
}

TEST_CASE("IsCv is false for function types", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE_FALSE(IsCvV<void()>);
  STATIC_REQUIRE_FALSE(IsCvV<void() const volatile>);
}

TEST_CASE("IsCv derives from TrueType or FalseType", "[mystic][traits][is_cv]") {
  STATIC_REQUIRE(std::is_base_of_v<TrueType, IsCv<const int>>);
  STATIC_REQUIRE(std::is_base_of_v<FalseType, IsCv<int>>);
  STATIC_REQUIRE(IsCvV<volatile int> == IsCv<volatile int>::Value);
  STATIC_REQUIRE(IsCvV<int> == IsCv<int>::Value);
}
