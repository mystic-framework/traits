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
/// @file is_trivially_destructible.test.cpp
/// @brief This file contains tests for the `IsTriviallyDestructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_destructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyDestructible;
using mystic::traits::IsTriviallyDestructibleV;

namespace {

struct TrivialDtor {
  TrivialDtor() = default;
  TrivialDtor(const TrivialDtor&) = default;
  TrivialDtor& operator=(const TrivialDtor&) = default;
  TrivialDtor(TrivialDtor&&) = default;
  TrivialDtor& operator=(TrivialDtor&&) = default;
  ~TrivialDtor() = default;
};

struct UserProvidedDtor {
  UserProvidedDtor() = default;
  UserProvidedDtor(const UserProvidedDtor&) = default;
  UserProvidedDtor& operator=(const UserProvidedDtor&) = default;
  UserProvidedDtor(UserProvidedDtor&&) = default;
  UserProvidedDtor& operator=(UserProvidedDtor&&) = default;
  ~UserProvidedDtor() {}  // NOLINT
};

struct VirtualDtor {
  virtual ~VirtualDtor() = default;
};

struct PrivateDtor {
 private:
  ~PrivateDtor() = default;
};

struct DeletedDtor {
  DeletedDtor() = default;
  DeletedDtor(const DeletedDtor&) = default;
  DeletedDtor& operator=(const DeletedDtor&) = default;
  DeletedDtor(DeletedDtor&&) = default;
  DeletedDtor& operator=(DeletedDtor&&) = default;
  ~DeletedDtor() = delete;
};

struct HasNonTrivialMember {
  UserProvidedDtor member;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyDestructible returns true for trivially destructible types",
          "[mystic][traits][is_trivially_destructible]") {
  STATIC_REQUIRE(IsTriviallyDestructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<double>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<int*>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<int&>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<int&&>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<const int&>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<TrivialDtor>::Value);
  STATIC_REQUIRE(IsTriviallyDestructible<int[3]>::Value);          // NOLINT
  STATIC_REQUIRE(IsTriviallyDestructible<TrivialDtor[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyDestructible returns false for non-trivial or non-destructible types",
          "[mystic][traits][is_trivially_destructible]") {
  STATIC_REQUIRE(!IsTriviallyDestructible<void>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyDestructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<VirtualDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<PrivateDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<DeletedDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<UserProvidedDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<HasNonTrivialMember>::Value);
  STATIC_REQUIRE(!IsTriviallyDestructible<UserProvidedDtor[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyDestructible inherits from BoolConstant",
          "[mystic][traits][is_trivially_destructible]") {
  STATIC_REQUIRE(IsTriviallyDestructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyDestructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyDestructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyDestructible<void>>);
}

TEST_CASE("IsTriviallyDestructibleV matches IsTriviallyDestructible<T>::Value",
          "[mystic][traits][is_trivially_destructible]") {
  STATIC_REQUIRE(IsTriviallyDestructibleV<int> == IsTriviallyDestructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<TrivialDtor> ==
                 IsTriviallyDestructible<TrivialDtor>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<UserProvidedDtor> ==
                 IsTriviallyDestructible<UserProvidedDtor>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<HasNonTrivialMember> ==
                 IsTriviallyDestructible<HasNonTrivialMember>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<VirtualDtor> ==
                 IsTriviallyDestructible<VirtualDtor>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<void> == IsTriviallyDestructible<void>::Value);
  STATIC_REQUIRE(IsTriviallyDestructibleV<AbstractType> ==
                 IsTriviallyDestructible<AbstractType>::Value);
}
