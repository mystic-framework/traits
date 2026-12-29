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
/// @file is_trivially_constructible.test.cpp
/// @brief This file contains tests for the `IsTriviallyConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyConstructible;
using mystic::traits::IsTriviallyConstructibleV;

namespace {

struct TrivialDefault {
  TrivialDefault() = default;
  TrivialDefault(const TrivialDefault&) = default;
  TrivialDefault& operator=(const TrivialDefault&) = default;
  TrivialDefault(TrivialDefault&&) = default;
  TrivialDefault& operator=(TrivialDefault&&) = default;
  ~TrivialDefault() = default;
};

struct UserProvidedDefault {
  UserProvidedDefault() {}  // NOLINT
  UserProvidedDefault(const UserProvidedDefault&) = default;
  UserProvidedDefault& operator=(const UserProvidedDefault&) = default;
  UserProvidedDefault(UserProvidedDefault&&) = default;
  UserProvidedDefault& operator=(UserProvidedDefault&&) = default;
  ~UserProvidedDefault() = default;
};

struct UserProvidedArgs {
  UserProvidedArgs() = default;
  UserProvidedArgs(const UserProvidedArgs&) = default;
  UserProvidedArgs& operator=(const UserProvidedArgs&) = default;
  UserProvidedArgs(UserProvidedArgs&&) = default;
  UserProvidedArgs& operator=(UserProvidedArgs&&) = default;
  ~UserProvidedArgs() = default;

  explicit UserProvidedArgs(int /*i*/) noexcept {}
  UserProvidedArgs(int /*i*/, double /*d*/) noexcept {}
};

struct NonTrivialCopy {
  NonTrivialCopy() = default;
  NonTrivialCopy(const NonTrivialCopy&) {}  // NOLINT
  NonTrivialCopy& operator=(const NonTrivialCopy&) = default;
  NonTrivialCopy(NonTrivialCopy&&) = default;
  NonTrivialCopy& operator=(NonTrivialCopy&&) = default;
  ~NonTrivialCopy() = default;
};

struct NonTrivialMove {
  NonTrivialMove() = default;
  NonTrivialMove(const NonTrivialMove&) = default;
  NonTrivialMove& operator=(const NonTrivialMove&) = default;
  NonTrivialMove(NonTrivialMove&&) noexcept {}  // NOLINT
  NonTrivialMove& operator=(NonTrivialMove&&) = default;
  ~NonTrivialMove() = default;
};

struct NonTrivialDtor {
  NonTrivialDtor() = default;
  NonTrivialDtor(const NonTrivialDtor&) = default;
  NonTrivialDtor& operator=(const NonTrivialDtor&) = default;
  NonTrivialDtor(NonTrivialDtor&&) = default;
  NonTrivialDtor& operator=(NonTrivialDtor&&) = default;
  ~NonTrivialDtor() {}  // NOLINT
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
  PrivateCtor() = default;
  PrivateCtor(const PrivateCtor&) = default;
  PrivateCtor& operator=(const PrivateCtor&) = default;
  PrivateCtor(PrivateCtor&&) = default;
  PrivateCtor& operator=(PrivateCtor&&) = default;
  ~PrivateCtor() = default;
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

TEST_CASE("IsTriviallyConstructible returns true for trivially constructible types",
          "[mystic][traits][is_trivially_constructible]") {
  STATIC_REQUIRE(IsTriviallyConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<int, int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<double, int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<TrivialDefault, const TrivialDefault&>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<TrivialDefault, TrivialDefault&&>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<NonTrivialCopy>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<NonTrivialMove>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<int&, int&>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<int&&, int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<const int&, int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyConstructible returns false for non-trivial or non-constructible types",
          "[mystic][traits][is_trivially_constructible]") {
  STATIC_REQUIRE(!IsTriviallyConstructible<void>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<PrivateCtor>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<NonTrivialDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<UserProvidedArgs, int>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<UserProvidedArgs, int, double>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<NonTrivialCopy, const NonTrivialCopy&>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<NonTrivialMove, NonTrivialMove&&>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<FromRef, int&>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<int&>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<int&, const int&>::Value);
  STATIC_REQUIRE(!IsTriviallyConstructible<int&&, int&>::Value);
}

TEST_CASE("IsTriviallyConstructible inherits from BoolConstant",
          "[mystic][traits][is_trivially_constructible]") {
  STATIC_REQUIRE(IsTriviallyConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyConstructible<void>>);
}

TEST_CASE("IsTriviallyConstructibleV matches IsTriviallyConstructible<T, Args...>::Value",
          "[mystic][traits][is_trivially_constructible]") {
  STATIC_REQUIRE(IsTriviallyConstructibleV<int> == IsTriviallyConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<TrivialDefault, const TrivialDefault&> ==
                 IsTriviallyConstructible<TrivialDefault, const TrivialDefault&>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<UserProvidedDefault> ==
                 IsTriviallyConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<UserProvidedArgs, int, double> ==
                 IsTriviallyConstructible<UserProvidedArgs, int, double>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<NonTrivialCopy, const NonTrivialCopy&> ==
                 IsTriviallyConstructible<NonTrivialCopy, const NonTrivialCopy&>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<void> == IsTriviallyConstructible<void>::Value);
  STATIC_REQUIRE(IsTriviallyConstructibleV<AbstractType> ==
                 IsTriviallyConstructible<AbstractType>::Value);
}
