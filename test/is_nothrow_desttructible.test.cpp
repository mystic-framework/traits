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
/// @file is_nothrow_destructible.test.cpp
/// @brief This file contains tests for the `IsNothrowDestructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_destructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowDestructible;
using mystic::traits::IsNothrowDestructibleV;

namespace {

struct TrivialDestructible {
  TrivialDestructible() = default;
  TrivialDestructible(const TrivialDestructible&) = default;
  TrivialDestructible& operator=(const TrivialDestructible&) = default;
  TrivialDestructible(TrivialDestructible&&) = default;
  TrivialDestructible& operator=(TrivialDestructible&&) = default;
  ~TrivialDestructible() = default;
};

struct NothrowDtor {
  NothrowDtor() noexcept = default;
  NothrowDtor(const NothrowDtor&) noexcept = default;
  NothrowDtor& operator=(const NothrowDtor&) noexcept = default;
  NothrowDtor(NothrowDtor&&) noexcept = default;
  NothrowDtor& operator=(NothrowDtor&&) noexcept = default;
  ~NothrowDtor() noexcept {}  // NOLINT
};

struct ThrowingDtor {
  ThrowingDtor() noexcept = default;
  ThrowingDtor(const ThrowingDtor&) noexcept = default;
  ThrowingDtor& operator=(const ThrowingDtor&) noexcept = default;
  ThrowingDtor(ThrowingDtor&&) noexcept = default;
  ThrowingDtor& operator=(ThrowingDtor&&) = default;
  ~ThrowingDtor() noexcept(false) {}  // NOLINT
};

struct DeletedDtor {
  DeletedDtor() = default;
  DeletedDtor(const DeletedDtor&) = delete;
  DeletedDtor& operator=(const DeletedDtor&) = delete;
  DeletedDtor(DeletedDtor&&) = default;
  DeletedDtor& operator=(DeletedDtor&&) = default;
  ~DeletedDtor() = delete;
};

struct PrivateDtor {
 private:
  ~PrivateDtor() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct AbstractWithNothrowDtor {
  virtual ~AbstractWithNothrowDtor() noexcept = default;
  virtual void Foo() = 0;
};

// NOLINTBEGIN
struct AbstractWithThrowingDtor {
  virtual ~AbstractWithThrowingDtor() noexcept(false) {}
  virtual void Foo() = 0;
};

struct AbstractWithDeletedDtor {
  virtual ~AbstractWithDeletedDtor() = delete;
  virtual void Foo() = 0;
};
// NOLINTEND

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowDestructible returns true for nothrow-destructible types",
          "[mystic][traits][is_nothrow_destructible]") {
  STATIC_REQUIRE(IsNothrowDestructible<int>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<const int>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<double>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<void*>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<const int&>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<int&&>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<TrivialDestructible>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<NothrowDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<AbstractType>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<AbstractWithNothrowDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsNothrowDestructible returns false for throwing or non-destructible types",
          "[mystic][traits][is_nothrow_destructible]") {
  STATIC_REQUIRE(!IsNothrowDestructible<void>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<const void>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<void()>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowDestructible<PrivateDtor>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<DeletedDtor>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<ThrowingDtor>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<AbstractWithThrowingDtor>::Value);
  STATIC_REQUIRE(!IsNothrowDestructible<AbstractWithDeletedDtor>::Value);
}

TEST_CASE("IsNothrowDestructible inherits from BoolConstant",
          "[mystic][traits][is_nothrow_destructible]") {
  STATIC_REQUIRE(IsNothrowDestructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowDestructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowDestructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowDestructible<void>>);
}

TEST_CASE("IsNothrowDestructibleV matches IsNothrowDestructible<T>::Value",
          "[mystic][traits][is_nothrow_destructible]") {
  STATIC_REQUIRE(IsNothrowDestructibleV<int> == IsNothrowDestructible<int>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<TrivialDestructible> ==
                 IsNothrowDestructible<TrivialDestructible>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<NothrowDtor> == IsNothrowDestructible<NothrowDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<ThrowingDtor> ==
                 IsNothrowDestructible<ThrowingDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<DeletedDtor> == IsNothrowDestructible<DeletedDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<PrivateDtor> == IsNothrowDestructible<PrivateDtor>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<int&> == IsNothrowDestructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<void> == IsNothrowDestructible<void>::Value);
  STATIC_REQUIRE(IsNothrowDestructibleV<AbstractType> ==
                 IsNothrowDestructible<AbstractType>::Value);
}
