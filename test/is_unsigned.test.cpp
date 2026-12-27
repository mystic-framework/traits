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
/// @file is_unsigned.test.cpp
/// @brief This file contains tests for the `IsUnsigned` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.is_unsigned;

using mystic::traits::IsUnsigned;
using mystic::traits::IsUnsignedV;

namespace {

struct Widget {
  int value{};
  void Method() const {}
};

union Payload {
  int as_int;
  double as_double;
};

struct Incomplete;

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

}  // namespace

TEST_CASE("IsUnsigned returns true for unsigned arithmetic types",
          "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(IsUnsignedV<bool>);
  STATIC_REQUIRE(IsUnsignedV<unsigned char>);
  STATIC_REQUIRE(IsUnsignedV<unsigned short>);
  STATIC_REQUIRE(IsUnsignedV<unsigned int>);
  STATIC_REQUIRE(IsUnsignedV<unsigned long>);
  STATIC_REQUIRE(IsUnsignedV<unsigned long long>);
}

TEST_CASE("IsUnsigned returns true for cv-qualified unsigned arithmetic types",
          "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(IsUnsignedV<const bool>);
  STATIC_REQUIRE(IsUnsignedV<volatile unsigned int>);
  STATIC_REQUIRE(IsUnsignedV<const volatile unsigned long long>);
  STATIC_REQUIRE(IsUnsignedV<const unsigned char>);
}

TEST_CASE("IsUnsigned returns false for signed arithmetic types", "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(!IsUnsignedV<signed char>);
  STATIC_REQUIRE(!IsUnsignedV<short>);
  STATIC_REQUIRE(!IsUnsignedV<int>);
  STATIC_REQUIRE(!IsUnsignedV<long>);
  STATIC_REQUIRE(!IsUnsignedV<long long>);
  STATIC_REQUIRE(!IsUnsignedV<float>);
  STATIC_REQUIRE(!IsUnsignedV<double>);
  STATIC_REQUIRE(!IsUnsignedV<long double>);
  STATIC_REQUIRE(!IsUnsignedV<const int>);
  STATIC_REQUIRE(!IsUnsignedV<volatile double>);
}

TEST_CASE("IsUnsigned matches std::is_unsigned for implementation-defined character types",
          "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(IsUnsignedV<char> == std::is_unsigned_v<char>);
  STATIC_REQUIRE(IsUnsignedV<wchar_t> == std::is_unsigned_v<wchar_t>);
  STATIC_REQUIRE(IsUnsignedV<char8_t> == std::is_unsigned_v<char8_t>);
  STATIC_REQUIRE(IsUnsignedV<char16_t> == std::is_unsigned_v<char16_t>);
  STATIC_REQUIRE(IsUnsignedV<char32_t> == std::is_unsigned_v<char32_t>);
}

TEST_CASE("IsUnsigned returns false for non-arithmetic types", "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(!IsUnsignedV<void>);
  STATIC_REQUIRE(!IsUnsignedV<const void>);
  STATIC_REQUIRE(!IsUnsignedV<volatile void>);
  STATIC_REQUIRE(!IsUnsignedV<std::nullptr_t>);
  STATIC_REQUIRE(!IsUnsignedV<int&>);
  STATIC_REQUIRE(!IsUnsignedV<const int&>);
  STATIC_REQUIRE(!IsUnsignedV<int&&>);
  STATIC_REQUIRE(!IsUnsignedV<int*>);
  STATIC_REQUIRE(!IsUnsignedV<const int*>);
  STATIC_REQUIRE(!IsUnsignedV<int* const>);
  STATIC_REQUIRE(!IsUnsignedV<Widget>);
  STATIC_REQUIRE(!IsUnsignedV<const Widget>);
  STATIC_REQUIRE(!IsUnsignedV<Payload>);
  STATIC_REQUIRE(!IsUnsignedV<Incomplete>);
  STATIC_REQUIRE(!IsUnsignedV<ScopedEnum>);
  STATIC_REQUIRE(!IsUnsignedV<UnscopedEnum>);
  STATIC_REQUIRE(!IsUnsignedV<int[3]>);        // NOLINT
  STATIC_REQUIRE(!IsUnsignedV<const int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsUnsignedV<int[]>);         // NOLINT
  STATIC_REQUIRE(!IsUnsignedV<void()>);
  STATIC_REQUIRE(!IsUnsignedV<void (*)()>);
  STATIC_REQUIRE(!IsUnsignedV<int Widget::*>);
  STATIC_REQUIRE(!IsUnsignedV<void (Widget::*)() const>);
}

TEST_CASE("IsUnsignedV matches IsUnsigned::Value", "[mystic][traits][is_unsigned]") {
  STATIC_REQUIRE(IsUnsignedV<unsigned int> == IsUnsigned<unsigned int>::Value);
  STATIC_REQUIRE(IsUnsignedV<int> == IsUnsigned<int>::Value);
  STATIC_REQUIRE(IsUnsignedV<const bool> == IsUnsigned<const bool>::Value);
  STATIC_REQUIRE(IsUnsignedV<Widget> == IsUnsigned<Widget>::Value);
  STATIC_REQUIRE(IsUnsignedV<int Widget::*> == IsUnsigned<int Widget::*>::Value);
}
