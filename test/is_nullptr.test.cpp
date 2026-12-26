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
/// @file is_nullptr.test.cpp
/// @brief This file contains tests for the `IsNullptr` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_nullptr;

using mystic::traits::IsNullptr;
using mystic::traits::IsNullptrV;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("IsNullptr returns true for nullptr_t and cv-qualified nullptr_t",
          "[mystic][traits][is_nullptr]") {
  STATIC_REQUIRE(IsNullptrV<std::nullptr_t>);
  STATIC_REQUIRE(IsNullptrV<decltype(nullptr)>);
  STATIC_REQUIRE(IsNullptrV<const std::nullptr_t>);
  STATIC_REQUIRE(IsNullptrV<volatile std::nullptr_t>);
  STATIC_REQUIRE(IsNullptrV<const volatile std::nullptr_t>);
}

TEST_CASE("IsNullptr returns false for non-nullptr types", "[mystic][traits][is_nullptr]") {
  STATIC_REQUIRE(!IsNullptrV<int>);
  STATIC_REQUIRE(!IsNullptrV<const volatile int>);
  STATIC_REQUIRE(!IsNullptrV<void*>);
  STATIC_REQUIRE(!IsNullptrV<const void*>);
  STATIC_REQUIRE(!IsNullptrV<int*>);
  STATIC_REQUIRE(!IsNullptrV<std::nullptr_t&>);
  STATIC_REQUIRE(!IsNullptrV<std::nullptr_t&&>);
  STATIC_REQUIRE(!IsNullptrV<void>);
  STATIC_REQUIRE(!IsNullptrV<Widget>);
  STATIC_REQUIRE(!IsNullptrV<Incomplete>);
  STATIC_REQUIRE(!IsNullptrV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsNullptrV<int[]>);   // NOLINT
}

TEST_CASE("IsNullptrV matches IsNullptr::Value", "[mystic][traits][is_nullptr]") {
  STATIC_REQUIRE(IsNullptrV<std::nullptr_t> == IsNullptr<std::nullptr_t>::Value);
  STATIC_REQUIRE(IsNullptrV<const std::nullptr_t> == IsNullptr<const std::nullptr_t>::Value);
  STATIC_REQUIRE(IsNullptrV<int*> == IsNullptr<int*>::Value);
}
