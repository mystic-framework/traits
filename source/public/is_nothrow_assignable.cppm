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
/// @file is_nothrow_assignable.cppm
/// @brief This module contains the implementation of a type trait to check if a type is
/// nothrow assignable to another type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_nothrow_assignable;

import mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief Type trait to check if a type is an nothrow assignable to another type.
/// @tparam To The type to check if it is assignable to.
/// @tparam From The type to check if it is assignable from.
export template <typename To, typename From>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowAssignable
    : BoolConstant<__is_nothrow_assignable(To, From)> {};

/// @brief Value alias for IsNothrowAssignable.
/// @tparam To The type to check if it is assignable to.
/// @tparam From The type to check if it is assignable from.
export template <typename To, typename From>
inline constexpr bool IsNothrowAssignableV = IsNothrowAssignable<To, From>::Value;  // NOLINT

}  // namespace mystic::traits
