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
/// @file remove_pointer.test.cpp
/// @brief This file contains tests for the `RemovePointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.remove_pointer;

using mystic::traits::RemovePointer;
using mystic::traits::RemovePointerT;

namespace {

struct S {
  int x = 0;
  void MemberFunc() {}
};

struct Incomplete;

void FreeFunc();
void NoexceptFreeFunc() noexcept;

}  // namespace

TEST_CASE("RemovePointer removes pointer from object and function pointers",
          "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int*>, int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<S*>, S>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int (*)[3]>, int[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<void (*)()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<void (*)() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<Incomplete*>, Incomplete>);
}

TEST_CASE("RemovePointer strips top-level CV qualifiers before removing pointer",
          "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int* const>, int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int* volatile>, int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int* const volatile>, int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const int* const>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<S* const>, S>);
}

TEST_CASE("RemovePointer preserves pointee CV qualifiers", "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const int*>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<volatile int*>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const volatile int*>, const volatile int>);
}

TEST_CASE("RemovePointer peels only one pointer level", "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int**>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const int**>, const int*>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int* const*>, int* const>);
}

TEST_CASE("RemovePointer leaves non-pointers, references, and member pointers unchanged",
          "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const int>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int&&>, int&&>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<std::nullptr_t>, std::nullptr_t>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int S::*>, int S::*>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<void (S::*)()>, void (S::*)()>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<decltype(FreeFunc)>, decltype(FreeFunc)>);
  STATIC_REQUIRE(
      std::is_same_v<RemovePointerT<decltype(NoexceptFreeFunc)>, decltype(NoexceptFreeFunc)>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<const void>, const void>);
}

TEST_CASE("RemovePointerT matches RemovePointer::Type", "[mystic][traits][remove_pointer]") {
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int*>, RemovePointer<int*>::Type>);
  STATIC_REQUIRE(
      std::is_same_v<RemovePointerT<const int* const>, RemovePointer<const int* const>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<int&>, RemovePointer<int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemovePointerT<void>, RemovePointer<void>::Type>);
}
