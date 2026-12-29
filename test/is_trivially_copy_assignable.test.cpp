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
/// @file is_trivially_copy_assignable.test.cpp
/// @brief This file contains tests for the `IsTriviallyCopyAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_copy_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyCopyAssignable;
using mystic::traits::IsTriviallyCopyAssignableV;

namespace {

struct TrivialCopyAssign {
  TrivialCopyAssign() = default;
  TrivialCopyAssign(const TrivialCopyAssign&) = default;
  TrivialCopyAssign& operator=(const TrivialCopyAssign&) = default;
  TrivialCopyAssign(TrivialCopyAssign&&) = default;
  TrivialCopyAssign& operator=(TrivialCopyAssign&&) = default;
  ~TrivialCopyAssign() = default;
};

struct UserProvidedCopyAssign {
  UserProvidedCopyAssign() = default;
  UserProvidedCopyAssign(const UserProvidedCopyAssign&) = default;
  UserProvidedCopyAssign& operator=(const UserProvidedCopyAssign&) { return *this; }  // NOLINT
  UserProvidedCopyAssign(UserProvidedCopyAssign&&) = default;
  UserProvidedCopyAssign& operator=(UserProvidedCopyAssign&&) = default;
  ~UserProvidedCopyAssign() = default;
};

struct MoveOnlyAssign {
  MoveOnlyAssign() = default;
  MoveOnlyAssign(const MoveOnlyAssign&) = delete;
  MoveOnlyAssign& operator=(const MoveOnlyAssign&) = delete;
  MoveOnlyAssign(MoveOnlyAssign&&) = default;
  MoveOnlyAssign& operator=(MoveOnlyAssign&&) = default;
  ~MoveOnlyAssign() = default;
};

struct ConstMember {
  const int value;  // NOLINT
};

struct PrivateCopyAssign {
  PrivateCopyAssign() = default;
  ~PrivateCopyAssign() = default;

 private:
  PrivateCopyAssign(const PrivateCopyAssign&) = default;
  PrivateCopyAssign& operator=(const PrivateCopyAssign&) = default;
  PrivateCopyAssign(PrivateCopyAssign&&) = default;
  PrivateCopyAssign& operator=(PrivateCopyAssign&&) = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyCopyAssignable returns true for trivially copy-assignable types",
          "[mystic][traits][is_trivially_copy_assignable]") {
  STATIC_REQUIRE(IsTriviallyCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignable<double>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignable<int*>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignable<TrivialCopyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignable<int&>::Value);
}

TEST_CASE("IsTriviallyCopyAssignable returns false for non-trivial or non-copy-assignable types",
          "[mystic][traits][is_trivially_copy_assignable]") {
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<const int>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<const int&>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<PrivateCopyAssign>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<MoveOnlyAssign>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<ConstMember>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyAssignable<UserProvidedCopyAssign>::Value);
}

TEST_CASE("IsTriviallyCopyAssignable inherits from BoolConstant",
          "[mystic][traits][is_trivially_copy_assignable]") {
  STATIC_REQUIRE(IsTriviallyCopyAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyCopyAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyCopyAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyCopyAssignable<void>>);
}

TEST_CASE("IsTriviallyCopyAssignableV matches IsTriviallyCopyAssignable<T>::Value",
          "[mystic][traits][is_trivially_copy_assignable]") {
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<int> == IsTriviallyCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<TrivialCopyAssign> ==
                 IsTriviallyCopyAssignable<TrivialCopyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<UserProvidedCopyAssign> ==
                 IsTriviallyCopyAssignable<UserProvidedCopyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<MoveOnlyAssign> ==
                 IsTriviallyCopyAssignable<MoveOnlyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<ConstMember> ==
                 IsTriviallyCopyAssignable<ConstMember>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<void> == IsTriviallyCopyAssignable<void>::Value);
  STATIC_REQUIRE(IsTriviallyCopyAssignableV<AbstractType> ==
                 IsTriviallyCopyAssignable<AbstractType>::Value);
}
