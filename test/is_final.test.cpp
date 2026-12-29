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
/// @file is_final.test.cpp
/// @brief This file contains tests for the `IsFinal` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_final;

using mystic::traits::BoolConstant;
using mystic::traits::IsFinal;
using mystic::traits::IsFinalV;

namespace {

struct FinalStruct final {
  int x;
};

class FinalClass final {
 public:
  virtual ~FinalClass() = default;
};

struct NonFinalStruct {
  int x;
};

union FinalUnion final {
  int i;
  double d;
};

union NonFinalUnion {
  int i;
  double d;
};

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

struct Incomplete;

}  // namespace

TEST_CASE("IsFinal returns true for final types", "[mystic][traits][is_final]") {
  STATIC_REQUIRE(IsFinal<FinalStruct>::Value);
  STATIC_REQUIRE(IsFinal<const FinalStruct>::Value);
  STATIC_REQUIRE(IsFinal<volatile FinalStruct>::Value);
  STATIC_REQUIRE(IsFinal<const volatile FinalStruct>::Value);
  STATIC_REQUIRE(IsFinal<FinalClass>::Value);
  STATIC_REQUIRE(IsFinal<FinalUnion>::Value);
}

TEST_CASE("IsFinal returns false for non-final types", "[mystic][traits][is_final]") {
  STATIC_REQUIRE(!IsFinal<NonFinalStruct>::Value);
  STATIC_REQUIRE(!IsFinal<NonFinalUnion>::Value);
  STATIC_REQUIRE(!IsFinal<int>::Value);
  STATIC_REQUIRE(!IsFinal<double>::Value);
  STATIC_REQUIRE(!IsFinal<int*>::Value);
  STATIC_REQUIRE(!IsFinal<int&>::Value);
  STATIC_REQUIRE(!IsFinal<int&&>::Value);
  STATIC_REQUIRE(!IsFinal<int[3]>::Value);          // NOLINT
  STATIC_REQUIRE(!IsFinal<int[]>::Value);           // NOLINT
  STATIC_REQUIRE(!IsFinal<FinalStruct[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsFinal<void>::Value);
  STATIC_REQUIRE(!IsFinal<const void>::Value);
  STATIC_REQUIRE(!IsFinal<void()>::Value);
  STATIC_REQUIRE(!IsFinal<ScopedEnum>::Value);
  STATIC_REQUIRE(!IsFinal<UnscopedEnum>::Value);
}

TEST_CASE("IsFinal inherits from BoolConstant", "[mystic][traits][is_final]") {
  STATIC_REQUIRE(IsFinal<FinalStruct>::Type::Value == true);
  STATIC_REQUIRE(IsFinal<NonFinalStruct>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsFinal<FinalStruct>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsFinal<NonFinalStruct>>);
}

TEST_CASE("IsFinalV matches IsFinal<T>::Value", "[mystic][traits][is_final]") {
  STATIC_REQUIRE(IsFinalV<FinalStruct> == IsFinal<FinalStruct>::Value);
  STATIC_REQUIRE(IsFinalV<FinalClass> == IsFinal<FinalClass>::Value);
  STATIC_REQUIRE(IsFinalV<FinalUnion> == IsFinal<FinalUnion>::Value);
  STATIC_REQUIRE(IsFinalV<NonFinalStruct> == IsFinal<NonFinalStruct>::Value);
  STATIC_REQUIRE(IsFinalV<NonFinalUnion> == IsFinal<NonFinalUnion>::Value);
  STATIC_REQUIRE(IsFinalV<int> == IsFinal<int>::Value);
  STATIC_REQUIRE(IsFinalV<void> == IsFinal<void>::Value);
}
