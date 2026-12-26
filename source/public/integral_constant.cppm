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
/// @file integral_constant.cppm
/// @brief This module contains the implementation of the integral_constant trait, which is a
/// compile-time constant wrapper for integral types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief A compile-time constant wrapper for integral types.
/// @tparam T The integral type.
/// @tparam V The value of the constant.
export template <typename T, T V>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IntegralConstant {
  // NOLINTNEXTLINE(readability-identifier-naming)
  static constexpr T Value = V;         ///< The value of the constant.
  using ValueType = T;                  ///< The type of the constant.
  using Type = IntegralConstant<T, V>;  ///< The type of the constant wrapper.

  /// @brief Implicit conversion operator to the underlying value type.
  /// @return The value of the constant.
  // NOLINTNEXTLINE(google-explicit-constructor,misc-explicit-constructor)
  constexpr operator ValueType() const noexcept { return Value; }

  /// @brief Function call operator to return the value of the constant.
  /// @return The value of the constant.
  constexpr ValueType operator()() const noexcept { return Value; }
};

/// @brief An alias of IntegralConstant for the boolean type.
/// @tparam B The value of the constant.
export template <bool B>
using BoolConstant = IntegralConstant<bool, B>;

/// @brief An alias of BoolConstant for the true value.
export using TrueType = BoolConstant<true>;

/// @brief An alias of BoolConstant for the false value.
export using FalseType = BoolConstant<false>;

}  // namespace mystic::traits
