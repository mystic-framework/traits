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
/// @file remove_reference.test.cpp
/// @brief This file contains tests for the `RemoveReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.remove_reference;

using mystic::traits::RemoveReference;
using mystic::traits::RemoveReferenceT;

namespace {

struct Widget {};

struct Incomplete;

}  // namespace

TEST_CASE("RemoveReference removes lvalue and rvalue references",
          "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int&&>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const int&>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const int&&>, const int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<volatile int&>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<volatile int&&>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const volatile int&>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const volatile int&&>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Widget&>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Widget&&>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Incomplete&>, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Incomplete&&>, Incomplete>);
}

TEST_CASE("RemoveReference preserves non-reference object types",
          "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int>, int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const volatile int>, const volatile int>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Widget>, Widget>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<Incomplete>, Incomplete>);
}

TEST_CASE("RemoveReference handles pointers and arrays", "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int*&>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int*&&>, int*>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int[3]>, int[3]>);                  // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int (&)[3]>, int[3]>);              // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int (&&)[3]>, int[3]>);             // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int[]>, int[]>);                    // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int (&)[]>, int[]>);                // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int (&&)[]>, int[]>);               // NOLINT
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const int (&)[3]>, const int[3]>);  // NOLINT
}

TEST_CASE("RemoveReference leaves void unchanged", "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void>, void>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const void>, const void>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<volatile void>, volatile void>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<const volatile void>, const volatile void>);
}

TEST_CASE("RemoveReference handles function types and function references",
          "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void (&)()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void (&&)()>, void()>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void (&)() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void (&&)() noexcept>, void() noexcept>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void() const>, void() const>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void() &>, void() &>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void() &&>, void() &&>);
}

TEST_CASE("RemoveReferenceT matches RemoveReference::Type", "[mystic][traits][remove_reference]") {
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int&>, RemoveReference<int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<int&&>, RemoveReference<int&&>::Type>);
  STATIC_REQUIRE(std::is_same_v<RemoveReferenceT<void>, RemoveReference<void>::Type>);
}
