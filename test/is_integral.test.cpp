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
/// @file is_integral.test.cpp
/// @brief This file contains tests for the `IsIntegral` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.is_integral;

using mystic::traits::IsIntegral;
using mystic::traits::IsIntegralV;

namespace {

struct Widget {};

struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsIntegral returns true for integral types", "[mystic][traits][is_integral]") {
  STATIC_REQUIRE(IsIntegralV<bool>);
  STATIC_REQUIRE(IsIntegralV<char>);
  STATIC_REQUIRE(IsIntegralV<signed char>);
  STATIC_REQUIRE(IsIntegralV<unsigned char>);
  STATIC_REQUIRE(IsIntegralV<wchar_t>);
  STATIC_REQUIRE(IsIntegralV<char8_t>);
  STATIC_REQUIRE(IsIntegralV<char16_t>);
  STATIC_REQUIRE(IsIntegralV<char32_t>);
  STATIC_REQUIRE(IsIntegralV<short>);
  STATIC_REQUIRE(IsIntegralV<unsigned short>);
  STATIC_REQUIRE(IsIntegralV<int>);
  STATIC_REQUIRE(IsIntegralV<unsigned int>);
  STATIC_REQUIRE(IsIntegralV<long>);
  STATIC_REQUIRE(IsIntegralV<unsigned long>);
  STATIC_REQUIRE(IsIntegralV<long long>);
  STATIC_REQUIRE(IsIntegralV<unsigned long long>);
}

TEST_CASE("IsIntegral returns true for cv-qualified integral types",
          "[mystic][traits][is_integral]") {
  STATIC_REQUIRE(IsIntegralV<const bool>);
  STATIC_REQUIRE(IsIntegralV<volatile int>);
  STATIC_REQUIRE(IsIntegralV<const volatile long long>);
  STATIC_REQUIRE(IsIntegralV<const char8_t>);
  STATIC_REQUIRE(IsIntegralV<const wchar_t>);
}

TEST_CASE("IsIntegral returns false for non-integral types", "[mystic][traits][is_integral]") {
  STATIC_REQUIRE(!IsIntegralV<float>);
  STATIC_REQUIRE(!IsIntegralV<double>);
  STATIC_REQUIRE(!IsIntegralV<long double>);
  STATIC_REQUIRE(!IsIntegralV<void>);
  STATIC_REQUIRE(!IsIntegralV<const void>);
  STATIC_REQUIRE(!IsIntegralV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsIntegralV<int&>);
  STATIC_REQUIRE(!IsIntegralV<int&&>);
  STATIC_REQUIRE(!IsIntegralV<int*>);
  STATIC_REQUIRE(!IsIntegralV<Widget>);
  STATIC_REQUIRE(!IsIntegralV<Incomplete>);
  STATIC_REQUIRE(!IsIntegralV<ScopedEnum>);
  STATIC_REQUIRE(!IsIntegralV<UnscopedEnum>);
  STATIC_REQUIRE(!IsIntegralV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsIntegralV<int[]>);   // NOLINT
}

TEST_CASE("IsIntegralV matches IsIntegral::Value", "[mystic][traits][is_integral]") {
  STATIC_REQUIRE(IsIntegralV<int> == IsIntegral<int>::Value);
  STATIC_REQUIRE(IsIntegralV<const bool> == IsIntegral<const bool>::Value);
  STATIC_REQUIRE(IsIntegralV<double> == IsIntegral<double>::Value);
}
