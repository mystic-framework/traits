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
/// @file is_copy_assignable.test.cpp
/// @brief This file contains tests for the `IsCopyAssignable` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_copy_assignable;

using mystic::traits::BoolConstant;
using mystic::traits::IsCopyAssignable;
using mystic::traits::IsCopyAssignableV;

namespace {

struct TrivialCopyAssignable {};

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
  MoveOnly(MoveOnly&&) = default;
  MoveOnly& operator=(MoveOnly&&) = default;
  ~MoveOnly() = default;
};

struct CopyFromConstRef {
  CopyFromConstRef() = default;
  CopyFromConstRef(const CopyFromConstRef&) = default;
  CopyFromConstRef& operator=(const CopyFromConstRef&) = default;
  CopyFromConstRef(CopyFromConstRef&&) = default;
  CopyFromConstRef& operator=(CopyFromConstRef&&) = default;
  ~CopyFromConstRef() = default;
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
  PrivateCopyAssign() = default;
  PrivateCopyAssign(const PrivateCopyAssign&) = default;
  PrivateCopyAssign& operator=(const PrivateCopyAssign&) = default;
  PrivateCopyAssign(PrivateCopyAssign&&) = default;
  PrivateCopyAssign& operator=(PrivateCopyAssign&&) = default;
  ~PrivateCopyAssign() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsCopyAssignable returns true for copy-assignable types",
          "[mystic][traits][is_copy_assignable]") {
  STATIC_REQUIRE(IsCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsCopyAssignable<double>::Value);
  STATIC_REQUIRE(IsCopyAssignable<void*>::Value);
  STATIC_REQUIRE(IsCopyAssignable<int&>::Value);
  STATIC_REQUIRE(IsCopyAssignable<int&&>::Value);
  STATIC_REQUIRE(IsCopyAssignable<TrivialCopyAssignable>::Value);
  STATIC_REQUIRE(IsCopyAssignable<CopyFromConstRef>::Value);
  STATIC_REQUIRE(IsCopyAssignable<AbstractType>::Value);
}

TEST_CASE("IsCopyAssignable returns false for non-copy-assignable types",
          "[mystic][traits][is_copy_assignable]") {
  STATIC_REQUIRE(!IsCopyAssignable<void>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<const void>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<void()>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsCopyAssignable<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsCopyAssignable<const int&>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<PrivateCopyAssign>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<DeletedCopyAssign>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(!IsCopyAssignable<CopyFromNonConstRef>::Value);
}

TEST_CASE("IsCopyAssignable inherits from BoolConstant", "[mystic][traits][is_copy_assignable]") {
  STATIC_REQUIRE(IsCopyAssignable<int>::Type::Value == true);
  STATIC_REQUIRE(IsCopyAssignable<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsCopyAssignable<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsCopyAssignable<void>>);
}

TEST_CASE("IsCopyAssignableV matches IsCopyAssignable<T>::Value",
          "[mystic][traits][is_copy_assignable]") {
  STATIC_REQUIRE(IsCopyAssignableV<int> == IsCopyAssignable<int>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<TrivialCopyAssignable> ==
                 IsCopyAssignable<TrivialCopyAssignable>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<DeletedCopyAssign> ==
                 IsCopyAssignable<DeletedCopyAssign>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<MoveOnly> == IsCopyAssignable<MoveOnly>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<CopyFromNonConstRef> ==
                 IsCopyAssignable<CopyFromNonConstRef>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<int&> == IsCopyAssignable<int&>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<void> == IsCopyAssignable<void>::Value);
  STATIC_REQUIRE(IsCopyAssignableV<AbstractType> == IsCopyAssignable<AbstractType>::Value);
}
