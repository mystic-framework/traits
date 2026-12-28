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
/// @file is_constructible.test.cpp
/// @brief This file contains tests for the `IsConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

import mystic.traits.integral_constant;
import mystic.traits.is_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsConstructible;
using mystic::traits::IsConstructibleV;

namespace {

struct TrivialDefault {};

struct WithArgs {
  WithArgs(int i, double d) {}
  explicit WithArgs(const char* str) {}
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

struct FromRef {
  explicit FromRef(int& i) {}
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsConstructible returns true for constructible types",
          "[mystic][traits][is_constructible]") {
  STATIC_REQUIRE(IsConstructible<int>::Value);
  STATIC_REQUIRE(IsConstructible<int, int>::Value);
  STATIC_REQUIRE(IsConstructible<double, int>::Value);
  STATIC_REQUIRE(IsConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsConstructible<TrivialDefault, const TrivialDefault&>::Value);
  STATIC_REQUIRE(IsConstructible<TrivialDefault, TrivialDefault&&>::Value);
  STATIC_REQUIRE(IsConstructible<WithArgs, int, double>::Value);
  STATIC_REQUIRE(IsConstructible<WithArgs, const char*>::Value);
  STATIC_REQUIRE(IsConstructible<NonDefaultConstructible, int>::Value);
  STATIC_REQUIRE(IsConstructible<NonCopyable>::Value);
  STATIC_REQUIRE(IsConstructible<NonCopyable, NonCopyable&&>::Value);
  STATIC_REQUIRE(IsConstructible<NonMovable>::Value);
  STATIC_REQUIRE(IsConstructible<NonMovable, const NonMovable&>::Value);
  STATIC_REQUIRE(IsConstructible<FromRef, int&>::Value);
  STATIC_REQUIRE(IsConstructible<int&>::Value == false);
  STATIC_REQUIRE(IsConstructible<int&, int&>::Value);
  STATIC_REQUIRE(IsConstructible<int&&, int>::Value);
  STATIC_REQUIRE(IsConstructible<const int&, int>::Value);
  STATIC_REQUIRE(IsConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsConstructible returns false for non-constructible types",
          "[mystic][traits][is_constructible]") {
  STATIC_REQUIRE(!IsConstructible<void>::Value);
  STATIC_REQUIRE(!IsConstructible<const void>::Value);
  STATIC_REQUIRE(!IsConstructible<void()>::Value);
  STATIC_REQUIRE(!IsConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsConstructible<PrivateCtor>::Value);
  STATIC_REQUIRE(!IsConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(!IsConstructible<NonCopyable, const NonCopyable&>::Value);
  STATIC_REQUIRE(!IsConstructible<WithArgs>::Value);
  STATIC_REQUIRE(!IsConstructible<WithArgs, int>::Value);
  STATIC_REQUIRE(!IsConstructible<FromRef, int>::Value);
  STATIC_REQUIRE(!IsConstructible<FromRef, const int&>::Value);
  STATIC_REQUIRE(!IsConstructible<int&, const int&>::Value);
  STATIC_REQUIRE(!IsConstructible<int&&, int&>::Value);
}

TEST_CASE("IsConstructible inherits from BoolConstant", "[mystic][traits][is_constructible]") {
  STATIC_REQUIRE(IsConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsConstructible<void>>);
}

TEST_CASE("IsConstructibleV matches IsConstructible<T>::Value",
          "[mystic][traits][is_constructible]") {
  STATIC_REQUIRE(IsConstructibleV<int> == IsConstructible<int>::Value);
  STATIC_REQUIRE(IsConstructibleV<TrivialDefault> == IsConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsConstructibleV<NonDefaultConstructible> ==
                 IsConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(IsConstructibleV<void> == IsConstructible<void>::Value);
  STATIC_REQUIRE(IsConstructibleV<AbstractType> == IsConstructible<AbstractType>::Value);
}
