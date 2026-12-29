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
/// @file is_trivially_assignable.test.cpp
/// @brief This file contains tests for the `IsTriviallyAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyAssignable;
using mystic::traits::IsTriviallyAssignableV;

namespace {

struct Trivial {
  Trivial() = default;
  Trivial(const Trivial&) = default;
  Trivial& operator=(const Trivial&) = default;
  Trivial(Trivial&&) = default;
  Trivial& operator=(Trivial&&) = default;
  ~Trivial() = default;
};

struct UserProvidedCopyAssign {
  UserProvidedCopyAssign() = default;
  UserProvidedCopyAssign(const UserProvidedCopyAssign&) = default;
  UserProvidedCopyAssign& operator=(const UserProvidedCopyAssign&) { return *this; }  // NOLINT
  UserProvidedCopyAssign(UserProvidedCopyAssign&&) = default;
  UserProvidedCopyAssign& operator=(UserProvidedCopyAssign&&) = default;
  ~UserProvidedCopyAssign() = default;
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

struct AssignableFromInt {
  AssignableFromInt& operator=(int /*i*/) noexcept { return *this; }
};

struct NonAssignable {
  NonAssignable() = default;
  NonAssignable(const NonAssignable&) = default;
  NonAssignable& operator=(const NonAssignable&) = delete;
  NonAssignable(NonAssignable&&) = default;
  NonAssignable& operator=(NonAssignable&&) = delete;
  ~NonAssignable() = default;
};

struct ConstMember {
  const int value;  // NOLINT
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

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyAssignable returns true for trivially assignable pairs",
          "[mystic][traits][is_trivially_assignable]") {
  STATIC_REQUIRE(IsTriviallyAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<int&, int&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<int&, const int&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<double&, int>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<Trivial&, const Trivial&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<Trivial&, Trivial&&>::Value);
  STATIC_REQUIRE(
      IsTriviallyAssignable<UserProvidedMoveAssign&, const UserProvidedMoveAssign&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignable<UserProvidedCopyAssign&, UserProvidedCopyAssign&&>::Value);
}

TEST_CASE("IsTriviallyAssignable returns false for non-trivial or non-assignable pairs",
          "[mystic][traits][is_trivially_assignable]") {
  STATIC_REQUIRE(!IsTriviallyAssignable<int, int>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<const int&, int>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<void, void>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<int&, void>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<void, int>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<AbstractType&, AbstractType&>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<PrivateAssign&, PrivateAssign&>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<NonAssignable&, NonAssignable&>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<ConstMember&, const ConstMember&>::Value);
  STATIC_REQUIRE(
      !IsTriviallyAssignable<UserProvidedCopyAssign&, const UserProvidedCopyAssign&>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<UserProvidedMoveAssign&, UserProvidedMoveAssign&&>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<AssignableFromInt&, int>::Value);
  STATIC_REQUIRE(!IsTriviallyAssignable<int[3], int[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyAssignable inherits from BoolConstant",
          "[mystic][traits][is_trivially_assignable]") {
  STATIC_REQUIRE(IsTriviallyAssignable<int&, int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyAssignable<int, int>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyAssignable<int&, int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyAssignable<int, int>>);
}

TEST_CASE("IsTriviallyAssignableV matches IsTriviallyAssignable<To, From>::Value",
          "[mystic][traits][is_trivially_assignable]") {
  STATIC_REQUIRE(IsTriviallyAssignableV<int&, int> == IsTriviallyAssignable<int&, int>::Value);
  STATIC_REQUIRE(IsTriviallyAssignableV<Trivial&, const Trivial&> ==
                 IsTriviallyAssignable<Trivial&, const Trivial&>::Value);
  STATIC_REQUIRE(
      IsTriviallyAssignableV<UserProvidedCopyAssign&, const UserProvidedCopyAssign&> ==
      IsTriviallyAssignable<UserProvidedCopyAssign&, const UserProvidedCopyAssign&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignableV<NonAssignable&, NonAssignable&> ==
                 IsTriviallyAssignable<NonAssignable&, NonAssignable&>::Value);
  STATIC_REQUIRE(IsTriviallyAssignableV<int, int> == IsTriviallyAssignable<int, int>::Value);
  STATIC_REQUIRE(IsTriviallyAssignableV<void, void> == IsTriviallyAssignable<void, void>::Value);
}
