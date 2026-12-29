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
/// @file is_base_of.cppm
/// @brief This module contains the implementation of a type trait to check if a type is base of
/// another type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_base_of;

import mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief Type trait to check if a type is a base of another type.
/// @tparam Base The base type.
/// @tparam Derived The derived type.
export template <typename Base, typename Derived>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsBaseOf : BoolConstant<__is_base_of(Base, Derived)> {};

/// @brief Value alias for IsBaseOf.
/// @tparam Base The base type.
/// @tparam Derived The derived type.
export template <typename Base, typename Derived>
inline constexpr bool IsBaseOfV = IsBaseOf<Base, Derived>::Value;  // NOLINT

}  // namespace mystic::traits
