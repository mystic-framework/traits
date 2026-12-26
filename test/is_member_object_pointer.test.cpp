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
/// @file is_member_object_pointer.test.cpp
/// @brief This file contains tests for the `IsMemberObjectPointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_member_object_pointer;

using mystic::traits::IsMemberObjectPointer;
using mystic::traits::IsMemberObjectPointerV;

namespace {

struct Widget {
  int field;
  const double kConstField;
  int arr_field[3];  // NOLINT
  void Foo();
  int Bar(double) const;
};

struct Incomplete;

void FreeFunc();

}  // namespace

TEST_CASE("IsMemberObjectPointer returns true for member object pointers",
          "[mystic][traits][is_member_object_pointer]") {
  STATIC_REQUIRE(IsMemberObjectPointerV<decltype(&Widget::field)>);
  STATIC_REQUIRE(IsMemberObjectPointerV<decltype(&Widget::kConstField)>);
  STATIC_REQUIRE(IsMemberObjectPointerV<decltype(&Widget::arr_field)>);
  STATIC_REQUIRE(IsMemberObjectPointerV<int Widget::*>);
  STATIC_REQUIRE(IsMemberObjectPointerV<const int Widget::*>);
  STATIC_REQUIRE(IsMemberObjectPointerV<volatile int Widget::*>);
  STATIC_REQUIRE(IsMemberObjectPointerV<const volatile int Widget::*>);
  STATIC_REQUIRE(IsMemberObjectPointerV<int Incomplete::*>);
  STATIC_REQUIRE(IsMemberObjectPointerV<int (Widget::*)[3]>);  // NOLINT
  STATIC_REQUIRE(IsMemberObjectPointerV<int (Widget::*)[]>);   // NOLINT
}

TEST_CASE("IsMemberObjectPointer returns true for cv-qualified member object pointers",
          "[mystic][traits][is_member_object_pointer]") {
  STATIC_REQUIRE(IsMemberObjectPointerV<int Widget::* const>);
  STATIC_REQUIRE(IsMemberObjectPointerV<int Widget::* volatile>);
  STATIC_REQUIRE(IsMemberObjectPointerV<int Widget::* const volatile>);
  STATIC_REQUIRE(IsMemberObjectPointerV<const int Widget::* const>);
}

TEST_CASE("IsMemberObjectPointer returns false for non-member-object pointers",
          "[mystic][traits][is_member_object_pointer]") {
  STATIC_REQUIRE(!IsMemberObjectPointerV<decltype(&Widget::Foo)>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<decltype(&Widget::Bar)>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void (Widget::*)()>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int (Widget::*)(double) const>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void (Widget::*)() &>);
  STATIC_REQUIRE(!IsMemberObjectPointerV < void (Widget::*)() && noexcept >);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void (Incomplete::*)()>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void()>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<decltype(FreeFunc)>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void (*)()>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<const volatile int>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int*>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int&>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int&&>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<std::nullptr_t>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<void>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<Widget>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<Incomplete>);
  STATIC_REQUIRE(!IsMemberObjectPointerV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsMemberObjectPointerV<int[]>);   // NOLINT
}

TEST_CASE("IsMemberObjectPointerV matches IsMemberObjectPointer::Value",
          "[mystic][traits][is_member_object_pointer]") {
  STATIC_REQUIRE(IsMemberObjectPointerV<int Widget::*> ==
                 IsMemberObjectPointer<int Widget::*>::Value);
  STATIC_REQUIRE(IsMemberObjectPointerV<void (Widget::*)()> ==
                 IsMemberObjectPointer<void (Widget::*)()>::Value);
  STATIC_REQUIRE(IsMemberObjectPointerV<int> == IsMemberObjectPointer<int>::Value);
}
