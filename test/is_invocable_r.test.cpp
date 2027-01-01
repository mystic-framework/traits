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
/// @file is_invocable_r.test.cpp
/// @brief This file contains tests for the `IsInvocableR` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_invocable_r;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::IsInvocableR;
using mystic::traits::IsInvocableRV;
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

struct ConvertibleToInt {
  operator int() const { return 42; }  // NOLINT
};

struct NotConvertible {
  int value = 0;
};

}  // namespace

TEST_CASE("IsInvocableR handles void return types", "[mystic][traits][is_invocable_r]") {
  STATIC_REQUIRE(IsInvocableRV<void, decltype(&FreeVoid)>);
  STATIC_REQUIRE(IsInvocableRV<void, decltype(&FreeAdd), int, int>);
  STATIC_REQUIRE(IsInvocableRV<void, Functor, int>);
  STATIC_REQUIRE(
      IsInvocableRV<void, decltype(&MemberFunctions::ConstMethod), const MemberFunctions&, int>);
  STATIC_REQUIRE(IsInvocableRV<void, decltype(&MemberFunctions::data), MemberFunctions&>);

  STATIC_REQUIRE_FALSE(IsInvocableRV<void, decltype(&FreeVoid), int>);
  STATIC_REQUIRE_FALSE(IsInvocableRV<void, int>);
}

TEST_CASE("IsInvocableR checks return type convertibility", "[mystic][traits][is_invocable_r]") {
  STATIC_REQUIRE(IsInvocableRV<int, decltype(&FreeAdd), int, int>);
  STATIC_REQUIRE(IsInvocableRV<long, decltype(&FreeAdd), int, int>);  // NOLINT
  STATIC_REQUIRE(IsInvocableRV<double, decltype(&FreeAdd), int, int>);
  STATIC_REQUIRE(IsInvocableRV<double, Functor, double, double>);

  const auto make_convertible = []() -> ConvertibleToInt { return {}; };
  STATIC_REQUIRE(IsInvocableRV<int, decltype(make_convertible)>);

  STATIC_REQUIRE_FALSE(IsInvocableRV<int, decltype(&FreeVoid)>);
  STATIC_REQUIRE_FALSE(IsInvocableRV<NotConvertible, decltype(&FreeAdd), int, int>);
}

TEST_CASE("IsInvocableR handles member pointers and mismatched arguments",
          "[mystic][traits][is_invocable_r]") {
  STATIC_REQUIRE(
      IsInvocableRV<int, decltype(&MemberFunctions::ConstMethod), const MemberFunctions&, int>);
  STATIC_REQUIRE(IsInvocableRV<int&, decltype(&MemberFunctions::data), MemberFunctions&>);
  STATIC_REQUIRE(
      IsInvocableRV<const int&, decltype(&MemberFunctions::data), const MemberFunctions&>);
  STATIC_REQUIRE(IsInvocableRV<int, decltype(&Base::value), Derived&>);

  STATIC_REQUIRE_FALSE(IsInvocableRV<int, decltype(&FreeAdd)>);
  STATIC_REQUIRE_FALSE(
      IsInvocableRV<int, decltype(&MemberFunctions::MutableMethod), const MemberFunctions&, int>);
  STATIC_REQUIRE_FALSE(IsInvocableRV<int, decltype(&Base::value), Unrelated&>);
  STATIC_REQUIRE_FALSE(IsInvocableRV<int, int, int>);
}

TEST_CASE("IsInvocableR inherits from BoolConstant and exposes expected types",
          "[mystic][traits][is_invocable_r]") {
  using TrueTrait = IsInvocableR<int, decltype(&FreeAdd), int, int>;
  using FalseTrait = IsInvocableR<NotConvertible, decltype(&FreeAdd), int, int>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, TrueTrait>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, FalseTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(
      std::is_same_v<decltype(IsInvocableRV<int, decltype(&FreeAdd), int, int>), const bool>);
  STATIC_REQUIRE(IsInvocableRV<int, decltype(&FreeAdd), int, int> == TrueTrait::Value);
  STATIC_REQUIRE(IsInvocableRV<NotConvertible, decltype(&FreeAdd), int, int> == FalseTrait::Value);
}
