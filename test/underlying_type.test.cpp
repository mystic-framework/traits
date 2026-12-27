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
/// @file underlying_type.test.cpp
/// @brief This file contains tests for the `UnderlyingType` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstdint>

import mystic.traits.underlying_type;

using mystic::traits::UnderlyingType;
using mystic::traits::UnderlyingTypeT;

namespace {

enum class ScopedDefault { A, B };
enum class ScopedU8 : std::uint8_t { A };
enum class ScopedI16 : std::int16_t { A };
enum class ScopedU64 : std::uint64_t { A };

enum UnscopedDefault { U0, U1 };
enum UnscopedFixed : int { UF0 };
enum UnscopedU32 : std::uint32_t { UU0 };

struct Widget {};

}  // namespace

TEST_CASE("UnderlyingType returns underlying types for scoped enums",
          "[mystic][traits][underlying_type]") {
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<ScopedDefault>) == sizeof(int));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<ScopedU8>) == sizeof(std::uint8_t));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<ScopedI16>) == sizeof(std::int16_t));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<ScopedU64>) == sizeof(std::uint64_t));
}

TEST_CASE("UnderlyingType returns underlying types for unscoped enums",
          "[mystic][traits][underlying_type]") {
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<UnscopedDefault>) == sizeof(int));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<UnscopedFixed>) == sizeof(int));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<UnscopedU32>) == sizeof(std::uint32_t));
}

TEST_CASE("UnderlyingTypeT matches UnderlyingType::Type", "[mystic][traits][underlying_type]") {
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<ScopedU8>) == sizeof(UnderlyingType<ScopedU8>::Type));
  STATIC_REQUIRE(sizeof(UnderlyingTypeT<UnscopedU32>) == sizeof(UnderlyingType<UnscopedU32>::Type));
}
