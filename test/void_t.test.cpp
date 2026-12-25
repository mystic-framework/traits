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
/// @file void_t.test.cpp
/// @brief This file contains tests for the `VoidT` alias.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.void_t;

using mystic::traits::VoidT;

namespace {

struct Widget {};

struct HasBoth {
  using ValueType = int;
  using SizeType = unsigned;
};

struct HasOnlyValue {
  using ValueType = int;
};

template <typename T, typename = void>
struct HasValueType : std::false_type {};

template <typename T>
struct HasValueType<T, VoidT<typename T::ValueType>> : std::true_type {};

template <typename T, typename = void>
struct HasValueAndSizeType : std::false_type {};

template <typename T>
struct HasValueAndSizeType<T, VoidT<typename T::ValueType, typename T::SizeType>> : std::true_type {
};

}  // namespace

TEST_CASE("VoidT with no arguments is void", "[mystic][traits][void_t]") {
  STATIC_REQUIRE(std::is_same_v<VoidT<>, void>);
}

TEST_CASE("VoidT maps any single type to void", "[mystic][traits][void_t]") {
  STATIC_REQUIRE(std::is_same_v<VoidT<int>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<const volatile int>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<int&>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<int&&>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<int*>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<int[3]>, void>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<VoidT<void()>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<Widget>, void>);
}

TEST_CASE("VoidT maps multiple types to void", "[mystic][traits][void_t]") {
  STATIC_REQUIRE(std::is_same_v<VoidT<int, double>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<int, int, int>, void>);
  STATIC_REQUIRE(std::is_same_v<VoidT<void, int&, Widget>, void>);
}

TEST_CASE("VoidT enables member type detection", "[mystic][traits][void_t]") {
  STATIC_REQUIRE(HasValueType<HasOnlyValue>::value);
  STATIC_REQUIRE_FALSE(HasValueType<Widget>::value);
  STATIC_REQUIRE_FALSE(HasValueType<int>::value);
}

TEST_CASE("VoidT requires every expression to be valid", "[mystic][traits][void_t]") {
  STATIC_REQUIRE(HasValueAndSizeType<HasBoth>::value);
  STATIC_REQUIRE_FALSE(HasValueAndSizeType<HasOnlyValue>::value);
  STATIC_REQUIRE_FALSE(HasValueAndSizeType<Widget>::value);
}
