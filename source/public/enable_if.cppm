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
/// @file enable_if.cppm
/// @brief This file contains the implementation of the enable_if utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.enable_if;

namespace mystic::traits {

/// @brief A utility that conditionally defines a type based on a boolean condition.
/// @tparam Cond The boolean condition.
/// @tparam T The type to define if the condition is true.
export template <bool Cond, typename T = void>
struct MYSTIC_TRAITS_TYPE_VISIBILITY EnableIf {};

/// @brief Specialization of EnableIf for the case when Cond is true.
/// @tparam T The type to define if the condition is true.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY EnableIf<true, T> {
  using Type = T;  ///< The type defined when Cond is true.
};

/// @brief Type alias for EnableIf.
/// @tparam Cond The boolean condition.
/// @tparam T The type to define if the condition is true.
export template <bool Cond, typename T = void>
using EnableIfT = EnableIf<Cond, T>::Type;

}  // namespace mystic::traits
