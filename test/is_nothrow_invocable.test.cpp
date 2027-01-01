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
/// @file is_nothrow_invocable.test.cpp
/// @brief This file contains tests for the `IsNothrowInvocable` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_invocable;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IsNothrowInvocable;
using mystic::traits::IsNothrowInvocableV;
using mystic::traits::TrueType;

namespace {

int NothrowAdd(int a, int b) noexcept {
  return a + b;
}
int ThrowingAdd(int a, int b) {
  return a + b;
}
void NothrowVoid() noexcept {}

struct NothrowFunctor {
  int operator()(int x) const noexcept { return x * 2; }
};

struct ThrowingFunctor {
  int operator()(int x) const { return x * 2; }
};

struct ConditionalFunctor {
  template <typename T>
  void operator()(T /*unused*/) const noexcept(noexcept(T{})) {}
};

struct MemberFunctions {
  int NothrowConstMethod(int x) const noexcept { return x + 1; }
  int ThrowingMutableMethod(int x) { return x + 2; }
  int data = 7;
};

struct Base {
  int value = 3;
};

struct Derived : Base {};

struct Unrelated {
  int value = 9;
};

struct NothrowDefault {
  NothrowDefault() noexcept = default;
};

struct ThrowingDefault {
  ThrowingDefault() {}  // NOLINT
};

}  // namespace

TEST_CASE("IsNothrowInvocable returns true for noexcept callables",
          "[mystic][traits][is_nothrow_invocable]") {
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&NothrowAdd), int, int>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&NothrowVoid)>);
  STATIC_REQUIRE(IsNothrowInvocableV<NothrowFunctor, int>);
  STATIC_REQUIRE(IsNothrowInvocableV<ConditionalFunctor, NothrowDefault>);

  const auto lambda = [](int a) noexcept -> int { return a; };
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(lambda), int>);
}

TEST_CASE("IsNothrowInvocable handles member pointers", "[mystic][traits][is_nothrow_invocable]") {
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&MemberFunctions::NothrowConstMethod),
                                     const MemberFunctions&,
                                     int>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&MemberFunctions::NothrowConstMethod),
                                     const MemberFunctions*,
                                     int>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&MemberFunctions::data), MemberFunctions&>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&MemberFunctions::data), const MemberFunctions&>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&MemberFunctions::data), MemberFunctions*>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&Base::value), Derived&>);

  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(&MemberFunctions::ThrowingMutableMethod),
                                           MemberFunctions&,
                                           int>);
}

TEST_CASE("IsNothrowInvocable returns false for throwing and non-invocable cases",
          "[mystic][traits][is_nothrow_invocable]") {
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(&ThrowingAdd), int, int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<ThrowingFunctor, int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<ConditionalFunctor, ThrowingDefault>);

  const auto throwing_lambda = [](int a) -> int { return a; };
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(throwing_lambda), int>);

  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(&NothrowAdd)>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(&NothrowAdd), int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<decltype(&Base::value), Unrelated&>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableV<void>);
}

TEST_CASE("IsNothrowInvocable inherits from BoolConstant and exposes expected types",
          "[mystic][traits][is_nothrow_invocable]") {
  using TrueTrait = IsNothrowInvocable<decltype(&NothrowAdd), int, int>;
  using FalseTrait = IsNothrowInvocable<decltype(&ThrowingAdd), int, int>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, TrueTrait>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, FalseTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(
      std::is_same_v<decltype(IsNothrowInvocableV<decltype(&ThrowingAdd), int, int>), const bool>);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&NothrowAdd), int, int> == TrueTrait::Value);
  STATIC_REQUIRE(IsNothrowInvocableV<decltype(&ThrowingAdd), int, int> == FalseTrait::Value);
}
