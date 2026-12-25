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
/// @file referenceable.test.cpp
/// @brief This file contains tests for the internal `Referenceable` helper.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.detail.referenceable;

using mystic::traits::FalseType;
using mystic::traits::TrueType;
using mystic::traits::detail::Referenceable;
using mystic::traits::detail::ReferenceableV;

namespace {

struct Widget {};

struct Abstract {
  virtual ~Abstract() = default;
  virtual void Run() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("Referenceable accepts object types", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE(ReferenceableV<int>);
  STATIC_REQUIRE(ReferenceableV<const volatile int>);
  STATIC_REQUIRE(ReferenceableV<Widget>);
  STATIC_REQUIRE(ReferenceableV<Abstract>);
  STATIC_REQUIRE(ReferenceableV<Incomplete>);
}

TEST_CASE("Referenceable accepts pointers and arrays", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE(ReferenceableV<int*>);
  STATIC_REQUIRE(ReferenceableV<void*>);
  STATIC_REQUIRE(ReferenceableV<int[3]>);  // NOLINT
  STATIC_REQUIRE(ReferenceableV<int[]>);   // NOLINT
}

TEST_CASE("Referenceable accepts references", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE(ReferenceableV<int&>);
  STATIC_REQUIRE(ReferenceableV<int&&>);
}

TEST_CASE("Referenceable accepts unqualified function types", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE(ReferenceableV<void()>);
  STATIC_REQUIRE(ReferenceableV<int(char)>);
}

TEST_CASE("Referenceable rejects void", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE_FALSE(ReferenceableV<void>);
  STATIC_REQUIRE_FALSE(ReferenceableV<const void>);
  STATIC_REQUIRE_FALSE(ReferenceableV<volatile void>);
  STATIC_REQUIRE_FALSE(ReferenceableV<const volatile void>);
}

TEST_CASE("Referenceable rejects qualified function types", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE_FALSE(ReferenceableV<void() const>);
  STATIC_REQUIRE_FALSE(ReferenceableV<void() volatile>);
  STATIC_REQUIRE_FALSE(ReferenceableV<void() &>);
  STATIC_REQUIRE_FALSE(ReferenceableV<void() &&>);
}

TEST_CASE("Referenceable derives from TrueType or FalseType", "[mystic][traits][referenceable]") {
  STATIC_REQUIRE(std::is_base_of_v<TrueType, Referenceable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<FalseType, Referenceable<void>>);
}
