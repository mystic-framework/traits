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
/// @file unwrap_reference.test.cpp
/// @brief This file contains tests for the `UnwrapReference` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.unwrap_reference;

using mystic::traits::UnwrapReference;
using mystic::traits::UnwrapReferenceT;

namespace {

struct DummyStruct {
  int value;
};

enum class DummyEnum {  // NOLINT
  kA,
  kB,
};

}  // namespace

TEST_CASE("UnwrapReference leaves non-wrapped types unchanged",
          "[mystic][traits][unwrap_reference]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<double>::Type, double>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<bool>::Type, bool>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<void>::Type, void>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<DummyStruct>::Type, DummyStruct>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReference<DummyEnum>::Type, DummyEnum>);
}

TEST_CASE("UnwrapReference preserves cv-qualifiers, references, pointers, and arrays",
          "[mystic][traits][unwrap_reference]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<const int>, const int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<volatile int>, volatile int>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<const volatile int>, const volatile int>);

  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<const int&>, const int&>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int&&>, int&&>);

  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int*>, int*>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<const int*>, const int*>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int* const>, int* const>);

  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int[4]>, int[4]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int(char)>, int(char)>);
}

TEST_CASE("UnwrapReferenceT matches UnwrapReference::Type", "[mystic][traits][unwrap_reference]") {
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int>, typename UnwrapReference<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<const DummyStruct&>,
                                typename UnwrapReference<const DummyStruct&>::Type>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<int*>, typename UnwrapReference<int*>::Type>);
  STATIC_REQUIRE(std::is_same_v<UnwrapReferenceT<void>, typename UnwrapReference<void>::Type>);
}
