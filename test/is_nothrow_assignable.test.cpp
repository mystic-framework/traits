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
/// @file is_nothrow_assignable.test.cpp
/// @brief This file contains tests for the `IsNothrowAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowAssignable;
using mystic::traits::IsNothrowAssignableV;

namespace {

struct TrivialAssignable {
  TrivialAssignable() = default;
  TrivialAssignable(const TrivialAssignable&) = default;
  TrivialAssignable& operator=(const TrivialAssignable&) = default;
  TrivialAssignable(TrivialAssignable&&) = default;
  TrivialAssignable& operator=(TrivialAssignable&&) = default;
  ~TrivialAssignable() = default;
};

struct NothrowAssign {
  NothrowAssign() noexcept = default;
  NothrowAssign(const NothrowAssign&) noexcept = default;
  NothrowAssign& operator=(const NothrowAssign&) noexcept = default;
  NothrowAssign(NothrowAssign&&) noexcept = default;
  NothrowAssign& operator=(NothrowAssign&&) noexcept = default;
  ~NothrowAssign() noexcept = default;
};

struct ThrowingCopyAssign {
  ThrowingCopyAssign() noexcept = default;
  ThrowingCopyAssign(const ThrowingCopyAssign&) noexcept = default;
  ThrowingCopyAssign& operator=(const ThrowingCopyAssign&) noexcept(false) {  // NOLINT
    return *this;
  }
  ThrowingCopyAssign(ThrowingCopyAssign&&) noexcept = default;
  ThrowingCopyAssign& operator=(ThrowingCopyAssign&&) noexcept = default;
  ~ThrowingCopyAssign() = default;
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

struct DeletedAssign {
  DeletedAssign() = default;
  DeletedAssign(const DeletedAssign&) = delete;
  DeletedAssign& operator=(const DeletedAssign&) = delete;
  DeletedAssign(DeletedAssign&&) = delete;
  DeletedAssign& operator=(DeletedAssign&&) = delete;
  ~DeletedAssign() = default;
};

struct CopyOnlyAssign {
  CopyOnlyAssign() = default;
  CopyOnlyAssign(const CopyOnlyAssign&) = default;
  CopyOnlyAssign& operator=(const CopyOnlyAssign&) = default;
  CopyOnlyAssign(CopyOnlyAssign&&) = delete;
  CopyOnlyAssign& operator=(CopyOnlyAssign&&) = delete;
  ~CopyOnlyAssign() = default;
};

struct MoveOnlyAssign {
  MoveOnlyAssign() = default;
  MoveOnlyAssign(const MoveOnlyAssign&) = delete;
  MoveOnlyAssign& operator=(const MoveOnlyAssign&) = delete;
  MoveOnlyAssign(MoveOnlyAssign&&) = default;
  MoveOnlyAssign& operator=(MoveOnlyAssign&&) = default;
  ~MoveOnlyAssign() = default;
};

struct AssignFromNonConstRef {
  AssignFromNonConstRef() = default;
  AssignFromNonConstRef(const AssignFromNonConstRef&) = default;
  AssignFromNonConstRef& operator=(AssignFromNonConstRef&) = default;  // NOLINT
  AssignFromNonConstRef(AssignFromNonConstRef&&) = default;
  AssignFromNonConstRef& operator=(AssignFromNonConstRef&&) = default;
  ~AssignFromNonConstRef() = default;
};

struct PrivateAssign {
 private:
  PrivateAssign() noexcept = default;
  PrivateAssign(const PrivateAssign&) noexcept = default;
  PrivateAssign& operator=(const PrivateAssign&) noexcept = default;
  PrivateAssign(PrivateAssign&&) noexcept = default;
  PrivateAssign& operator=(PrivateAssign&&) noexcept = default;
  ~PrivateAssign() noexcept = default;
};

struct CustomFromInt {
  CustomFromInt() noexcept = default;
  CustomFromInt(const CustomFromInt&) noexcept = default;
  CustomFromInt& operator=(const CustomFromInt&) noexcept = default;
  CustomFromInt(CustomFromInt&&) noexcept = default;
  CustomFromInt& operator=(CustomFromInt&&) noexcept = default;
  ~CustomFromInt() noexcept = default;

