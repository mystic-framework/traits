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
/// @file is_polymorphic.test.cpp
/// @brief This file contains tests for the `IsPolymorphic` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_polymorphic;

using mystic::traits::BoolConstant;
using mystic::traits::IsPolymorphic;
using mystic::traits::IsPolymorphicV;

namespace {

struct PolymorphicVirtualFn {
  virtual ~PolymorphicVirtualFn() = default;
  virtual void Foo() {}
};

struct PolymorphicVirtualDtor {
  virtual ~PolymorphicVirtualDtor() = default;
};

struct DerivedPolymorphic : PolymorphicVirtualFn {};

struct VirtualBase {};
struct DerivedVirtualBase : virtual VirtualBase {};

struct NonPolymorphic {};

struct NonPolymorphicWithMethods {
  void Foo() {}
  static int bar;  // NOLINT
};

struct AbstractPolymorphic {
  virtual ~AbstractPolymorphic() = default;
  virtual void Foo() = 0;
};

struct DerivedAbstract : AbstractPolymorphic {
  void Foo() override {}
};

union UnionType {
  int i;
  double d;
};

enum class ScopedEnum { A };  // NOLINT
enum UnscopedEnum { B };      // NOLINT

struct Incomplete;

}  // namespace

TEST_CASE("IsPolymorphic returns true for polymorphic class types",
          "[mystic][traits][is_polymorphic]") {
  STATIC_REQUIRE(IsPolymorphic<PolymorphicVirtualFn>::Value);
  STATIC_REQUIRE(IsPolymorphic<const PolymorphicVirtualFn>::Value);
  STATIC_REQUIRE(IsPolymorphic<PolymorphicVirtualDtor>::Value);
  STATIC_REQUIRE(IsPolymorphic<DerivedPolymorphic>::Value);
  STATIC_REQUIRE(IsPolymorphic<AbstractPolymorphic>::Value);
  STATIC_REQUIRE(IsPolymorphic<DerivedAbstract>::Value);
}

TEST_CASE("IsPolymorphic returns false for non-polymorphic or non-class types",
          "[mystic][traits][is_polymorphic]") {
  STATIC_REQUIRE(!IsPolymorphic<int>::Value);
  STATIC_REQUIRE(!IsPolymorphic<double>::Value);
  STATIC_REQUIRE(!IsPolymorphic<int*>::Value);
  STATIC_REQUIRE(!IsPolymorphic<int&>::Value);
  STATIC_REQUIRE(!IsPolymorphic<int&&>::Value);
  STATIC_REQUIRE(!IsPolymorphic<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsPolymorphic<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsPolymorphic<void>::Value);
  STATIC_REQUIRE(!IsPolymorphic<const void>::Value);
  STATIC_REQUIRE(!IsPolymorphic<void()>::Value);
  STATIC_REQUIRE(!IsPolymorphic<NonPolymorphic>::Value);
  STATIC_REQUIRE(!IsPolymorphic<NonPolymorphicWithMethods>::Value);
  STATIC_REQUIRE(!IsPolymorphic<DerivedVirtualBase>::Value);
  STATIC_REQUIRE(!IsPolymorphic<UnionType>::Value);
  STATIC_REQUIRE(!IsPolymorphic<ScopedEnum>::Value);
  STATIC_REQUIRE(!IsPolymorphic<UnscopedEnum>::Value);
}

TEST_CASE("IsPolymorphic inherits from BoolConstant", "[mystic][traits][is_polymorphic]") {
  STATIC_REQUIRE(IsPolymorphic<PolymorphicVirtualFn>::Type::Value == true);
  STATIC_REQUIRE(IsPolymorphic<NonPolymorphic>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsPolymorphic<PolymorphicVirtualFn>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsPolymorphic<NonPolymorphic>>);
}

TEST_CASE("IsPolymorphicV matches IsPolymorphic<T>::Value", "[mystic][traits][is_polymorphic]") {
  STATIC_REQUIRE(IsPolymorphicV<PolymorphicVirtualFn> ==
                 IsPolymorphic<PolymorphicVirtualFn>::Value);
  STATIC_REQUIRE(IsPolymorphicV<PolymorphicVirtualDtor> ==
                 IsPolymorphic<PolymorphicVirtualDtor>::Value);
  STATIC_REQUIRE(IsPolymorphicV<DerivedPolymorphic> == IsPolymorphic<DerivedPolymorphic>::Value);
  STATIC_REQUIRE(IsPolymorphicV<AbstractPolymorphic> == IsPolymorphic<AbstractPolymorphic>::Value);
  STATIC_REQUIRE(IsPolymorphicV<NonPolymorphic> == IsPolymorphic<NonPolymorphic>::Value);
  STATIC_REQUIRE(IsPolymorphicV<DerivedVirtualBase> == IsPolymorphic<DerivedVirtualBase>::Value);
  STATIC_REQUIRE(IsPolymorphicV<int> == IsPolymorphic<int>::Value);
  STATIC_REQUIRE(IsPolymorphicV<void> == IsPolymorphic<void>::Value);
}
