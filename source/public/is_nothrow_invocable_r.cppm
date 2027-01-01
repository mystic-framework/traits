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
/// @file is_nothrow_invocable_r.cppm
/// @brief This module contains the implementation of a type trait to check if a given type is
/// nothrow invocable with specified argument types with a specific return type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_nothrow_invocable_r;

import mystic.traits.detail.declval;
import mystic.traits.detail.do_invoke;
import mystic.traits.enable_if;
import mystic.traits.integral_constant;
import mystic.traits.is_convertible;
import mystic.traits.is_void;
import mystic.traits.void_t;

namespace mystic::traits {

namespace detail {

/// @brief Helper for IsNothrowInvocableR.
/// @tparam R The return type to check against.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
template <typename /* Enable */, typename R, typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableRImpl : FalseType {};

template <typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableRImpl<
    VoidT<decltype(detail::DoInvoke(detail::Declval<F>(), detail::Declval<Args>()...))>,
    void,
    F,
    Args...>
    : BoolConstant<noexcept(detail::DoInvoke(detail::Declval<F>(), detail::Declval<Args>()...))> {};

template <typename R, typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableRImpl<
    EnableIfT<!IsVoidV<R> && IsConvertibleV<decltype(detail::DoInvoke(detail::Declval<F>(),
                                                                      detail::Declval<Args>()...)),
                                            R>>,
    R,
    F,
    Args...>
    : BoolConstant<noexcept(detail::DoInvoke(detail::Declval<F>(), detail::Declval<Args>()...))> {};

}  // namespace detail

/// @brief Type trait to check if a given type is nothrow invocable with specified argument types
/// with a specific return type.
/// @tparam R The return type to check against.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
export template <typename R, typename F, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY IsNothrowInvocableR
    : detail::IsNothrowInvocableRImpl<void, R, F, Args...> {};

/// @brief Value alias for IsNothrowInvocableR.
/// @tparam R The return type to check against.
/// @tparam F The type to check for invocability.
/// @tparam Args The argument types to check against.
export template <typename R, typename F, typename... Args>
inline constexpr bool IsNothrowInvocableRV = IsNothrowInvocableR<R, F, Args...>::Value;  // NOLINT

}  // namespace mystic::traits
