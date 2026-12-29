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
/// @file is_trivially_move_constructible.test.cpp
/// @brief This file contains tests for the `IsTriviallyMoveConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_move_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyMoveConstructible;
using mystic::traits::IsTriviallyMoveConstructibleV;

namespace {

struct TrivialMove {
  TrivialMove() = default;
  TrivialMove(const TrivialMove&) = default;
  TrivialMove& operator=(const TrivialMove&) = default;
  TrivialMove(TrivialMove&&) = default;
  TrivialMove& operator=(TrivialMove&&) = default;
  ~TrivialMove() = default;
};

struct UserProvidedMove {
  UserProvidedMove() = default;
  UserProvidedMove(const UserProvidedMove&) = default;
  UserProvidedMove& operator=(const UserProvidedMove&) = default;
  UserProvidedMove(UserProvidedMove&&) noexcept {}  // NOLINT
  UserProvidedMove& operator=(UserProvidedMove&&) = default;
  ~UserProvidedMove() = default;
};

struct CopyOnly {
  CopyOnly() = default;
  CopyOnly(const CopyOnly&) = default;
  CopyOnly& operator=(const CopyOnly&) = default;
  CopyOnly(CopyOnly&&) = delete;
  CopyOnly& operator=(CopyOnly&&) = delete;
  ~CopyOnly() = default;
};

struct PrivateMove {
  PrivateMove() = default;
  ~PrivateMove() = default;

 private:
  PrivateMove(const PrivateMove&) = default;
  PrivateMove& operator=(const PrivateMove&) = default;
  PrivateMove(PrivateMove&&) = default;
  PrivateMove& operator=(PrivateMove&&) = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyMoveConstructible returns true for trivially move-constructible types",
          "[mystic][traits][is_trivially_move_constructible]") {
  STATIC_REQUIRE(IsTriviallyMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<double>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<int*>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<TrivialMove>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<int&>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<int&&>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<const int&>::Value);
}

TEST_CASE(
    "IsTriviallyMoveConstructible returns false for non-trivial or non-move-constructible types",
    "[mystic][traits][is_trivially_move_constructible]") {
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<void>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<CopyOnly>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<PrivateMove>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveConstructible<UserProvidedMove>::Value);
}

TEST_CASE("IsTriviallyMoveConstructible inherits from BoolConstant",
          "[mystic][traits][is_trivially_move_constructible]") {
  STATIC_REQUIRE(IsTriviallyMoveConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyMoveConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyMoveConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyMoveConstructible<void>>);
}

TEST_CASE("IsTriviallyMoveConstructibleV matches IsTriviallyMoveConstructible<T>::Value",
          "[mystic][traits][is_trivially_move_constructible]") {
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<int> == IsTriviallyMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<TrivialMove> ==
                 IsTriviallyMoveConstructible<TrivialMove>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<UserProvidedMove> ==
                 IsTriviallyMoveConstructible<UserProvidedMove>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<CopyOnly> ==
                 IsTriviallyMoveConstructible<CopyOnly>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<void> == IsTriviallyMoveConstructible<void>::Value);
  STATIC_REQUIRE(IsTriviallyMoveConstructibleV<AbstractType> ==
                 IsTriviallyMoveConstructible<AbstractType>::Value);
}
