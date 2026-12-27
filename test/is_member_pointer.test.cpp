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
/// @file is_member_pointer.test.cpp
/// @brief This file contains tests for the `IsMemberPointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_member_pointer;

using mystic::traits::IsMemberPointer;
using mystic::traits::IsMemberPointerV;

namespace {

struct Widget {
  int field;
  const double kConstField;
  int arr_field[3];  // NOLINT
  void Foo();
  int Bar(double) const;
  void Baz() &;
  void Qux() && noexcept;
};

struct Incomplete;

void FreeFunc();

}  // namespace

TEST_CASE("IsMemberPointer returns true for member object and member function pointers",
          "[mystic][traits][is_member_pointer]") {
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::field)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::kConstField)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::arr_field)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::Foo)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::Bar)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::Baz)>);
  STATIC_REQUIRE(IsMemberPointerV<decltype(&Widget::Qux)>);
  STATIC_REQUIRE(IsMemberPointerV<int Widget::*>);
  STATIC_REQUIRE(IsMemberPointerV<const int Widget::*>);
  STATIC_REQUIRE(IsMemberPointerV<int Incomplete::*>);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::*)()>);
  STATIC_REQUIRE(IsMemberPointerV<int (Widget::*)(double) const>);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::*)() &>);
  STATIC_REQUIRE(IsMemberPointerV < void (Widget::*)() && noexcept >);
  STATIC_REQUIRE(IsMemberPointerV<void (Incomplete::*)()>);
  STATIC_REQUIRE(IsMemberPointerV<int (Widget::*)[3]>);  // NOLINT
  STATIC_REQUIRE(IsMemberPointerV<int (Widget::*)[]>);   // NOLINT
}

TEST_CASE("IsMemberPointer returns true for cv-qualified member pointers",
          "[mystic][traits][is_member_pointer]") {
  STATIC_REQUIRE(IsMemberPointerV<int Widget::* const>);
  STATIC_REQUIRE(IsMemberPointerV<int Widget::* volatile>);
  STATIC_REQUIRE(IsMemberPointerV<int Widget::* const volatile>);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::* const)()>);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::* volatile)()>);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::* const volatile)()>);
  STATIC_REQUIRE(IsMemberPointerV<int (Widget::* const)(double) const noexcept>);
}

TEST_CASE("IsMemberPointer returns false for non-member pointers",
          "[mystic][traits][is_member_pointer]") {
  STATIC_REQUIRE(!IsMemberPointerV<void()>);
  STATIC_REQUIRE(!IsMemberPointerV<decltype(FreeFunc)>);
  STATIC_REQUIRE(!IsMemberPointerV<void (*)()>);
  STATIC_REQUIRE(!IsMemberPointerV<int>);
  STATIC_REQUIRE(!IsMemberPointerV<const volatile int>);
  STATIC_REQUIRE(!IsMemberPointerV<int*>);
  STATIC_REQUIRE(!IsMemberPointerV<int&>);
  STATIC_REQUIRE(!IsMemberPointerV<int&&>);
  STATIC_REQUIRE(!IsMemberPointerV<std::nullptr_t>);
  STATIC_REQUIRE(!IsMemberPointerV<void>);
  STATIC_REQUIRE(!IsMemberPointerV<Widget>);
  STATIC_REQUIRE(!IsMemberPointerV<Incomplete>);
  STATIC_REQUIRE(!IsMemberPointerV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsMemberPointerV<int[]>);   // NOLINT
}

TEST_CASE("IsMemberPointerV matches IsMemberPointer::Value",
          "[mystic][traits][is_member_pointer]") {
  STATIC_REQUIRE(IsMemberPointerV<int Widget::*> == IsMemberPointer<int Widget::*>::Value);
  STATIC_REQUIRE(IsMemberPointerV<void (Widget::*)()> ==
                 IsMemberPointer<void (Widget::*)()>::Value);
  STATIC_REQUIRE(IsMemberPointerV<int> == IsMemberPointer<int>::Value);
}
