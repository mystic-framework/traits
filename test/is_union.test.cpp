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
/// @file is_union.test.cpp
/// @brief This file contains tests for the `IsUnion` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.is_union;

using mystic::traits::IsUnion;
using mystic::traits::IsUnionV;

namespace {

struct EmptyStruct {};
class EmptyClass {};
union UnionType {
  int i;
  double d;
};
union EmptyUnion {};
union IncompleteUnion;
struct Incomplete;

enum class ScopedEnum { A };
enum UnscopedEnum { B };

}  // namespace

TEST_CASE("IsUnion returns true for union types", "[mystic][traits][is_union]") {
  STATIC_REQUIRE(IsUnionV<UnionType>);
  STATIC_REQUIRE(IsUnionV<const UnionType>);
  STATIC_REQUIRE(IsUnionV<volatile UnionType>);
  STATIC_REQUIRE(IsUnionV<const volatile UnionType>);
  STATIC_REQUIRE(IsUnionV<EmptyUnion>);
  STATIC_REQUIRE(IsUnionV<IncompleteUnion>);
  STATIC_REQUIRE(IsUnionV<const IncompleteUnion>);
}

TEST_CASE("IsUnion returns false for non-union types", "[mystic][traits][is_union]") {
  STATIC_REQUIRE(!IsUnionV<EmptyStruct>);
  STATIC_REQUIRE(!IsUnionV<EmptyClass>);
  STATIC_REQUIRE(!IsUnionV<int>);
  STATIC_REQUIRE(!IsUnionV<const volatile int>);
  STATIC_REQUIRE(!IsUnionV<double>);
  STATIC_REQUIRE(!IsUnionV<void>);
  STATIC_REQUIRE(!IsUnionV<const void>);
  STATIC_REQUIRE(!IsUnionV<decltype(nullptr)>);
  STATIC_REQUIRE(!IsUnionV<UnionType&>);
  STATIC_REQUIRE(!IsUnionV<UnionType&&>);
  STATIC_REQUIRE(!IsUnionV<UnionType*>);
  STATIC_REQUIRE(!IsUnionV<Incomplete>);
  STATIC_REQUIRE(!IsUnionV<ScopedEnum>);
  STATIC_REQUIRE(!IsUnionV<UnscopedEnum>);
  STATIC_REQUIRE(!IsUnionV<void()>);
  STATIC_REQUIRE(!IsUnionV<int[3]>);  // NOLINT
  STATIC_REQUIRE(!IsUnionV<int[]>);   // NOLINT
}

TEST_CASE("IsUnionV matches IsUnion::Value", "[mystic][traits][is_union]") {
  STATIC_REQUIRE(IsUnionV<UnionType> == IsUnion<UnionType>::Value);
  STATIC_REQUIRE(IsUnionV<EmptyStruct> == IsUnion<EmptyStruct>::Value);
  STATIC_REQUIRE(IsUnionV<int> == IsUnion<int>::Value);
}
