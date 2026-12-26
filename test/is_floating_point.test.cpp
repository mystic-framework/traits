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
/// @file is_floating_point.test.cpp
/// @brief This file contains tests for the `IsFloatingPoint` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_floating_point;

using mystic::traits::IsFloatingPoint;
using mystic::traits::IsFloatingPointV;

namespace {

struct Widget {};

struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsFloatingPoint returns true for floating-point types",
          "[mystic][traits][is_floating_point]") {
  STATIC_REQUIRE(IsFloatingPointV<float>);
  STATIC_REQUIRE(IsFloatingPointV<double>);
  STATIC_REQUIRE(IsFloatingPointV<long double>);
}

TEST_CASE("IsFloatingPoint returns true for cv-qualified floating-point types",
          "[mystic][traits][is_floating_point]") {
  STATIC_REQUIRE(IsFloatingPointV<const float>);
  STATIC_REQUIRE(IsFloatingPointV<volatile double>);
  STATIC_REQUIRE(IsFloatingPointV<const volatile long double>);
}

TEST_CASE("IsFloatingPoint returns false for non-floating-point types",
          "[mystic][traits][is_floating_point]") {
  STATIC_REQUIRE(!IsFloatingPointV<bool>);
  STATIC_REQUIRE(!IsFloatingPointV<char>);
  STATIC_REQUIRE(!IsFloatingPointV<int>);
  STATIC_REQUIRE(!IsFloatingPointV<unsigned long long>);
  STATIC_REQUIRE(!IsFloatingPointV<void>);
  STATIC_REQUIRE(!IsFloatingPointV<const void>);
  STATIC_REQUIRE(!IsFloatingPointV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsFloatingPointV<int&>);
  STATIC_REQUIRE(!IsFloatingPointV<int&&>);
  STATIC_REQUIRE(!IsFloatingPointV<int*>);
  STATIC_REQUIRE(!IsFloatingPointV<Widget>);
  STATIC_REQUIRE(!IsFloatingPointV<Incomplete>);
  STATIC_REQUIRE(!IsFloatingPointV<ScopedEnum>);
  STATIC_REQUIRE(!IsFloatingPointV<UnscopedEnum>);
  STATIC_REQUIRE(!IsFloatingPointV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsFloatingPointV<int[]>);   // NOLINT
}

TEST_CASE("IsFloatingPointV matches IsFloatingPoint::Value",
          "[mystic][traits][is_floating_point]") {
  STATIC_REQUIRE(IsFloatingPointV<float> == IsFloatingPoint<float>::Value);
  STATIC_REQUIRE(IsFloatingPointV<const double> == IsFloatingPoint<const double>::Value);
  STATIC_REQUIRE(IsFloatingPointV<int> == IsFloatingPoint<int>::Value);
}
