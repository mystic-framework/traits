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
/// @file add_const.test.cpp
/// @brief This file contains tests for the `AddConst` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_const;

using mystic::traits::AddConst;
using mystic::traits::AddConstT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("AddConst adds const to plain types", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<int>, const int>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<void>, const void>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<Widget>, const Widget>);
}

TEST_CASE("AddConst handles cv-qualified types", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<const int>, const int>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<volatile int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<const volatile int>, const volatile int>);
}

TEST_CASE("AddConst adds top-level const to pointers", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<int*>, int* const>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<const int*>, const int* const>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<int* const>, int* const>);
}

TEST_CASE("AddConst leaves references unchanged", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<int&&>, int&&>);
}

TEST_CASE("AddConst applies const to array elements", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<int[3]>, const int[3]>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddConstT<int[]>, const int[]>);          // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddConstT<int[2][3]>, const int[2][3]>);  // NOLINT
}

TEST_CASE("AddConst leaves function types unchanged", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<void() const>, void() const>);
}

TEST_CASE("AddConstT matches AddConst::Type", "[mystic][traits][add_const]") {
  STATIC_REQUIRE(std::is_same_v<AddConstT<int>, AddConst<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddConstT<int&>, AddConst<int&>::Type>);
}
