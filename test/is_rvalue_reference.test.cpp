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
/// @file is_rvalue_reference.test.cpp
/// @brief This file contains tests for the `IsRvalueReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_rvalue_reference;

using mystic::traits::IsRvalueReference;
using mystic::traits::IsRvalueReferenceV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsRvalueReference returns true for rvalue reference types",
          "[mystic][traits][is_rvalue_reference]") {
  STATIC_REQUIRE(IsRvalueReferenceV<int&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<const int&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<volatile int&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<const volatile int&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<Widget&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<const Widget&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<Incomplete&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<int*&&>);
  STATIC_REQUIRE(IsRvalueReferenceV<int (&&)[3]>);  // NOLINT
  STATIC_REQUIRE(IsRvalueReferenceV<int (&&)[]>);   // NOLINT
  STATIC_REQUIRE(IsRvalueReferenceV<void (&&)()>);
}

TEST_CASE("IsRvalueReference returns false for non-rvalue-reference types",
          "[mystic][traits][is_rvalue_reference]") {
  STATIC_REQUIRE(!IsRvalueReferenceV<int>);
  STATIC_REQUIRE(!IsRvalueReferenceV<const volatile int>);
  STATIC_REQUIRE(!IsRvalueReferenceV<int&>);
  STATIC_REQUIRE(!IsRvalueReferenceV<const int&>);
  STATIC_REQUIRE(!IsRvalueReferenceV<Widget&>);
  STATIC_REQUIRE(!IsRvalueReferenceV<Incomplete&>);
  STATIC_REQUIRE(!IsRvalueReferenceV<int*&>);
  STATIC_REQUIRE(!IsRvalueReferenceV<int*>);
  STATIC_REQUIRE(!IsRvalueReferenceV<Widget>);
  STATIC_REQUIRE(!IsRvalueReferenceV<Incomplete>);
  STATIC_REQUIRE(!IsRvalueReferenceV<void>);
  STATIC_REQUIRE(!IsRvalueReferenceV<void()>);
  STATIC_REQUIRE(!IsRvalueReferenceV<void (&)()>);
  STATIC_REQUIRE(!IsRvalueReferenceV<int[3]>);      // NOLINT
  STATIC_REQUIRE(!IsRvalueReferenceV<int[]>);       // NOLINT
  STATIC_REQUIRE(!IsRvalueReferenceV<int (&)[3]>);  // NOLINT
  STATIC_REQUIRE(!IsRvalueReferenceV<int (&)[]>);   // NOLINT
}

TEST_CASE("IsRvalueReferenceV matches IsRvalueReference::Value",
          "[mystic][traits][is_rvalue_reference]") {
  STATIC_REQUIRE(IsRvalueReferenceV<int&&> == IsRvalueReference<int&&>::Value);
  STATIC_REQUIRE(IsRvalueReferenceV<int&> == IsRvalueReference<int&>::Value);
  STATIC_REQUIRE(IsRvalueReferenceV<int> == IsRvalueReference<int>::Value);
}
