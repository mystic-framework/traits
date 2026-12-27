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
/// @file is_object.test.cpp
/// @brief This file contains tests for the `IsObject` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_object;

using mystic::traits::IsObject;
using mystic::traits::IsObjectV;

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

TEST_CASE("IsObject returns true for object types", "[mystic][traits][is_object]") {
  STATIC_REQUIRE(IsObjectV<int>);
  STATIC_REQUIRE(IsObjectV<const int>);
  STATIC_REQUIRE(IsObjectV<volatile int>);
  STATIC_REQUIRE(IsObjectV<const volatile int>);
  STATIC_REQUIRE(IsObjectV<double>);
  STATIC_REQUIRE(IsObjectV<bool>);
  STATIC_REQUIRE(IsObjectV<std::nullptr_t>);
  STATIC_REQUIRE(IsObjectV<decltype(nullptr)>);
  STATIC_REQUIRE(IsObjectV<ScopedEnum>);
  STATIC_REQUIRE(IsObjectV<UnscopedEnum>);
  STATIC_REQUIRE(IsObjectV<Widget>);
  STATIC_REQUIRE(IsObjectV<const Widget>);
  STATIC_REQUIRE(IsObjectV<UnionType>);
  STATIC_REQUIRE(IsObjectV<Incomplete>);
  STATIC_REQUIRE(IsObjectV<const Incomplete>);
  STATIC_REQUIRE(IsObjectV<int*>);
  STATIC_REQUIRE(IsObjectV<int* const>);
  STATIC_REQUIRE(IsObjectV<void (*)()>);
  STATIC_REQUIRE(IsObjectV<int Widget::*>);
  STATIC_REQUIRE(IsObjectV<void (Widget::*)()>);
  STATIC_REQUIRE(IsObjectV<int[3]>);  // NOLINT
  STATIC_REQUIRE(IsObjectV<int[]>);   // NOLINT
}

TEST_CASE("IsObject returns false for non-object types", "[mystic][traits][is_object]") {
  STATIC_REQUIRE(!IsObjectV<void>);
  STATIC_REQUIRE(!IsObjectV<const void>);
  STATIC_REQUIRE(!IsObjectV<volatile void>);
  STATIC_REQUIRE(!IsObjectV<const volatile void>);
  STATIC_REQUIRE(!IsObjectV<int&>);
  STATIC_REQUIRE(!IsObjectV<const int&>);
  STATIC_REQUIRE(!IsObjectV<int&&>);
  STATIC_REQUIRE(!IsObjectV<const int&&>);
  STATIC_REQUIRE(!IsObjectV<Widget&>);
  STATIC_REQUIRE(!IsObjectV<Widget&&>);
  STATIC_REQUIRE(!IsObjectV<void()>);
  STATIC_REQUIRE(!IsObjectV<int(int, int)>);
  STATIC_REQUIRE(!IsObjectV<int(double) noexcept>);
  STATIC_REQUIRE(!IsObjectV<decltype(FreeFunc)>);
}

TEST_CASE("IsObjectV matches IsObject::Value", "[mystic][traits][is_object]") {
  STATIC_REQUIRE(IsObjectV<int> == IsObject<int>::Value);
  STATIC_REQUIRE(IsObjectV<Widget> == IsObject<Widget>::Value);
  STATIC_REQUIRE(IsObjectV<void> == IsObject<void>::Value);
  STATIC_REQUIRE(IsObjectV<int&> == IsObject<int&>::Value);
  STATIC_REQUIRE(IsObjectV<void()> == IsObject<void()>::Value);
}
