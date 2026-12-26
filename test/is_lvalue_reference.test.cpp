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
/// @file is_lvalue_reference.test.cpp
/// @brief This file contains tests for the `IsLvalueReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_lvalue_reference;

using mystic::traits::IsLvalueReference;
using mystic::traits::IsLvalueReferenceV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsLvalueReference returns true for lvalue reference types",
          "[mystic][traits][is_lvalue_reference]") {
  STATIC_REQUIRE(IsLvalueReferenceV<int&>);
  STATIC_REQUIRE(IsLvalueReferenceV<const int&>);
  STATIC_REQUIRE(IsLvalueReferenceV<volatile int&>);
  STATIC_REQUIRE(IsLvalueReferenceV<const volatile int&>);
  STATIC_REQUIRE(IsLvalueReferenceV<Widget&>);
  STATIC_REQUIRE(IsLvalueReferenceV<const Widget&>);
  STATIC_REQUIRE(IsLvalueReferenceV<Incomplete&>);
  STATIC_REQUIRE(IsLvalueReferenceV<int*&>);
  STATIC_REQUIRE(IsLvalueReferenceV<int (&)[3]>);  // NOLINT
  STATIC_REQUIRE(IsLvalueReferenceV<int (&)[]>);   // NOLINT
  STATIC_REQUIRE(IsLvalueReferenceV<void (&)()>);
}

TEST_CASE("IsLvalueReference returns false for non-lvalue-reference types",
          "[mystic][traits][is_lvalue_reference]") {
  STATIC_REQUIRE(!IsLvalueReferenceV<int>);
  STATIC_REQUIRE(!IsLvalueReferenceV<const volatile int>);
  STATIC_REQUIRE(!IsLvalueReferenceV<int&&>);
  STATIC_REQUIRE(!IsLvalueReferenceV<const int&&>);
  STATIC_REQUIRE(!IsLvalueReferenceV<Widget&&>);
  STATIC_REQUIRE(!IsLvalueReferenceV<Incomplete&&>);
  STATIC_REQUIRE(!IsLvalueReferenceV<int*>);
  STATIC_REQUIRE(!IsLvalueReferenceV<Widget>);
  STATIC_REQUIRE(!IsLvalueReferenceV<Incomplete>);
  STATIC_REQUIRE(!IsLvalueReferenceV<void>);
  STATIC_REQUIRE(!IsLvalueReferenceV<void()>);
  STATIC_REQUIRE(!IsLvalueReferenceV<void (&&)()>);
  STATIC_REQUIRE(!IsLvalueReferenceV<int[3]>);       // NOLINT
  STATIC_REQUIRE(!IsLvalueReferenceV<int[]>);        // NOLINT
  STATIC_REQUIRE(!IsLvalueReferenceV<int (&&)[3]>);  // NOLINT
  STATIC_REQUIRE(!IsLvalueReferenceV<int (&&)[]>);   // NOLINT
}

TEST_CASE("IsLvalueReferenceV matches IsLvalueReference::Value",
          "[mystic][traits][is_lvalue_reference]") {
  STATIC_REQUIRE(IsLvalueReferenceV<int&> == IsLvalueReference<int&>::Value);
  STATIC_REQUIRE(IsLvalueReferenceV<int&&> == IsLvalueReference<int&&>::Value);
  STATIC_REQUIRE(IsLvalueReferenceV<int> == IsLvalueReference<int>::Value);
}
