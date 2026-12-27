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
/// @file underlying_type.cppm
/// @brief This module contains the implementation of a type trait to get the underlying type of an
/// enumeration.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.underlying_type;

import mystic.traits.is_enum;

namespace mystic::traits {

/// @brief Type trait to get the underlying type of an enumeration.
/// @tparam T The enumeration type.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY UnderlyingType {
  static_assert(IsEnumV<T>, "UnderlyingType can only be used with enumeration types.");
  using Type = __underlying_type(T);
};

/// @brief Type alias for `UnderlyingType`.
/// @tparam T The enumeration type.
export template <typename T>
using UnderlyingTypeT = UnderlyingType<T>::Type;

}  // namespace mystic::traits
