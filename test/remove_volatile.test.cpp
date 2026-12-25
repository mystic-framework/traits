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
/// @file remove_volatile.test.cpp
/// @brief This file contains tests for the `RemoveVolatile` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_volatile;

using mystic::traits::RemoveVolatile;
using mystic::traits::RemoveVolatileT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("RemoveVolatile removes volatile from plain types", "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile Widget>, Widget>);
}

TEST_CASE("RemoveVolatile keeps other qualifiers", "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<const int>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<const volatile int>, const int>);
}

TEST_CASE("RemoveVolatile only removes top-level volatile from pointers",
          "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<int* volatile>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int*>, volatile int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int* volatile>, volatile int*>);
}

TEST_CASE("RemoveVolatile leaves references unchanged", "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int&>, volatile int&>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int&&>, volatile int&&>);
}

TEST_CASE("RemoveVolatile removes volatile from array elements",
          "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int[3]>, int[3]>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int[]>, int[]>);          // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int[2][3]>, int[2][3]>);  // NOLINT
}

TEST_CASE("RemoveVolatile leaves function types unchanged", "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<void() volatile>, void() volatile>);
}

TEST_CASE("RemoveVolatileT matches RemoveVolatile::Type", "[mystic][traits][remove_volatile]") {
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<volatile int>, RemoveVolatile<volatile int>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveVolatileT<int>, RemoveVolatile<int>::Type>);
}
