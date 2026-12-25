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
/// @file add_lvalue_reference.test.cpp
/// @brief This file contains tests for the `AddLvalueReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_lvalue_reference;

using mystic::traits::AddLvalueReference;
using mystic::traits::AddLvalueReferenceT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("AddLvalueReference adds a reference to object types",
          "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<const volatile int>, const volatile int&>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<Widget>, Widget&>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<Incomplete>, Incomplete&>);
}

TEST_CASE("AddLvalueReference handles pointers and arrays",
          "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int*>, int*&>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int[3]>, int (&)[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int[]>, int (&)[]>);    // NOLINT
}

TEST_CASE("AddLvalueReference collapses references", "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int&&>, int&>);
}

TEST_CASE("AddLvalueReference leaves void unchanged", "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<volatile void>, volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<const volatile void>, const volatile void>);
}

TEST_CASE("AddLvalueReference handles function types", "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<void()>, void (&)()>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<void() const>, void() const>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<void() &&>, void() &&>);
}

TEST_CASE("AddLvalueReferenceT matches AddLvalueReference::Type",
          "[mystic][traits][add_lvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<int>, AddLvalueReference<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddLvalueReferenceT<void>, AddLvalueReference<void>::Type>);
}
