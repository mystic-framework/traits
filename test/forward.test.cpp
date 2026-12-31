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
/// @file forward.test.cpp
/// @brief This file contains tests for `mystic::traits::detail::Forward`.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.detail.forward;

using mystic::traits::detail::Forward;

namespace {

enum class ValueCategory {  // NOLINT
  kLvalue,
  kConstLvalue,
  kRvalue,
  kConstRvalue,
};

constexpr ValueCategory Classify(int& /*unused*/) noexcept {
  return ValueCategory::kLvalue;
}
constexpr ValueCategory Classify(const int& /*unused*/) noexcept {
  return ValueCategory::kConstLvalue;
}
constexpr ValueCategory Classify(int&& /*unused*/) noexcept {  // NOLINT
  return ValueCategory::kRvalue;
}
constexpr ValueCategory Classify(const int&& /*unused*/) noexcept {
  return ValueCategory::kConstRvalue;
}

template <typename T>
constexpr ValueCategory ForwardAndClassify(T&& value) noexcept {  // NOLINT
  return Classify(Forward<T>(value));
}

struct MoveTracker {
  bool moved = false;

  constexpr MoveTracker() = default;
  constexpr MoveTracker(const MoveTracker& /*unused*/) noexcept = default;
  constexpr MoveTracker(MoveTracker&& /*unused*/) noexcept : moved(true) {}
  constexpr MoveTracker& operator=(const MoveTracker&) noexcept = default;
  constexpr MoveTracker& operator=(MoveTracker&&) noexcept = default;
  constexpr ~MoveTracker() = default;
};

template <typename T>
constexpr MoveTracker ForwardToTracker(T&& value) noexcept {  // NOLINT
  return MoveTracker(Forward<T>(value));
}

}  // namespace

TEST_CASE("Forward preserves lvalue and const lvalue references",
          "[mystic][traits][detail][forward]") {
  int value = 10;
  const int const_value = 20;

  STATIC_REQUIRE(std::is_same_v<decltype(Forward<int&>(value)), int&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Forward<const int&>(value)), const int&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Forward<const int&>(const_value)), const int&>);

  REQUIRE(ForwardAndClassify(value) == ValueCategory::kLvalue);
  REQUIRE(ForwardAndClassify(const_value) == ValueCategory::kConstLvalue);
  REQUIRE(&Forward<int&>(value) == &value);
  REQUIRE(&Forward<const int&>(const_value) == &const_value);
}

TEST_CASE("Forward preserves rvalue and const rvalue references",
          "[mystic][traits][detail][forward]") {
  int value = 10;
  const int const_value = 20;

  STATIC_REQUIRE(std::is_same_v<decltype(Forward<int>(value)), int&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Forward<int&&>(value)), int&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Forward<const int>(const_value)), const int&&>);
  STATIC_REQUIRE(std::is_same_v<decltype(Forward<const int&&>(const_value)), const int&&>);

  REQUIRE(ForwardAndClassify(42) == ValueCategory::kRvalue);
  REQUIRE(ForwardAndClassify(static_cast<const int&&>(const_value)) == ValueCategory::kConstRvalue);
}

TEST_CASE("Forward triggers move for rvalues and copy for lvalues",
          "[mystic][traits][detail][forward]") {
  MoveTracker lvalue{};
  const MoveTracker copied = ForwardToTracker(lvalue);
  REQUIRE_FALSE(copied.moved);

  const MoveTracker moved = ForwardToTracker(MoveTracker{});
  REQUIRE(moved.moved);
}

TEST_CASE("Forward works in constant expressions and is noexcept",
          "[mystic][traits][detail][forward]") {
  STATIC_REQUIRE(ForwardAndClassify(123) == ValueCategory::kRvalue);

  constexpr auto kTestLvalue = []() constexpr noexcept {
    int x = 5;
    return ForwardAndClassify(x);
  };
  constexpr auto kTestConstLvalue = []() constexpr noexcept {
    const int x = 5;
    return ForwardAndClassify(x);
  };

  STATIC_REQUIRE(kTestLvalue() == ValueCategory::kLvalue);
  STATIC_REQUIRE(kTestConstLvalue() == ValueCategory::kConstLvalue);

  int x = 0;
  STATIC_REQUIRE(noexcept(Forward<int&>(x)));
  STATIC_REQUIRE(noexcept(Forward<int>(x)));
  STATIC_REQUIRE(noexcept(Forward<int>(0)));
}
