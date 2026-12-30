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
/// @file declval.test.cpp
/// @brief This file contains tests for the internal `Declval` helper.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.add_rvalue_reference;
import mystic.traits.detail.declval;

using mystic::traits::AddRvalueReferenceT;
using mystic::traits::detail::Declval;

namespace {

struct Widget {
  Widget() = delete;
  int Value() const noexcept { return 42; }  // NOLINT
};

struct Abstract {
  virtual ~Abstract() = default;
  virtual void Run() = 0;
};

struct Incomplete;

}  // namespace

TEST_CASE("Declval returns rvalue reference in unevaluated object contexts",
          "[mystic][traits][declval]") {
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int>()), AddRvalueReferenceT<int>>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int>()), int&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<const Widget>()), const Widget&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<Widget>()), Widget&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<Abstract>()), Abstract&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<Incomplete>()), Incomplete&&>);
}

TEST_CASE("Declval preserves reference collapsing rules", "[mystic][traits][declval]") {
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int&>()), int&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int&&>()), int&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<const int&>()), const int&>);
}

TEST_CASE("Declval handles pointers, arrays, and functions", "[mystic][traits][declval]") {
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int*>()), int*&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int[3]>()), int (&&)[3]>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<int[]>()), int (&&)[]>);    // NOLINT
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<void()>()), void (&)()>);
}

TEST_CASE("Declval handles void and cv-qualified void", "[mystic][traits][declval]") {
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<void>()), void>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<const void>()), void>);
  /* vvv This works but we don't test it due to -Wdeprecated-volatile vvv
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<volatile void>()), void>);
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<const volatile void>()), void>);
  */
}

TEST_CASE("Declval supports unevaluated member and noexcept queries", "[mystic][traits][declval]") {
  STATIC_REQUIRE(noexcept(Declval<Widget>()));
  STATIC_REQUIRE(noexcept(Declval<Widget>().Value()));
  STATIC_REQUIRE(std::is_same_v<decltype(Declval<Widget>().Value()), int>);
}
