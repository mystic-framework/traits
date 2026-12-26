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
/// @file is_nullptr.cppm
/// @brief This module contains the implementation of a type trait to check if a type is nullptr.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_nullptr;

import mystic.traits.integral_constant;
import mystic.traits.remove_cv;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsNullptr.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNullptrImpl : FalseType {};

/// @brief Specialization of IsNullptrImpl for nullptr type.
template <>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNullptrImpl<decltype(nullptr)> : TrueType {};

}  // namespace detail

/// @brief Type trait to check if a type is nullptr.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNullptr : detail::IsNullptrImpl<RemoveCvT<T>> {};

/// @brief Value alias for IsNullptr.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsNullptrV = IsNullptr<T>::Value;  // NOLINT

}  // namespace mystic::traits
