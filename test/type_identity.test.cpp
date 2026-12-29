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
/// @file type_identity.test.cpp
/// @brief This file contains tests for the `TypeIdentity` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.type_identity;

using mystic::traits::TypeIdentity;
using mystic::traits::TypeIdentityT;

namespace {

struct SampleStruct {
  int value;
};

union SampleUnion {
  int i;
  double d;
};

// NOLINTBEGIN
enum class ScopedEnum { A };
enum UnscopedEnum { B };
// NOLINTEND

struct Incomplete;

template <typename T>
void DeduceIdentity(TypeIdentityT<T> /*value*/) {}

template <typename T>
concept HasTypeMember = requires { typename T::Type; };

}  // namespace

TEST_CASE("TypeIdentity preserves fundamental, cv-qualified, and reference types",
          "[mystic][traits][type_identity]") {
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<void>::Type, void>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const void>::Type, const void>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<volatile void>::Type, volatile void>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const volatile void>::Type, const volatile void>);

  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const int>::Type, const int>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<volatile int>::Type, volatile int>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const volatile int>::Type, const volatile int>);

  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int&>::Type, int&>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const int&>::Type, const int&>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int&&>::Type, int&&>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<const int&&>::Type, const int&&>);
}

TEST_CASE("TypeIdentity preserves compound, incomplete, and function types",
          "[mystic][traits][type_identity]") {
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<SampleStruct>::Type, SampleStruct>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<SampleUnion>::Type, SampleUnion>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<ScopedEnum>::Type, ScopedEnum>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<UnscopedEnum>::Type, UnscopedEnum>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<Incomplete>::Type, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<Incomplete*>::Type, Incomplete*>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int[3]>::Type, int[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int[]>::Type, int[]>);    // NOLINT
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int(double)>::Type, int(double)>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int (*)(double)>::Type, int (*)(double)>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentity<int SampleStruct::*>::Type, int SampleStruct::*>);
}

TEST_CASE("TypeIdentityT matches TypeIdentity<T>::Type", "[mystic][traits][type_identity]") {
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<int>, TypeIdentity<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<const int&>, TypeIdentity<const int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<int&&>, TypeIdentity<int&&>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<void>, TypeIdentity<void>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<SampleStruct>, TypeIdentity<SampleStruct>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<Incomplete>, TypeIdentity<Incomplete>::Type>);
  STATIC_REQUIRE(std::is_same_v<TypeIdentityT<int[3]>, TypeIdentity<int[3]>::Type>);  // NOLINT
}

TEST_CASE("TypeIdentity blocks template argument deduction", "[mystic][traits][type_identity]") {
  STATIC_REQUIRE(requires { DeduceIdentity<int>(42); });
  STATIC_REQUIRE(HasTypeMember<TypeIdentity<int>>);
}
