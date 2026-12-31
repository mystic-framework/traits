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
/// @file has_unique_object_representations.test.cpp
/// @brief This file contains tests for the `HasUniqueObjectRepresentations` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.has_unique_object_representations;
import mystic.traits.integral_constant;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::HasUniqueObjectRepresentations;
using mystic::traits::HasUniqueObjectRepresentationsV;
using mystic::traits::TrueType;

namespace {

struct TrivialPacked {
  int a;
  int b;
};

struct WithPadding {
  char c;
  int i;
};

struct WithBitfield {
  unsigned int a : 3;  // NOLINT
  unsigned int b : 5;  // NOLINT
};

struct EmptyStruct {};

struct NonTrivialStruct {
  NonTrivialStruct() {}  // NOLINT
  int x;
};

struct PolymorphicStruct {
  virtual ~PolymorphicStruct() = default;
  int x = 0;
};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

union DummyUnion {
  int i;
  float f;
};

}  // namespace

TEST_CASE("HasUniqueObjectRepresentations returns true for unique-representation types",
          "[mystic][traits][has_unique_object_representations]") {
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<int>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<unsigned int>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<char>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<unsigned char>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<DummyEnum>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<TrivialPacked>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<const int>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<volatile int>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<const volatile TrivialPacked>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<NonTrivialStruct>);
}

TEST_CASE("HasUniqueObjectRepresentations strips extents and cv-qualifiers",
          "[mystic][traits][has_unique_object_representations]") {
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<int[4]>);                 // NOLINT
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<int[2][3]>);              // NOLINT
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<const int[4]>);           // NOLINT
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<TrivialPacked[5]>);       // NOLINT
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<const WithPadding[2]> ==  // NOLINT
                 HasUniqueObjectRepresentationsV<WithPadding>);
}

TEST_CASE("HasUniqueObjectRepresentations returns false for padded, floating, and special types",
          "[mystic][traits][has_unique_object_representations]") {
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<float>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<double>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<void>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<WithPadding>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<WithBitfield>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<EmptyStruct>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<PolymorphicStruct>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<DummyUnion>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<int&>);
  STATIC_REQUIRE_FALSE(HasUniqueObjectRepresentationsV<int&&>);
}

TEST_CASE("HasUniqueObjectRepresentations matches builtin after extent and cv removal",
          "[mystic][traits][has_unique_object_representations]") {
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<int> == __has_unique_object_representations(int));
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<const int[4]> ==  // NOLINT
                 __has_unique_object_representations(int));
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<float> ==
                 __has_unique_object_representations(float));
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<WithPadding> ==
                 __has_unique_object_representations(WithPadding));
}

TEST_CASE("HasUniqueObjectRepresentations inherits from BoolConstant and exposes expected types",
          "[mystic][traits][has_unique_object_representations]") {
  using TrueTrait = HasUniqueObjectRepresentations<int>;
  using FalseTrait = HasUniqueObjectRepresentations<float>;

  STATIC_REQUIRE(
      std::is_base_of_v<BoolConstant<__has_unique_object_representations(int)>, TrueTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(HasUniqueObjectRepresentationsV<int>), const bool>);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<int> == TrueTrait::Value);
  STATIC_REQUIRE(HasUniqueObjectRepresentationsV<float> == FalseTrait::Value);
}
