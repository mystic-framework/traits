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
/// @file is_scoped_enum.cppm
/// @brief This module contains the implementation of a type trait to check if a type is scoped
/// enum.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_scoped_enum;

import mystic.traits.integral_constant;
import mystic.traits.is_convertible;
import mystic.traits.is_enum;
import mystic.traits.underlying_type;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsScopedEnum.
/// @tparam T The type to check.
template <typename T, bool = IsEnumV<T>>
struct IsScopedEnumImpl : FalseType {};

/// @brief Specialization for IsScopedEnumImpl when T is an enum.
/// @tparam T The type to check.
template <typename T>
struct IsScopedEnumImpl<T, true> : BoolConstant<!IsConvertibleV<T, UnderlyingTypeT<T>>> {};

}  // namespace detail

/// @brief Type trait to check if a type is a scoped enum.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsScopedEnum : detail::IsScopedEnumImpl<T> {};

/// @brief Value alias for IsScopedEnum.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsScopedEnumV = IsScopedEnum<T>::Value;  // NOLINT

}  // namespace mystic::traits
