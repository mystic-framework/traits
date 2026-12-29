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
/// @file is_trivially_copyable.test.cpp
/// @brief This file contains tests for the `IsTriviallyCopyable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_copyable;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyCopyable;
using mystic::traits::IsTriviallyCopyableV;

namespace {

struct TrivialCopyableStruct {
  int a;
  double b;
};

struct UserProvidedCopyCtor {
  UserProvidedCopyCtor() = default;
  UserProvidedCopyCtor(const UserProvidedCopyCtor&) {}  // NOLINT
  UserProvidedCopyCtor& operator=(const UserProvidedCopyCtor&) = default;
  UserProvidedCopyCtor(UserProvidedCopyCtor&&) = default;
  UserProvidedCopyCtor& operator=(UserProvidedCopyCtor&&) = default;
  ~UserProvidedCopyCtor() = default;
};

struct UserProvidedCopyAssign {
  UserProvidedCopyAssign() = default;
  UserProvidedCopyAssign(const UserProvidedCopyAssign&) = default;
  UserProvidedCopyAssign& operator=(const UserProvidedCopyAssign&) { return *this; }  // NOLINT
  UserProvidedCopyAssign(UserProvidedCopyAssign&&) = default;
  UserProvidedCopyAssign& operator=(UserProvidedCopyAssign&&) = default;
  ~UserProvidedCopyAssign() = default;
};

struct DeletedCopy {
  DeletedCopy() = default;
  DeletedCopy(const DeletedCopy&) = delete;
  DeletedCopy& operator=(const DeletedCopy&) = delete;
  DeletedCopy(DeletedCopy&&) = default;
  DeletedCopy& operator=(DeletedCopy&&) = default;
  ~DeletedCopy() = default;
};

struct NonTrivialDtor {
  NonTrivialDtor() = default;
  NonTrivialDtor(const NonTrivialDtor&) = default;
  NonTrivialDtor& operator=(const NonTrivialDtor&) = default;
  NonTrivialDtor(NonTrivialDtor&&) = default;
  NonTrivialDtor& operator=(NonTrivialDtor&&) = default;
  ~NonTrivialDtor() {}  // NOLINT
};

struct VirtualMethod {
  virtual ~VirtualMethod() = default;
  virtual void Foo() {}
};

struct HasNonTrivialMember {
  UserProvidedCopyCtor member;
};

union TrivialUnion {
  int i;
  double d;
};

enum class ScopedEnum { A };  // NOLINT
enum UnscopedEnum { B };      // NOLINT

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyCopyable returns true for trivially copyable types",
          "[mystic][traits][is_trivially_copyable]") {
  STATIC_REQUIRE(IsTriviallyCopyable<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<double>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<int*>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<const int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<TrivialCopyableStruct>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<DeletedCopy>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<TrivialUnion>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<ScopedEnum>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<UnscopedEnum>::Value);
  STATIC_REQUIRE(IsTriviallyCopyable<int[3]>::Value);                    // NOLINT
  STATIC_REQUIRE(IsTriviallyCopyable<TrivialCopyableStruct[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyCopyable returns false for non-trivially-copyable types",
          "[mystic][traits][is_trivially_copyable]") {
  STATIC_REQUIRE(!IsTriviallyCopyable<void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<VirtualMethod>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<NonTrivialDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<UserProvidedCopyCtor>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<UserProvidedCopyAssign>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<HasNonTrivialMember>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyable<UserProvidedCopyCtor[3]>::Value);  // NOLINT
}

TEST_CASE("IsTriviallyCopyable inherits from BoolConstant",
          "[mystic][traits][is_trivially_copyable]") {
  STATIC_REQUIRE(IsTriviallyCopyable<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyCopyable<UserProvidedCopyCtor>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyCopyable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyCopyable<UserProvidedCopyCtor>>);
}

TEST_CASE("IsTriviallyCopyableV matches IsTriviallyCopyable<T>::Value",
          "[mystic][traits][is_trivially_copyable]") {
  STATIC_REQUIRE(IsTriviallyCopyableV<int> == IsTriviallyCopyable<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<TrivialCopyableStruct> ==
                 IsTriviallyCopyable<TrivialCopyableStruct>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<DeletedCopy> == IsTriviallyCopyable<DeletedCopy>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<UserProvidedCopyCtor> ==
                 IsTriviallyCopyable<UserProvidedCopyCtor>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<UserProvidedCopyAssign> ==
                 IsTriviallyCopyable<UserProvidedCopyAssign>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<NonTrivialDtor> ==
                 IsTriviallyCopyable<NonTrivialDtor>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<VirtualMethod> == IsTriviallyCopyable<VirtualMethod>::Value);
  STATIC_REQUIRE(IsTriviallyCopyableV<void> == IsTriviallyCopyable<void>::Value);
}
