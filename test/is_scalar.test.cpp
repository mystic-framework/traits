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
/// @file is_scalar.test.cpp
/// @brief This file contains tests for the `IsScalar` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>

import mystic.traits.is_scalar;

using mystic::traits::IsScalar;
using mystic::traits::IsScalarV;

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

TEST_CASE("IsScalar returns true for arithmetic types", "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(IsScalarV<bool>);
  STATIC_REQUIRE(IsScalarV<char>);
  STATIC_REQUIRE(IsScalarV<int>);
  STATIC_REQUIRE(IsScalarV<const int>);
  STATIC_REQUIRE(IsScalarV<volatile double>);
  STATIC_REQUIRE(IsScalarV<const volatile long double>);
}

TEST_CASE("IsScalar returns true for enumeration types", "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(IsScalarV<ScopedEnum>);
  STATIC_REQUIRE(IsScalarV<const ScopedEnum>);
  STATIC_REQUIRE(IsScalarV<UnscopedEnum>);
  STATIC_REQUIRE(IsScalarV<volatile UnscopedEnum>);
}

TEST_CASE("IsScalar returns true for pointer and null-pointer types",
          "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(IsScalarV<int*>);
  STATIC_REQUIRE(IsScalarV<const int* const>);
  STATIC_REQUIRE(IsScalarV<void*>);
  STATIC_REQUIRE(IsScalarV<Widget*>);
  STATIC_REQUIRE(IsScalarV<Incomplete*>);
  STATIC_REQUIRE(IsScalarV<void (*)()>);
  STATIC_REQUIRE(IsScalarV<std::nullptr_t>);
  STATIC_REQUIRE(IsScalarV<decltype(nullptr)>);
  STATIC_REQUIRE(IsScalarV<const std::nullptr_t>);
}

TEST_CASE("IsScalar returns true for member pointer types", "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(IsScalarV<decltype(&Widget::field)>);
  STATIC_REQUIRE(IsScalarV<decltype(&Widget::Foo)>);
  STATIC_REQUIRE(IsScalarV<int Widget::*>);
  STATIC_REQUIRE(IsScalarV<const int Widget::* const>);
  STATIC_REQUIRE(IsScalarV<void (Widget::*)()>);
  STATIC_REQUIRE(IsScalarV<void (Widget::* const)() const noexcept>);
  STATIC_REQUIRE(IsScalarV<int Incomplete::*>);
}

TEST_CASE("IsScalar returns false for non-scalar types", "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(!IsScalarV<void>);
  STATIC_REQUIRE(!IsScalarV<const volatile void>);
  STATIC_REQUIRE(!IsScalarV<int&>);
  STATIC_REQUIRE(!IsScalarV<int&&>);
  STATIC_REQUIRE(!IsScalarV<Widget>);
  STATIC_REQUIRE(!IsScalarV<UnionType>);
  STATIC_REQUIRE(!IsScalarV<Incomplete>);
  STATIC_REQUIRE(!IsScalarV<void()>);
  STATIC_REQUIRE(!IsScalarV<decltype(FreeFunc)>);
  STATIC_REQUIRE(!IsScalarV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsScalarV<int[]>);   // NOLINT
}

TEST_CASE("IsScalarV matches IsScalar::Value", "[mystic][traits][is_scalar]") {
  STATIC_REQUIRE(IsScalarV<int> == IsScalar<int>::Value);
  STATIC_REQUIRE(IsScalarV<ScopedEnum> == IsScalar<ScopedEnum>::Value);
  STATIC_REQUIRE(IsScalarV<int*> == IsScalar<int*>::Value);
  STATIC_REQUIRE(IsScalarV<int Widget::*> == IsScalar<int Widget::*>::Value);
  STATIC_REQUIRE(IsScalarV<std::nullptr_t> == IsScalar<std::nullptr_t>::Value);
  STATIC_REQUIRE(IsScalarV<Widget> == IsScalar<Widget>::Value);
}
