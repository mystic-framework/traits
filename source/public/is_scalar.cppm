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
/// @file is_scalar.cppm
/// @brief This module contains the implementation of a type trait to check if a type is scalar.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_scalar;

import mystic.traits.integral_constant;
import mystic.traits.is_arithmetic;
import mystic.traits.is_enum;
import mystic.traits.is_member_pointer;
import mystic.traits.is_nullptr;
import mystic.traits.is_pointer;

namespace mystic::traits {

/// @brief Type trait to check if a type is scalar.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsScalar
    : BoolConstant<IsArithmeticV<T> || IsEnumV<T> || IsPointerV<T> || IsMemberPointerV<T> ||
                   IsNullptrV<T>> {};

/// @brief Value alias for IsScalar.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsScalarV = IsScalar<T>::Value;  // NOLINT

}  // namespace mystic::traits
