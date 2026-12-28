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
/// @file is_move_constructible.test.cpp
/// @brief This file contains tests for the `IsMoveConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_move_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsMoveConstructible;
using mystic::traits::IsMoveConstructibleV;

namespace {

struct TrivialMovable {};

struct DeletedMove {
  DeletedMove() = default;
  DeletedMove(const DeletedMove&) = default;
  DeletedMove& operator=(const DeletedMove&) = default;
  DeletedMove(DeletedMove&&) = delete;
  DeletedMove& operator=(DeletedMove&&) = delete;
  ~DeletedMove() = default;
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(MoveOnly&&) = default;
  MoveOnly& operator=(MoveOnly&&) = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  ~MoveOnly() = default;
};

struct PrivateMove {
 private:
  PrivateMove() = default;
  PrivateMove(const PrivateMove&) = default;
  PrivateMove& operator=(const PrivateMove&) = default;
  PrivateMove(PrivateMove&&) = default;
  PrivateMove& operator=(PrivateMove&&) = default;
  ~PrivateMove() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsMoveConstructible returns true for move-constructible types",
          "[mystic][traits][is_move_constructible]") {
  STATIC_REQUIRE(IsMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsMoveConstructible<double>::Value);
  STATIC_REQUIRE(IsMoveConstructible<void*>::Value);
  STATIC_REQUIRE(IsMoveConstructible<int&>::Value);
  STATIC_REQUIRE(IsMoveConstructible<const int&>::Value);
  STATIC_REQUIRE(IsMoveConstructible<int&&>::Value);
  STATIC_REQUIRE(IsMoveConstructible<TrivialMovable>::Value);
  STATIC_REQUIRE(IsMoveConstructible<MoveOnly>::Value);
}

TEST_CASE("IsMoveConstructible returns false for non-move-constructible types",
          "[mystic][traits][is_move_constructible]") {
  STATIC_REQUIRE(!IsMoveConstructible<void>::Value);
  STATIC_REQUIRE(!IsMoveConstructible<const void>::Value);
  STATIC_REQUIRE(!IsMoveConstructible<void()>::Value);
  STATIC_REQUIRE(!IsMoveConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsMoveConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsMoveConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsMoveConstructible<PrivateMove>::Value);
  STATIC_REQUIRE(!IsMoveConstructible<DeletedMove>::Value);
}

TEST_CASE("IsMoveConstructible inherits from BoolConstant",
          "[mystic][traits][is_move_constructible]") {
  STATIC_REQUIRE(IsMoveConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsMoveConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsMoveConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsMoveConstructible<void>>);
}

TEST_CASE("IsMoveConstructibleV matches IsMoveConstructible<T>::Value",
          "[mystic][traits][is_move_constructible]") {
  STATIC_REQUIRE(IsMoveConstructibleV<int> == IsMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<TrivialMovable> ==
                 IsMoveConstructible<TrivialMovable>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<MoveOnly> == IsMoveConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<DeletedMove> == IsMoveConstructible<DeletedMove>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<int&> == IsMoveConstructible<int&>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<void> == IsMoveConstructible<void>::Value);
  STATIC_REQUIRE(IsMoveConstructibleV<AbstractType> == IsMoveConstructible<AbstractType>::Value);
}
