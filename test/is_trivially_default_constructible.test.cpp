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
/// @file is_trivially_default_constructible.test.cpp
/// @brief This file contains tests for the `IsTriviallyDefaultConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_default_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyDefaultConstructible;
using mystic::traits::IsTriviallyDefaultConstructibleV;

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

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyDefaultConstructible returns true for trivially default-constructible types",
          "[mystic][traits][is_trivially_default_constructible]") {
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<double>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<int*>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE(
    "IsTriviallyDefaultConstructible returns false for non-trivial or non-default-constructible "
    "types",
    "[mystic][traits][is_trivially_default_constructible]") {
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<void>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<PrivateCtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<NonTrivialDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<int&>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<int&&>::Value);
  STATIC_REQUIRE(!IsTriviallyDefaultConstructible<const int&>::Value);
}

TEST_CASE("IsTriviallyDefaultConstructible inherits from BoolConstant",
          "[mystic][traits][is_trivially_default_constructible]") {
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyDefaultConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyDefaultConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyDefaultConstructible<void>>);
}

TEST_CASE("IsTriviallyDefaultConstructibleV matches IsTriviallyDefaultConstructible<T>::Value",
          "[mystic][traits][is_trivially_default_constructible]") {
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<int> ==
                 IsTriviallyDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<TrivialDefault> ==
                 IsTriviallyDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<UserProvidedDefault> ==
                 IsTriviallyDefaultConstructible<UserProvidedDefault>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<NonTrivialDtor> ==
                 IsTriviallyDefaultConstructible<NonTrivialDtor>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<NonDefaultConstructible> ==
                 IsTriviallyDefaultConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<void> ==
                 IsTriviallyDefaultConstructible<void>::Value);
  STATIC_REQUIRE(IsTriviallyDefaultConstructibleV<AbstractType> ==
                 IsTriviallyDefaultConstructible<AbstractType>::Value);
}
