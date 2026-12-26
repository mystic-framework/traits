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
/// @file is_pointer.test.cpp
/// @brief This file contains tests for the `IsPointer` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_pointer;

using mystic::traits::IsPointer;
using mystic::traits::IsPointerV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsPointer returns true for pointer types", "[mystic][traits][is_pointer]") {
  STATIC_REQUIRE(IsPointerV<int*>);
  STATIC_REQUIRE(IsPointerV<const int*>);
  STATIC_REQUIRE(IsPointerV<volatile int*>);
  STATIC_REQUIRE(IsPointerV<const volatile int*>);
  STATIC_REQUIRE(IsPointerV<void*>);
  STATIC_REQUIRE(IsPointerV<const void*>);
  STATIC_REQUIRE(IsPointerV<Widget*>);
  STATIC_REQUIRE(IsPointerV<Incomplete*>);
  STATIC_REQUIRE(IsPointerV<int**>);
  STATIC_REQUIRE(IsPointerV<void (*)()>);
  STATIC_REQUIRE(IsPointerV<void (*)(int) noexcept>);
  STATIC_REQUIRE(IsPointerV<int (*)[3]>);  // NOLINT
  STATIC_REQUIRE(IsPointerV<int (*)[]>);   // NOLINT
}

TEST_CASE("IsPointer returns true for cv-qualified pointer types", "[mystic][traits][is_pointer]") {
  STATIC_REQUIRE(IsPointerV<int* const>);
  STATIC_REQUIRE(IsPointerV<int* volatile>);
  STATIC_REQUIRE(IsPointerV<int* const volatile>);
  STATIC_REQUIRE(IsPointerV<const int* const>);
  STATIC_REQUIRE(IsPointerV<Widget* const>);
  STATIC_REQUIRE(IsPointerV<void (*const)()>);
}

TEST_CASE("IsPointer returns false for non-pointer types", "[mystic][traits][is_pointer]") {
  STATIC_REQUIRE(!IsPointerV<int>);
  STATIC_REQUIRE(!IsPointerV<const volatile int>);
  STATIC_REQUIRE(!IsPointerV<std::nullptr_t>);
  STATIC_REQUIRE(!IsPointerV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsPointerV<int&>);
  STATIC_REQUIRE(!IsPointerV<int&&>);
  STATIC_REQUIRE(!IsPointerV<int*&>);
  STATIC_REQUIRE(!IsPointerV<void>);
  STATIC_REQUIRE(!IsPointerV<const void>);
  STATIC_REQUIRE(!IsPointerV<Widget>);
  STATIC_REQUIRE(!IsPointerV<Incomplete>);
  STATIC_REQUIRE(!IsPointerV<void()>);
  STATIC_REQUIRE(!IsPointerV<int[3]>);      // NOLINT
  STATIC_REQUIRE(!IsPointerV<int[]>);       // NOLINT
  STATIC_REQUIRE(!IsPointerV<int (&)[3]>);  // NOLINT
}

TEST_CASE("IsPointerV matches IsPointer::Value", "[mystic][traits][is_pointer]") {
  STATIC_REQUIRE(IsPointerV<int*> == IsPointer<int*>::Value);
  STATIC_REQUIRE(IsPointerV<const int* const> == IsPointer<const int* const>::Value);
  STATIC_REQUIRE(IsPointerV<int> == IsPointer<int>::Value);
}
