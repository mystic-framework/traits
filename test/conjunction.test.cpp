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
/// @file conjunction.test.cpp
/// @brief This file contains tests for the `Conjunction` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.conjunction;
import mystic.traits.integral_constant;

using mystic::traits::BoolConstant;
using mystic::traits::Conjunction;
using mystic::traits::ConjunctionV;
using mystic::traits::FalseType;
using mystic::traits::TrueType;

namespace {

template <bool Val>
struct DependentTrait : BoolConstant<Val> {};

// NOLINTBEGIN
template <typename T = void>
struct IllFormedWhenInstantiated {
  static_assert(sizeof(T) == 0, "Conjunction should short-circuit before instantiating this trait");
  static constexpr bool Value = false;
};

struct MissingValueTrait {
  // No Value member
};

struct CustomTrue {
  static constexpr int Value = 42;
};

struct CustomFalse {
  static constexpr int Value = 0;
};
// NOLINTEND

}  // namespace

TEST_CASE("Conjunction handles empty and single-trait packs", "[mystic][traits][conjunction]") {
  STATIC_REQUIRE(ConjunctionV<>);
  STATIC_REQUIRE(Conjunction<>::Value);

  STATIC_REQUIRE(ConjunctionV<TrueType>);
  STATIC_REQUIRE(!ConjunctionV<FalseType>);
  STATIC_REQUIRE(ConjunctionV<DependentTrait<true>>);
  STATIC_REQUIRE(!ConjunctionV<DependentTrait<false>>);
}

TEST_CASE("Conjunction evaluates logical AND across multiple traits",
          "[mystic][traits][conjunction]") {
  STATIC_REQUIRE(ConjunctionV<TrueType, TrueType>);
  STATIC_REQUIRE(ConjunctionV<TrueType, TrueType, TrueType>);

  STATIC_REQUIRE(!ConjunctionV<TrueType, FalseType>);
  STATIC_REQUIRE(!ConjunctionV<FalseType, TrueType>);
  STATIC_REQUIRE(!ConjunctionV<FalseType, FalseType>);
  STATIC_REQUIRE(!ConjunctionV<TrueType, TrueType, FalseType>);
  STATIC_REQUIRE(!ConjunctionV<TrueType, FalseType, TrueType>);
  STATIC_REQUIRE(!ConjunctionV<FalseType, TrueType, TrueType>);
}

TEST_CASE("Conjunction short-circuits on the first false trait", "[mystic][traits][conjunction]") {
  STATIC_REQUIRE(!ConjunctionV<FalseType, IllFormedWhenInstantiated<>>);
  STATIC_REQUIRE(!ConjunctionV<TrueType, FalseType, IllFormedWhenInstantiated<>>);
  STATIC_REQUIRE(!ConjunctionV<FalseType, MissingValueTrait>);
}

TEST_CASE("Conjunction converts non-bool trait values via bool(First::Value)",
          "[mystic][traits][conjunction]") {
  STATIC_REQUIRE(ConjunctionV<CustomTrue>);
  STATIC_REQUIRE(ConjunctionV<CustomTrue, TrueType>);
  STATIC_REQUIRE(!ConjunctionV<CustomFalse, TrueType>);
  STATIC_REQUIRE(!ConjunctionV<CustomTrue, CustomFalse, IllFormedWhenInstantiated<>>);
}

TEST_CASE("ConjunctionV matches Conjunction::Value", "[mystic][traits][conjunction]") {
  STATIC_REQUIRE(ConjunctionV<> == Conjunction<>::Value);
  STATIC_REQUIRE(ConjunctionV<TrueType, FalseType> == Conjunction<TrueType, FalseType>::Value);
  STATIC_REQUIRE(ConjunctionV<TrueType, TrueType> == Conjunction<TrueType, TrueType>::Value);
  STATIC_REQUIRE(ConjunctionV<FalseType, MissingValueTrait> ==
                 Conjunction<FalseType, MissingValueTrait>::Value);
}
