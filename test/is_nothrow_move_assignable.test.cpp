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
/// @file is_nothrow_move_assignable.test.cpp
/// @brief This file contains tests for the `IsNothrowMoveAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_move_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowMoveAssignable;
using mystic::traits::IsNothrowMoveAssignableV;

namespace {

struct TrivialMovable {
  TrivialMovable() = default;
  TrivialMovable(const TrivialMovable&) = default;
  TrivialMovable& operator=(const TrivialMovable&) = default;
  TrivialMovable(TrivialMovable&&) = default;
  TrivialMovable& operator=(TrivialMovable&&) = default;
  ~TrivialMovable() = default;
};

struct NothrowMoveAssign {
  NothrowMoveAssign() noexcept = default;
  NothrowMoveAssign(const NothrowMoveAssign&) noexcept = default;
  NothrowMoveAssign& operator=(const NothrowMoveAssign&) noexcept = default;
  NothrowMoveAssign(NothrowMoveAssign&&) noexcept = default;
  NothrowMoveAssign& operator=(NothrowMoveAssign&&) noexcept = default;
  ~NothrowMoveAssign() noexcept = default;
};

struct ThrowingMoveAssign {
  ThrowingMoveAssign() noexcept = default;
  ThrowingMoveAssign(const ThrowingMoveAssign&) noexcept = default;
  ThrowingMoveAssign& operator=(const ThrowingMoveAssign&) noexcept = default;
  ThrowingMoveAssign(ThrowingMoveAssign&&) noexcept = default;
  ThrowingMoveAssign& operator=(ThrowingMoveAssign&&) noexcept(false) {  // NOLINT
    return *this;
  }
  ~ThrowingMoveAssign() = default;
};

struct DeletedMoveAssign {
  DeletedMoveAssign() = default;
  DeletedMoveAssign(const DeletedMoveAssign&) = delete;
  DeletedMoveAssign& operator=(const DeletedMoveAssign&) = delete;
  DeletedMoveAssign(DeletedMoveAssign&&) = delete;
  DeletedMoveAssign& operator=(DeletedMoveAssign&&) = delete;
  ~DeletedMoveAssign() = default;
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) noexcept = default;
  MoveOnly& operator=(MoveOnly&&) noexcept = default;
  ~MoveOnly() noexcept = default;
};

struct PrivateMoveAssign {
 private:
  PrivateMoveAssign() noexcept = default;
  PrivateMoveAssign(const PrivateMoveAssign&) noexcept = default;
  PrivateMoveAssign& operator=(const PrivateMoveAssign&) noexcept = default;
  PrivateMoveAssign(PrivateMoveAssign&&) noexcept = default;
  PrivateMoveAssign& operator=(PrivateMoveAssign&&) noexcept = default;
  ~PrivateMoveAssign() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowMoveAssignable returns true for nothrow move-assignable types",
          "[mystic][traits][is_nothrow_move_assignable]") {
  STATIC_REQUIRE(IsNothrowMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<double>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<void*>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<int&>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<int&&>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<TrivialMovable>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<NothrowMoveAssign>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignable<AbstractType>::Value);
}

TEST_CASE("IsNothrowMoveAssignable returns false for throwing or non-move-assignable types",
          "[mystic][traits][is_nothrow_move_assignable]") {
  STATIC_REQUIRE(!IsNothrowMoveAssignable<void>::Value);
  STATIC_REQUIRE(!IsNothrowMoveAssignable<const void>::Value);
  STATIC_REQUIRE(!IsNothrowMoveAssignable<void()>::Value);
  STATIC_REQUIRE(!IsNothrowMoveAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsNothrowMoveAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowMoveAssignable<PrivateMoveAssign>::Value);
  STATIC_REQUIRE(!IsNothrowMoveAssignable<DeletedMoveAssign>::Value);
  STATIC_REQUIRE(!IsNothrowMoveAssignable<ThrowingMoveAssign>::Value);
}

TEST_CASE("IsNothrowMoveAssignable inherits from BoolConstant",
          "[mystic][traits][is_nothrow_move_assignable]") {
  STATIC_REQUIRE(IsNothrowMoveAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowMoveAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowMoveAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowMoveAssignable<void>>);
}

TEST_CASE("IsNothrowMoveAssignableV matches IsNothrowMoveAssignable<T>::Value",
          "[mystic][traits][is_nothrow_move_assignable]") {
  STATIC_REQUIRE(IsNothrowMoveAssignableV<int> == IsNothrowMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<TrivialMovable> ==
                 IsNothrowMoveAssignable<TrivialMovable>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<NothrowMoveAssign> ==
                 IsNothrowMoveAssignable<NothrowMoveAssign>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<ThrowingMoveAssign> ==
                 IsNothrowMoveAssignable<ThrowingMoveAssign>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<DeletedMoveAssign> ==
                 IsNothrowMoveAssignable<DeletedMoveAssign>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<MoveOnly> == IsNothrowMoveAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<int&> == IsNothrowMoveAssignable<int&>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<void> == IsNothrowMoveAssignable<void>::Value);
  STATIC_REQUIRE(IsNothrowMoveAssignableV<AbstractType> ==
                 IsNothrowMoveAssignable<AbstractType>::Value);
}
