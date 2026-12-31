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
/// @file is_constant_evaluated.test.cpp
/// @brief This file contains tests for the `IsConstantEvaluated` function.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.is_constant_evaluated;

using mystic::traits::IsConstantEvaluated;

namespace {

constexpr int SelectValue(int constant_value, int runtime_value) noexcept {
  if (IsConstantEvaluated()) {
    return constant_value;
  }
  return runtime_value;
}

consteval int MustBeConstantEvaluated() noexcept {
  return IsConstantEvaluated() ? 1 : 0;
}

}  // namespace

TEST_CASE("IsConstantEvaluated returns true in constant expressions",
          "[mystic][traits][is_constant_evaluated]") {
  STATIC_REQUIRE(IsConstantEvaluated());
  STATIC_REQUIRE(SelectValue(42, -1) == 42);
  STATIC_REQUIRE(MustBeConstantEvaluated() == 1);

  constexpr int kValue = SelectValue(10, 20);
  STATIC_REQUIRE(kValue == 10);

  int buffer[IsConstantEvaluated() ? 3 : 1] = {};  // NOLINT
  STATIC_REQUIRE(sizeof(buffer) == 3 * sizeof(int));
}

TEST_CASE("IsConstantEvaluated returns false in runtime contexts",
          "[mystic][traits][is_constant_evaluated]") {
  int runtime_result = SelectValue(42, -1);  // NOLINT
  REQUIRE(runtime_result == -1);

  bool called_at_runtime = false;
  const auto check = [&]() noexcept -> bool {
    called_at_runtime = true;
    return IsConstantEvaluated();
  };
  REQUIRE(called_at_runtime == false);
  REQUIRE_FALSE(check());
  REQUIRE(called_at_runtime);
}

TEST_CASE("IsConstantEvaluated signature and noexcept properties",
          "[mystic][traits][is_constant_evaluated]") {
  STATIC_REQUIRE(std::is_same_v<decltype(IsConstantEvaluated()), bool>);
  STATIC_REQUIRE(noexcept(IsConstantEvaluated()));
}
