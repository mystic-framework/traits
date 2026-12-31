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
/// @file is_implicit_lifetime.test.cpp
/// @brief This file contains tests for the `IsImplicitLifetime` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_implicit_lifetime;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IsImplicitLifetime;
using mystic::traits::IsImplicitLifetimeV;
using mystic::traits::TrueType;

namespace {

struct TrivialAggregate {
  int x;
  double y;
};

struct EmptyStruct {};

struct NonTrivialStruct {
  NonTrivialStruct() {}  // NOLINT
  int x;
};

struct NonImplicitLifetimeStruct {  // NOLINT
  ~NonImplicitLifetimeStruct() {}   // NOLINT
  int x;
};

struct PolymorphicStruct {
  virtual ~PolymorphicStruct() = default;
  int x = 0;
};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

}  // namespace

TEST_CASE("IsImplicitLifetime matches builtin for scalar and aggregate types",
          "[mystic][traits][is_implicit_lifetime]") {
  STATIC_REQUIRE(IsImplicitLifetimeV<int> == __builtin_is_implicit_lifetime(int));
  STATIC_REQUIRE(IsImplicitLifetimeV<double> == __builtin_is_implicit_lifetime(double));
  STATIC_REQUIRE(IsImplicitLifetimeV<bool> == __builtin_is_implicit_lifetime(bool));
  STATIC_REQUIRE(IsImplicitLifetimeV<char> == __builtin_is_implicit_lifetime(char));
  STATIC_REQUIRE(IsImplicitLifetimeV<void*> == __builtin_is_implicit_lifetime(void*));
  STATIC_REQUIRE(IsImplicitLifetimeV<DummyEnum> == __builtin_is_implicit_lifetime(DummyEnum));
  STATIC_REQUIRE(IsImplicitLifetimeV<TrivialAggregate> ==
                 __builtin_is_implicit_lifetime(TrivialAggregate));
  STATIC_REQUIRE(IsImplicitLifetimeV<EmptyStruct> == __builtin_is_implicit_lifetime(EmptyStruct));

  STATIC_REQUIRE(IsImplicitLifetimeV<int>);
  STATIC_REQUIRE(IsImplicitLifetimeV<TrivialAggregate>);
  STATIC_REQUIRE(IsImplicitLifetimeV<EmptyStruct>);
}

TEST_CASE("IsImplicitLifetime handles arrays, pointers, and references",
          "[mystic][traits][is_implicit_lifetime]") {
  STATIC_REQUIRE(IsImplicitLifetimeV<int[4]> == __builtin_is_implicit_lifetime(int[4]));  // NOLINT
  STATIC_REQUIRE(IsImplicitLifetimeV<TrivialAggregate[2]> ==                              // NOLINT
                 __builtin_is_implicit_lifetime(TrivialAggregate[2]));                    // NOLINT
  STATIC_REQUIRE(IsImplicitLifetimeV<int*> == __builtin_is_implicit_lifetime(int*));
  STATIC_REQUIRE(IsImplicitLifetimeV<int&> == __builtin_is_implicit_lifetime(int&));
  STATIC_REQUIRE(IsImplicitLifetimeV<const int&> == __builtin_is_implicit_lifetime(const int&));
  STATIC_REQUIRE(IsImplicitLifetimeV<int&&> == __builtin_is_implicit_lifetime(int&&));
}

TEST_CASE("IsImplicitLifetime handles non-implicit-lifetime and special types",
          "[mystic][traits][is_implicit_lifetime]") {
  STATIC_REQUIRE(IsImplicitLifetimeV<void> == __builtin_is_implicit_lifetime(void));
  STATIC_REQUIRE(IsImplicitLifetimeV<NonTrivialStruct> ==
                 __builtin_is_implicit_lifetime(NonTrivialStruct));
  STATIC_REQUIRE(IsImplicitLifetimeV<NonImplicitLifetimeStruct> ==
                 __builtin_is_implicit_lifetime(NonImplicitLifetimeStruct));
  STATIC_REQUIRE(IsImplicitLifetimeV<PolymorphicStruct> ==
                 __builtin_is_implicit_lifetime(PolymorphicStruct));
  STATIC_REQUIRE_FALSE(IsImplicitLifetimeV<NonImplicitLifetimeStruct>);
}

TEST_CASE("IsImplicitLifetime inherits from BoolConstant and exposes expected types",
          "[mystic][traits][is_implicit_lifetime]") {
  using TrueTrait = IsImplicitLifetime<int>;
  using FalseTrait = IsImplicitLifetime<NonImplicitLifetimeStruct>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<__builtin_is_implicit_lifetime(int)>, TrueTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(IsImplicitLifetimeV<int>), const bool>);
  STATIC_REQUIRE(IsImplicitLifetimeV<int> == TrueTrait::Value);
  STATIC_REQUIRE(IsImplicitLifetimeV<NonImplicitLifetimeStruct> == FalseTrait::Value);
}
