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
/// @file is_volatile.cppm
/// @brief This module contains the implementation of a type trait to check if a type is
/// volatile-qualified.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_volatile;

import mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief Type trait to check if a type is volatile-qualified.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsVolatile : FalseType {};

/// @brief Specialization of IsVolatile for volatile-qualified types.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsVolatile<volatile T> : TrueType {};

/// @brief Value alias for IsVolatile.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsVolatileV = IsVolatile<T>::Value;  // NOLINT(readability-identifier-naming)

}  // namespace mystic::traits
