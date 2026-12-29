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
/// @file is_empty.test.cpp
/// @brief This file contains tests for the `IsEmpty` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_empty;

using mystic::traits::BoolConstant;
using mystic::traits::IsEmpty;
using mystic::traits::IsEmptyV;

namespace {

struct EmptyStruct {};

struct EmptyWithMethods {
  void Foo() {}
  static int bar;  // NOLINT
};

struct EmptyWithTypedef {
  using ValueType = int;
};

struct EmptyWithUserCtorDtor {
  EmptyWithUserCtorDtor() {}   // NOLINT
  ~EmptyWithUserCtorDtor() {}  // NOLINT
};

struct EmptyBase {};
struct DerivedEmpty : EmptyBase {};

struct VirtualFunction {
  virtual void Foo() {}
};

struct VirtualBase {};
struct VirtualDerived : virtual VirtualBase {};

struct NonEmptyDataMember {
  int x;
};

struct BitFieldStruct {
  int : 0;  // NOLINT
};

union EmptyUnion {};

enum class ScopedEnum { A };
enum UnscopedEnum { B };

struct Incomplete;

}  // namespace

TEST_CASE("IsEmpty returns true for empty class types", "[mystic][traits][is_empty]") {
  STATIC_REQUIRE(IsEmpty<EmptyStruct>::Value);
  STATIC_REQUIRE(IsEmpty<const EmptyStruct>::Value);
  STATIC_REQUIRE(IsEmpty<EmptyWithMethods>::Value);
  STATIC_REQUIRE(IsEmpty<EmptyWithTypedef>::Value);
  STATIC_REQUIRE(IsEmpty<EmptyWithUserCtorDtor>::Value);
  STATIC_REQUIRE(IsEmpty<DerivedEmpty>::Value);
  STATIC_REQUIRE(IsEmpty<BitFieldStruct>::Value);
}

TEST_CASE("IsEmpty returns false for non-empty or non-class types", "[mystic][traits][is_empty]") {
  STATIC_REQUIRE(!IsEmpty<int>::Value);
  STATIC_REQUIRE(!IsEmpty<double>::Value);
  STATIC_REQUIRE(!IsEmpty<int*>::Value);
  STATIC_REQUIRE(!IsEmpty<int&>::Value);
  STATIC_REQUIRE(!IsEmpty<int&&>::Value);
  STATIC_REQUIRE(!IsEmpty<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsEmpty<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsEmpty<void>::Value);
  STATIC_REQUIRE(!IsEmpty<const void>::Value);
  STATIC_REQUIRE(!IsEmpty<void()>::Value);
  STATIC_REQUIRE(!IsEmpty<VirtualFunction>::Value);
  STATIC_REQUIRE(!IsEmpty<VirtualDerived>::Value);
  STATIC_REQUIRE(!IsEmpty<NonEmptyDataMember>::Value);
  STATIC_REQUIRE(!IsEmpty<EmptyUnion>::Value);
  STATIC_REQUIRE(!IsEmpty<ScopedEnum>::Value);
  STATIC_REQUIRE(!IsEmpty<UnscopedEnum>::Value);
}

TEST_CASE("IsEmpty inherits from BoolConstant", "[mystic][traits][is_empty]") {
  STATIC_REQUIRE(IsEmpty<EmptyStruct>::Type::Value == true);
  STATIC_REQUIRE(IsEmpty<int>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsEmpty<EmptyStruct>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsEmpty<int>>);
}

TEST_CASE("IsEmptyV matches IsEmpty<T>::Value", "[mystic][traits][is_empty]") {
  STATIC_REQUIRE(IsEmptyV<EmptyStruct> == IsEmpty<EmptyStruct>::Value);
  STATIC_REQUIRE(IsEmptyV<EmptyWithMethods> == IsEmpty<EmptyWithMethods>::Value);
  STATIC_REQUIRE(IsEmptyV<DerivedEmpty> == IsEmpty<DerivedEmpty>::Value);
  STATIC_REQUIRE(IsEmptyV<VirtualFunction> == IsEmpty<VirtualFunction>::Value);
  STATIC_REQUIRE(IsEmptyV<VirtualDerived> == IsEmpty<VirtualDerived>::Value);
  STATIC_REQUIRE(IsEmptyV<NonEmptyDataMember> == IsEmpty<NonEmptyDataMember>::Value);
  STATIC_REQUIRE(IsEmptyV<EmptyUnion> == IsEmpty<EmptyUnion>::Value);
  STATIC_REQUIRE(IsEmptyV<int> == IsEmpty<int>::Value);
  STATIC_REQUIRE(IsEmptyV<void> == IsEmpty<void>::Value);
}
