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
/// @file is_copy_constructible.test.cpp
/// @brief This file contains tests for the `IsCopyConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_copy_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsCopyConstructible;
using mystic::traits::IsCopyConstructibleV;

namespace {

struct TrivialCopyable {};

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
  CopyFromNonConstRef(CopyFromNonConstRef&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&) = default;  // NOLINT
  CopyFromNonConstRef(CopyFromNonConstRef&&) = default;
  CopyFromNonConstRef& operator=(CopyFromNonConstRef&&) = default;
  ~CopyFromNonConstRef() = default;
};

struct PrivateCopy {
 private:
  PrivateCopy() = default;
  PrivateCopy(const PrivateCopy&) = default;
  PrivateCopy& operator=(const PrivateCopy&) = default;
  PrivateCopy(PrivateCopy&&) = default;
  PrivateCopy& operator=(PrivateCopy&&) = default;
  ~PrivateCopy() = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsCopyConstructible returns true for copy-constructible types",
          "[mystic][traits][is_copy_constructible]") {
  STATIC_REQUIRE(IsCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsCopyConstructible<double>::Value);
  STATIC_REQUIRE(IsCopyConstructible<void*>::Value);
  STATIC_REQUIRE(IsCopyConstructible<int&>::Value);
  STATIC_REQUIRE(IsCopyConstructible<const int&>::Value);
  STATIC_REQUIRE(IsCopyConstructible<TrivialCopyable>::Value);
  STATIC_REQUIRE(IsCopyConstructible<CopyFromConstRef>::Value);
}

TEST_CASE("IsCopyConstructible returns false for non-copy-constructible types",
          "[mystic][traits][is_copy_constructible]") {
  STATIC_REQUIRE(!IsCopyConstructible<void>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<const void>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<void()>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<int[]>::Value);   // NOLINT
  STATIC_REQUIRE(!IsCopyConstructible<int[3]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsCopyConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<PrivateCopy>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<DeletedCopy>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<int&&>::Value);
  STATIC_REQUIRE(!IsCopyConstructible<CopyFromNonConstRef>::Value);
}

TEST_CASE("IsCopyConstructible inherits from BoolConstant",
          "[mystic][traits][is_copy_constructible]") {
  STATIC_REQUIRE(IsCopyConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsCopyConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsCopyConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsCopyConstructible<void>>);
}

TEST_CASE("IsCopyConstructibleV matches IsCopyConstructible<T>::Value",
          "[mystic][traits][is_copy_constructible]") {
  STATIC_REQUIRE(IsCopyConstructibleV<int> == IsCopyConstructible<int>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<TrivialCopyable> ==
                 IsCopyConstructible<TrivialCopyable>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<DeletedCopy> == IsCopyConstructible<DeletedCopy>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<MoveOnly> == IsCopyConstructible<MoveOnly>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<int&> == IsCopyConstructible<int&>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<void> == IsCopyConstructible<void>::Value);
  STATIC_REQUIRE(IsCopyConstructibleV<AbstractType> == IsCopyConstructible<AbstractType>::Value);
}
