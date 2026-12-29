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
/// @file is_nothrow_default_constructible.test.cpp
/// @brief This file contains tests for the `IsNothrowDefaultConstructible` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_nothrow_default_constructible;

using mystic::traits::BoolConstant;
using mystic::traits::IsNothrowDefaultConstructible;
using mystic::traits::IsNothrowDefaultConstructibleV;

namespace {

struct TrivialDefault {
  TrivialDefault() = default;
  TrivialDefault(const TrivialDefault&) = default;
  TrivialDefault& operator=(const TrivialDefault&) = default;
  TrivialDefault(TrivialDefault&&) = default;
  TrivialDefault& operator=(TrivialDefault&&) = default;
  ~TrivialDefault() = default;
};

struct NothrowDefault {
  NothrowDefault() noexcept = default;
  NothrowDefault(const NothrowDefault&) noexcept = default;
  NothrowDefault& operator=(const NothrowDefault&) noexcept = default;
  NothrowDefault(NothrowDefault&&) noexcept = default;
  NothrowDefault& operator=(NothrowDefault&&) noexcept = default;
  ~NothrowDefault() noexcept = default;
};

struct ThrowingDefault {
  ThrowingDefault() noexcept(false) {}  // NOLINT
  ThrowingDefault(const ThrowingDefault&) = default;
  ThrowingDefault& operator=(const ThrowingDefault&) = default;
  ThrowingDefault(ThrowingDefault&&) = default;
  ThrowingDefault& operator=(ThrowingDefault&&) = default;
  ~ThrowingDefault() = default;
};

struct ThrowingDtorDefault {
  ThrowingDtorDefault() noexcept = default;
  ThrowingDtorDefault(const ThrowingDtorDefault&) = default;
  ThrowingDtorDefault& operator=(const ThrowingDtorDefault&) = default;
  ThrowingDtorDefault(ThrowingDtorDefault&&) = default;
  ThrowingDtorDefault& operator=(ThrowingDtorDefault&&) = default;
  ~ThrowingDtorDefault() noexcept(false) {}  // NOLINT
};

struct NonDefaultConstructible {
  NonDefaultConstructible() = delete;
  NonDefaultConstructible(const NonDefaultConstructible&) = default;
  NonDefaultConstructible& operator=(const NonDefaultConstructible&) = default;
  NonDefaultConstructible(NonDefaultConstructible&&) = default;
  NonDefaultConstructible& operator=(NonDefaultConstructible&&) = default;
  ~NonDefaultConstructible() = default;

  explicit NonDefaultConstructible(int /*i*/) noexcept {}
};

struct PrivateDefaultCtor {
 private:
  PrivateDefaultCtor() noexcept = default;
  PrivateDefaultCtor(const PrivateDefaultCtor&) noexcept = default;
  PrivateDefaultCtor& operator=(const PrivateDefaultCtor&) noexcept = default;
  PrivateDefaultCtor(PrivateDefaultCtor&&) noexcept = default;
  PrivateDefaultCtor& operator=(PrivateDefaultCtor&&) noexcept = default;
  ~PrivateDefaultCtor() noexcept = default;
};

struct AbstractType {
  virtual ~AbstractType() = default;
  virtual void Foo() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("IsNothrowDefaultConstructible returns true for nothrow default-constructible types",
          "[mystic][traits][is_nothrow_default_constructible]") {
  STATIC_REQUIRE(IsNothrowDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<double>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<void*>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<NothrowDefault>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<int[3]>::Value);  // NOLINT
}

TEST_CASE("IsNothrowDefaultConstructible returns false for throwing or non-default types",
          "[mystic][traits][is_nothrow_default_constructible]") {
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<void>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<const void>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<void()>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<int[]>::Value);  // NOLINT
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<int&>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<const int&>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<int&&>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<AbstractType>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<PrivateDefaultCtor>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<ThrowingDefault>::Value);
  STATIC_REQUIRE(!IsNothrowDefaultConstructible<ThrowingDtorDefault>::Value);
}

TEST_CASE("IsNothrowDefaultConstructible inherits from BoolConstant",
          "[mystic][traits][is_nothrow_default_constructible]") {
  STATIC_REQUIRE(IsNothrowDefaultConstructible<int>::Type::Value == true);
  STATIC_REQUIRE(IsNothrowDefaultConstructible<void>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsNothrowDefaultConstructible<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsNothrowDefaultConstructible<void>>);
}

TEST_CASE("IsNothrowDefaultConstructibleV matches IsNothrowDefaultConstructible<T>::Value",
          "[mystic][traits][is_nothrow_default_constructible]") {
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<int> == IsNothrowDefaultConstructible<int>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<TrivialDefault> ==
                 IsNothrowDefaultConstructible<TrivialDefault>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<NothrowDefault> ==
                 IsNothrowDefaultConstructible<NothrowDefault>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<ThrowingDefault> ==
                 IsNothrowDefaultConstructible<ThrowingDefault>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<NonDefaultConstructible> ==
                 IsNothrowDefaultConstructible<NonDefaultConstructible>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<int&> ==
                 IsNothrowDefaultConstructible<int&>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<void> ==
                 IsNothrowDefaultConstructible<void>::Value);
  STATIC_REQUIRE(IsNothrowDefaultConstructibleV<AbstractType> ==
                 IsNothrowDefaultConstructible<AbstractType>::Value);
}
