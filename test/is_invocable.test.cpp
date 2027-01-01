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
/// @file is_invocable.test.cpp
/// @brief This file contains tests for the `IsInvocable` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_invocable;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IsInvocable;
using mystic::traits::IsInvocableV;
using mystic::traits::TrueType;

namespace {

int FreeAdd(int a, int b) {
  return a + b;
}
void FreeVoid() {}

struct Functor {
  int operator()(int x) const { return x * 2; }
  double operator()(double x, double y) { return x + y; }
};

struct CallableObject {
  int value = 10;
};

struct MemberFunctions {
  int ConstMethod(int x) const { return x + 1; }
  int MutableMethod(int x) { return x + 2; }
  int data = 7;
};

struct Base {
  int value = 3;
};

struct Derived : Base {};

struct Unrelated {
  int value = 9;
};

}  // namespace

TEST_CASE("IsInvocable returns true for valid callables and signatures",
          "[mystic][traits][is_invocable]") {
  STATIC_REQUIRE(IsInvocableV<decltype(&FreeAdd), int, int>);
  STATIC_REQUIRE(IsInvocableV<decltype(&FreeVoid)>);
  STATIC_REQUIRE(IsInvocableV<Functor, int>);
  STATIC_REQUIRE(IsInvocableV<Functor, double, double>);
  STATIC_REQUIRE(IsInvocableV<const Functor&, int>);

  const auto lambda = [](int a) -> int { return a; };
  STATIC_REQUIRE(IsInvocableV<decltype(lambda), int>);
}

TEST_CASE("IsInvocable handles member pointers and object references",
          "[mystic][traits][is_invocable]") {
  STATIC_REQUIRE(
      IsInvocableV<decltype(&MemberFunctions::ConstMethod), const MemberFunctions&, int>);
  STATIC_REQUIRE(
      IsInvocableV<decltype(&MemberFunctions::ConstMethod), const MemberFunctions*, int>);
  STATIC_REQUIRE(IsInvocableV<decltype(&MemberFunctions::MutableMethod), MemberFunctions&, int>);
  STATIC_REQUIRE(IsInvocableV<decltype(&MemberFunctions::MutableMethod), MemberFunctions*, int>);

  STATIC_REQUIRE(IsInvocableV<decltype(&MemberFunctions::data), MemberFunctions&>);
  STATIC_REQUIRE(IsInvocableV<decltype(&MemberFunctions::data), const MemberFunctions&>);
  STATIC_REQUIRE(IsInvocableV<decltype(&MemberFunctions::data), MemberFunctions*>);
  STATIC_REQUIRE(IsInvocableV<decltype(&Base::value), Derived&>);
  STATIC_REQUIRE(IsInvocableV<decltype(&Base::value), Derived*>);
}

TEST_CASE("IsInvocable returns false for mismatched arguments and non-callables",
          "[mystic][traits][is_invocable]") {
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&FreeAdd)>);
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&FreeAdd), int>);
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&FreeAdd), int, int, int>);
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&FreeVoid), int>);

  STATIC_REQUIRE_FALSE(IsInvocableV<Functor>);
  STATIC_REQUIRE_FALSE(IsInvocableV<const Functor&, double, double>);
  STATIC_REQUIRE_FALSE(
      IsInvocableV<decltype(&MemberFunctions::MutableMethod), const MemberFunctions&, int>);
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&Base::value), Unrelated&>);
  STATIC_REQUIRE_FALSE(IsInvocableV<decltype(&Base::value), Unrelated*>);

  STATIC_REQUIRE_FALSE(IsInvocableV<int>);
  STATIC_REQUIRE_FALSE(IsInvocableV<CallableObject, int>);
  STATIC_REQUIRE_FALSE(IsInvocableV<void>);
}

TEST_CASE("IsInvocable inherits from BoolConstant and exposes expected types",
          "[mystic][traits][is_invocable]") {
  using TrueTrait = IsInvocable<decltype(&FreeAdd), int, int>;
  using FalseTrait = IsInvocable<int>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, TrueTrait>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, FalseTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(IsInvocableV<int>), const bool>);
  STATIC_REQUIRE(IsInvocableV<decltype(&FreeAdd), int, int> == TrueTrait::Value);
  STATIC_REQUIRE(IsInvocableV<int> == FalseTrait::Value);
}
