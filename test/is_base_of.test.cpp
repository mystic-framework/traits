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
/// @file is_base_of.test.cpp
/// @brief This file contains tests for the `IsBaseOf` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_base_of;

using mystic::traits::BoolConstant;
using mystic::traits::IsBaseOf;
using mystic::traits::IsBaseOfV;

namespace {

struct Base {};
struct Derived : Base {};
struct MultiDerived : Derived {};

struct LeftBase {};
struct RightBase {};
struct DiamondDerived : LeftBase, RightBase {};

struct PrivateBase {};
struct PrivateDerived : private PrivateBase {};

struct ProtectedBase {};
struct ProtectedDerived : protected ProtectedBase {};

struct VirtualBase {};
struct VirtualDerived : virtual VirtualBase {};

struct Unrelated {};

struct AbstractBase {
  virtual ~AbstractBase() = default;
  virtual void Foo() = 0;
};
struct AbstractDerived : AbstractBase {
  void Foo() override {}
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

TEST_CASE("IsBaseOf returns true for base/derived pairs and same class types",
          "[mystic][traits][is_base_of]") {
  STATIC_REQUIRE(IsBaseOf<Base, Base>::Value);
  STATIC_REQUIRE(IsBaseOf<Base, Derived>::Value);
  STATIC_REQUIRE(IsBaseOf<Base, MultiDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<Derived, MultiDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<LeftBase, DiamondDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<RightBase, DiamondDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<PrivateBase, PrivateDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<ProtectedBase, ProtectedDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<VirtualBase, VirtualDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<AbstractBase, AbstractDerived>::Value);
  STATIC_REQUIRE(IsBaseOf<const Base, Derived>::Value);
  STATIC_REQUIRE(IsBaseOf<Base, const Derived>::Value);
}

TEST_CASE("IsBaseOf returns false for non-base, reversed, or non-class types",
          "[mystic][traits][is_base_of]") {
  STATIC_REQUIRE(!IsBaseOf<Derived, Base>::Value);
  STATIC_REQUIRE(!IsBaseOf<Base, Unrelated>::Value);
  STATIC_REQUIRE(!IsBaseOf<Unrelated, Base>::Value);
  STATIC_REQUIRE(!IsBaseOf<int, int>::Value);
  STATIC_REQUIRE(!IsBaseOf<int, double>::Value);
  STATIC_REQUIRE(!IsBaseOf<Base, int>::Value);
  STATIC_REQUIRE(!IsBaseOf<int, Base>::Value);
  STATIC_REQUIRE(!IsBaseOf<Base&, Derived&>::Value);
  STATIC_REQUIRE(!IsBaseOf<Base*, Derived*>::Value);
  STATIC_REQUIRE(!IsBaseOf<void, void>::Value);
  STATIC_REQUIRE(!IsBaseOf<Base, void>::Value);
  STATIC_REQUIRE(!IsBaseOf<void, Base>::Value);
  STATIC_REQUIRE(!IsBaseOf<UnionType, UnionType>::Value);
  STATIC_REQUIRE(!IsBaseOf<ScopedEnum, ScopedEnum>::Value);
  STATIC_REQUIRE(!IsBaseOf<UnscopedEnum, UnscopedEnum>::Value);
}

TEST_CASE("IsBaseOf inherits from BoolConstant", "[mystic][traits][is_base_of]") {
  STATIC_REQUIRE(IsBaseOf<Base, Derived>::Type::Value == true);
  STATIC_REQUIRE(IsBaseOf<Derived, Base>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsBaseOf<Base, Derived>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsBaseOf<Derived, Base>>);
}

TEST_CASE("IsBaseOfV matches IsBaseOf<Base, Derived>::Value", "[mystic][traits][is_base_of]") {
  STATIC_REQUIRE(IsBaseOfV<Base, Derived> == IsBaseOf<Base, Derived>::Value);
  STATIC_REQUIRE(IsBaseOfV<Base, Base> == IsBaseOf<Base, Base>::Value);
  STATIC_REQUIRE(IsBaseOfV<PrivateBase, PrivateDerived> ==
                 IsBaseOf<PrivateBase, PrivateDerived>::Value);
  STATIC_REQUIRE(IsBaseOfV<VirtualBase, VirtualDerived> ==
                 IsBaseOf<VirtualBase, VirtualDerived>::Value);
  STATIC_REQUIRE(IsBaseOfV<Derived, Base> == IsBaseOf<Derived, Base>::Value);
  STATIC_REQUIRE(IsBaseOfV<Base, Unrelated> == IsBaseOf<Base, Unrelated>::Value);
  STATIC_REQUIRE(IsBaseOfV<int, int> == IsBaseOf<int, int>::Value);
  STATIC_REQUIRE(IsBaseOfV<void, Base> == IsBaseOf<void, Base>::Value);
}
