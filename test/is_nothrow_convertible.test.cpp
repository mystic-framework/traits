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
/// @file is_nothrow_convertible.test.cpp
/// @brief This file contains tests for the `IsNothrowConvertible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

import mystic.traits.is_nothrow_convertible;

using mystic::traits::IsNothrowConvertible;
using mystic::traits::IsNothrowConvertibleV;

namespace {

struct Base {};
struct Derived : Base {};

struct ExplicitTarget {
  explicit ExplicitTarget(int x) noexcept {}
};

struct NothrowImplicitTarget {
  NothrowImplicitTarget(int x) noexcept {}  // NOLINT(google-explicit-constructor)
};

struct ThrowingImplicitTarget {
  ThrowingImplicitTarget(int x) {}  // NOLINT(google-explicit-constructor)
};

struct ThrowingConvSource {
  operator int() const { return 0; }  // NOLINT(google-explicit-constructor)
};

struct NothrowConvSource {
  operator int() const noexcept { return 0; }  // NOLINT(google-explicit-constructor)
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

void FreeFunc() noexcept;

}  // namespace

TEST_CASE("IsNothrowConvertible returns true for nothrow implicit conversions",
          "[mystic][traits][is_nothrow_convertible]") {
  STATIC_REQUIRE(IsNothrowConvertibleV<int, long>);
  STATIC_REQUIRE(IsNothrowConvertibleV<int, double>);
  STATIC_REQUIRE(IsNothrowConvertibleV<Derived*, Base*>);
  STATIC_REQUIRE(IsNothrowConvertibleV<Derived&, Base&>);
  STATIC_REQUIRE(IsNothrowConvertibleV<Derived&&, Base&&>);
  STATIC_REQUIRE(IsNothrowConvertibleV<Derived&&, const Base&>);
  STATIC_REQUIRE(IsNothrowConvertibleV<int, NothrowImplicitTarget>);
  STATIC_REQUIRE(IsNothrowConvertibleV<NothrowConvSource, int>);
  STATIC_REQUIRE(IsNothrowConvertibleV<int*, void*>);
  STATIC_REQUIRE(IsNothrowConvertibleV<std::nullptr_t, int*>);
  STATIC_REQUIRE(IsNothrowConvertibleV<int[3], int*>);  // NOLINT
  STATIC_REQUIRE(IsNothrowConvertibleV<decltype(FreeFunc), void (*)() noexcept>);
  STATIC_REQUIRE(IsNothrowConvertibleV<void, void>);
  STATIC_REQUIRE(IsNothrowConvertibleV<const void, void>);
  STATIC_REQUIRE(IsNothrowConvertibleV<void, const void>);
}

TEST_CASE("IsNothrowConvertible returns false for throwing conversions",
          "[mystic][traits][is_nothrow_convertible]") {
  STATIC_REQUIRE(!IsNothrowConvertibleV<int, ThrowingImplicitTarget>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<ThrowingConvSource, int>);
}

TEST_CASE("IsNothrowConvertible returns false for non-convertible or explicit-only conversions",
          "[mystic][traits][is_nothrow_convertible]") {
  STATIC_REQUIRE(!IsNothrowConvertibleV<Base*, Derived*>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<Base&, Derived&>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<int, ExplicitTarget>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<int*, int>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<void*, int*>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<const int&, int&>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<const int*, int*>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<int&, int&&>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<int, void>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<void, int>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<Incomplete, Incomplete>);
}

TEST_CASE("IsNothrowConvertible handles access control and ambiguity",
          "[mystic][traits][is_nothrow_convertible]") {
  STATIC_REQUIRE(!IsNothrowConvertibleV<PrivateDerived*, PrivateBase*>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<PrivateDerived&, PrivateBase&>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<DiamondDerived*, DiamondBase*>);
  STATIC_REQUIRE(!IsNothrowConvertibleV<DiamondDerived&, DiamondBase&>);
}

TEST_CASE("IsNothrowConvertibleV matches IsNothrowConvertible::Value",
          "[mystic][traits][is_nothrow_convertible]") {
  STATIC_REQUIRE(IsNothrowConvertibleV<int, double> == IsNothrowConvertible<int, double>::Value);
  STATIC_REQUIRE(IsNothrowConvertibleV<Derived*, Base*> ==
                 IsNothrowConvertible<Derived*, Base*>::Value);
  STATIC_REQUIRE(IsNothrowConvertibleV<int, ThrowingImplicitTarget> ==
                 IsNothrowConvertible<int, ThrowingImplicitTarget>::Value);
  STATIC_REQUIRE(IsNothrowConvertibleV<int, ExplicitTarget> ==
                 IsNothrowConvertible<int, ExplicitTarget>::Value);
  STATIC_REQUIRE(IsNothrowConvertibleV<void, int> == IsNothrowConvertible<void, int>::Value);
}
