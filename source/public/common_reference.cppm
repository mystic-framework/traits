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
/// @file common_reference.cppm
/// @brief This module contains the implementation of a type trait to get the common reference type
/// of multiple types.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.common_reference;

import mystic.traits.add_const;
import mystic.traits.add_lvalue_reference;
import mystic.traits.add_rvalue_reference;
import mystic.traits.add_volatile;
import mystic.traits.basic_common_reference;
import mystic.traits.common_type;
import mystic.traits.conditional;
import mystic.traits.enable_if;
import mystic.traits.is_const;
import mystic.traits.is_convertible;
import mystic.traits.is_reference;
import mystic.traits.is_volatile;
import mystic.traits.remove_reference;
import mystic.traits.remove_cvref;
import mystic.traits.void_t;

namespace mystic::traits {

namespace detail {

/// Similar to Declval, but returns a value of type T instead of an rvalue reference to T.
template <typename T>
T Val() noexcept;

/// Type of conditional operator applied to T and U.
template <typename T, typename U>
using CondResT = decltype(false ? Val<T>() : Val<U>());

/// Copies the cv-qualifiers from From to To.
template <typename From, typename To>
struct CopyCv {
 private:
  using WithConst = ConditionalT<IsConstV<From>, AddConstT<To>, To>;

 public:
  using Type = ConditionalT<IsVolatileV<From>, AddVolatileT<WithConst>, WithConst>;
};

template <typename From, typename To>
using CopyCvT = CopyCv<From, To>::Type;

/// Applies the cv and reference qualifiers of T to U.
// no refs
template <typename T>
struct QualOf {
  template <typename U>
  using Apply = CopyCvT<T, U>;
};
// lvalue refs
template <typename T>
struct QualOf<T&> {
  template <typename U>
  using Apply = AddLvalueReferenceT<CopyCvT<T, U>>;
};
// rvalue refs
template <typename T>
struct QualOf<T&&> {
  template <typename U>
  using Apply = AddRvalueReferenceT<CopyCvT<T, U>>;
};

/// Try to resolve with CommonType
template <typename T, typename U, typename = void>
struct ResolveWithCommonType {};

template <typename T, typename U>
struct ResolveWithCommonType<T, U, VoidT<CommonTypeT<T, U>>> {
  using Type = CommonTypeT<T, U>;
};

/// Try to resolve with Conditional operator
template <typename T, typename U, typename = void>
struct ResolveWithConditional : ResolveWithCommonType<T, U> {};

template <typename T, typename U>
struct ResolveWithConditional<T, U, VoidT<CondResT<T, U>>> {
  using Type = CondResT<T, U>;
};

/// Try to resolve with BasicCommonReference
template <typename T, typename U, typename = void>
struct ResolveWithBasicCommonRef : ResolveWithConditional<T, U> {};

template <typename T, typename U>
using BasicCommonRefT = BasicCommonReference<RemoveCvrefT<T>,
                                             RemoveCvrefT<U>,
                                             QualOf<T>::template Apply,
                                             QualOf<U>::template Apply>::Type;

template <typename T, typename U>
struct ResolveWithBasicCommonRef<T, U, VoidT<BasicCommonRefT<T, U>>> {
  using Type = BasicCommonRefT<T, U>;
};

/// Try to resolve with simple common reference.
template <typename T, typename U, typename = void>
struct ResolveWithSimpleCommonRef {};

// Lvalue x Lvalue
template <typename T, typename U>
using LvalueCondResT = CondResT<CopyCvT<T, U>&, CopyCvT<U, T>&>;

template <typename T, typename U>
struct ResolveWithSimpleCommonRef<T&, U&, EnableIfT<IsReferenceV<LvalueCondResT<T, U>>>> {
  using Type = LvalueCondResT<T, U>;
};

// Rvalue x Rvalue
template <typename T, typename U>
using RvalueCandidate = RemoveReferenceT<typename ResolveWithSimpleCommonRef<T&, U&>::Type>&&;

template <typename T, typename U>
struct ResolveWithSimpleCommonRef<T&&,
                                  U&&,
                                  EnableIfT<IsConvertibleV<T&&, RvalueCandidate<T, U>> &&
                                            IsConvertibleV<U&&, RvalueCandidate<T, U>>>> {
  using Type = RvalueCandidate<T, U>;
};

// Lvalue x Rvalue
template <typename T, typename U>
struct ResolveWithSimpleCommonRef<
    T&,
    U&&,
    EnableIfT<IsConvertibleV<U&&, typename ResolveWithSimpleCommonRef<T&, const U&>::Type>>> {
  using Type = ResolveWithSimpleCommonRef<T&, const U&>::Type;
};

// Rvalue x Lvalue <=> Lvalue x Rvalue
template <typename T, typename U>
struct ResolveWithSimpleCommonRef<T&&, U&> : ResolveWithSimpleCommonRef<U&, T&&> {};

/// Try to resolve CommonReference.
// Simple Common Ref -> BasicCommonReference -> Conditional operator -> CommonType
template <typename T, typename U, typename = void>
struct ResolveCommonReference : ResolveWithBasicCommonRef<T, U> {};

// Use simple common ref only for types whose pointers are compatible.
template <typename T, typename U>
struct ResolveCommonReference<
    T,
    U,
    EnableIfT<IsConvertibleV<RemoveReferenceT<T>*,
                             RemoveReferenceT<typename ResolveWithSimpleCommonRef<T, U>::Type>*> &&
              IsConvertibleV<RemoveReferenceT<U>*,
                             RemoveReferenceT<typename ResolveWithSimpleCommonRef<T, U>::Type>*>>> {
  using Type = ResolveWithSimpleCommonRef<T, U>::Type;
};

/// Helper for CommonReference.
template <typename... Ts>
struct CommonReferenceImpl {};

// one
template <typename T>
struct CommonReferenceImpl<T> {
  using Type = T;
};

// two
template <typename T, typename U>
struct CommonReferenceImpl<T, U> : ResolveCommonReference<T, U> {};

// variadic
template <typename Void, typename T, typename U, typename... Rest>
struct FoldCommonReference {};

template <typename T, typename U, typename... Rest>
struct FoldCommonReference<VoidT<typename ResolveCommonReference<T, U>::Type>, T, U, Rest...>
    : CommonReferenceImpl<typename ResolveCommonReference<T, U>::Type, Rest...> {};

template <typename T, typename U, typename V, typename... Rest>
struct CommonReferenceImpl<T, U, V, Rest...> : FoldCommonReference<void, T, U, V, Rest...> {};

}  // namespace detail

/// @brief Type trait to get the common reference type of multiple types.
/// @tparam Ts The types to get the common reference type of.
export template <typename... Ts>
struct MYSTIC_TRAITS_TYPE_VISIBILITY CommonReference : detail::CommonReferenceImpl<Ts...> {};

/// @brief Type alias for CommonReference.
/// @tparam Ts The types to get the common reference type of.
export template <typename... Ts>
using CommonReferenceT = CommonReference<Ts...>::Type;

}  // namespace mystic::traits
