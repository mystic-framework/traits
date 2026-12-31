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
/// @file common_type.cppm
/// @brief This module contains the implementation of a type trait to get the common type of
/// multiple types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.common_type;

import mystic.traits.detail.declval;
import mystic.traits.decay;
import mystic.traits.enable_if;
import mystic.traits.is_same;
import mystic.traits.type_identity;

namespace mystic::traits {

// Forward Declaration
export template <typename...>
struct MYSTIC_TRAITS_TYPE_VISIBILITY CommonType;

namespace detail {

/// --- Structs to resolve path of finding common type ---
struct FailPath {};
struct ConstRefPath : FailPath {};
struct TernaryPath : ConstRefPath {};

/// No common type found.
struct NoCommonType {};

/// --- Overloads to resolve common type ---
template <typename T, typename U>
auto ResolveCommonType(TernaryPath)
    -> TypeIdentity<DecayT<decltype(true ? Declval<T>() : Declval<U>())>>;

template <typename T, typename U>
auto ResolveCommonType(ConstRefPath)
    -> TypeIdentity<DecayT<decltype(true ? Declval<const T&>() : Declval<const U&>())>>;

template <typename T, typename U>
auto ResolveCommonType(FailPath) -> TypeIdentity<NoCommonType>;

/// If not NoCommonType, expose `Type`.
template <typename T, typename = void>
struct ExposeCommonType {};

template <typename T>
struct ExposeCommonType<T, EnableIfT<!IsSameV<typename T::Type, NoCommonType>>> {
  using Type = T::Type;
};

/// --- Pair Resolution ---
// Not decayed, decay types and try again.
template <typename T, typename U, bool = IsSameV<T, DecayT<T>> && IsSameV<U, DecayT<U>>>
struct CommonTypePair : CommonType<DecayT<T>, DecayT<U>> {};
// Decayed, try ternary operator.
template <typename T, typename U>
struct CommonTypePair<T, U, true>
    : ExposeCommonType<decltype(ResolveCommonType<T, U>(TernaryPath{}))> {};

/// Concept to check if a common type exists between two types.
template <typename T, typename U>
concept HasCommonType = requires { typename CommonType<T, U>::Type; };

/// --- Helper for CommonType ---
// main
template <typename...>
struct CommonTypeImpl {};
// one
template <typename T>
struct CommonTypeImpl<T> : CommonTypePair<T, T> {};
// two
template <typename T, typename U>
struct CommonTypeImpl<T, U> : CommonTypePair<T, U> {};
// variadic
template <typename T, typename U, typename V, typename... Rest>
  requires HasCommonType<T, U>
struct CommonTypeImpl<T, U, V, Rest...> : CommonType<typename CommonType<T, U>::Type, V, Rest...> {
};

}  // namespace detail

/// @brief Type trait to get the common type of multiple types.
/// @tparam Ts The types to get the common type of.
template <typename... Ts>
struct MYSTIC_TRAITS_TYPE_VISIBILITY CommonType : detail::CommonTypeImpl<Ts...> {};

/// @brief Type alias for CommonType.
/// @tparam Ts The types to get the common type of.
export template <typename... Ts>
using CommonTypeT = CommonType<Ts...>::Type;

}  // namespace mystic::traits
