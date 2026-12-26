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
/// @file is_function.test.cpp
/// @brief This file contains tests for the `IsFunction` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_function;

using mystic::traits::IsFunction;
using mystic::traits::IsFunctionV;

namespace {

struct Widget {};

struct Incomplete;

void free_func();
int add_func(int, int);
int noexcept_func(double) noexcept;
void varargs_func(int, ...) noexcept;

struct Callable {
  void operator()() const;
  void member_func();
  void const_member_func() const;
  void ref_member_func() &;
  void rref_member_func() && noexcept;
};

}  // namespace

TEST_CASE("IsFunction returns true for function types", "[mystic][traits][is_function]") {
  STATIC_REQUIRE(IsFunctionV<void()>);
  STATIC_REQUIRE(IsFunctionV<int(int, int)>);
  STATIC_REQUIRE(IsFunctionV<int(double) noexcept>);
  STATIC_REQUIRE(IsFunctionV<void(int, ...) noexcept>);
  STATIC_REQUIRE(IsFunctionV<decltype(free_func)>);
  STATIC_REQUIRE(IsFunctionV<decltype(add_func)>);
  STATIC_REQUIRE(IsFunctionV<decltype(noexcept_func)>);
  STATIC_REQUIRE(IsFunctionV<decltype(varargs_func)>);
}

TEST_CASE("IsFunction returns false for non-function types", "[mystic][traits][is_function]") {
  STATIC_REQUIRE(!IsFunctionV<int>);
  STATIC_REQUIRE(!IsFunctionV<const volatile int>);
  STATIC_REQUIRE(!IsFunctionV<void>);
  STATIC_REQUIRE(!IsFunctionV<const void>);
  STATIC_REQUIRE(!IsFunctionV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsFunctionV<Widget>);
  STATIC_REQUIRE(!IsFunctionV<Callable>);
  STATIC_REQUIRE(!IsFunctionV<Incomplete>);
  STATIC_REQUIRE(!IsFunctionV<void (*)()>);
  STATIC_REQUIRE(!IsFunctionV<void (*)(int) noexcept>);
  STATIC_REQUIRE(!IsFunctionV<void (&)()>);
  STATIC_REQUIRE(!IsFunctionV<void (&&)()>);
  STATIC_REQUIRE(!IsFunctionV<void (Callable::*)()>);
  STATIC_REQUIRE(!IsFunctionV<void (Callable::*)() const>);
  STATIC_REQUIRE(!IsFunctionV<void (Callable::*)() &>);
  STATIC_REQUIRE(!IsFunctionV < void (Callable::*)() && noexcept >);
  STATIC_REQUIRE(!IsFunctionV<int Callable::*>);
  STATIC_REQUIRE(!IsFunctionV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsFunctionV<int[]>);   // NOLINT
}

TEST_CASE("IsFunctionV matches IsFunction::Value", "[mystic][traits][is_function]") {
  STATIC_REQUIRE(IsFunctionV<void()> == IsFunction<void()>::Value);
  STATIC_REQUIRE(IsFunctionV<int(double) noexcept> == IsFunction<int(double) noexcept>::Value);
  STATIC_REQUIRE(IsFunctionV<void (*)()> == IsFunction<void (*)()>::Value);
  STATIC_REQUIRE(IsFunctionV<int> == IsFunction<int>::Value);
}
