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
/// @file do_invoke.cppm
/// @brief This module contains internal DoInvoke which implements INVOKE.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

export module mystic.traits.detail.do_invoke;

import mystic.traits.integral_constant;
import mystic.traits.decay;
import mystic.traits.detail.forward;
import mystic.traits.is_base_of;
import mystic.traits.is_member_function_pointer;
import mystic.traits.is_member_object_pointer;
import mystic.traits.is_same;

// Forward declaration for mystic::ReferenceWrapper
extern "C++" {
namespace mystic {
template <typename T>
class ReferenceWrapper;
}
}

namespace mystic::traits::detail {

/// Trait to detect if a type is a mystic::ReferenceWrapper.
template <typename T>
inline constexpr bool IsReferenceWrapperV = false;  // NOLINT

template <typename T>
inline constexpr bool IsReferenceWrapperV<mystic::ReferenceWrapper<T>> = true;  // NOLINT

/// `MemberClass` to extract owning class type from pointer-to-member.
template <typename T, typename = void>
struct MemberClass {};

template <typename R, typename C>
struct MemberClass<R C::*> {
  using Type = C;
};

// Value alias
template <typename T>
using MemberClassT = MemberClass<DecayT<T>>::Type;

/// Predicate Helpers
template <typename F>
using IsMemFnPred = IsMemberFunctionPointer<DecayT<F>>;

template <typename F>
using IsMemObjPred = IsMemberObjectPointer<DecayT<F>>;

/// Checks if a pointer-to-member F is owned by a class same as/or base of T.
template <typename F, typename T, bool IsMem = false>
struct IsBaseMatchImpl : FalseType {};

// IsSame is needed for unions, where IsBaseOf<U, U> is false
template <typename F, typename T>
struct IsBaseMatchImpl<F, T, true>
    : IntegralConstant<bool,
                       IsSame<MemberClassT<F>, DecayT<T>>::Value ||
                           IsBaseOf<MemberClassT<F>, DecayT<T>>::Value> {};

template <typename F, typename T>
struct IsBaseMatch : IsBaseMatchImpl<F, T, (IsMemFnPred<F>::Value || IsMemObjPred<F>::Value)> {};

// Value alias
template <typename F, typename T>
inline constexpr bool IsBaseMatchV = IsBaseMatch<F, T>::Value;  // NOLINT

/// Tags for 7 INVOKE categories
struct MemFnBaseTag {};
struct MemFnWrapTag {};
struct MemFnPtrTag {};
struct MemObjBaseTag {};
struct MemObjWrapTag {};
struct MemObjPtrTag {};
struct OtherTag {};

/// Tag selector/dispatcher for INVOKE categories
template <typename F,
          typename T,
          bool IsMemFn = IsMemFnPred<F>::Value,
          bool IsMemObj = IsMemObjPred<F>::Value,
          bool IsWrap = IsReferenceWrapperV<DecayT<T>>,
          bool IsBase = IsBaseMatchV<F, T>>
struct InvokeTagSelector {
  using Type = OtherTag;
};

// member fn - object or base ref
template <typename F, typename T, bool IsWrap>
struct InvokeTagSelector<F, T, true, false, IsWrap, true> {
  using Type = MemFnBaseTag;
};

// member fn - mystic::ReferenceWrapper
template <typename F, typename T>
struct InvokeTagSelector<F, T, true, false, true, false> {
  using Type = MemFnWrapTag;
};

// member fn - pointer
template <typename F, typename T>
struct InvokeTagSelector<F, T, true, false, false, false> {
  using Type = MemFnPtrTag;
};

// member obj - object or base ref
template <typename F, typename T, bool IsWrap>
struct InvokeTagSelector<F, T, false, true, IsWrap, true> {
  using Type = MemObjBaseTag;
};

// member obj - mystic::ReferenceWrapper
template <typename F, typename T>
struct InvokeTagSelector<F, T, false, true, true, false> {
  using Type = MemObjWrapTag;
};

// member obj - pointer
template <typename F, typename T>
struct InvokeTagSelector<F, T, false, true, false, false> {
  using Type = MemObjPtrTag;
};

/// INVOKE impl
// MemFnBaseTag: (t1.*f)(args...)
template <typename F, typename T, typename... Args>
constexpr auto DoInvokeImpl(MemFnBaseTag, F&& f, T&& t1, Args&&... args) noexcept(
    noexcept((detail::Forward<T>(t1).*detail::Forward<F>(f))(detail::Forward<Args>(args)...)))
    -> decltype((detail::Forward<T>(t1).*detail::Forward<F>(f))(detail::Forward<Args>(args)...)) {
  return (detail::Forward<T>(t1).*detail::Forward<F>(f))(detail::Forward<Args>(args)...);
}

// MemFnWrapTag: (t1.Get().*f)(args...)
template <typename F, typename T, typename... Args>
constexpr auto DoInvokeImpl(MemFnWrapTag, F&& f, T&& t1, Args&&... args) noexcept(
    noexcept((detail::Forward<T>(t1).Get().*detail::Forward<F>(f))(detail::Forward<Args>(args)...)))
    -> decltype((detail::Forward<T>(t1).Get().*
                 detail::Forward<F>(f))(detail::Forward<Args>(args)...)) {
  return (detail::Forward<T>(t1).Get().*detail::Forward<F>(f))(detail::Forward<Args>(args)...);
}

// MemFnPtrTag: ((*t1).*f)(args...)
template <typename F, typename T, typename... Args>
constexpr auto DoInvokeImpl(MemFnPtrTag, F&& f, T&& t1, Args&&... args) noexcept(
    noexcept(((*detail::Forward<T>(t1)).*detail::Forward<F>(f))(detail::Forward<Args>(args)...)))
    -> decltype(((*detail::Forward<T>(t1)).*
                 detail::Forward<F>(f))(detail::Forward<Args>(args)...)) {
  return ((*detail::Forward<T>(t1)).*detail::Forward<F>(f))(detail::Forward<Args>(args)...);
}

// MemObjBaseTag: t1.*f
template <typename F, typename T>
constexpr auto DoInvokeImpl(MemObjBaseTag, F&& f, T&& t1) noexcept(noexcept(detail::Forward<T>(t1).*
                                                                            detail::Forward<F>(f)))
    -> decltype(detail::Forward<T>(t1).*detail::Forward<F>(f)) {
  return detail::Forward<T>(t1).*detail::Forward<F>(f);
}

// MemObjWrapTag: t1.Get().*f
template <typename F, typename T>
constexpr auto DoInvokeImpl(MemObjWrapTag, F&& f, T&& t1) noexcept(
    noexcept(detail::Forward<T>(t1).Get().*detail::Forward<F>(f)))
    -> decltype(detail::Forward<T>(t1).Get().*detail::Forward<F>(f)) {
  return detail::Forward<T>(t1).Get().*detail::Forward<F>(f);
}

// MemObjPtrTag: (*t1).*f
template <typename F, typename T>
constexpr auto DoInvokeImpl(MemObjPtrTag, F&& f, T&& t1) noexcept(
    noexcept((*detail::Forward<T>(t1)).*detail::Forward<F>(f)))
    -> decltype((*detail::Forward<T>(t1)).*detail::Forward<F>(f)) {
  return (*detail::Forward<T>(t1)).*detail::Forward<F>(f);
}

// OtherTag: f(args...)
template <typename F, typename... Args>
constexpr auto DoInvokeImpl(OtherTag, F&& f, Args&&... args) noexcept(
    noexcept(detail::Forward<F>(f)(detail::Forward<Args>(args)...)))
    -> decltype(detail::Forward<F>(f)(detail::Forward<Args>(args)...)) {
  return detail::Forward<F>(f)(detail::Forward<Args>(args)...);
}

/// DoInvoke: main entry point for INVOKE
// zero-arg
export template <typename F>
constexpr auto DoInvoke(F&& f) noexcept(noexcept(detail::DoInvokeImpl(OtherTag{},
                                                                      detail::Forward<F>(f))))
    -> decltype(detail::DoInvokeImpl(OtherTag{}, detail::Forward<F>(f))) {
  return detail::DoInvokeImpl(OtherTag{}, detail::Forward<F>(f));
}

// one or more args
export template <typename F, typename T, typename... Args>
constexpr auto DoInvoke(F&& f, T&& t1, Args&&... args) noexcept(
    noexcept(detail::DoInvokeImpl(typename InvokeTagSelector<F, T>::Type{},
                                  detail::Forward<F>(f),
                                  detail::Forward<T>(t1),
                                  detail::Forward<Args>(args)...)))
    -> decltype(detail::DoInvokeImpl(typename InvokeTagSelector<F, T>::Type{},
                                     detail::Forward<F>(f),
                                     detail::Forward<T>(t1),
                                     detail::Forward<Args>(args)...)) {
  return detail::DoInvokeImpl(typename InvokeTagSelector<F, T>::Type{},
                              detail::Forward<F>(f),
                              detail::Forward<T>(t1),
                              detail::Forward<Args>(args)...);
}

}  // namespace mystic::traits::detail
