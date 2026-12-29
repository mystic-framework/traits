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
/// @file is_aggregate.test.cpp
/// @brief This file contains tests for the `IsAggregate` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_aggregate;

using mystic::traits::BoolConstant;
using mystic::traits::IsAggregate;
using mystic::traits::IsAggregateV;

namespace {

struct AggregateStruct {
  int a;
  double b;
};

struct AggregateWithDefaultMemberInit {
  int a = 1;
  double b = 1.0F;
};

struct AggregateWithBase {
  int a;
};
struct DerivedAggregate : AggregateWithBase {
  double b;
};

struct NonAggregateUserCtor {
  NonAggregateUserCtor(int /*a*/) {}  // NOLINT
};

struct NonAggregatePrivateMember {
 private:
  int a;  // NOLINT
};

struct NonAggregateVirtual {
  virtual ~NonAggregateVirtual() = default;
  virtual void Foo() {}
};

struct NonAggregateVirtualBase {
  virtual ~NonAggregateVirtualBase() = default;
};
struct DerivedFromVirtualBase : NonAggregateVirtualBase {
  int a;
};

union AggregateUnion {
  int i;
  double d;
};

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

struct Incomplete;

}  // namespace

TEST_CASE("IsAggregate returns true for aggregate types", "[mystic][traits][is_aggregate]") {
  STATIC_REQUIRE(IsAggregate<AggregateStruct>::Value);
  STATIC_REQUIRE(IsAggregate<const AggregateStruct>::Value);
  STATIC_REQUIRE(IsAggregate<AggregateWithDefaultMemberInit>::Value);
  STATIC_REQUIRE(IsAggregate<DerivedAggregate>::Value);
  STATIC_REQUIRE(IsAggregate<AggregateUnion>::Value);
  STATIC_REQUIRE(IsAggregate<int[3]>::Value);              // NOLINT
  STATIC_REQUIRE(IsAggregate<int[]>::Value);               // NOLINT
  STATIC_REQUIRE(IsAggregate<AggregateStruct[3]>::Value);  // NOLINT
}

TEST_CASE("IsAggregate returns false for non-aggregate types", "[mystic][traits][is_aggregate]") {
  STATIC_REQUIRE(!IsAggregate<NonAggregateUserCtor>::Value);
  STATIC_REQUIRE(!IsAggregate<NonAggregatePrivateMember>::Value);
  STATIC_REQUIRE(!IsAggregate<NonAggregateVirtual>::Value);
  STATIC_REQUIRE(!IsAggregate<DerivedFromVirtualBase>::Value);
  STATIC_REQUIRE(!IsAggregate<int>::Value);
  STATIC_REQUIRE(!IsAggregate<double>::Value);
  STATIC_REQUIRE(!IsAggregate<int*>::Value);
  STATIC_REQUIRE(!IsAggregate<int&>::Value);
  STATIC_REQUIRE(!IsAggregate<int&&>::Value);
  STATIC_REQUIRE(!IsAggregate<void>::Value);
  STATIC_REQUIRE(!IsAggregate<const void>::Value);
  STATIC_REQUIRE(!IsAggregate<void()>::Value);
  STATIC_REQUIRE(!IsAggregate<ScopedEnum>::Value);
  STATIC_REQUIRE(!IsAggregate<UnscopedEnum>::Value);
}

TEST_CASE("IsAggregate inherits from BoolConstant", "[mystic][traits][is_aggregate]") {
  STATIC_REQUIRE(IsAggregate<AggregateStruct>::Type::Value == true);
  STATIC_REQUIRE(IsAggregate<NonAggregateUserCtor>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsAggregate<AggregateStruct>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsAggregate<NonAggregateUserCtor>>);
}

TEST_CASE("IsAggregateV matches IsAggregate<T>::Value", "[mystic][traits][is_aggregate]") {
  STATIC_REQUIRE(IsAggregateV<AggregateStruct> == IsAggregate<AggregateStruct>::Value);
  STATIC_REQUIRE(IsAggregateV<AggregateWithDefaultMemberInit> ==
                 IsAggregate<AggregateWithDefaultMemberInit>::Value);
  STATIC_REQUIRE(IsAggregateV<DerivedAggregate> == IsAggregate<DerivedAggregate>::Value);
  STATIC_REQUIRE(IsAggregateV<AggregateUnion> == IsAggregate<AggregateUnion>::Value);
  STATIC_REQUIRE(IsAggregateV<int[3]> == IsAggregate<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(IsAggregateV<NonAggregateUserCtor> == IsAggregate<NonAggregateUserCtor>::Value);
  STATIC_REQUIRE(IsAggregateV<NonAggregatePrivateMember> ==
                 IsAggregate<NonAggregatePrivateMember>::Value);
  STATIC_REQUIRE(IsAggregateV<NonAggregateVirtual> == IsAggregate<NonAggregateVirtual>::Value);
  STATIC_REQUIRE(IsAggregateV<int> == IsAggregate<int>::Value);
  STATIC_REQUIRE(IsAggregateV<void> == IsAggregate<void>::Value);
}
