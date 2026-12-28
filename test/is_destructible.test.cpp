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
/// @file is_destructible.test.cpp
/// @brief This file contains tests for the `IsDestructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_destructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsDestructible;
using mystic::traits::IsDestructibleV;

namespace {

struct TrivialDestructible {};

struct UserProvidedDtor {
  UserProvidedDtor() = default;
  UserProvidedDtor(const UserProvidedDtor&) = default;
  UserProvidedDtor& operator=(const UserProvidedDtor&) = default;
  UserProvidedDtor(UserProvidedDtor&&) = default;
  UserProvidedDtor& operator=(UserProvidedDtor&&) = default;
  ~UserProvidedDtor() {}  // NOLINT
};

struct DeletedDtor {
  DeletedDtor() = default;
  DeletedDtor(const DeletedDtor&) = default;
  DeletedDtor& operator=(const DeletedDtor&) = default;
  DeletedDtor(DeletedDtor&&) = default;
  DeletedDtor& operator=(DeletedDtor&&) = default;
  ~DeletedDtor() = delete;
};

struct PrivateDtor {
 private:
  ~PrivateDtor() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct AbstractWithDeletedDtor {
  virtual ~AbstractWithDeletedDtor() = delete;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsDestructible returns true for destructible types",
          "[mystic][traits][is_destructible]") {
  STATIC_REQUIRE(IsDestructible<int>::Value);
  STATIC_REQUIRE(IsDestructible<const int>::Value);
  STATIC_REQUIRE(IsDestructible<double>::Value);
  STATIC_REQUIRE(IsDestructible<void*>::Value);
  STATIC_REQUIRE(IsDestructible<int&>::Value);
  STATIC_REQUIRE(IsDestructible<const int&>::Value);
  STATIC_REQUIRE(IsDestructible<int&&>::Value);
  STATIC_REQUIRE(IsDestructible<TrivialDestructible>::Value);
  STATIC_REQUIRE(IsDestructible<UserProvidedDtor>::Value);
  STATIC_REQUIRE(IsDestructible<AbstractType>::Value);
  STATIC_REQUIRE(IsDestructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsDestructible returns false for non-destructible types",
          "[mystic][traits][is_destructible]") {
  STATIC_REQUIRE(!IsDestructible<void>::Value);
  STATIC_REQUIRE(!IsDestructible<const void>::Value);
  STATIC_REQUIRE(!IsDestructible<void()>::Value);
  STATIC_REQUIRE(!IsDestructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsDestructible<PrivateDtor>::Value);
  STATIC_REQUIRE(!IsDestructible<DeletedDtor>::Value);
  STATIC_REQUIRE(!IsDestructible<AbstractWithDeletedDtor>::Value);
}

TEST_CASE("IsDestructible inherits from BoolConstant", "[mystic][traits][is_destructible]") {
  STATIC_REQUIRE(IsDestructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsDestructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsDestructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsDestructible<void>>);
}

TEST_CASE("IsDestructibleV matches IsDestructible<T>::Value", "[mystic][traits][is_destructible]") {
  STATIC_REQUIRE(IsDestructibleV<int> == IsDestructible<int>::Value);
  STATIC_REQUIRE(IsDestructibleV<TrivialDestructible> ==
                 IsDestructible<TrivialDestructible>::Value);
  STATIC_REQUIRE(IsDestructibleV<UserProvidedDtor> == IsDestructible<UserProvidedDtor>::Value);
  STATIC_REQUIRE(IsDestructibleV<DeletedDtor> == IsDestructible<DeletedDtor>::Value);
  STATIC_REQUIRE(IsDestructibleV<PrivateDtor> == IsDestructible<PrivateDtor>::Value);
  STATIC_REQUIRE(IsDestructibleV<int&> == IsDestructible<int&>::Value);
  STATIC_REQUIRE(IsDestructibleV<void> == IsDestructible<void>::Value);
  STATIC_REQUIRE(IsDestructibleV<AbstractType> == IsDestructible<AbstractType>::Value);
}
