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
/// @file is_nothrow_convertible.cppm
/// @brief This module contains the implementation of a type trait to check if a type is nothrow
/// convertible to another type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_nothrow_convertible;

import mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief Type trait to check if a type is nothrow convertible to another type.
/// @tparam From The source type.
/// @tparam To The target type.
export template <typename From, typename To>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowConvertible
    : BoolConstant<__is_nothrow_convertible(From, To)> {};

/// @brief Value alias for IsNothrowConvertible.
/// @tparam From The source type.
/// @tparam To The target type.
export template <typename From, typename To>
inline constexpr bool IsNothrowConvertibleV = IsNothrowConvertible<From, To>::Value;  // NOLINT

}  // namespace mystic::traits
