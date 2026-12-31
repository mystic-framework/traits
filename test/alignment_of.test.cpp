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
/// @file alignment_of.test.cpp
/// @brief This file contains tests for the `AlignmentOf` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.alignment_of;
import mystic.traits.integral_constant;

using mystic::traits::AlignmentOf;
using mystic::traits::AlignmentOfV;
using mystic::traits::IntegralConstant;

namespace {

struct EmptyStruct {};

struct SmallStruct {
  char a;
  short b;  // NOLINT
};

struct alignas(16) Aligned16Struct {  // NOLINT
  int x;
};

struct alignas(64) Aligned64Struct {  // NOLINT
  char data[64];                      // NOLINT
};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

}  // namespace

TEST_CASE("AlignmentOf matches alignof for fundamental and composite types",
          "[mystic][traits][alignment_of]") {
  STATIC_REQUIRE(AlignmentOf<char>::Value == alignof(char));
  STATIC_REQUIRE(AlignmentOf<bool>::Value == alignof(bool));
  STATIC_REQUIRE(AlignmentOf<short>::Value == alignof(short));  // NOLINT
  STATIC_REQUIRE(AlignmentOf<int>::Value == alignof(int));
  STATIC_REQUIRE(AlignmentOf<long>::Value == alignof(long));            // NOLINT
  STATIC_REQUIRE(AlignmentOf<long long>::Value == alignof(long long));  // NOLINT
  STATIC_REQUIRE(AlignmentOf<float>::Value == alignof(float));
  STATIC_REQUIRE(AlignmentOf<double>::Value == alignof(double));
  STATIC_REQUIRE(AlignmentOf<void*>::Value == alignof(void*));
  STATIC_REQUIRE(AlignmentOf<EmptyStruct>::Value == alignof(EmptyStruct));
  STATIC_REQUIRE(AlignmentOf<SmallStruct>::Value == alignof(SmallStruct));
  STATIC_REQUIRE(AlignmentOf<DummyEnum>::Value == alignof(DummyEnum));
}

TEST_CASE("AlignmentOf respects explicit alignment specifiers", "[mystic][traits][alignment_of]") {
  STATIC_REQUIRE(AlignmentOfV<Aligned16Struct> == 16);  // NOLINT
  STATIC_REQUIRE(AlignmentOfV<Aligned64Struct> == 64);  // NOLINT
  STATIC_REQUIRE(AlignmentOfV<Aligned16Struct> == alignof(Aligned16Struct));
  STATIC_REQUIRE(AlignmentOfV<Aligned64Struct> == alignof(Aligned64Struct));
}

TEST_CASE("AlignmentOf handles references and arrays", "[mystic][traits][alignment_of]") {
  STATIC_REQUIRE(AlignmentOfV<int&> == alignof(int&));
  STATIC_REQUIRE(AlignmentOfV<const int&> == alignof(const int&));
  STATIC_REQUIRE(AlignmentOfV<int&&> == alignof(int&&));
  STATIC_REQUIRE(AlignmentOfV<int[8]> == alignof(int[8]));  // NOLINT
  STATIC_REQUIRE(AlignmentOfV<Aligned16Struct[4]> == 16);   // NOLINT
}

TEST_CASE("AlignmentOf inherits from IntegralConstant and exposes expected types",
          "[mystic][traits][alignment_of]") {
  using Trait = AlignmentOf<int>;

  STATIC_REQUIRE(
      std::is_base_of_v<IntegralConstant<unsigned long long, alignof(int)>, Trait>);      // NOLINT
  STATIC_REQUIRE(std::is_same_v<Trait::ValueType, unsigned long long>);                   // NOLINT
  STATIC_REQUIRE(std::is_same_v<decltype(Trait::Value), const unsigned long long>);       // NOLINT
  STATIC_REQUIRE(std::is_same_v<decltype(AlignmentOfV<int>), const unsigned long long>);  // NOLINT
  STATIC_REQUIRE(AlignmentOfV<int> == Trait::Value);
}
