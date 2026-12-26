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
/// @file is_unbounded_array.cppm
/// @brief This module contains the implementation of a type trait to check if a type is unbounded
/// array.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_unbounded_array;

import mystic.traits.integral_constant;

namespace mystic::traits {

// NOLINTBEGIN(google-runtime-int,modernize-avoid-c-arrays)

/// @brief Type trait to check if a type is an unbounded array.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsUnboundedArray : FalseType {};

/// @brief Specialization of IsUnboundedArray for unbounded array types.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsUnboundedArray<T[]> : TrueType {};

/// @brief Value alias for IsUnboundedArray.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsUnboundedArrayV = IsUnboundedArray<T>::Value;  // NOLINT

// NOLINTEND(google-runtime-int,modernize-avoid-c-arrays)

}  // namespace mystic::traits
