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
/// @file is_member_function_pointer.test.cpp
/// @brief This file contains tests for the `IsMemberFunctionPointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_member_function_pointer;

using mystic::traits::IsMemberFunctionPointer;
using mystic::traits::IsMemberFunctionPointerV;

namespace {

struct Widget {
  void foo();
  int bar(double) const;
  void baz() &;
  void qux() && noexcept;
  int field;
};

struct Incomplete;

void free_func();

}  // namespace

TEST_CASE("IsMemberFunctionPointer returns true for member function pointers",
          "[mystic][traits][is_member_function_pointer]") {
  STATIC_REQUIRE(IsMemberFunctionPointerV<decltype(&Widget::foo)>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<decltype(&Widget::bar)>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<decltype(&Widget::baz)>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<decltype(&Widget::qux)>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::*)()>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<int (Widget::*)(double) const>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::*)() &>);
  STATIC_REQUIRE(IsMemberFunctionPointerV < void (Widget::*)() && noexcept >);
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Incomplete::*)()>);
}

TEST_CASE("IsMemberFunctionPointer returns true for cv-qualified member function pointers",
          "[mystic][traits][is_member_function_pointer]") {
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::* const)()>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::* volatile)()>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::* const volatile)()>);
  STATIC_REQUIRE(IsMemberFunctionPointerV<int (Widget::* const)(double) const noexcept>);
}

TEST_CASE("IsMemberFunctionPointer returns false for non-member-function pointers",
          "[mystic][traits][is_member_function_pointer]") {
  STATIC_REQUIRE(!IsMemberFunctionPointerV<decltype(&Widget::field)>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int Widget::*>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<const int Widget::*>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int Incomplete::*>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<void()>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<decltype(free_func)>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<void (*)()>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<const volatile int>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int*>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int&>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int&&>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<std::nullptr_t>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<void>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<Widget>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<Incomplete>);
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsMemberFunctionPointerV<int[]>);   // NOLINT
}

TEST_CASE("IsMemberFunctionPointerV matches IsMemberFunctionPointer::Value",
          "[mystic][traits][is_member_function_pointer]") {
  STATIC_REQUIRE(IsMemberFunctionPointerV<void (Widget::*)()> ==
                 IsMemberFunctionPointer<void (Widget::*)()>::Value);
  STATIC_REQUIRE(IsMemberFunctionPointerV<int Widget::*> ==
                 IsMemberFunctionPointer<int Widget::*>::Value);
  STATIC_REQUIRE(IsMemberFunctionPointerV<int> == IsMemberFunctionPointer<int>::Value);
}
