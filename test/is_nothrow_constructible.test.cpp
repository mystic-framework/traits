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
/// @file is_nothrow_constructible.test.cpp
/// @brief This file contains tests for the `IsNothrowConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowConstructible;
using mystic::traits::IsNothrowConstructibleV;

namespace {

struct TrivialDefault {
  TrivialDefault() = default;
  TrivialDefault(const TrivialDefault&) = default;
  TrivialDefault& operator=(const TrivialDefault&) = default;
  TrivialDefault(TrivialDefault&&) = default;
  TrivialDefault& operator=(TrivialDefault&&) = default;
  ~TrivialDefault() = default;
};

struct NothrowWithArgs {
  NothrowWithArgs() noexcept = default;
  NothrowWithArgs(const NothrowWithArgs&) noexcept = default;
  NothrowWithArgs& operator=(const NothrowWithArgs&) noexcept = default;
  NothrowWithArgs(NothrowWithArgs&&) noexcept = default;
  NothrowWithArgs& operator=(NothrowWithArgs&&) noexcept = default;
  ~NothrowWithArgs() noexcept = default;

  explicit NothrowWithArgs(int /*i*/) noexcept {}
  NothrowWithArgs(int /*i*/, double /*d*/) noexcept {}
};

struct ThrowingDefault {
  ThrowingDefault() noexcept(false) {}  // NOLINT
  ThrowingDefault(const ThrowingDefault&) = default;
  ThrowingDefault& operator=(const ThrowingDefault&) = default;
  ThrowingDefault(ThrowingDefault&&) = default;
  ThrowingDefault& operator=(ThrowingDefault&&) = default;
  ~ThrowingDefault() = default;
};

struct ThrowingArgs {
  ThrowingArgs() noexcept = default;
  ThrowingArgs(const ThrowingArgs&) = default;
  ThrowingArgs& operator=(const ThrowingArgs&) = default;
  ThrowingArgs(ThrowingArgs&&) = default;
  ThrowingArgs& operator=(ThrowingArgs&&) = default;
  ~ThrowingArgs() = default;

  explicit ThrowingArgs(int /*i*/) noexcept(false) {}  // NOLINT
};

struct NonDefaultConstructible {
  NonDefaultConstructible() = delete;
  NonDefaultConstructible(const NonDefaultConstructible&) = default;
  NonDefaultConstructible& operator=(const NonDefaultConstructible&) = default;
  NonDefaultConstructible(NonDefaultConstructible&&) = default;
  NonDefaultConstructible& operator=(NonDefaultConstructible&&) = default;
  ~NonDefaultConstructible() = default;

  explicit NonDefaultConstructible(int /*i*/) noexcept {}
};

struct PrivateCtor {
 private:
  PrivateCtor() noexcept = default;
  PrivateCtor(const PrivateCtor&) noexcept = default;
  PrivateCtor& operator=(const PrivateCtor&) noexcept = default;
  PrivateCtor(PrivateCtor&&) noexcept = default;
  PrivateCtor& operator=(PrivateCtor&&) noexcept = default;
  ~PrivateCtor() noexcept = default;
};

struct FromRef {
  FromRef() = delete;
  FromRef(const FromRef&) = delete;
  FromRef& operator=(const FromRef&) = delete;
  FromRef(FromRef&&) = delete;
  FromRef& operator=(FromRef&&) = delete;
  ~FromRef() = default;

  explicit FromRef(int& /*i*/) noexcept {}
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowConstructible returns true for nothrow-constructible types",
          "[mystic][traits][is_nothrow_constructible]") {
  STATIC_REQUIRE(IsNothrowConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<int, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<double, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<TrivialDefault, const TrivialDefault&>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<TrivialDefault, TrivialDefault&&>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<NothrowWithArgs>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<NothrowWithArgs, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<NothrowWithArgs, int, double>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<NonDefaultConstructible, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<FromRef, int&>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<int&, int&>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<int&&, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<const int&, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsNothrowConstructible returns false for throwing or non-constructible types",
          "[mystic][traits][is_nothrow_constructible]") {
  STATIC_REQUIRE(!IsNothrowConstructible<void>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<const void>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<void()>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<PrivateCtor>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<ThrowingDefault>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<ThrowingArgs, int>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<FromRef, int>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<FromRef, const int&>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<int&>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<int&, const int&>::Value);
  STATIC_REQUIRE(!IsNothrowConstructible<int&&, int&>::Value);
}

TEST_CASE("IsNothrowConstructible inherits from BoolConstant",
          "[mystic][traits][is_nothrow_constructible]") {
  STATIC_REQUIRE(IsNothrowConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowConstructible<void>>);
}

TEST_CASE("IsNothrowConstructibleV matches IsNothrowConstructible<T, Args...>::Value",
          "[mystic][traits][is_nothrow_constructible]") {
  STATIC_REQUIRE(IsNothrowConstructibleV<int> == IsNothrowConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowConstructibleV<NothrowWithArgs, int, double> ==
                 IsNothrowConstructible<NothrowWithArgs, int, double>::Value);
  STATIC_REQUIRE(IsNothrowConstructibleV<ThrowingDefault> ==
                 IsNothrowConstructible<ThrowingDefault>::Value);
  STATIC_REQUIRE(IsNothrowConstructibleV<NonDefaultConstructible, int> ==
                 IsNothrowConstructible<NonDefaultConstructible, int>::Value);
  STATIC_REQUIRE(IsNothrowConstructibleV<void> == IsNothrowConstructible<void>::Value);
  STATIC_REQUIRE(IsNothrowConstructibleV<AbstractType> ==
                 IsNothrowConstructible<AbstractType>::Value);
}
