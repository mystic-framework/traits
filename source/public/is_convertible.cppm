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
/// @file is_convertible.cppm
/// @brief This module contains the implementation of a type trait to check if a type is convertible
/// to another type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_convertible;

import mystic.traits.integral_constant;

namespace mystic::traits {

#if defined(__clang__) || defined(__GNUC__)
#  define MYSTIC_BUILTIN_IS_CONVERTIBLE(T, U) __is_convertible(T, U)
#elif defined(_MSC_VER)
#  define MYSTIC_BUILTIN_IS_CONVERTIBLE(T, U) __is_convertible_to(T, U)
#else
#  error "IsConvertible is not supported on this compiler."
#endif

/// @brief Type trait to check if a type is convertible to another type.
/// @tparam From The source type.
/// @tparam To The target type.
export template <typename From, typename To>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsConvertible
    : BoolConstant<MYSTIC_BUILTIN_IS_CONVERTIBLE(From, To)> {};

/// @brief Value alias for IsConvertible.
/// @tparam From The source type.
/// @tparam To The target type.
export template <typename From, typename To>
inline constexpr bool IsConvertibleV = IsConvertible<From, To>::Value;  // NOLINT

#undef MYSTIC_BUILTIN_IS_CONVERTIBLE

}  // namespace mystic::traits
