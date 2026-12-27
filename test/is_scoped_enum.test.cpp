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
/// @file is_scoped_enum.test.cpp
/// @brief This file contains tests for the `IsScopedEnum` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <cstdint>

import mystic.traits.is_scoped_enum;

using mystic::traits::IsScopedEnum;
using mystic::traits::IsScopedEnumV;

namespace {

struct Widget {};

struct Incomplete;

// NOLINTBEGIN
enum class ScopedDefault { A, B };
enum class ScopedU8 : std::uint8_t { A };
enum class ScopedI16 : std::int16_t { A };
enum class ScopedU64 : std::uint64_t { A };

enum UnscopedDefault { U0, U1 };
enum UnscopedFixed : int { UF0 };
enum UnscopedU32 : std::uint32_t { UU0 };
// NOLINTEND

}  // namespace

TEST_CASE("IsScopedEnum returns true for scoped enum types", "[mystic][traits][is_scoped_enum]") {
  STATIC_REQUIRE(IsScopedEnumV<ScopedDefault>);
  STATIC_REQUIRE(IsScopedEnumV<const ScopedDefault>);
  STATIC_REQUIRE(IsScopedEnumV<volatile ScopedDefault>);
  STATIC_REQUIRE(IsScopedEnumV<const volatile ScopedDefault>);
  STATIC_REQUIRE(IsScopedEnumV<ScopedU8>);
  STATIC_REQUIRE(IsScopedEnumV<ScopedI16>);
  STATIC_REQUIRE(IsScopedEnumV<ScopedU64>);
}

TEST_CASE("IsScopedEnum returns false for unscoped enums and non-enum types",
          "[mystic][traits][is_scoped_enum]") {
  STATIC_REQUIRE(!IsScopedEnumV<UnscopedDefault>);
  STATIC_REQUIRE(!IsScopedEnumV<const UnscopedDefault>);
  STATIC_REQUIRE(!IsScopedEnumV<UnscopedFixed>);
  STATIC_REQUIRE(!IsScopedEnumV<UnscopedU32>);
  STATIC_REQUIRE(!IsScopedEnumV<int>);
  STATIC_REQUIRE(!IsScopedEnumV<const volatile int>);
  STATIC_REQUIRE(!IsScopedEnumV<bool>);
  STATIC_REQUIRE(!IsScopedEnumV<double>);
  STATIC_REQUIRE(!IsScopedEnumV<void>);
  STATIC_REQUIRE(!IsScopedEnumV<const void>);
  STATIC_REQUIRE(!IsScopedEnumV<std::nullptr_t>);
  STATIC_REQUIRE(!IsScopedEnumV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsScopedEnumV<int&>);
  STATIC_REQUIRE(!IsScopedEnumV<int&&>);
  STATIC_REQUIRE(!IsScopedEnumV<int*>);
  STATIC_REQUIRE(!IsScopedEnumV<Widget>);
  STATIC_REQUIRE(!IsScopedEnumV<Incomplete>);
  STATIC_REQUIRE(!IsScopedEnumV<ScopedDefault&>);
  STATIC_REQUIRE(!IsScopedEnumV<ScopedDefault*>);
  STATIC_REQUIRE(!IsScopedEnumV<void()>);
  STATIC_REQUIRE(!IsScopedEnumV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsScopedEnumV<int[]>);   // NOLINT
}

TEST_CASE("IsScopedEnumV matches IsScopedEnum::Value", "[mystic][traits][is_scoped_enum]") {
  STATIC_REQUIRE(IsScopedEnumV<ScopedDefault> == IsScopedEnum<ScopedDefault>::Value);
  STATIC_REQUIRE(IsScopedEnumV<ScopedU8> == IsScopedEnum<ScopedU8>::Value);
  STATIC_REQUIRE(IsScopedEnumV<UnscopedDefault> == IsScopedEnum<UnscopedDefault>::Value);
  STATIC_REQUIRE(IsScopedEnumV<int> == IsScopedEnum<int>::Value);
}
