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
/// @file add_cv.test.cpp
/// @brief This file contains tests for the `AddCv` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_const;
import mystic.traits.add_volatile;
import mystic.traits.add_cv;

using mystic::traits::AddConstT;
using mystic::traits::AddCv;
using mystic::traits::AddCvT;
using mystic::traits::AddVolatileT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("AddCv adds const volatile to plain types", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<void>, const volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<Widget>, const volatile Widget>);
}

TEST_CASE("AddCv completes partially qualified types", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<const int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<volatile int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<const volatile int>, const volatile int>);
}

TEST_CASE("AddCv adds top-level qualifiers to pointers", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<int*>, int* const volatile>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<const int*>, const int* const volatile>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<volatile int*>, volatile int* const volatile>);
}

TEST_CASE("AddCv leaves references unchanged", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<int&&>, int&&>);
}

TEST_CASE("AddCv applies qualifiers to array elements", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<int[3]>, const volatile int[3]>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddCvT<int[]>, const volatile int[]>);          // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddCvT<int[2][3]>, const volatile int[2][3]>);  // NOLINT
}

TEST_CASE("AddCv leaves function types unchanged", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<void() const volatile>, void() const volatile>);
}

TEST_CASE("AddCvT is consistent with related traits", "[mystic][traits][add_cv]") {
  STATIC_REQUIRE(std::is_same_v<AddCvT<int>, AddCv<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<int>, AddConstT<AddVolatileT<int>>>);
  STATIC_REQUIRE(std::is_same_v<AddCvT<int>, AddVolatileT<AddConstT<int>>>);
}
