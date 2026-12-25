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
/// @file remove_const.test.cpp
/// @brief This file contains tests for the `RemoveConst` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_const;

using mystic::traits::RemoveConst;
using mystic::traits::RemoveConstT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("RemoveConst removes const from plain types", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const Widget>, Widget>);
}

TEST_CASE("RemoveConst keeps other qualifiers", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<volatile int>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const volatile int>, volatile int>);
}

TEST_CASE("RemoveConst only removes top-level const from pointers",
          "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<int* const>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int*>, const int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int* const>, const int*>);
}

TEST_CASE("RemoveConst leaves references unchanged", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int&>, const int&>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int&&>, const int&&>);
}

TEST_CASE("RemoveConst removes const from array elements", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int[3]>, int[3]>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int[]>, int[]>);          // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int[2][3]>, int[2][3]>);  // NOLINT
}

TEST_CASE("RemoveConst leaves function types unchanged", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<void() const>, void() const>);
}

TEST_CASE("RemoveConstT matches RemoveConst::Type", "[mystic][traits][remove_const]") {
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<const int>, RemoveConst<const int>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveConstT<int>, RemoveConst<int>::Type>);
}
