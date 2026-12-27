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
/// @file is_signed.test.cpp
/// @brief This file contains tests for the `IsSigned` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.is_signed;

using mystic::traits::IsSigned;
using mystic::traits::IsSignedV;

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

TEST_CASE("IsSigned returns true for signed arithmetic types", "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(IsSignedV<signed char>);
  STATIC_REQUIRE(IsSignedV<short>);
  STATIC_REQUIRE(IsSignedV<int>);
  STATIC_REQUIRE(IsSignedV<long>);
  STATIC_REQUIRE(IsSignedV<long long>);
  STATIC_REQUIRE(IsSignedV<float>);
  STATIC_REQUIRE(IsSignedV<double>);
  STATIC_REQUIRE(IsSignedV<long double>);
}

TEST_CASE("IsSigned returns true for cv-qualified signed arithmetic types",
          "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(IsSignedV<const int>);
  STATIC_REQUIRE(IsSignedV<volatile long>);
  STATIC_REQUIRE(IsSignedV<const volatile long long>);
  STATIC_REQUIRE(IsSignedV<const double>);
}

TEST_CASE("IsSigned returns false for unsigned arithmetic types", "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(!IsSignedV<bool>);
  STATIC_REQUIRE(!IsSignedV<unsigned char>);
  STATIC_REQUIRE(!IsSignedV<unsigned short>);
  STATIC_REQUIRE(!IsSignedV<unsigned int>);
  STATIC_REQUIRE(!IsSignedV<unsigned long>);
  STATIC_REQUIRE(!IsSignedV<unsigned long long>);
  STATIC_REQUIRE(!IsSignedV<const unsigned int>);
  STATIC_REQUIRE(!IsSignedV<volatile unsigned long long>);
}

TEST_CASE("IsSigned matches std::is_signed for implementation-defined character types",
          "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(IsSignedV<char> == std::is_signed_v<char>);
  STATIC_REQUIRE(IsSignedV<wchar_t> == std::is_signed_v<wchar_t>);
  STATIC_REQUIRE(IsSignedV<char8_t> == std::is_signed_v<char8_t>);
  STATIC_REQUIRE(IsSignedV<char16_t> == std::is_signed_v<char16_t>);
  STATIC_REQUIRE(IsSignedV<char32_t> == std::is_signed_v<char32_t>);
}

TEST_CASE("IsSigned returns false for non-arithmetic types", "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(!IsSignedV<void>);
  STATIC_REQUIRE(!IsSignedV<const void>);
  STATIC_REQUIRE(!IsSignedV<volatile void>);
  STATIC_REQUIRE(!IsSignedV<std::nullptr_t>);
  STATIC_REQUIRE(!IsSignedV<int&>);
  STATIC_REQUIRE(!IsSignedV<const int&>);
  STATIC_REQUIRE(!IsSignedV<int&&>);
  STATIC_REQUIRE(!IsSignedV<int*>);
  STATIC_REQUIRE(!IsSignedV<const int*>);
  STATIC_REQUIRE(!IsSignedV<int* const>);
  STATIC_REQUIRE(!IsSignedV<Widget>);
  STATIC_REQUIRE(!IsSignedV<const Widget>);
  STATIC_REQUIRE(!IsSignedV<Payload>);
  STATIC_REQUIRE(!IsSignedV<Incomplete>);
  STATIC_REQUIRE(!IsSignedV<ScopedEnum>);
  STATIC_REQUIRE(!IsSignedV<UnscopedEnum>);
  STATIC_REQUIRE(!IsSignedV<int[3]>);        // NOLINT
  STATIC_REQUIRE(!IsSignedV<const int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsSignedV<int[]>);         // NOLINT
  STATIC_REQUIRE(!IsSignedV<void()>);
  STATIC_REQUIRE(!IsSignedV<void (*)()>);
  STATIC_REQUIRE(!IsSignedV<int Widget::*>);
  STATIC_REQUIRE(!IsSignedV<void (Widget::*)() const>);
}

TEST_CASE("IsSignedV matches IsSigned::Value", "[mystic][traits][is_signed]") {
  STATIC_REQUIRE(IsSignedV<int> == IsSigned<int>::Value);
  STATIC_REQUIRE(IsSignedV<unsigned int> == IsSigned<unsigned int>::Value);
  STATIC_REQUIRE(IsSignedV<const double> == IsSigned<const double>::Value);
  STATIC_REQUIRE(IsSignedV<Widget> == IsSigned<Widget>::Value);
  STATIC_REQUIRE(IsSignedV<int Widget::*> == IsSigned<int Widget::*>::Value);
}
