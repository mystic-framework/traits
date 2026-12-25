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
/// @file referenceable.cppm
/// @brief Internal helper to check if a type is referenceable (i.e., can be bound to a reference).
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.detail.referenceable;

import mystic.traits.integral_constant;
import mystic.traits.void_t;

namespace mystic::traits::detail {

/// @brief Helper struct to determine if a type is referenceable.
/// @tparam T The type to check.
export template <typename T, typename = void>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Referenceable : FalseType {};

/// @brief Specialization for types that can be bound to a reference.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Referenceable<T, VoidT<T&>> : TrueType {};

/// @brief Value alias for Referenceable.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool ReferenceableV = Referenceable<T>::Value;  // NOLINT

}  // namespace mystic::traits::detail
