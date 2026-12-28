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
/// @file is_assignable.test.cpp
/// @brief This file contains tests for the `IsAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsAssignable;
using mystic::traits::IsAssignableV;

namespace {

struct TrivialAssignable {};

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
  MoveOnlyAssign(const MoveOnlyAssign&) = default;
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
  PrivateAssign() = default;
  PrivateAssign(const PrivateAssign&) = default;
  PrivateAssign& operator=(const PrivateAssign&) = default;
  PrivateAssign(PrivateAssign&&) = default;
  PrivateAssign& operator=(PrivateAssign&&) = default;
  ~PrivateAssign() = default;
};

struct CustomFromInt {
  CustomFromInt() = default;
  CustomFromInt(const CustomFromInt&) = default;
  CustomFromInt& operator=(const CustomFromInt&) = default;
  CustomFromInt(CustomFromInt&&) = default;
  CustomFromInt& operator=(CustomFromInt&&) = default;
  ~CustomFromInt() = default;
  CustomFromInt& operator=(int) { return *this; }  // NOLINT
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsAssignable returns true for assignable types", "[mystic][traits][is_assignable]") {
  STATIC_REQUIRE(IsAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsAssignable<int&, int&>::Value);
  STATIC_REQUIRE(IsAssignable<int&, const int&>::Value);
  STATIC_REQUIRE(IsAssignable<double&, int>::Value);
  STATIC_REQUIRE(IsAssignable<TrivialAssignable&, const TrivialAssignable&>::Value);
  STATIC_REQUIRE(IsAssignable<TrivialAssignable&, TrivialAssignable&&>::Value);
  STATIC_REQUIRE(IsAssignable<CopyOnlyAssign&, const CopyOnlyAssign&>::Value);
  STATIC_REQUIRE(IsAssignable<AbstractType&, AbstractType&>::Value);
  STATIC_REQUIRE(IsAssignable<MoveOnlyAssign&, MoveOnlyAssign&&>::Value);
  STATIC_REQUIRE(IsAssignable<AssignFromNonConstRef&, AssignFromNonConstRef&>::Value);
  STATIC_REQUIRE(IsAssignable<CustomFromInt&, int>::Value);
}

TEST_CASE("IsAssignable returns false for non-assignable types",
          "[mystic][traits][is_assignable]") {
  STATIC_REQUIRE(!IsAssignable<int, int>::Value);
  STATIC_REQUIRE(!IsAssignable<const int&, int>::Value);
  STATIC_REQUIRE(!IsAssignable<const int, int>::Value);
  STATIC_REQUIRE(!IsAssignable<void, void>::Value);
  STATIC_REQUIRE(!IsAssignable<int&, void>::Value);
  STATIC_REQUIRE(!IsAssignable<void(), void (*)()>::Value);
  STATIC_REQUIRE(!IsAssignable<int[3], int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsAssignable<PrivateAssign&, const PrivateAssign&>::Value);
  STATIC_REQUIRE(!IsAssignable<CopyOnlyAssign&, CopyOnlyAssign&&>::Value);
  STATIC_REQUIRE(!IsAssignable<MoveOnlyAssign&, const MoveOnlyAssign&>::Value);
  STATIC_REQUIRE(!IsAssignable<DeletedAssign&, const DeletedAssign&>::Value);
  STATIC_REQUIRE(!IsAssignable<DeletedAssign&, DeletedAssign&&>::Value);
  STATIC_REQUIRE(!IsAssignable<AssignFromNonConstRef&, const AssignFromNonConstRef&>::Value);
  STATIC_REQUIRE(!IsAssignable<CustomFromInt&, const char*>::Value);
}

TEST_CASE("IsAssignable inherits from BoolConstant", "[mystic][traits][is_assignable]") {
  STATIC_REQUIRE(IsAssignable<int&, int>::Type::Value == true);
  STATIC_REQUIRE(IsAssignable<int, int>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsAssignable<int&, int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsAssignable<int, int>>);
}

TEST_CASE("IsAssignableV matches IsAssignable<To, From>::Value",
          "[mystic][traits][is_assignable]") {
  STATIC_REQUIRE(IsAssignableV<int&, int> == IsAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsAssignableV<TrivialAssignable&, const TrivialAssignable&> ==
                 IsAssignable<TrivialAssignable&, const TrivialAssignable&>::Value);
  STATIC_REQUIRE(IsAssignableV<DeletedAssign&, const DeletedAssign&> ==
                 IsAssignable<DeletedAssign&, const DeletedAssign&>::Value);
  STATIC_REQUIRE(IsAssignableV<AssignFromNonConstRef&, const AssignFromNonConstRef&> ==
                 IsAssignable<AssignFromNonConstRef&, const AssignFromNonConstRef&>::Value);
  STATIC_REQUIRE(IsAssignableV<int, int> == IsAssignable<int, int>::Value);
  STATIC_REQUIRE(IsAssignableV<void, void> == IsAssignable<void, void>::Value);
}
