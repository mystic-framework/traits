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
/// @file invoke_result.cppm
/// @brief This module contains the implementation of a type trait to get the result type of
/// invoking a given type with specified argument types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.invoke_result;

import mystic.traits.detail.declval;
import mystic.traits.detail.do_invoke;
import mystic.traits.integral_constant;
import mystic.traits.void_t;

namespace mystic::traits {

namespace detail {

/// @brief Helper for InvokeResult.
/// @tparam T The type to check.
/// @tparam Args The argument types to check against.
template <typename /* Enable */, typename T, typename... Args>
struct InvokeResultImpl {};

template <typename T, typename... Args>
struct InvokeResultImpl<
    VoidT<decltype(detail::DoInvoke(detail::Declval<T>(), detail::Declval<Args>()...))>,
    T,
    Args...> {
  using Type = decltype(detail::DoInvoke(detail::Declval<T>(), detail::Declval<Args>()...));
};

}  // namespace detail

/// @brief Type trait to get the result type of invoking a given type with specified argument types.
/// @tparam T The type to check.
/// @tparam Args The argument types to check against.
export template <typename T, typename... Args>
struct MYSTIC_TRAITS_TYPE_VISIBILITY InvokeResult : detail::InvokeResultImpl<void, T, Args...> {};

/// @brief Type alias for InvokeResult.
/// @tparam T The type to check.
/// @tparam Args The argument types to check against.
export template <typename T, typename... Args>
using InvokeResultT = typename InvokeResult<T, Args...>::Type;

}  // namespace mystic::traits
