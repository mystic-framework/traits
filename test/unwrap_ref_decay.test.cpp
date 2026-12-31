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
/// @file unwrap_ref_decay.test.cpp
/// @brief This file contains tests for the `UnwrapRefDecay` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.unwrap_ref_decay;

using mystic::traits::UnwrapRefDecay;
using mystic::traits::UnwrapRefDecayT;

namespace {

struct DummyStruct {
  int value;
};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

}  // namespace

TEST_CASE("UnwrapRefDecay decays non-wrapped types", "[mystic][traits][unwrap_ref_decay]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<double>::Type, double>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<bool>::Type, bool>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<void>::Type, void>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<DummyStruct>::Type, DummyStruct>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecay<DummyEnum>::Type, DummyEnum>);
}

TEST_CASE("UnwrapRefDecay strips cv-qualifiers and references",
          "[mystic][traits][unwrap_ref_decay]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const int>, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<volatile int>, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const volatile int>, int>);

  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int&>, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const int&>, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int&&>, int>);

  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const DummyStruct&>, DummyStruct>);
}

TEST_CASE("UnwrapRefDecay decays arrays and functions", "[mystic][traits][unwrap_ref_decay]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int[4]>, int*>);              // NOLINT
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const int[4]>, const int*>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int (&)[4]>, int*>);          // NOLINT

  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int(char)>, int (*)(char)>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int (&)(char)>, int (*)(char)>);
}

TEST_CASE("UnwrapRefDecay preserves pointers and top-level pointer qualifiers",
          "[mystic][traits][unwrap_ref_decay]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const int*>, const int*>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int* const>, int*>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int* const&>, int*>);
}

TEST_CASE("UnwrapRefDecayT matches UnwrapRefDecay::Type", "[mystic][traits][unwrap_ref_decay]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int>, typename UnwrapRefDecay<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<const DummyStruct&>,
                                typename UnwrapRefDecay<const DummyStruct&>::Type>);
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<int[4]>,                  // NOLINT
                                typename UnwrapRefDecay<int[4]>::Type>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<UnwrapRefDecayT<void>, typename UnwrapRefDecay<void>::Type>);
}
