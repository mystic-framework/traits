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
/// @file conditional.cppm
/// @brief This file contains the implementation of the conditional utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.conditional;

namespace mystic::traits {

/// @brief A utility that selects one of two types based on a boolean condition.
/// @tparam Cond The boolean condition.
/// @tparam T The type to select if the condition is true.
/// @tparam F The type to select if the condition is false.
export template <bool Cond, typename T, typename F>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Conditional {
  using Type = T;  ///< The type defined when Cond is true.
};

/// @brief Specialization of Conditional for the case when Cond is false.
/// @tparam T The type to select if the condition is true.
/// @tparam F The type to select if the condition is false.
template <typename T, typename F>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Conditional<false, T, F> {
  using Type = F;  ///< The type defined when Cond is false.
};

/// @brief Type alias for Conditional.
/// @tparam Cond The boolean condition.
/// @tparam T The type to select if the condition is true.
/// @tparam F The type to select if the condition is false.
export template <bool Cond, typename T, typename F>
using ConditionalT = Conditional<Cond, T, F>::Type;

}  // namespace mystic::traits
