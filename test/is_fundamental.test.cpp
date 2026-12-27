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
/// @file is_fundamental.test.cpp
/// @brief This file contains tests for the `IsFundamental` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_fundamental;

using mystic::traits::IsFundamental;
using mystic::traits::IsFundamentalV;

namespace {

struct Widget {};

struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsFundamental returns true for fundamental types", "[mystic][traits][is_fundamental]") {
  STATIC_REQUIRE(IsFundamentalV<void>);
  STATIC_REQUIRE(IsFundamentalV<std::nullptr_t>);
  STATIC_REQUIRE(IsFundamentalV<decltype(nullptr)>);
  STATIC_REQUIRE(IsFundamentalV<bool>);
  STATIC_REQUIRE(IsFundamentalV<char>);
  STATIC_REQUIRE(IsFundamentalV<signed char>);
  STATIC_REQUIRE(IsFundamentalV<unsigned char>);
  STATIC_REQUIRE(IsFundamentalV<wchar_t>);
  STATIC_REQUIRE(IsFundamentalV<char8_t>);
  STATIC_REQUIRE(IsFundamentalV<char16_t>);
  STATIC_REQUIRE(IsFundamentalV<char32_t>);
  STATIC_REQUIRE(IsFundamentalV<short>);
  STATIC_REQUIRE(IsFundamentalV<unsigned short>);
  STATIC_REQUIRE(IsFundamentalV<int>);
  STATIC_REQUIRE(IsFundamentalV<unsigned int>);
  STATIC_REQUIRE(IsFundamentalV<long>);
  STATIC_REQUIRE(IsFundamentalV<unsigned long>);
  STATIC_REQUIRE(IsFundamentalV<long long>);
  STATIC_REQUIRE(IsFundamentalV<unsigned long long>);
  STATIC_REQUIRE(IsFundamentalV<float>);
  STATIC_REQUIRE(IsFundamentalV<double>);
  STATIC_REQUIRE(IsFundamentalV<long double>);
}

TEST_CASE("IsFundamental returns true for cv-qualified fundamental types",
          "[mystic][traits][is_fundamental]") {
  STATIC_REQUIRE(IsFundamentalV<const void>);
  STATIC_REQUIRE(IsFundamentalV<volatile void>);
  STATIC_REQUIRE(IsFundamentalV<const volatile void>);
  STATIC_REQUIRE(IsFundamentalV<const std::nullptr_t>);
  STATIC_REQUIRE(IsFundamentalV<const int>);
  STATIC_REQUIRE(IsFundamentalV<volatile double>);
  STATIC_REQUIRE(IsFundamentalV<const volatile bool>);
  STATIC_REQUIRE(IsFundamentalV<const long double>);
}

TEST_CASE("IsFundamental returns false for non-fundamental types",
          "[mystic][traits][is_fundamental]") {
  STATIC_REQUIRE(!IsFundamentalV<int&>);
  STATIC_REQUIRE(!IsFundamentalV<int&&>);
  STATIC_REQUIRE(!IsFundamentalV<int*>);
  STATIC_REQUIRE(!IsFundamentalV<int Widget::*>);
  STATIC_REQUIRE(!IsFundamentalV<void (Widget::*)()>);
  STATIC_REQUIRE(!IsFundamentalV<Widget>);
  STATIC_REQUIRE(!IsFundamentalV<Incomplete>);
  STATIC_REQUIRE(!IsFundamentalV<ScopedEnum>);
  STATIC_REQUIRE(!IsFundamentalV<UnscopedEnum>);
  STATIC_REQUIRE(!IsFundamentalV<void()>);
  STATIC_REQUIRE(!IsFundamentalV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsFundamentalV<int[]>);   // NOLINT
}

TEST_CASE("IsFundamentalV matches IsFundamental::Value", "[mystic][traits][is_fundamental]") {
  STATIC_REQUIRE(IsFundamentalV<int> == IsFundamental<int>::Value);
  STATIC_REQUIRE(IsFundamentalV<void> == IsFundamental<void>::Value);
  STATIC_REQUIRE(IsFundamentalV<std::nullptr_t> == IsFundamental<std::nullptr_t>::Value);
  STATIC_REQUIRE(IsFundamentalV<Widget> == IsFundamental<Widget>::Value);
}
