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
/// @file remove_extent.cppm
/// @brief This module contains the implementation of a type trait to remove all dimension of an
/// array type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.remove_all_extent;

namespace mystic::traits {

// NOLINTBEGIN(google-runtime-int,modernize-avoid-c-arrays)

/// @brief Type trait to remove all dimensions of an array type.
/// @tparam T The type to remove the extent from.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveAllExtent {
  using Type = T;
};

/// @brief Specialization for unbounded array types.
/// @tparam T The type of the array elements.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveAllExtent<T[]> {
  using Type = RemoveAllExtent<T>::Type;
};

/// @brief Specialization for bounded array types.
/// @tparam T The type of the array elements.
/// @tparam N The size of the array.
template <typename T, unsigned long long N>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveAllExtent<T[N]> {
  using Type = RemoveAllExtent<T>::Type;
};

/// @brief Type alias for RemoveAllExtent.
/// @tparam T The type to remove the extent from.
export template <typename T>
using RemoveAllExtentT = RemoveAllExtent<T>::Type;

// NOLINTEND(google-runtime-int,modernize-avoid-c-arrays)

}  // namespace mystic::traits
