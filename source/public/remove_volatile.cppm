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
/// @file remove_volatile.cppm
/// @brief This module contains the implementation of a type trait to remove volatile-qualification
/// from a type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.remove_volatile;

namespace mystic::traits {

/// @brief Type trait to remove volatile-qualification from a type.
/// @tparam T The type to remove volatile-qualification from.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveVolatile {
  using Type = T;
};

/// @brief Specialization of RemoveVolatile for volatile-qualified types.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveVolatile<volatile T> {
  using Type = T;
};

/// @brief Type alias for RemoveVolatile.
/// @tparam T The type to remove volatile-qualification from.
export template <typename T>
using RemoveVolatileT = RemoveVolatile<T>::Type;

}  // namespace mystic::traits
