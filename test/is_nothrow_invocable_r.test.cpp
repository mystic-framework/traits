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
/// @file is_nothrow_invocable_r.test.cpp
/// @brief This file contains tests for the `IsNothrowInvocableR` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_invocable_r;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IsNothrowInvocableR;
using mystic::traits::IsNothrowInvocableRV;
using mystic::traits::TrueType;

namespace {

int NothrowAdd(int a, int b) noexcept {
  return a + b;
}
int ThrowingAdd(int a, int b) {
  return a + b;
}
void NothrowVoid() noexcept {}
void ThrowingVoid() {}

struct NothrowFunctor {
  int operator()(int x) const noexcept { return x * 2; }
};

struct ThrowingFunctor {
  int operator()(int x) const { return x * 2; }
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

struct NothrowConvertibleToInt {
  operator int() const noexcept { return 42; }  // NOLINT
};

struct ThrowingConvertibleToInt {
  operator int() const { return 42; }  // NOLINT
};

struct NotConvertible {
  int value = 0;
};

}  // namespace

TEST_CASE("IsNothrowInvocableR handles void return types",
          "[mystic][traits][is_nothrow_invocable_r]") {
  STATIC_REQUIRE(IsNothrowInvocableRV<void, decltype(&NothrowVoid)>);
  STATIC_REQUIRE(IsNothrowInvocableRV<void, decltype(&NothrowAdd), int, int>);
  STATIC_REQUIRE(IsNothrowInvocableRV<void, NothrowFunctor, int>);
  STATIC_REQUIRE(IsNothrowInvocableRV<void,
                                      decltype(&MemberFunctions::NothrowConstMethod),
                                      const MemberFunctions&,
                                      int>);
  STATIC_REQUIRE(IsNothrowInvocableRV<void, decltype(&MemberFunctions::data), MemberFunctions&>);

  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<void, decltype(&ThrowingVoid)>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<void, decltype(&ThrowingAdd), int, int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<void, ThrowingFunctor, int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<void, decltype(&NothrowVoid), int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<void, int>);
}

TEST_CASE("IsNothrowInvocableR checks return type and conversion noexcept",
          "[mystic][traits][is_nothrow_invocable_r]") {
  STATIC_REQUIRE(IsNothrowInvocableRV<int, decltype(&NothrowAdd), int, int>);
  STATIC_REQUIRE(IsNothrowInvocableRV<long, decltype(&NothrowAdd), int, int>);  // NOLINT
  STATIC_REQUIRE(IsNothrowInvocableRV<double, decltype(&NothrowAdd), int, int>);

  const auto make_nothrow_conv = []() noexcept -> NothrowConvertibleToInt { return {}; };
  const auto make_throwing_conv = []() -> ThrowingConvertibleToInt { return {}; };
  STATIC_REQUIRE(IsNothrowInvocableRV<int, decltype(make_nothrow_conv)>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, decltype(make_throwing_conv)>);

  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, decltype(&ThrowingAdd), int, int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, decltype(&NothrowVoid)>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<NotConvertible, decltype(&NothrowAdd), int, int>);
}

TEST_CASE("IsNothrowInvocableR handles member pointers and mismatched arguments",
          "[mystic][traits][is_nothrow_invocable_r]") {
  STATIC_REQUIRE(IsNothrowInvocableRV<int,
                                      decltype(&MemberFunctions::NothrowConstMethod),
                                      const MemberFunctions&,
                                      int>);
  STATIC_REQUIRE(IsNothrowInvocableRV<int&, decltype(&MemberFunctions::data), MemberFunctions&>);
  STATIC_REQUIRE(
      IsNothrowInvocableRV<const int&, decltype(&MemberFunctions::data), const MemberFunctions&>);
  STATIC_REQUIRE(IsNothrowInvocableRV<int, decltype(&Base::value), Derived&>);

  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int,
                                            decltype(&MemberFunctions::ThrowingMutableMethod),
                                            MemberFunctions&,
                                            int>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, decltype(&NothrowAdd)>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, decltype(&Base::value), Unrelated&>);
  STATIC_REQUIRE_FALSE(IsNothrowInvocableRV<int, int, int>);
}

TEST_CASE("IsNothrowInvocableR inherits from BoolConstant and exposes expected types",
          "[mystic][traits][is_nothrow_invocable_r]") {
  using TrueTrait = IsNothrowInvocableR<int, decltype(&NothrowAdd), int, int>;
  using FalseTrait = IsNothrowInvocableR<int, decltype(&ThrowingAdd), int, int>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, TrueTrait>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, FalseTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(
      std::is_same_v<decltype(IsNothrowInvocableRV<int, decltype(&ThrowingAdd), int, int>),
                     const bool>);
  STATIC_REQUIRE(IsNothrowInvocableRV<int, decltype(&NothrowAdd), int, int> == TrueTrait::Value);
  STATIC_REQUIRE(IsNothrowInvocableRV<int, decltype(&ThrowingAdd), int, int> == FalseTrait::Value);
}
