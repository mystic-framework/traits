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
/// @file is_nothrow_copy_constructible.test.cpp
/// @brief This file contains tests for the `IsNothrowCopyConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_copy_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowCopyConstructible;
using mystic::traits::IsNothrowCopyConstructibleV;

namespace {

struct TrivialCopyable {
  TrivialCopyable() = default;
  TrivialCopyable(const TrivialCopyable&) = default;
  TrivialCopyable& operator=(const TrivialCopyable&) = default;
  TrivialCopyable(TrivialCopyable&&) = default;
  TrivialCopyable& operator=(TrivialCopyable&&) = default;
  ~TrivialCopyable() = default;
};

struct NothrowCopy {
  NothrowCopy() noexcept = default;
  NothrowCopy(const NothrowCopy&) noexcept = default;
  NothrowCopy& operator=(const NothrowCopy&) noexcept = default;
  NothrowCopy(NothrowCopy&&) noexcept = default;
  NothrowCopy& operator=(NothrowCopy&&) noexcept = default;
  ~NothrowCopy() noexcept = default;
};

struct ThrowingCopy {
  ThrowingCopy() noexcept = default;
  ThrowingCopy(const ThrowingCopy&) noexcept(false) {}  // NOLINT
  ThrowingCopy& operator=(const ThrowingCopy&) noexcept = default;
  ThrowingCopy(ThrowingCopy&&) noexcept = default;
  ThrowingCopy& operator=(ThrowingCopy&&) noexcept = default;
  ~ThrowingCopy() = default;
};

struct ThrowingDtorCopy {
  ThrowingDtorCopy() noexcept = default;
  ThrowingDtorCopy(const ThrowingDtorCopy&) noexcept = default;
  ThrowingDtorCopy& operator=(const ThrowingDtorCopy&) noexcept = default;
  ThrowingDtorCopy(ThrowingDtorCopy&&) noexcept = default;
  ThrowingDtorCopy& operator=(ThrowingDtorCopy&&) noexcept = default;
  ~ThrowingDtorCopy() noexcept(false) {}  // NOLINT
};

struct DeletedCopy {
  DeletedCopy() = default;
  DeletedCopy(const DeletedCopy&) = delete;
  DeletedCopy& operator=(const DeletedCopy&) = delete;
  DeletedCopy(DeletedCopy&&) = default;
  DeletedCopy& operator=(DeletedCopy&&) = default;
  ~DeletedCopy() = default;
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) = default;
  MoveOnly& operator=(MoveOnly&&) = default;
  ~MoveOnly() = default;
};

struct CopyFromNonConstRef {
  CopyFromNonConstRef() = default;
  CopyFromNonConstRef(CopyFromNonConstRef&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&) = default;  // NOLINT
  CopyFromNonConstRef(CopyFromNonConstRef&&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&&) = default;
  ~CopyFromNonConstRef() = default;
};

struct PrivateCopy {
 private:
  PrivateCopy() noexcept = default;
  PrivateCopy(const PrivateCopy&) noexcept = default;
  PrivateCopy& operator=(const PrivateCopy&) noexcept = default;
  PrivateCopy(PrivateCopy&&) noexcept = default;
  PrivateCopy& operator=(PrivateCopy&&) noexcept = default;
  ~PrivateCopy() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowCopyConstructible returns true for nothrow copy-constructible types",
          "[mystic][traits][is_nothrow_copy_constructible]") {
  STATIC_REQUIRE(IsNothrowCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<double>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<void*>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<const int&>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<TrivialCopyable>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructible<NothrowCopy>::Value);
}

TEST_CASE("IsNothrowCopyConstructible returns false for throwing or non-copyable types",
          "[mystic][traits][is_nothrow_copy_constructible]") {
  STATIC_REQUIRE(!IsNothrowCopyConstructible<void>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<const void>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<void()>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsNothrowCopyConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowCopyConstructible<int&&>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<PrivateCopy>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<DeletedCopy>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<CopyFromNonConstRef>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<ThrowingCopy>::Value);
  STATIC_REQUIRE(!IsNothrowCopyConstructible<ThrowingDtorCopy>::Value);
}

TEST_CASE("IsNothrowCopyConstructible inherits from BoolConstant",
          "[mystic][traits][is_nothrow_copy_constructible]") {
  STATIC_REQUIRE(IsNothrowCopyConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowCopyConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowCopyConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowCopyConstructible<void>>);
}

TEST_CASE("IsNothrowCopyConstructibleV matches IsNothrowCopyConstructible<T>::Value",
          "[mystic][traits][is_nothrow_copy_constructible]") {
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<int> == IsNothrowCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<TrivialCopyable> ==
                 IsNothrowCopyConstructible<TrivialCopyable>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<NothrowCopy> ==
                 IsNothrowCopyConstructible<NothrowCopy>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<ThrowingCopy> ==
                 IsNothrowCopyConstructible<ThrowingCopy>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<DeletedCopy> ==
                 IsNothrowCopyConstructible<DeletedCopy>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<MoveOnly> ==
                 IsNothrowCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<int&> == IsNothrowCopyConstructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<void> == IsNothrowCopyConstructible<void>::Value);
  STATIC_REQUIRE(IsNothrowCopyConstructibleV<AbstractType> ==
                 IsNothrowCopyConstructible<AbstractType>::Value);
}
