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
/// @file add_volatile.test.cpp
/// @brief This file contains tests for the `AddVolatile` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_volatile;

using mystic::traits::AddVolatile;
using mystic::traits::AddVolatileT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("AddVolatile adds volatile to plain types", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<void>, volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<Widget>, volatile Widget>);
}

TEST_CASE("AddVolatile handles cv-qualified types", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<volatile int>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<const int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<const volatile int>, const volatile int>);
}

TEST_CASE("AddVolatile adds top-level volatile to pointers", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int*>, int* volatile>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<volatile int*>, volatile int* volatile>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int* volatile>, int* volatile>);
}

TEST_CASE("AddVolatile leaves references unchanged", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int&&>, int&&>);
}

TEST_CASE("AddVolatile applies volatile to array elements", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int[3]>, volatile int[3]>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int[]>, volatile int[]>);          // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int[2][3]>, volatile int[2][3]>);  // NOLINT
}

TEST_CASE("AddVolatile leaves function types unchanged", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<void() volatile>, void() volatile>);
}

TEST_CASE("AddVolatileT matches AddVolatile::Type", "[mystic][traits][add_volatile]") {
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int>, AddVolatile<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddVolatileT<int&>, AddVolatile<int&>::Type>);
}
