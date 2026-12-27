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
/// @file negation.test.cpp
/// @brief This file contains tests for the `Negation` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.integral_constant;
import mystic.traits.negation;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::Negation;
using mystic::traits::NegationV;
using mystic::traits::TrueType;

namespace {

template <bool Val>
struct DependentTrait : BoolConstant<Val> {};

// NOLINTBEGIN
struct CustomTrue {
  static constexpr int Value = 42;
};

struct CustomFalse {
  static constexpr int Value = 0;
};

struct CustomNegative {
  static constexpr int Value = -1;
};
// NOLINTEND

}  // namespace

TEST_CASE("Negation inverts boolean type traits", "[mystic][traits][negation]") {
  STATIC_REQUIRE(!NegationV<TrueType>);
  STATIC_REQUIRE(NegationV<FalseType>);

  STATIC_REQUIRE(!NegationV<DependentTrait<true>>);
  STATIC_REQUIRE(NegationV<DependentTrait<false>>);
}

TEST_CASE("Negation supports nested negation", "[mystic][traits][negation]") {
  STATIC_REQUIRE(NegationV<Negation<TrueType>>);
  STATIC_REQUIRE(!NegationV<Negation<FalseType>>);
}

TEST_CASE("Negation converts non-bool trait values via !bool(Trait::Value)",
          "[mystic][traits][negation]") {
  STATIC_REQUIRE(!NegationV<CustomTrue>);
  STATIC_REQUIRE(NegationV<CustomFalse>);
  STATIC_REQUIRE(!NegationV<CustomNegative>);
}

TEST_CASE("NegationV matches Negation::Value", "[mystic][traits][negation]") {
  STATIC_REQUIRE(NegationV<TrueType> == Negation<TrueType>::Value);
  STATIC_REQUIRE(NegationV<FalseType> == Negation<FalseType>::Value);
  STATIC_REQUIRE(NegationV<CustomTrue> == Negation<CustomTrue>::Value);
  STATIC_REQUIRE(NegationV<CustomFalse> == Negation<CustomFalse>::Value);
}
