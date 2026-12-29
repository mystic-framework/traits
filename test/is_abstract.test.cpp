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
/// @file is_abstract.test.cpp
/// @brief This file contains tests for the `IsAbstract` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_abstract;

using mystic::traits::BoolConstant;
using mystic::traits::IsAbstract;
using mystic::traits::IsAbstractV;

namespace {

struct AbstractPureVirtual {
  virtual ~AbstractPureVirtual() = default;
  virtual void Foo() = 0;
};

struct DerivedStillAbstract : AbstractPureVirtual {};

struct DerivedConcrete : AbstractPureVirtual {
  void Foo() override {}
};

struct PolymorphicNonAbstract {
  virtual ~PolymorphicNonAbstract() = default;
  virtual void Foo() {}
};

struct ConcreteStruct {
  int x;
};

union UnionType {
  int i;
  double d;
};

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

struct Incomplete;

}  // namespace

TEST_CASE("IsAbstract returns true for abstract class types", "[mystic][traits][is_abstract]") {
  STATIC_REQUIRE(IsAbstract<AbstractPureVirtual>::Value);
  STATIC_REQUIRE(IsAbstract<const AbstractPureVirtual>::Value);
  STATIC_REQUIRE(IsAbstract<DerivedStillAbstract>::Value);
}

TEST_CASE("IsAbstract returns false for non-abstract or non-class types",
          "[mystic][traits][is_abstract]") {
  STATIC_REQUIRE(!IsAbstract<DerivedConcrete>::Value);
  STATIC_REQUIRE(!IsAbstract<PolymorphicNonAbstract>::Value);
  STATIC_REQUIRE(!IsAbstract<ConcreteStruct>::Value);
  STATIC_REQUIRE(!IsAbstract<int>::Value);
  STATIC_REQUIRE(!IsAbstract<double>::Value);
  STATIC_REQUIRE(!IsAbstract<int*>::Value);
  STATIC_REQUIRE(!IsAbstract<int&>::Value);
  STATIC_REQUIRE(!IsAbstract<int&&>::Value);
  STATIC_REQUIRE(!IsAbstract<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsAbstract<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsAbstract<void>::Value);
  STATIC_REQUIRE(!IsAbstract<const void>::Value);
  STATIC_REQUIRE(!IsAbstract<void()>::Value);
  STATIC_REQUIRE(!IsAbstract<UnionType>::Value);
  STATIC_REQUIRE(!IsAbstract<ScopedEnum>::Value);
  STATIC_REQUIRE(!IsAbstract<UnscopedEnum>::Value);
}

TEST_CASE("IsAbstract inherits from BoolConstant", "[mystic][traits][is_abstract]") {
  STATIC_REQUIRE(IsAbstract<AbstractPureVirtual>::Type::Value == true);
  STATIC_REQUIRE(IsAbstract<ConcreteStruct>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsAbstract<AbstractPureVirtual>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsAbstract<ConcreteStruct>>);
}

TEST_CASE("IsAbstractV matches IsAbstract<T>::Value", "[mystic][traits][is_abstract]") {
  STATIC_REQUIRE(IsAbstractV<AbstractPureVirtual> == IsAbstract<AbstractPureVirtual>::Value);
  STATIC_REQUIRE(IsAbstractV<DerivedStillAbstract> == IsAbstract<DerivedStillAbstract>::Value);
  STATIC_REQUIRE(IsAbstractV<DerivedConcrete> == IsAbstract<DerivedConcrete>::Value);
  STATIC_REQUIRE(IsAbstractV<PolymorphicNonAbstract> == IsAbstract<PolymorphicNonAbstract>::Value);
  STATIC_REQUIRE(IsAbstractV<ConcreteStruct> == IsAbstract<ConcreteStruct>::Value);
  STATIC_REQUIRE(IsAbstractV<int> == IsAbstract<int>::Value);
  STATIC_REQUIRE(IsAbstractV<void> == IsAbstract<void>::Value);
}
