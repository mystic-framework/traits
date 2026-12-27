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
/// @file add_pointer.test.cpp
/// @brief This file contains tests for the `AddPointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.add_pointer;

using mystic::traits::AddPointer;
using mystic::traits::AddPointerT;

namespace {

struct S {
  int x = 0;
  void MemberFunc() {}
  void ConstMemberFunc() const {}
};

struct Incomplete;

void FreeFunc();
void NoexceptFreeFunc() noexcept;

}  // namespace

TEST_CASE("AddPointer adds pointer to object and function types", "[mystic][traits][add_pointer]") {
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int>, int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const int>, const int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<volatile int>, volatile int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const volatile int>, const volatile int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<S>, S*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int[3]>, int (*)[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddPointerT<decltype(FreeFunc)>, void (*)()>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<decltype(NoexceptFreeFunc)>, void (*)() noexcept>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<Incomplete>, Incomplete*>);
}

TEST_CASE("AddPointer strips references before adding pointer", "[mystic][traits][add_pointer]") {
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int&>, int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int&&>, int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const int&>, const int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const int&&>, const int*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<S&>, S*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<S&&>, S*>);
}

TEST_CASE("AddPointer preserves existing pointers and member pointers",
          "[mystic][traits][add_pointer]") {
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int*>, int**>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const int*>, const int**>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<std::nullptr_t>, std::nullptr_t*>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int S::*>, int S::**>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<void (S::*)()>, void (S::**)()>);
}

TEST_CASE("AddPointer leaves void and non-referenceable types unchanged",
          "[mystic][traits][add_pointer]") {
  STATIC_REQUIRE(std::is_same_v<AddPointerT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<volatile void>, volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<const volatile void>, const volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<void() const>, void() const>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<void() &>, void() &>);
}

TEST_CASE("AddPointerT matches AddPointer::Type", "[mystic][traits][add_pointer]") {
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int>, AddPointer<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<int&>, AddPointer<int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddPointerT<void>, AddPointer<void>::Type>);
  STATIC_REQUIRE(
      std::is_same_v<AddPointerT<decltype(FreeFunc)>, AddPointer<decltype(FreeFunc)>::Type>);
}
