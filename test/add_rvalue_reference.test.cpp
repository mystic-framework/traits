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
/// @file add_rvalue_reference.test.cpp
/// @brief This file contains tests for the `AddRvalueReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_rvalue_reference;

using mystic::traits::AddRvalueReference;
using mystic::traits::AddRvalueReferenceT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("AddRvalueReference adds a reference to object types",
          "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int>, int&&>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<const volatile int>, const volatile int&&>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<Widget>, Widget&&>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<Incomplete>, Incomplete&&>);
}

TEST_CASE("AddRvalueReference handles pointers and arrays",
          "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int*>, int*&&>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int[3]>, int (&&)[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int[]>, int (&&)[]>);    // NOLINT
}

TEST_CASE("AddRvalueReference collapses references", "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int&&>, int&&>);
}

TEST_CASE("AddRvalueReference leaves void unchanged", "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<volatile void>, volatile void>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<const volatile void>, const volatile void>);
}

TEST_CASE("AddRvalueReference handles function types", "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void()>, void (&&)()>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void() noexcept>, void (&&)() noexcept>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void() const>, void() const>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void() &>, void() &>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void() &&>, void() &&>);
}

TEST_CASE("AddRvalueReferenceT matches AddRvalueReference::Type",
          "[mystic][traits][add_rvalue_reference]") {
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<int>, AddRvalueReference<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<AddRvalueReferenceT<void>, AddRvalueReference<void>::Type>);
}
