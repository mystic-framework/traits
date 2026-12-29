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
/// @file is_nothrow_move_constructible.test.cpp
/// @brief This file contains tests for the `IsNothrowMoveConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_move_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowMoveConstructible;
using mystic::traits::IsNothrowMoveConstructibleV;

namespace {

struct TrivialMovable {
  TrivialMovable() = default;
  TrivialMovable(const TrivialMovable&) = default;
  TrivialMovable& operator=(const TrivialMovable&) = default;
  TrivialMovable(TrivialMovable&&) = default;
  TrivialMovable& operator=(TrivialMovable&&) = default;
  ~TrivialMovable() = default;
};

struct NothrowMove {
  NothrowMove() noexcept = default;
  NothrowMove(const NothrowMove&) noexcept = default;
  NothrowMove& operator=(const NothrowMove&) noexcept = default;
  NothrowMove(NothrowMove&&) noexcept = default;
  NothrowMove& operator=(NothrowMove&&) noexcept = default;
  ~NothrowMove() noexcept = default;
};

struct ThrowingMove {
  ThrowingMove() noexcept = default;
  ThrowingMove(const ThrowingMove&) = default;
  ThrowingMove& operator=(const ThrowingMove&) = default;
  ThrowingMove(ThrowingMove&&) noexcept(false) {}  // NOLINT
  ThrowingMove& operator=(ThrowingMove&&) = default;
  ~ThrowingMove() = default;
};

struct ThrowingDtorMove {
  ThrowingDtorMove() noexcept = default;
  ThrowingDtorMove(const ThrowingDtorMove&) = default;
  ThrowingDtorMove& operator=(const ThrowingDtorMove&) = default;
  ThrowingDtorMove(ThrowingDtorMove&&) = default;
  ThrowingDtorMove& operator=(ThrowingDtorMove&&) = default;
  ~ThrowingDtorMove() noexcept(false) {}  // NOLINT
};

struct DeletedMove {
  DeletedMove() = default;
  DeletedMove(const DeletedMove&) = delete;
  DeletedMove& operator=(const DeletedMove&) = delete;
  DeletedMove(DeletedMove&&) = delete;
  DeletedMove& operator=(DeletedMove&&) = delete;
  ~DeletedMove() = default;
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) noexcept = default;
  MoveOnly& operator=(MoveOnly&&) noexcept = default;
  ~MoveOnly() noexcept = default;
};

struct PrivateMove {
 private:
  PrivateMove() noexcept = default;
  PrivateMove(const PrivateMove&) noexcept = default;
  PrivateMove& operator=(const PrivateMove&) noexcept = default;
  PrivateMove(PrivateMove&&) noexcept = default;
  PrivateMove& operator=(PrivateMove&&) noexcept = default;
  ~PrivateMove() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowMoveConstructible returns true for nothrow move-constructible types",
          "[mystic][traits][is_nothrow_move_constructible]") {
  STATIC_REQUIRE(IsNothrowMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<double>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<void*>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<const int&>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<int&&>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<TrivialMovable>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<NothrowMove>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructible<MoveOnly>::Value);
}

TEST_CASE("IsNothrowMoveConstructible returns false for throwing or non-movable types",
          "[mystic][traits][is_nothrow_move_constructible]") {
  STATIC_REQUIRE(!IsNothrowMoveConstructible<void>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<const void>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<void()>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsNothrowMoveConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowMoveConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<PrivateMove>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<DeletedMove>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<ThrowingMove>::Value);
  STATIC_REQUIRE(!IsNothrowMoveConstructible<ThrowingDtorMove>::Value);
}

TEST_CASE("IsNothrowMoveConstructible inherits from BoolConstant",
          "[mystic][traits][is_nothrow_move_constructible]") {
  STATIC_REQUIRE(IsNothrowMoveConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowMoveConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowMoveConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowMoveConstructible<void>>);
}

TEST_CASE("IsNothrowMoveConstructibleV matches IsNothrowMoveConstructible<T>::Value",
          "[mystic][traits][is_nothrow_move_constructible]") {
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<int> == IsNothrowMoveConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<TrivialMovable> ==
                 IsNothrowMoveConstructible<TrivialMovable>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<NothrowMove> ==
                 IsNothrowMoveConstructible<NothrowMove>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<MoveOnly> ==
                 IsNothrowMoveConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<ThrowingMove> ==
                 IsNothrowMoveConstructible<ThrowingMove>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<DeletedMove> ==
                 IsNothrowMoveConstructible<DeletedMove>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<int&> == IsNothrowMoveConstructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<void> == IsNothrowMoveConstructible<void>::Value);
  STATIC_REQUIRE(IsNothrowMoveConstructibleV<AbstractType> ==
                 IsNothrowMoveConstructible<AbstractType>::Value);
}
