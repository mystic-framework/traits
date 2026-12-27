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
/// @file is_compound.test.cpp
/// @brief This file contains tests for the `IsCompound` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_compound;

using mystic::traits::IsCompound;
using mystic::traits::IsCompoundV;

namespace {

struct Widget {
  int field;
  void Foo();
};

union UnionType {
  int i;
  double d;
};

struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

void FreeFunc();

}  // namespace

TEST_CASE("IsCompound returns true for compound types", "[mystic][traits][is_compound]") {
  STATIC_REQUIRE(IsCompoundV<int&>);
  STATIC_REQUIRE(IsCompoundV<const int&>);
  STATIC_REQUIRE(IsCompoundV<int&&>);
  STATIC_REQUIRE(IsCompoundV<const int&&>);
  STATIC_REQUIRE(IsCompoundV<int*>);
  STATIC_REQUIRE(IsCompoundV<const int* const>);
  STATIC_REQUIRE(IsCompoundV<void (*)()>);
  STATIC_REQUIRE(IsCompoundV<int Widget::*>);
  STATIC_REQUIRE(IsCompoundV<void (Widget::*)()>);
  STATIC_REQUIRE(IsCompoundV<Widget>);
  STATIC_REQUIRE(IsCompoundV<const Widget>);
  STATIC_REQUIRE(IsCompoundV<UnionType>);
  STATIC_REQUIRE(IsCompoundV<Incomplete>);
  STATIC_REQUIRE(IsCompoundV<const Incomplete>);
  STATIC_REQUIRE(IsCompoundV<ScopedEnum>);
  STATIC_REQUIRE(IsCompoundV<UnscopedEnum>);
  STATIC_REQUIRE(IsCompoundV<void()>);
  STATIC_REQUIRE(IsCompoundV<int(int, int) noexcept>);
  STATIC_REQUIRE(IsCompoundV<decltype(FreeFunc)>);
  STATIC_REQUIRE(IsCompoundV<int[3]>);      // NOLINT
  STATIC_REQUIRE(IsCompoundV<int[]>);       // NOLINT
  STATIC_REQUIRE(IsCompoundV<int (&)[3]>);  // NOLINT
}

TEST_CASE("IsCompound returns false for fundamental types", "[mystic][traits][is_compound]") {
  STATIC_REQUIRE(!IsCompoundV<void>);
  STATIC_REQUIRE(!IsCompoundV<const void>);
  STATIC_REQUIRE(!IsCompoundV<volatile void>);
  STATIC_REQUIRE(!IsCompoundV<const volatile void>);
  STATIC_REQUIRE(!IsCompoundV<std::nullptr_t>);
  STATIC_REQUIRE(!IsCompoundV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsCompoundV<const std::nullptr_t>);
  STATIC_REQUIRE(!IsCompoundV<bool>);
  STATIC_REQUIRE(!IsCompoundV<char>);
  STATIC_REQUIRE(!IsCompoundV<signed char>);
  STATIC_REQUIRE(!IsCompoundV<unsigned char>);
  STATIC_REQUIRE(!IsCompoundV<wchar_t>);
  STATIC_REQUIRE(!IsCompoundV<char8_t>);
  STATIC_REQUIRE(!IsCompoundV<char16_t>);
  STATIC_REQUIRE(!IsCompoundV<char32_t>);
  STATIC_REQUIRE(!IsCompoundV<short>);
  STATIC_REQUIRE(!IsCompoundV<unsigned short>);
  STATIC_REQUIRE(!IsCompoundV<int>);
  STATIC_REQUIRE(!IsCompoundV<unsigned int>);
  STATIC_REQUIRE(!IsCompoundV<long>);
  STATIC_REQUIRE(!IsCompoundV<unsigned long>);
  STATIC_REQUIRE(!IsCompoundV<long long>);
  STATIC_REQUIRE(!IsCompoundV<unsigned long long>);
  STATIC_REQUIRE(!IsCompoundV<float>);
  STATIC_REQUIRE(!IsCompoundV<double>);
  STATIC_REQUIRE(!IsCompoundV<long double>);
  STATIC_REQUIRE(!IsCompoundV<const int>);
  STATIC_REQUIRE(!IsCompoundV<volatile double>);
  STATIC_REQUIRE(!IsCompoundV<const volatile bool>);
}

TEST_CASE("IsCompoundV matches IsCompound::Value", "[mystic][traits][is_compound]") {
  STATIC_REQUIRE(IsCompoundV<int> == IsCompound<int>::Value);
  STATIC_REQUIRE(IsCompoundV<void> == IsCompound<void>::Value);
  STATIC_REQUIRE(IsCompoundV<Widget> == IsCompound<Widget>::Value);
  STATIC_REQUIRE(IsCompoundV<int&> == IsCompound<int&>::Value);
  STATIC_REQUIRE(IsCompoundV<ScopedEnum> == IsCompound<ScopedEnum>::Value);
}
