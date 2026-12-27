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
/// @file is_convertible.test.cpp
/// @brief This file contains tests for the `IsConvertible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_convertible;

using mystic::traits::IsConvertible;
using mystic::traits::IsConvertibleV;

namespace {

struct Base {};
struct Derived : Base {};

struct ExplicitTarget {
  explicit ExplicitTarget(int x) {}
};

struct ImplicitTarget {
  ImplicitTarget(int x) {}  // NOLINT(google-explicit-constructor)
};

struct DiamondBase {
  int x = 0;
};

struct Left : DiamondBase {};
struct Right : DiamondBase {};
struct DiamondDerived : Left, Right {};  // NOLINT

struct PrivateBase {};
struct PrivateDerived : private PrivateBase {};

struct Incomplete;

void FreeFunc();

}  // namespace

TEST_CASE("IsConvertible returns true for implicit conversions",
          "[mystic][traits][is_convertible]") {
  STATIC_REQUIRE(IsConvertibleV<int, long>);
  STATIC_REQUIRE(IsConvertibleV<int, double>);
  STATIC_REQUIRE(IsConvertibleV<Derived*, Base*>);
  STATIC_REQUIRE(IsConvertibleV<Derived&, Base&>);
  STATIC_REQUIRE(IsConvertibleV<Derived&&, Base&&>);
  STATIC_REQUIRE(IsConvertibleV<Derived&&, const Base&>);
  STATIC_REQUIRE(IsConvertibleV<int, ImplicitTarget>);
  STATIC_REQUIRE(IsConvertibleV<int*, void*>);
  STATIC_REQUIRE(IsConvertibleV<std::nullptr_t, int*>);
  STATIC_REQUIRE(IsConvertibleV<int[3], int*>);  // NOLINT
  STATIC_REQUIRE(IsConvertibleV<decltype(FreeFunc), void (*)()>);
  STATIC_REQUIRE(IsConvertibleV<void, void>);
  STATIC_REQUIRE(IsConvertibleV<const void, void>);
  STATIC_REQUIRE(IsConvertibleV<void, const void>);
}

TEST_CASE("IsConvertible returns false for non-convertible or explicit-only conversions",
          "[mystic][traits][is_convertible]") {
  STATIC_REQUIRE(!IsConvertibleV<Base*, Derived*>);
  STATIC_REQUIRE(!IsConvertibleV<Base&, Derived&>);
  STATIC_REQUIRE(!IsConvertibleV<int, ExplicitTarget>);
  STATIC_REQUIRE(!IsConvertibleV<int*, int>);
  STATIC_REQUIRE(!IsConvertibleV<void*, int*>);
  STATIC_REQUIRE(!IsConvertibleV<const int&, int&>);
  STATIC_REQUIRE(!IsConvertibleV<const int*, int*>);
  STATIC_REQUIRE(!IsConvertibleV<int&, int&&>);
  STATIC_REQUIRE(!IsConvertibleV<int, void>);
  STATIC_REQUIRE(!IsConvertibleV<void, int>);
  STATIC_REQUIRE(!IsConvertibleV<Incomplete, Incomplete>);
}

TEST_CASE("IsConvertible handles access control and ambiguity",
          "[mystic][traits][is_convertible]") {
  STATIC_REQUIRE(!IsConvertibleV<PrivateDerived*, PrivateBase*>);
  STATIC_REQUIRE(!IsConvertibleV<PrivateDerived&, PrivateBase&>);
  STATIC_REQUIRE(!IsConvertibleV<DiamondDerived*, DiamondBase*>);
  STATIC_REQUIRE(!IsConvertibleV<DiamondDerived&, DiamondBase&>);
}

TEST_CASE("IsConvertibleV matches IsConvertible::Value", "[mystic][traits][is_convertible]") {
  STATIC_REQUIRE(IsConvertibleV<int, double> == IsConvertible<int, double>::Value);
  STATIC_REQUIRE(IsConvertibleV<Derived*, Base*> == IsConvertible<Derived*, Base*>::Value);
  STATIC_REQUIRE(IsConvertibleV<int, ExplicitTarget> == IsConvertible<int, ExplicitTarget>::Value);
  STATIC_REQUIRE(IsConvertibleV<void, int> == IsConvertible<void, int>::Value);
}
