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
/// @file is_nothrow_copy_assignable.test.cpp
/// @brief This file contains tests for the `IsNothrowCopyAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_copy_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowCopyAssignable;
using mystic::traits::IsNothrowCopyAssignableV;

namespace {

struct TrivialCopyAssignable {
  TrivialCopyAssignable() = default;
  TrivialCopyAssignable(const TrivialCopyAssignable&) = default;
  TrivialCopyAssignable& operator=(const TrivialCopyAssignable&) = default;
  TrivialCopyAssignable(TrivialCopyAssignable&&) = default;
  TrivialCopyAssignable& operator=(TrivialCopyAssignable&&) = default;
  ~TrivialCopyAssignable() = default;
};

struct NothrowCopyAssign {
  NothrowCopyAssign() noexcept = default;
  NothrowCopyAssign(const NothrowCopyAssign&) noexcept = default;
  NothrowCopyAssign& operator=(const NothrowCopyAssign&) noexcept = default;
  NothrowCopyAssign(NothrowCopyAssign&&) noexcept = default;
  NothrowCopyAssign& operator=(NothrowCopyAssign&&) noexcept = default;
  ~NothrowCopyAssign() noexcept = default;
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

struct DeletedCopyAssign {
  DeletedCopyAssign() = default;
  DeletedCopyAssign(const DeletedCopyAssign&) = delete;
  DeletedCopyAssign& operator=(const DeletedCopyAssign&) = delete;
  DeletedCopyAssign(DeletedCopyAssign&&) = default;
  DeletedCopyAssign& operator=(DeletedCopyAssign&&) = default;
  ~DeletedCopyAssign() = default;
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&&) noexcept = default;
  MoveOnly& operator=(MoveOnly&&) noexcept = default;
  ~MoveOnly() noexcept = default;
};

struct CopyFromNonConstRef {
  CopyFromNonConstRef() = default;
  CopyFromNonConstRef(const CopyFromNonConstRef&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&) = default;  // NOLINT
  CopyFromNonConstRef(CopyFromNonConstRef&&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&&) = default;
  ~CopyFromNonConstRef() = default;
};

struct PrivateCopyAssign {
 private:
  PrivateCopyAssign() noexcept = default;
  PrivateCopyAssign(const PrivateCopyAssign&) noexcept = default;
  PrivateCopyAssign& operator=(const PrivateCopyAssign&) noexcept = default;
  PrivateCopyAssign(PrivateCopyAssign&&) noexcept = default;
  PrivateCopyAssign& operator=(PrivateCopyAssign&&) noexcept = default;
  ~PrivateCopyAssign() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowCopyAssignable returns true for nothrow copy-assignable types",
          "[mystic][traits][is_nothrow_copy_assignable]") {
  STATIC_REQUIRE(IsNothrowCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<double>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<void*>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<int&>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<int&&>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<TrivialCopyAssignable>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<NothrowCopyAssign>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignable<AbstractType>::Value);
}

TEST_CASE("IsNothrowCopyAssignable returns false for throwing or non-copy-assignable types",
          "[mystic][traits][is_nothrow_copy_assignable]") {
  STATIC_REQUIRE(!IsNothrowCopyAssignable<void>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<const void>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<void()>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsNothrowCopyAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowCopyAssignable<PrivateCopyAssign>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<DeletedCopyAssign>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<CopyFromNonConstRef>::Value);
  STATIC_REQUIRE(!IsNothrowCopyAssignable<ThrowingCopyAssign>::Value);
}

TEST_CASE("IsNothrowCopyAssignable inherits from BoolConstant",
          "[mystic][traits][is_nothrow_copy_assignable]") {
  STATIC_REQUIRE(IsNothrowCopyAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowCopyAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowCopyAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowCopyAssignable<void>>);
}

TEST_CASE("IsNothrowCopyAssignableV matches IsNothrowCopyAssignable<T>::Value",
          "[mystic][traits][is_nothrow_copy_assignable]") {
  STATIC_REQUIRE(IsNothrowCopyAssignableV<int> == IsNothrowCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<TrivialCopyAssignable> ==
                 IsNothrowCopyAssignable<TrivialCopyAssignable>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<NothrowCopyAssign> ==
                 IsNothrowCopyAssignable<NothrowCopyAssign>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<ThrowingCopyAssign> ==
                 IsNothrowCopyAssignable<ThrowingCopyAssign>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<DeletedCopyAssign> ==
                 IsNothrowCopyAssignable<DeletedCopyAssign>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<MoveOnly> == IsNothrowCopyAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<CopyFromNonConstRef> ==
                 IsNothrowCopyAssignable<CopyFromNonConstRef>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<int&> == IsNothrowCopyAssignable<int&>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<void> == IsNothrowCopyAssignable<void>::Value);
  STATIC_REQUIRE(IsNothrowCopyAssignableV<AbstractType> ==
                 IsNothrowCopyAssignable<AbstractType>::Value);
}
