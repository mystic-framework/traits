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
/// @file disjunction.test.cpp
/// @brief This file contains tests for the `Disjunction` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.disjunction;
import mystic.traits.integral_constant;

using mystic::traits::BoolConstant;
using mystic::traits::Disjunction;
using mystic::traits::DisjunctionV;
using mystic::traits::FalseType;
using mystic::traits::TrueType;

namespace {

template <bool Val>
struct DependentTrait : BoolConstant<Val> {};

// NOLINTBEGIN
template <typename T = void>
struct IllFormedWhenInstantiated {
  static_assert(sizeof(T) == 0, "Disjunction should short-circuit before instantiating this trait");
  static constexpr bool Value = true;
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

TEST_CASE("Disjunction handles empty and single-trait packs", "[mystic][traits][disjunction]") {
  STATIC_REQUIRE(!DisjunctionV<>);
  STATIC_REQUIRE(!Disjunction<>::Value);

  STATIC_REQUIRE(DisjunctionV<TrueType>);
  STATIC_REQUIRE(!DisjunctionV<FalseType>);
  STATIC_REQUIRE(DisjunctionV<DependentTrait<true>>);
  STATIC_REQUIRE(!DisjunctionV<DependentTrait<false>>);
}

TEST_CASE("Disjunction evaluates logical OR across multiple traits",
          "[mystic][traits][disjunction]") {
  STATIC_REQUIRE(!DisjunctionV<FalseType, FalseType>);
  STATIC_REQUIRE(!DisjunctionV<FalseType, FalseType, FalseType>);

  STATIC_REQUIRE(DisjunctionV<TrueType, FalseType>);
  STATIC_REQUIRE(DisjunctionV<FalseType, TrueType>);
  STATIC_REQUIRE(DisjunctionV<TrueType, TrueType>);
  STATIC_REQUIRE(DisjunctionV<FalseType, FalseType, TrueType>);
  STATIC_REQUIRE(DisjunctionV<FalseType, TrueType, FalseType>);
  STATIC_REQUIRE(DisjunctionV<TrueType, FalseType, FalseType>);
}

TEST_CASE("Disjunction short-circuits on the first true trait", "[mystic][traits][disjunction]") {
  STATIC_REQUIRE(DisjunctionV<TrueType, IllFormedWhenInstantiated<>>);
  STATIC_REQUIRE(DisjunctionV<FalseType, TrueType, IllFormedWhenInstantiated<>>);
  STATIC_REQUIRE(DisjunctionV<TrueType, MissingValueTrait>);
}

TEST_CASE("Disjunction converts non-bool trait values via bool(First::Value)",
          "[mystic][traits][disjunction]") {
  STATIC_REQUIRE(DisjunctionV<CustomTrue>);
  STATIC_REQUIRE(DisjunctionV<CustomTrue, FalseType>);
  STATIC_REQUIRE(!DisjunctionV<CustomFalse, FalseType>);
  STATIC_REQUIRE(DisjunctionV<CustomFalse, CustomTrue, IllFormedWhenInstantiated<>>);
}

TEST_CASE("DisjunctionV matches Disjunction::Value", "[mystic][traits][disjunction]") {
  STATIC_REQUIRE(DisjunctionV<> == Disjunction<>::Value);
  STATIC_REQUIRE(DisjunctionV<FalseType, FalseType> == Disjunction<FalseType, FalseType>::Value);
  STATIC_REQUIRE(DisjunctionV<TrueType, FalseType> == Disjunction<TrueType, FalseType>::Value);
  STATIC_REQUIRE(DisjunctionV<TrueType, MissingValueTrait> ==
                 Disjunction<TrueType, MissingValueTrait>::Value);
}
