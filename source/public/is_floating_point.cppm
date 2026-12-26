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
/// @file is_floating_point.cppm
/// @brief This module contains the implementation of a type trait to check if a type is floating
/// point.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_floating_point;

import mystic.traits.integral_constant;
import mystic.traits.remove_cv;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsFloatingPoint.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsFloatingPointImpl : FalseType {};

/// --- Specialization of IsFloatingPointImpl for floating point types ---
#define MYSTIC_DEFINE_FOR_TYPE(type) \
  template <>                        \
  struct MYSTIC_TRAITS_TYPE_VISIBILITY IsFloatingPointImpl<type> : TrueType {};

MYSTIC_DEFINE_FOR_TYPE(float)
MYSTIC_DEFINE_FOR_TYPE(double)
MYSTIC_DEFINE_FOR_TYPE(long double)

#undef MYSTIC_DEFINE_FOR_TYPE

}  // namespace detail

/// @brief Type trait to check if a type is floating point.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsFloatingPoint : detail::IsFloatingPointImpl<RemoveCvT<T>> {};

/// @brief Value alias for IsFloatingPoint.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsFloatingPointV = IsFloatingPoint<T>::Value;  // NOLINT

}  // namespace mystic::traits
