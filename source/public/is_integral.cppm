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
/// @file is_integral.cppm
/// @brief This module contains the implementation of a type trait to check if a type is integral.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_integral;

import mystic.traits.integral_constant;
import mystic.traits.remove_cv;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsIntegral.
/// @tparam T The type to check.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsIntegralImpl : FalseType {};

/// --- Specialization of IsIntegralImpl for integral types ---
#define MYSTIC_DEFINE_FOR_TYPE(type) \
  template <>                        \
  struct MYSTIC_TRAITS_TYPE_VISIBILITY IsIntegralImpl<type> : TrueType {};

MYSTIC_DEFINE_FOR_TYPE(bool)
MYSTIC_DEFINE_FOR_TYPE(char)
MYSTIC_DEFINE_FOR_TYPE(signed char)
MYSTIC_DEFINE_FOR_TYPE(unsigned char)
MYSTIC_DEFINE_FOR_TYPE(wchar_t)
MYSTIC_DEFINE_FOR_TYPE(char8_t)
MYSTIC_DEFINE_FOR_TYPE(char16_t)
MYSTIC_DEFINE_FOR_TYPE(char32_t)
MYSTIC_DEFINE_FOR_TYPE(short)
MYSTIC_DEFINE_FOR_TYPE(unsigned short)
MYSTIC_DEFINE_FOR_TYPE(int)
MYSTIC_DEFINE_FOR_TYPE(unsigned int)
MYSTIC_DEFINE_FOR_TYPE(long)
MYSTIC_DEFINE_FOR_TYPE(unsigned long)
MYSTIC_DEFINE_FOR_TYPE(long long)
MYSTIC_DEFINE_FOR_TYPE(unsigned long long)

#undef MYSTIC_DEFINE_FOR_TYPE

}  // namespace detail

/// @brief Type trait to check if a type is integral.
/// @tparam T The type to check.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsIntegral : detail::IsIntegralImpl<RemoveCvT<T>> {};

/// @brief Value alias for IsIntegral.
/// @tparam T The type to check.
export template <typename T>
inline constexpr bool IsIntegralV = IsIntegral<T>::Value;  // NOLINT

}  // namespace mystic::traits
