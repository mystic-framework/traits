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
/// @file is_void.test.cpp
/// @brief This file contains tests for the `IsVoid` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_void;

using mystic::traits::IsVoid;
using mystic::traits::IsVoidV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsVoid returns true for void and cv-qualified void", "[mystic][traits][is_void]") {
  STATIC_REQUIRE(IsVoidV<void>);
  STATIC_REQUIRE(IsVoidV<const void>);
  STATIC_REQUIRE(IsVoidV<volatile void>);
  STATIC_REQUIRE(IsVoidV<const volatile void>);
}

TEST_CASE("IsVoid returns false for non-void types", "[mystic][traits][is_void]") {
  STATIC_REQUIRE(!IsVoidV<int>);
  STATIC_REQUIRE(!IsVoidV<const volatile int>);
  STATIC_REQUIRE(!IsVoidV<void*>);
  STATIC_REQUIRE(!IsVoidV<const void*>);
  STATIC_REQUIRE(!IsVoidV<void (&)()>);
  STATIC_REQUIRE(!IsVoidV<void()>);
  STATIC_REQUIRE(!IsVoidV<Widget>);
  STATIC_REQUIRE(!IsVoidV<Incomplete>);
  STATIC_REQUIRE(!IsVoidV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsVoidV<int[]>);   // NOLINT
}

TEST_CASE("IsVoidV matches IsVoid::Value", "[mystic][traits][is_void]") {
  STATIC_REQUIRE(IsVoidV<void> == IsVoid<void>::Value);
  STATIC_REQUIRE(IsVoidV<const void> == IsVoid<const void>::Value);
  STATIC_REQUIRE(IsVoidV<int> == IsVoid<int>::Value);
}
