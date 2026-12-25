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
/// @file rank.cppm
/// @brief This module contains the implementation of the rank type trait, which determines the
/// number of dimensions (rank) of an array type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.rank;

import mystic.traits.integral_constant;

namespace mystic::traits {

// NOLINTBEGIN(google-runtime-int,modernize-avoid-c-arrays)

/// @brief Type trait that determines the rank (number of dimensions) of an array type.
/// @tparam T The type to evaluate.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Rank : IntegralConstant<unsigned long long, 0> {};

/// @brief Specialization of Rank for unbound array types.
/// @tparam T The type of the array elements.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY
    Rank<T[]> : IntegralConstant<unsigned long long, 1 + Rank<T>::Value> {};

/// @brief Specialization of Rank for bound array types.
/// @tparam T The type of the array elements.
/// @tparam N The size of the array.
template <typename T, unsigned long long N>
struct MYSTIC_TRAITS_TYPE_VISIBILITY
    Rank<T[N]> : IntegralConstant<unsigned long long, 1 + Rank<T>::Value> {};

/// @brief Value alias for Rank<T>.
/// @tparam T The type to evaluate.
export template <typename T>
inline constexpr unsigned long long RankV = Rank<T>::Value;  // NOLINT

// NOLINTEND(google-runtime-int,modernize-avoid-c-arrays)

}  // namespace mystic::traits
