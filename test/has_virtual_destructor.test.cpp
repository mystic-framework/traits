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
/// @file has_virtual_destructor.test.cpp
/// @brief This file contains tests for the `HasVirtualDestructor` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.has_virtual_destructor;
import mystic.traits.integral_constant;

using mystic::traits::BoolConstant;
using mystic::traits::FalseType;
using mystic::traits::HasVirtualDestructor;
using mystic::traits::HasVirtualDestructorV;
using mystic::traits::TrueType;

namespace {

struct EmptyStruct {};

struct NonVirtualDtor {
  ~NonVirtualDtor() = default;
};

struct VirtualDtor {
  virtual ~VirtualDtor() = default;
};

struct DerivedVirtualDtor : VirtualDtor {};

struct PolymorphicNonVirtualDtor {  // NOLINT
  virtual void Foo() {}
  ~PolymorphicNonVirtualDtor() = default;
};

struct VirtualBase {
  virtual ~VirtualBase() = default;
};

struct DerivedFromVirtualBase : virtual VirtualBase {};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

union DummyUnion {
  int i;
  double d;
};

}  // namespace

TEST_CASE("HasVirtualDestructor returns false for non-virtual and non-class types",
          "[mystic][traits][has_virtual_destructor]") {
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<int>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<double>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<bool>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<void>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<int*>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<int&>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<int[4]>);  // NOLINT
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<DummyEnum>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<DummyUnion>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<EmptyStruct>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<NonVirtualDtor>);
  STATIC_REQUIRE_FALSE(HasVirtualDestructorV<PolymorphicNonVirtualDtor>);
}

TEST_CASE("HasVirtualDestructor returns true for types with virtual destructors",
          "[mystic][traits][has_virtual_destructor]") {
  STATIC_REQUIRE(HasVirtualDestructorV<VirtualDtor>);
  STATIC_REQUIRE(HasVirtualDestructorV<DerivedVirtualDtor>);
  STATIC_REQUIRE(HasVirtualDestructorV<VirtualBase>);
  STATIC_REQUIRE(HasVirtualDestructorV<DerivedFromVirtualBase>);
  STATIC_REQUIRE(HasVirtualDestructorV<const VirtualDtor>);
  STATIC_REQUIRE(HasVirtualDestructorV<volatile VirtualDtor>);
}

TEST_CASE("HasVirtualDestructor matches builtin", "[mystic][traits][has_virtual_destructor]") {
  STATIC_REQUIRE(HasVirtualDestructorV<int> == __has_virtual_destructor(int));
  STATIC_REQUIRE(HasVirtualDestructorV<NonVirtualDtor> == __has_virtual_destructor(NonVirtualDtor));
  STATIC_REQUIRE(HasVirtualDestructorV<VirtualDtor> == __has_virtual_destructor(VirtualDtor));
  STATIC_REQUIRE(HasVirtualDestructorV<DerivedVirtualDtor> ==
                 __has_virtual_destructor(DerivedVirtualDtor));
}

TEST_CASE("HasVirtualDestructor inherits from BoolConstant and exposes expected types",
          "[mystic][traits][has_virtual_destructor]") {
  using TrueTrait = HasVirtualDestructor<VirtualDtor>;
  using FalseTrait = HasVirtualDestructor<NonVirtualDtor>;

  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<__has_virtual_destructor(VirtualDtor)>, TrueTrait>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::Type, TrueType>);
  STATIC_REQUIRE(std::is_same_v<FalseTrait::Type, FalseType>);
  STATIC_REQUIRE(std::is_same_v<TrueTrait::ValueType, bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(TrueTrait::Value), const bool>);
  STATIC_REQUIRE(std::is_same_v<decltype(HasVirtualDestructorV<VirtualDtor>), const bool>);
  STATIC_REQUIRE(HasVirtualDestructorV<VirtualDtor> == TrueTrait::Value);
  STATIC_REQUIRE(HasVirtualDestructorV<NonVirtualDtor> == FalseTrait::Value);
}
