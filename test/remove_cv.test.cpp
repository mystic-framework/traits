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
/// @file remove_cv.test.cpp
/// @brief This file contains tests for the `RemoveCv` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_cv;
import mystic.traits.remove_const;
import mystic.traits.remove_volatile;
import mystic.traits.remove_cv;

using mystic::traits::AddCvT;
using mystic::traits::RemoveConstT;
using mystic::traits::RemoveCv;
using mystic::traits::RemoveCvT;
using mystic::traits::RemoveVolatileT;

namespace {

struct Widget {};

}  // namespace

TEST_CASE("RemoveCv removes cv-qualifiers from plain types", "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<volatile void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile Widget>, Widget>);
}

TEST_CASE("RemoveCv leaves unqualified types unchanged", "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<Widget>, Widget>);
}

TEST_CASE("RemoveCv only removes top-level qualifiers from pointers",
          "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<int* const volatile>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int*>, const volatile int*>);
  STATIC_REQUIRE(
      std::is_same_v<RemoveCvT<const volatile int* const volatile>, const volatile int*>);
}

TEST_CASE("RemoveCv leaves references unchanged", "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int&>, const volatile int&>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int&&>, const volatile int&&>);
}

TEST_CASE("RemoveCv removes qualifiers from array elements", "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int[3]>, int[3]>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int[]>, int[]>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<const volatile int[2][3]>, int[2][3]>);
}

TEST_CASE("RemoveCv leaves function types unchanged", "[mystic][traits][remove_cv]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<void() const volatile>, void() const volatile>);
}

TEST_CASE("RemoveCvT is consistent with related traits", "[mystic][traits][remove_cv]") {
  using Qualified = const volatile int;

  STATIC_REQUIRE(std::is_same_v<RemoveCvT<Qualified>, RemoveCv<Qualified>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<Qualified>, RemoveConstT<RemoveVolatileT<Qualified>>>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<Qualified>, RemoveVolatileT<RemoveConstT<Qualified>>>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvT<AddCvT<int>>, int>);
}
