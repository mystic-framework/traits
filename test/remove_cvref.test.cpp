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
/// @file remove_cvref.test.cpp
/// @brief This file contains tests for the `RemoveCvref` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_cvref;

using mystic::traits::RemoveCvref;
using mystic::traits::RemoveCvrefT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("RemoveCvref removes cv and reference qualifiers from object types",
          "[mystic][traits][remove_cvref]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int&&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int&&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<volatile int&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<volatile int&&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile int&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile int&&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<Widget>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile Widget&>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile Widget&&>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<Incomplete>, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile Incomplete&>, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile Incomplete&&>, Incomplete>);
}

TEST_CASE("RemoveCvref handles pointers and arrays", "[mystic][traits][remove_cvref]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int* const>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int* const&>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int* volatile&&>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int* const>, const int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int[3]>, int[3]>);                      // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int[3]>, int[3]>);                // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int (&)[3]>, int[3]>);                  // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int (&)[3]>, int[3]>);            // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile int (&&)[3]>, int[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int[]>, int[]>);                        // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile int[]>, int[]>);         // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int (&)[]>, int[]>);                    // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int (&&)[]>, int[]>);             // NOLINT
}

TEST_CASE("RemoveCvref leaves void unchanged", "[mystic][traits][remove_cvref]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<volatile void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const volatile void>, void>);
}

TEST_CASE("RemoveCvref handles function types and function references",
          "[mystic][traits][remove_cvref]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void (&)()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void (&&)()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void (&)() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void (&&)() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void() const>, void() const>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void() &>, void() &>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<void() &&>, void() &&>);
}

TEST_CASE("RemoveCvrefT matches RemoveCvref::Type", "[mystic][traits][remove_cvref]") {
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const int&>, RemoveCvref<const int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<int&&>, RemoveCvref<int&&>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveCvrefT<const void>, RemoveCvref<const void>::Type>);
}
