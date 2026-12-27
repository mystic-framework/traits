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
/// @file is_arithmetic.test.cpp
/// @brief This file contains tests for the `IsArithmetic` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_arithmetic;

using mystic::traits::IsArithmetic;
using mystic::traits::IsArithmeticV;

namespace {

struct Widget {};

struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsArithmetic returns true for integral and floating-point types",
          "[mystic][traits][is_arithmetic]") {
  STATIC_REQUIRE(IsArithmeticV<bool>);
  STATIC_REQUIRE(IsArithmeticV<char>);
  STATIC_REQUIRE(IsArithmeticV<signed char>);
  STATIC_REQUIRE(IsArithmeticV<unsigned char>);
  STATIC_REQUIRE(IsArithmeticV<wchar_t>);
  STATIC_REQUIRE(IsArithmeticV<char8_t>);
  STATIC_REQUIRE(IsArithmeticV<char16_t>);
  STATIC_REQUIRE(IsArithmeticV<char32_t>);
  STATIC_REQUIRE(IsArithmeticV<short>);
  STATIC_REQUIRE(IsArithmeticV<unsigned short>);
  STATIC_REQUIRE(IsArithmeticV<int>);
  STATIC_REQUIRE(IsArithmeticV<unsigned int>);
  STATIC_REQUIRE(IsArithmeticV<long>);
  STATIC_REQUIRE(IsArithmeticV<unsigned long>);
  STATIC_REQUIRE(IsArithmeticV<long long>);
  STATIC_REQUIRE(IsArithmeticV<unsigned long long>);
  STATIC_REQUIRE(IsArithmeticV<float>);
  STATIC_REQUIRE(IsArithmeticV<double>);
  STATIC_REQUIRE(IsArithmeticV<long double>);
}

TEST_CASE("IsArithmetic returns true for cv-qualified arithmetic types",
          "[mystic][traits][is_arithmetic]") {
  STATIC_REQUIRE(IsArithmeticV<const int>);
  STATIC_REQUIRE(IsArithmeticV<volatile double>);
  STATIC_REQUIRE(IsArithmeticV<const volatile bool>);
  STATIC_REQUIRE(IsArithmeticV<const long double>);
}

TEST_CASE("IsArithmetic returns false for non-arithmetic types",
          "[mystic][traits][is_arithmetic]") {
  STATIC_REQUIRE(!IsArithmeticV<void>);
  STATIC_REQUIRE(!IsArithmeticV<const void>);
  STATIC_REQUIRE(!IsArithmeticV<std::nullptr_t>);
  STATIC_REQUIRE(!IsArithmeticV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsArithmeticV<int&>);
  STATIC_REQUIRE(!IsArithmeticV<int&&>);
  STATIC_REQUIRE(!IsArithmeticV<int*>);
  STATIC_REQUIRE(!IsArithmeticV<Widget>);
  STATIC_REQUIRE(!IsArithmeticV<Incomplete>);
  STATIC_REQUIRE(!IsArithmeticV<ScopedEnum>);
  STATIC_REQUIRE(!IsArithmeticV<UnscopedEnum>);
  STATIC_REQUIRE(!IsArithmeticV<void()>);
  STATIC_REQUIRE(!IsArithmeticV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsArithmeticV<int[]>);   // NOLINT
}

TEST_CASE("IsArithmeticV matches IsArithmetic::Value", "[mystic][traits][is_arithmetic]") {
  STATIC_REQUIRE(IsArithmeticV<int> == IsArithmetic<int>::Value);
  STATIC_REQUIRE(IsArithmeticV<double> == IsArithmetic<double>::Value);
  STATIC_REQUIRE(IsArithmeticV<Widget> == IsArithmetic<Widget>::Value);
}
