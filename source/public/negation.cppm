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
/// @file negation.cppm
/// @brief This module contains the implementation of a type trait that represents logical NOT of
/// another type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.negation;

import mystic.traits.integral_constant;

namespace mystic::traits {

/// @brief Type trait that represents the logical NOT of another type trait.
/// @tparam Trait The type trait to evaluate.
export template <typename Trait>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Negation : BoolConstant<!bool(Trait::Value)> {};

/// @brief Value alias for Negation.
/// @tparam Trait The type trait to evaluate.
export template <typename Trait>
inline constexpr bool NegationV = Negation<Trait>::Value;  // NOLINT

}  // namespace mystic::traits
