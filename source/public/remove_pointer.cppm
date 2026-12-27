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
/// @file remove_pointer.cppm
/// @brief This module contains the implementation of a type trait to remove pointer from a type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.remove_pointer;

import mystic.traits.remove_cv;

namespace mystic::traits {

namespace detail {

/// @brief Helper for RemovePointer.
/// @tparam T The type to remove pointer from.
/// @tparam U The type after removing cv-qualifiers from T.
template <typename T, typename U>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemovePointerImpl {
  using Type = T;
};

/// @brief Specialization of RemovePointerImpl for pointer types.
/// @tparam T The type to remove pointer from.
/// @tparam U The type after removing cv-qualifiers from T.
template <typename T, typename U>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemovePointerImpl<T, U*> {
  using Type = U;
};

}  // namespace detail

/// @brief Type trait to remove pointer from a type.
/// @tparam T The type to remove pointer from.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemovePointer : detail::RemovePointerImpl<T, RemoveCvT<T>> {};

/// @brief Type alias for RemovePointer.
/// @tparam T The type to remove pointer from.
export template <typename T>
using RemovePointerT = RemovePointer<T>::Type;

}  // namespace mystic::traits
