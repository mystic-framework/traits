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
/// @file is_trivially_move_assignable.test.cpp
/// @brief This file contains tests for the `IsTriviallyMoveAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_move_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyMoveAssignable;
using mystic::traits::IsTriviallyMoveAssignableV;

namespace {

struct TrivialMoveAssign {
  TrivialMoveAssign() = default;
  TrivialMoveAssign(const TrivialMoveAssign&) = default;
  TrivialMoveAssign& operator=(const TrivialMoveAssign&) = default;
  TrivialMoveAssign(TrivialMoveAssign&&) = default;
  TrivialMoveAssign& operator=(TrivialMoveAssign&&) = default;
  ~TrivialMoveAssign() = default;
};

struct UserProvidedMoveAssign {
  UserProvidedMoveAssign() = default;
  UserProvidedMoveAssign(const UserProvidedMoveAssign&) = default;
  UserProvidedMoveAssign& operator=(const UserProvidedMoveAssign&) = default;
  UserProvidedMoveAssign(UserProvidedMoveAssign&&) = default;
  UserProvidedMoveAssign& operator=(UserProvidedMoveAssign&&) noexcept {  // NOLINT
    return *this;
  }
  ~UserProvidedMoveAssign() = default;
};

struct CopyOnlyAssign {
  CopyOnlyAssign() = default;
  CopyOnlyAssign(const CopyOnlyAssign&) = default;
  CopyOnlyAssign& operator=(const CopyOnlyAssign&) = default;
  CopyOnlyAssign(CopyOnlyAssign&&) = delete;
  CopyOnlyAssign& operator=(CopyOnlyAssign&&) = delete;
  ~CopyOnlyAssign() = default;
};

struct ConstMember {
  const int value;  // NOLINT
};

struct PrivateMoveAssign {
  PrivateMoveAssign() = default;
  ~PrivateMoveAssign() = default;

 private:
  PrivateMoveAssign(const PrivateMoveAssign&) = default;
  PrivateMoveAssign& operator=(const PrivateMoveAssign&) = default;
  PrivateMoveAssign(PrivateMoveAssign&&) = default;
  PrivateMoveAssign& operator=(PrivateMoveAssign&&) = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyMoveAssignable returns true for trivially move-assignable types",
          "[mystic][traits][is_trivially_move_assignable]") {
  STATIC_REQUIRE(IsTriviallyMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignable<double>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignable<int*>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignable<TrivialMoveAssign>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignable<int&>::Value);
}

TEST_CASE("IsTriviallyMoveAssignable returns false for non-trivial or non-move-assignable types",
          "[mystic][traits][is_trivially_move_assignable]") {
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<void>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<const int>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<const int&>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<CopyOnlyAssign>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<PrivateMoveAssign>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<ConstMember>::Value);
  STATIC_REQUIRE(!IsTriviallyMoveAssignable<UserProvidedMoveAssign>::Value);
}

TEST_CASE("IsTriviallyMoveAssignable inherits from BoolConstant",
          "[mystic][traits][is_trivially_move_assignable]") {
  STATIC_REQUIRE(IsTriviallyMoveAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyMoveAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyMoveAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyMoveAssignable<void>>);
}

TEST_CASE("IsTriviallyMoveAssignableV matches IsTriviallyMoveAssignable<T>::Value",
          "[mystic][traits][is_trivially_move_assignable]") {
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<int> == IsTriviallyMoveAssignable<int>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<TrivialMoveAssign> ==
                 IsTriviallyMoveAssignable<TrivialMoveAssign>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<UserProvidedMoveAssign> ==
                 IsTriviallyMoveAssignable<UserProvidedMoveAssign>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<CopyOnlyAssign> ==
                 IsTriviallyMoveAssignable<CopyOnlyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<ConstMember> ==
                 IsTriviallyMoveAssignable<ConstMember>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<void> == IsTriviallyMoveAssignable<void>::Value);
  STATIC_REQUIRE(IsTriviallyMoveAssignableV<AbstractType> ==
                 IsTriviallyMoveAssignable<AbstractType>::Value);
}
