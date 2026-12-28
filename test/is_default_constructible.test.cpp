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
/// @file is_default_constructible.test.cpp
/// @brief This file contains tests for the `IsDefaultConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_default_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsDefaultConstructible;
using mystic::traits::IsDefaultConstructibleV;

namespace {

struct TrivialDefault {};

struct ExplicitDefault {
  ExplicitDefault() = default;
};

struct UserProvidedDefault {
  UserProvidedDefault() {}  // NOLINT
};

struct WithArgs {
  explicit WithArgs(int i) {}
  WithArgs(int i, double d) {}
};

struct NonDefaultConstructible {
  NonDefaultConstructible() = delete;
  explicit NonDefaultConstructible(int i) {}
};

struct NonCopyable {
  NonCopyable() = default;
  NonCopyable(const NonCopyable&) = delete;
  NonCopyable& operator=(const NonCopyable&) = delete;
  NonCopyable(NonCopyable&&) = default;
  NonCopyable& operator=(NonCopyable&&) = default;
  ~NonCopyable() = default;
};

struct NonMovable {
  NonMovable() = default;
  NonMovable(const NonMovable&) = default;
  NonMovable& operator=(const NonMovable&) = default;
  NonMovable(NonMovable&&) = delete;
  NonMovable& operator=(NonMovable&&) = delete;
  ~NonMovable() = default;
};

struct PrivateCtor {
 private:
  PrivateCtor() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsDefaultConstructible returns true for default-constructible types",
          "[mystic][traits][is_default_constructible]") {
  STATIC_REQUIRE(IsDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<double>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<void*>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<ExplicitDefault>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<NonCopyable>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<NonMovable>::Value);
  STATIC_REQUIRE(IsDefaultConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsDefaultConstructible returns false for non-default-constructible types",
          "[mystic][traits][is_default_constructible]") {
  STATIC_REQUIRE(!IsDefaultConstructible<void>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<const void>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<void()>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsDefaultConstructible<int&>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<const int&>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<int&&>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<PrivateCtor>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<WithArgs>::Value);
  STATIC_REQUIRE(!IsDefaultConstructible<NonDefaultConstructible>::Value);
}

TEST_CASE("IsDefaultConstructible inherits from BoolConstant",
          "[mystic][traits][is_default_constructible]") {
  STATIC_REQUIRE(IsDefaultConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsDefaultConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsDefaultConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsDefaultConstructible<void>>);
}

TEST_CASE("IsDefaultConstructibleV matches IsDefaultConstructible<T>::Value",
          "[mystic][traits][is_default_constructible]") {
  STATIC_REQUIRE(IsDefaultConstructibleV<int> == IsDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<TrivialDefault> ==
                 IsDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<UserProvidedDefault> ==
                 IsDefaultConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<NonDefaultConstructible> ==
                 IsDefaultConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<int&> == IsDefaultConstructible<int&>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<void> == IsDefaultConstructible<void>::Value);
  STATIC_REQUIRE(IsDefaultConstructibleV<AbstractType> ==
                 IsDefaultConstructible<AbstractType>::Value);
}
