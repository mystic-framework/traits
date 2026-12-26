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
/// @file extent.cppm
/// @brief This module contains the implementation of the extent type trait, which determines the
/// size of a specific dimension of an array type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.extent;

import mystic.traits.integral_constant;

namespace mystic::traits {

// NOLINTBEGIN(google-runtime-int,modernize-avoid-c-arrays)

/// @brief Type trait that determines the extent (size) of a specific dimension of an array type.
/// @tparam T The type to evaluate.
/// @tparam N The dimension index (0-based) for which to determine the extent.
export template <typename T, unsigned U = 0>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Extent : IntegralConstant<unsigned long long, 0> {};

/// @brief Specialization of Extent for unbound array types of dimension 0.
/// @tparam T The type of the array elements.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Extent<T[], 0> : IntegralConstant<unsigned long long, 0> {};

/// @brief Specialization of Extent for unbound array types of dimension greater than 0.
/// @tparam T The type of the array elements.
/// @tparam U The dimension index (0-based) for which to determine the extent.
template <typename T, unsigned U>
struct MYSTIC_TRAITS_TYPE_VISIBILITY
    Extent<T[], U> : IntegralConstant<unsigned long long, Extent<T, U - 1>::Value> {};

/// @brief Specialization of Extent for bound array types of dimension 0.
/// @tparam T The type of the array elements.
/// @tparam N The size of the array.
template <typename T, unsigned long long N>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Extent<T[N], 0> : IntegralConstant<unsigned long long, N> {};

/// @brief Specialization of Extent for bound array types of dimension greater than 0.
/// @tparam T The type of the array elements.
/// @tparam N The size of the array.
/// @tparam U The dimension index (0-based) for which to determine the extent.
template <typename T, unsigned long long N, unsigned U>
struct MYSTIC_TRAITS_TYPE_VISIBILITY
    Extent<T[N], U> : IntegralConstant<unsigned long long, Extent<T, U - 1>::Value> {};

/// @brief Value alias for Extent<T, U>.
/// @tparam T The type to evaluate.
/// @tparam U The dimension index (0-based) for which to determine the extent.
export template <typename T, unsigned U = 0>
inline constexpr unsigned long long ExtentV = Extent<T, U>::Value;  // NOLINT

// NOLINTEND(google-runtime-int,modernize-avoid-c-arrays)

}  // namespace mystic::traits
