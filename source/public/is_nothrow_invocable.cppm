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
/// @file is_nothrow_invocable.cppm
/// @brief This module contains the implementation of a type trait to check if a given type is
/// nothrow invocable with specified argument types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_nothrow_invocable;

import mystic.traits.detail.declval;
import mystic.traits.detail.do_invoke;
import mystic.traits.integral_constant;
import mystic.traits.void_t;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsNothrowInvocable.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
template <typename /* Enable */, typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableImpl : FalseType {};

template <typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableImpl<
    VoidT<decltype(detail::DoInvoke(detail::Declval<F>(), detail::Declval<Args>()...))>,
    F,
    Args...>
    : BoolConstant<noexcept(detail::DoInvoke(detail::Declval<F>(), detail::Declval<Args>()...))> {};

}  // namespace detail

/// @brief Type trait to check if a given type is nothrow invocable with specified argument types.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
export template <typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocable
    : detail::IsNothrowInvocableImpl<void, F, Args...> {};

/// @brief Value alias for IsNothrowInvocable.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
export template <typename F, typename... Args>
inline constexpr bool IsNothrowInvocableV = IsNothrowInvocable<F, Args...>::Value;  // NOLINT

}  // namespace mystic::traits
