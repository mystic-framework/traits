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
/// @file is_trivially_copy_constructible.test.cpp
/// @brief This file contains tests for the `IsTriviallyCopyConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_trivially_copy_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsTriviallyCopyConstructible;
using mystic::traits::IsTriviallyCopyConstructibleV;

namespace {

struct TrivialCopy {
  TrivialCopy() = default;
  TrivialCopy(const TrivialCopy&) = default;
  TrivialCopy& operator=(const TrivialCopy&) = default;
  TrivialCopy(TrivialCopy&&) = default;
  TrivialCopy& operator=(TrivialCopy&&) = default;
  ~TrivialCopy() = default;
};

struct UserProvidedCopy {
  UserProvidedCopy() = default;
  UserProvidedCopy(const UserProvidedCopy&) {}  // NOLINT
  UserProvidedCopy& operator=(const UserProvidedCopy&) = default;
  UserProvidedCopy(UserProvidedCopy&&) = default;
  UserProvidedCopy& operator=(UserProvidedCopy&&) = default;
  ~UserProvidedCopy() = default;
};

struct NonTrivialDtor {
  NonTrivialDtor() = default;
  NonTrivialDtor(const NonTrivialDtor&) = default;
  NonTrivialDtor& operator=(const NonTrivialDtor&) = default;
  NonTrivialDtor(NonTrivialDtor&&) = default;
  NonTrivialDtor& operator=(NonTrivialDtor&&) = default;
  ~NonTrivialDtor() {}  // NOLINT
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default;
  MoveOnly& operator=(MoveOnly&&) = default;
  ~MoveOnly() = default;
};

struct PrivateCopy {
  PrivateCopy() = default;
  PrivateCopy(const PrivateCopy&&) = delete;
  ~PrivateCopy() = default;

 private:
  PrivateCopy(const PrivateCopy&) = default;
  PrivateCopy& operator=(const PrivateCopy&) = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsTriviallyCopyConstructible returns true for trivially copy-constructible types",
          "[mystic][traits][is_trivially_copy_constructible]") {
  STATIC_REQUIRE(IsTriviallyCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<double>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<int*>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<TrivialCopy>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<int&>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<const int&>::Value);
}

TEST_CASE(
    "IsTriviallyCopyConstructible returns false for non-trivial or non-copy-constructible types",
    "[mystic][traits][is_trivially_copy_constructible]") {
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<const void>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<void()>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<PrivateCopy>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<UserProvidedCopy>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<NonTrivialDtor>::Value);
  STATIC_REQUIRE(!IsTriviallyCopyConstructible<int&&>::Value);
}

TEST_CASE("IsTriviallyCopyConstructible inherits from BoolConstant",
          "[mystic][traits][is_trivially_copy_constructible]") {
  STATIC_REQUIRE(IsTriviallyCopyConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsTriviallyCopyConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsTriviallyCopyConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsTriviallyCopyConstructible<void>>);
}

TEST_CASE("IsTriviallyCopyConstructibleV matches IsTriviallyCopyConstructible<T>::Value",
          "[mystic][traits][is_trivially_copy_constructible]") {
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<int> == IsTriviallyCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<TrivialCopy> ==
                 IsTriviallyCopyConstructible<TrivialCopy>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<UserProvidedCopy> ==
                 IsTriviallyCopyConstructible<UserProvidedCopy>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<NonTrivialDtor> ==
                 IsTriviallyCopyConstructible<NonTrivialDtor>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<MoveOnly> ==
                 IsTriviallyCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<void> == IsTriviallyCopyConstructible<void>::Value);
  STATIC_REQUIRE(IsTriviallyCopyConstructibleV<AbstractType> ==
                 IsTriviallyCopyConstructible<AbstractType>::Value);
}