  CustomFromInt& operator=(int /*i*/) noexcept { return *this; }  // NOLINT
};

struct ThrowingCustomFromInt {
  ThrowingCustomFromInt() noexcept = default;
  ThrowingCustomFromInt(const ThrowingCustomFromInt&) noexcept = default;
  ThrowingCustomFromInt& operator=(const ThrowingCustomFromInt&) noexcept = default;
  ThrowingCustomFromInt(ThrowingCustomFromInt&&) noexcept = default;
  ThrowingCustomFromInt& operator=(ThrowingCustomFromInt&&) noexcept = default;
  ~ThrowingCustomFromInt() = default;

  ThrowingCustomFromInt& operator=(int /*i*/) noexcept(false) { return *this; }  // NOLINT
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowAssignable returns true for nothrow-assignable types",
          "[mystic][traits][is_nothrow_assignable]") {
  STATIC_REQUIRE(IsNothrowAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<int&, int&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<int&, const int&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<double&, int>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<TrivialAssignable&, const TrivialAssignable&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<TrivialAssignable&, TrivialAssignable&&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<NothrowAssign&, const NothrowAssign&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<NothrowAssign&, NothrowAssign&&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<CopyOnlyAssign&, const CopyOnlyAssign&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<MoveOnlyAssign&, MoveOnlyAssign&&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<AssignFromNonConstRef&, AssignFromNonConstRef&>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<CustomFromInt&, int>::Value);
  STATIC_REQUIRE(IsNothrowAssignable<AbstractType&, AbstractType&>::Value);
}

TEST_CASE("IsNothrowAssignable returns false for throwing or non-assignable types",
          "[mystic][traits][is_nothrow_assignable]") {
  STATIC_REQUIRE(!IsNothrowAssignable<int, int>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<const int&, int>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<const int, int>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<void, void>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<int&, void>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<void(), void (*)()>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<int[3], int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowAssignable<PrivateAssign&, const PrivateAssign&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<DeletedAssign&, const DeletedAssign&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<DeletedAssign&, DeletedAssign&&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<CopyOnlyAssign&, CopyOnlyAssign&&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<MoveOnlyAssign&, const MoveOnlyAssign&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<AssignFromNonConstRef&, const AssignFromNonConstRef&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<ThrowingCopyAssign&, const ThrowingCopyAssign&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<ThrowingMoveAssign&, ThrowingMoveAssign&&>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<CustomFromInt&, const char*>::Value);
  STATIC_REQUIRE(!IsNothrowAssignable<ThrowingCustomFromInt&, int>::Value);
}

TEST_CASE("IsNothrowAssignable inherits from BoolConstant",
          "[mystic][traits][is_nothrow_assignable]") {
  STATIC_REQUIRE(IsNothrowAssignable<int&, int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowAssignable<int, int>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowAssignable<int&, int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowAssignable<int, int>>);
}

TEST_CASE("IsNothrowAssignableV matches IsNothrowAssignable<To, From>::Value",
          "[mystic][traits][is_nothrow_assignable]") {
  STATIC_REQUIRE(IsNothrowAssignableV<int&, int> == IsNothrowAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsNothrowAssignableV<TrivialAssignable&, const TrivialAssignable&> ==
                 IsNothrowAssignable<TrivialAssignable&, const TrivialAssignable&>::Value);
  STATIC_REQUIRE(IsNothrowAssignableV<ThrowingCopyAssign&, const ThrowingCopyAssign&> ==
                 IsNothrowAssignable<ThrowingCopyAssign&, const ThrowingCopyAssign&>::Value);
  STATIC_REQUIRE(IsNothrowAssignableV<DeletedAssign&, const DeletedAssign&> ==
                 IsNothrowAssignable<DeletedAssign&, const DeletedAssign&>::Value);
  STATIC_REQUIRE(IsNothrowAssignableV<int, int> == IsNothrowAssignable<int, int>::Value);
  STATIC_REQUIRE(IsNothrowAssignableV<void, void> == IsNothrowAssignable<void, void>::Value);
}
