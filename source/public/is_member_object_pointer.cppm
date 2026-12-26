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
/// @file is_member_object_pointer.cppm
/// @brief This module contains the implementation of a type trait to check if a type is member
/// object pointer.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_member_object_pointer;

import mystic.traits.integral_constant;
import mystic.traits.is_function;
import mystic.traits.remove_cv;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsMemberObjectPointer.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsMemberObjectPointerImpl : FalseType {};

/// @brief Specialization of IsMemberObjectPointerImpl for member object pointer type.
/// @tparam T The member object type.
/// @tparam U The class/struct type.
template <typename T, typename U>
struct MYSTIC_TRAITS_TYPE_VISIBILITY
    IsMemberObjectPointerImpl<T U::*> : BoolConstant<!IsFunctionV<T>> {};

}  // namespace detail

/// @brief Type trait to check if a type is member object pointer.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsMemberObjectPointer
    : detail::IsMemberObjectPointerImpl<RemoveCvT<T>> {};

/// @brief Value alias for IsMemberObjectPointer.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsMemberObjectPointerV = IsMemberObjectPointer<T>::Value;  // NOLINT

}  // namespace mystic::traits
