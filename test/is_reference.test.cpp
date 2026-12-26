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
/// @file is_reference.test.cpp
/// @brief This file contains tests for the `IsReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_reference;

using mystic::traits::IsReference;
using mystic::traits::IsReferenceV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsReference returns true for lvalue and rvalue reference types",
          "[mystic][traits][is_reference]") {
  STATIC_REQUIRE(IsReferenceV<int&>);
  STATIC_REQUIRE(IsReferenceV<int&&>);
  STATIC_REQUIRE(IsReferenceV<const int&>);
  STATIC_REQUIRE(IsReferenceV<const int&&>);
  STATIC_REQUIRE(IsReferenceV<volatile int&>);
  STATIC_REQUIRE(IsReferenceV<volatile int&&>);
  STATIC_REQUIRE(IsReferenceV<const volatile int&>);
  STATIC_REQUIRE(IsReferenceV<const volatile int&&>);
  STATIC_REQUIRE(IsReferenceV<Widget&>);
  STATIC_REQUIRE(IsReferenceV<Widget&&>);
  STATIC_REQUIRE(IsReferenceV<Incomplete&>);
  STATIC_REQUIRE(IsReferenceV<Incomplete&&>);
  STATIC_REQUIRE(IsReferenceV<int*&>);
  STATIC_REQUIRE(IsReferenceV<int*&&>);
  STATIC_REQUIRE(IsReferenceV<int (&)[3]>);   // NOLINT
  STATIC_REQUIRE(IsReferenceV<int (&&)[3]>);  // NOLINT
  STATIC_REQUIRE(IsReferenceV<int (&)[]>);    // NOLINT
  STATIC_REQUIRE(IsReferenceV<int (&&)[]>);   // NOLINT
  STATIC_REQUIRE(IsReferenceV<void (&)()>);
  STATIC_REQUIRE(IsReferenceV<void (&&)()>);
}

TEST_CASE("IsReference returns false for non-reference types", "[mystic][traits][is_reference]") {
  STATIC_REQUIRE(!IsReferenceV<int>);
  STATIC_REQUIRE(!IsReferenceV<const volatile int>);
  STATIC_REQUIRE(!IsReferenceV<int*>);
  STATIC_REQUIRE(!IsReferenceV<Widget>);
  STATIC_REQUIRE(!IsReferenceV<Incomplete>);
  STATIC_REQUIRE(!IsReferenceV<void>);
  STATIC_REQUIRE(!IsReferenceV<const void>);
  STATIC_REQUIRE(!IsReferenceV<void()>);
  STATIC_REQUIRE(!IsReferenceV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsReferenceV<int[]>);   // NOLINT
}

TEST_CASE("IsReferenceV matches IsReference::Value", "[mystic][traits][is_reference]") {
  STATIC_REQUIRE(IsReferenceV<int&> == IsReference<int&>::Value);
  STATIC_REQUIRE(IsReferenceV<int&&> == IsReference<int&&>::Value);
  STATIC_REQUIRE(IsReferenceV<int> == IsReference<int>::Value);
}
