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
/// @file is_enum.test.cpp
/// @brief This file contains tests for the `IsEnum` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstdint>

import mystic.traits.is_enum;

using mystic::traits::IsEnum;
using mystic::traits::IsEnumV;

namespace {

struct Widget {};

struct Incomplete;

enum class ScopedEnum { A };
enum class ScopedEnumU8 : std::uint8_t { A };
enum UnscopedEnum { B };
enum UnscopedEnumFixed : int { C };

}  // namespace

TEST_CASE("IsEnum returns true for enumeration types", "[mystic][traits][is_enum]") {
  STATIC_REQUIRE(IsEnumV<ScopedEnum>);
  STATIC_REQUIRE(IsEnumV<const ScopedEnum>);
  STATIC_REQUIRE(IsEnumV<volatile ScopedEnum>);
  STATIC_REQUIRE(IsEnumV<const volatile ScopedEnum>);
  STATIC_REQUIRE(IsEnumV<ScopedEnumU8>);
  STATIC_REQUIRE(IsEnumV<UnscopedEnum>);
  STATIC_REQUIRE(IsEnumV<const UnscopedEnum>);
  STATIC_REQUIRE(IsEnumV<UnscopedEnumFixed>);
}

TEST_CASE("IsEnum returns false for non-enumeration types", "[mystic][traits][is_enum]") {
  STATIC_REQUIRE(!IsEnumV<int>);
  STATIC_REQUIRE(!IsEnumV<const volatile int>);
  STATIC_REQUIRE(!IsEnumV<bool>);
  STATIC_REQUIRE(!IsEnumV<double>);
  STATIC_REQUIRE(!IsEnumV<void>);
  STATIC_REQUIRE(!IsEnumV<const void>);
  STATIC_REQUIRE(!IsEnumV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsEnumV<int&>);
  STATIC_REQUIRE(!IsEnumV<int&&>);
  STATIC_REQUIRE(!IsEnumV<int*>);
  STATIC_REQUIRE(!IsEnumV<Widget>);
  STATIC_REQUIRE(!IsEnumV<Incomplete>);
  STATIC_REQUIRE(!IsEnumV<ScopedEnum&>);
  STATIC_REQUIRE(!IsEnumV<UnscopedEnum*>);
  STATIC_REQUIRE(!IsEnumV<void()>);
  STATIC_REQUIRE(!IsEnumV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsEnumV<int[]>);   // NOLINT
}

TEST_CASE("IsEnumV matches IsEnum::Value", "[mystic][traits][is_enum]") {
  STATIC_REQUIRE(IsEnumV<ScopedEnum> == IsEnum<ScopedEnum>::Value);
  STATIC_REQUIRE(IsEnumV<UnscopedEnum> == IsEnum<UnscopedEnum>::Value);
  STATIC_REQUIRE(IsEnumV<int> == IsEnum<int>::Value);
}
