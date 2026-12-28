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
/// @file is_move_assignable.test.cpp
/// @brief This file contains tests for the `IsMoveAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_move_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsMoveAssignable;
using mystic::traits::IsMoveAssignableV;

namespace {

struct TrivialMovable {};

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
  MoveOnly(MoveOnly&&) = default;
  MoveOnly& operator=(MoveOnly&&) = default;
  ~MoveOnly() = default;
};

struct MoveFromNonConstRef {
  MoveFromNonConstRef() = default;
  MoveFromNonConstRef(const MoveFromNonConstRef&) = default;
  MoveFromNonConstRef& operator=(const MoveFromNonConstRef&) = default;
  MoveFromNonConstRef(MoveFromNonConstRef&&) = default;
  MoveFromNonConstRef& operator=(MoveFromNonConstRef&&) = default;
  ~MoveFromNonConstRef() = default;
};

struct PrivateMoveAssign {
 private:
  PrivateMoveAssign() = default;
  PrivateMoveAssign(const PrivateMoveAssign&) = default;
  PrivateMoveAssign& operator=(const PrivateMoveAssign&) = default;
  PrivateMoveAssign(PrivateMoveAssign&&) = default;
  PrivateMoveAssign& operator=(PrivateMoveAssign&&) = default;
  ~PrivateMoveAssign() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsMoveAssignable returns true for move-assignable types",
          "[mystic][traits][is_move_assignable]") {
  STATIC_REQUIRE(IsMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsMoveAssignable<double>::Value);
  STATIC_REQUIRE(IsMoveAssignable<void*>::Value);
  STATIC_REQUIRE(IsMoveAssignable<int&>::Value);
  STATIC_REQUIRE(IsMoveAssignable<int&&>::Value);
  STATIC_REQUIRE(IsMoveAssignable<TrivialMovable>::Value);
  STATIC_REQUIRE(IsMoveAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsMoveAssignable<MoveFromNonConstRef>::Value);
  STATIC_REQUIRE(IsMoveAssignable<AbstractType>::Value);
}

TEST_CASE("IsMoveAssignable returns false for non-move-assignable types",
          "[mystic][traits][is_move_assignable]") {
  STATIC_REQUIRE(!IsMoveAssignable<void>::Value);
  STATIC_REQUIRE(!IsMoveAssignable<const void>::Value);
  STATIC_REQUIRE(!IsMoveAssignable<void()>::Value);
  STATIC_REQUIRE(!IsMoveAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsMoveAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsMoveAssignable<PrivateMoveAssign>::Value);
  STATIC_REQUIRE(!IsMoveAssignable<DeletedMoveAssign>::Value);
  STATIC_REQUIRE(!IsMoveAssignable<const int&>::Value);
}

TEST_CASE("IsMoveAssignable inherits from BoolConstant", "[mystic][traits][is_move_assignable]") {
  STATIC_REQUIRE(IsMoveAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsMoveAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsMoveAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsMoveAssignable<void>>);
}

TEST_CASE("IsMoveAssignableV matches IsMoveAssignable<T>::Value",
          "[mystic][traits][is_move_assignable]") {
  STATIC_REQUIRE(IsMoveAssignableV<int> == IsMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<TrivialMovable> == IsMoveAssignable<TrivialMovable>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<MoveOnly> == IsMoveAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<DeletedMoveAssign> ==
                 IsMoveAssignable<DeletedMoveAssign>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<int&> == IsMoveAssignable<int&>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<void> == IsMoveAssignable<void>::Value);
  STATIC_REQUIRE(IsMoveAssignableV<AbstractType> == IsMoveAssignable<AbstractType>::Value);
}
