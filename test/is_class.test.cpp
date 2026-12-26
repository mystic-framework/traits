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
/// @file is_class.test.cpp
/// @brief This file contains tests for the `IsClass` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_class;

using mystic::traits::IsClass;
using mystic::traits::IsClassV;

namespace {

struct EmptyStruct {};
class EmptyClass {};
struct DerivedClass : EmptyClass {};
union UnionType {
  int i;
  double d;
};
struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsClass returns true for class and struct types", "[mystic][traits][is_class]") {
  STATIC_REQUIRE(IsClassV<EmptyStruct>);
  STATIC_REQUIRE(IsClassV<const EmptyStruct>);
  STATIC_REQUIRE(IsClassV<volatile EmptyStruct>);
  STATIC_REQUIRE(IsClassV<const volatile EmptyStruct>);
  STATIC_REQUIRE(IsClassV<EmptyClass>);
  STATIC_REQUIRE(IsClassV<DerivedClass>);
  STATIC_REQUIRE(IsClassV<Incomplete>);
  STATIC_REQUIRE(IsClassV<const Incomplete>);
}

TEST_CASE("IsClass returns false for non-class types", "[mystic][traits][is_class]") {
  STATIC_REQUIRE(!IsClassV<UnionType>);
  STATIC_REQUIRE(!IsClassV<const UnionType>);
  STATIC_REQUIRE(!IsClassV<int>);
  STATIC_REQUIRE(!IsClassV<const volatile int>);
  STATIC_REQUIRE(!IsClassV<double>);
  STATIC_REQUIRE(!IsClassV<void>);
  STATIC_REQUIRE(!IsClassV<const void>);
  STATIC_REQUIRE(!IsClassV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsClassV<EmptyStruct&>);
  STATIC_REQUIRE(!IsClassV<EmptyStruct&&>);
  STATIC_REQUIRE(!IsClassV<EmptyStruct*>);
  STATIC_REQUIRE(!IsClassV<ScopedEnum>);
  STATIC_REQUIRE(!IsClassV<UnscopedEnum>);
  STATIC_REQUIRE(!IsClassV<void()>);
  STATIC_REQUIRE(!IsClassV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsClassV<int[]>);   // NOLINT
}

TEST_CASE("IsClassV matches IsClass::Value", "[mystic][traits][is_class]") {
  STATIC_REQUIRE(IsClassV<EmptyStruct> == IsClass<EmptyStruct>::Value);
  STATIC_REQUIRE(IsClassV<UnionType> == IsClass<UnionType>::Value);
  STATIC_REQUIRE(IsClassV<int> == IsClass<int>::Value);
}
