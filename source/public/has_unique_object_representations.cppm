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
/// @file has_unique_object_representations.cppm
/// @brief This module contains the implementation of a type trait to check if a type has a unique
/// object representation.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.has_unique_object_representations;

import mystic.traits.integral_constant;
import mystic.traits.remove_cv;
import mystic.traits.remove_all_extent;

namespace mystic::traits {

/// @brief Type trait to check if a type has a unique object representation.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY HasUniqueObjectRepresentations
    : BoolConstant<__has_unique_object_representations(RemoveCvT<RemoveAllExtentT<T>>)> {};

/// @brief Value alias for HasUniqueObjectRepresentations.
/// @tparam T The type to check.
export template <typename T>
// NOLINTNEXTLINE
inline constexpr bool HasUniqueObjectRepresentationsV = HasUniqueObjectRepresentations<T>::Value;

}  // namespace mystic::traits
