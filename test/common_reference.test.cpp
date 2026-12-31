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
/// @file common_reference.test.cpp
/// @brief This file contains tests for the `CommonReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.basic_common_reference;
import mystic.traits.common_reference;
import mystic.traits.common_type;
import mystic.traits.is_same;

using mystic::traits::CommonReference;
using mystic::traits::CommonReferenceT;
using mystic::traits::IsSameV;

// NOLINTBEGIN
namespace {

template <typename... Ts>
concept HasType = requires { typename CommonReference<Ts...>::Type; };

template <typename... Ts>
concept StdHasType = requires { typename std::common_reference<Ts...>::type; };

/// Both lack a type, or both have the same one.
template <typename... Ts>
consteval bool MatchesStd() {
  if constexpr (HasType<Ts...> && StdHasType<Ts...>) {
    return IsSameV<CommonReferenceT<Ts...>, std::common_reference_t<Ts...>>;
  } else {
    return HasType<Ts...> == StdHasType<Ts...>;
  }
}

template <typename... Ts>
struct List {};

template <typename T>
using Quals = List<T,
                   T&,
                   T&&,
                   const T,
                   const T&,
                   const T&&,
                   volatile T&,
                   volatile T&&,
                   const volatile T&,
                   const volatile T&&>;

/// Every ordered pair from As x Bs matches std.
template <typename A, typename... Bs>
consteval bool RowMatches(List<Bs...>) {
  return (MatchesStd<A, Bs>() && ...);
}

template <typename... As, typename Bs>
consteval bool PairsMatch(List<As...>, Bs bs) {
  return (RowMatches<As>(bs) && ...);
}

struct Base {};
struct Derived : Base {};
struct Unrelated {};
struct Incomplete;

struct Source {};
struct Target {
  Target(Source);
};

struct ToIntRef {
  operator int&() const;
};

struct ToIntValue {
  operator int() const;
};

struct AmbiguousA;
struct AmbiguousB {
  AmbiguousB() = default;
  AmbiguousB(const AmbiguousA&);
};
struct AmbiguousA {
  AmbiguousA() = default;
  AmbiguousA(const AmbiguousB&);
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(MoveOnly&&) = default;
};

enum Unscoped { kUnscoped };
enum class Scoped { kValue };

// User BasicCommonReference: the result carries the qualifiers it was given.
struct Left {};
struct Right {};
template <typename T, typename U>
struct Qualified {};

// User BasicCommonReference without a Type: must fall through.
struct NoTypeA {};
struct NoTypeB : NoTypeA {};

// Proxy whose pointers are not compatible with the simple common reference.
struct Proxy {
  operator int&() const;
};

// User CommonType only.
struct OnlyCommonA {};
struct OnlyCommonB {};
struct OnlyCommonResult {};

}  // namespace

// Each mystic specialization has a std twin, so MatchesStd compares like with like.
template <template <typename> class TQ, template <typename> class UQ>
struct mystic::traits::BasicCommonReference<Left, Right, TQ, UQ> {
  using Type = Qualified<TQ<int>, UQ<int>>;
};
template <template <typename> class TQ, template <typename> class UQ>
struct std::basic_common_reference<Left, Right, TQ, UQ> {
  using type = Qualified<TQ<int>, UQ<int>>;
};

// Tries to override a pair that already has a simple common reference.
template <template <typename> class TQ, template <typename> class UQ>
struct mystic::traits::BasicCommonReference<Left, Left, TQ, UQ> {
  using Type = int;
};
template <template <typename> class TQ, template <typename> class UQ>
struct std::basic_common_reference<Left, Left, TQ, UQ> {
  using type = int;
};

template <template <typename> class TQ, template <typename> class UQ>
struct mystic::traits::BasicCommonReference<NoTypeA, NoTypeB, TQ, UQ> {};
template <template <typename> class TQ, template <typename> class UQ>
struct std::basic_common_reference<NoTypeA, NoTypeB, TQ, UQ> {};

template <template <typename> class TQ, template <typename> class UQ>
struct mystic::traits::BasicCommonReference<Proxy, int, TQ, UQ> {
  using Type = long;
};
template <template <typename> class TQ, template <typename> class UQ>
struct std::basic_common_reference<Proxy, int, TQ, UQ> {
  using type = long;
};

template <>
struct mystic::traits::CommonType<OnlyCommonA, OnlyCommonB> {
  using Type = OnlyCommonResult;
};
template <>
struct std::common_type<OnlyCommonA, OnlyCommonB> {
  using type = OnlyCommonResult;
};
// NOLINTEND

TEST_CASE("CommonReference arity", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(!HasType<>);
  STATIC_REQUIRE(MatchesStd<>());
  // A single argument is returned as is, without decay.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int>, int>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&&>, int&&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const volatile int&>, const volatile int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int[3]>, int[3]>);  // NOLINT
  STATIC_REQUIRE(IsSameV<CommonReferenceT<void()>, void()>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const void>, const void>);
}

TEST_CASE("CommonReference simple common reference", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&, const int&>, const int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const int&, volatile int&>, const volatile int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&&, int&&>, int&&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const int&&, volatile int&&>, const volatile int&&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&, int&&>, const int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&&, int&>, const int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&, const int&&>, const int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const int&&, int&>, const int&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Base&, Derived&>, Base&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Derived&&, const Base&>, const Base&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Base&&, Derived&&>, Base&&>);
  // Failed conditions fall through instead of erroring.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&, long&>, long>);
  STATIC_REQUIRE(MatchesStd<int&&, long&>());
  STATIC_REQUIRE(MatchesStd<volatile int&, int&&>());
}

TEST_CASE("CommonReference pointer compatibility", "[mystic][traits][common_reference]") {
  // int& is the conditional result, but Proxy* does not convert to int*, so the user
  // specialization wins. Hardcoded: older standard libraries lack this check.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Proxy&, int&>, long>);
  // Without a specialization the conditional operator still finds an answer.
  STATIC_REQUIRE(MatchesStd<ToIntRef&, int&>());
}

TEST_CASE("CommonReference BasicCommonReference", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Left, Right>, Qualified<int, int>>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Left&, const Right&&>, Qualified<int&, const int&&>>);
  STATIC_REQUIRE(
      IsSameV<CommonReferenceT<const Left, volatile Right&>, Qualified<const int, volatile int&>>);
  STATIC_REQUIRE(PairsMatch(Quals<Left>{}, Quals<Right>{}));
  // Cannot override a valid simple common reference.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Left&, const Left&>, const Left&>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<Left, Left>, int>);
  // No Type means the next step is tried.
  STATIC_REQUIRE(MatchesStd<NoTypeA, NoTypeB>());
  // Not symmetric unless the user specializes both orders.
  STATIC_REQUIRE(!HasType<Right, Left>);
  STATIC_REQUIRE(MatchesStd<Right, Left>());
}

TEST_CASE("CommonReference later steps", "[mystic][traits][common_reference]") {
  // Conditional operator.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int, int>, int>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<const Base, Derived>, const Base>);
  STATIC_REQUIRE(MatchesStd<Source, Target>());
  STATIC_REQUIRE(MatchesStd<ToIntValue&, int&>());
  STATIC_REQUIRE(MatchesStd<const Base&, Derived>());
  // CommonType.
  STATIC_REQUIRE(IsSameV<CommonReferenceT<OnlyCommonA, OnlyCommonB>, OnlyCommonResult>);
  STATIC_REQUIRE(PairsMatch(Quals<OnlyCommonA>{}, Quals<OnlyCommonB>{}));
}

TEST_CASE("CommonReference failure", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(!HasType<Base&, Unrelated&>);
  STATIC_REQUIRE(!HasType<int, int*>);
  STATIC_REQUIRE(!HasType<Scoped, int>);
  STATIC_REQUIRE(!HasType<AmbiguousA, AmbiguousB>);
  STATIC_REQUIRE(!HasType<void, int>);
  STATIC_REQUIRE(MatchesStd<AmbiguousA&, AmbiguousB&>());
  STATIC_REQUIRE(MatchesStd<void, int&>());
}

TEST_CASE("CommonReference variadic", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(IsSameV<CommonReferenceT<int&, const int&, volatile int&>, const volatile int&>);
  STATIC_REQUIRE(MatchesStd<int&, int&&, int&>());
  STATIC_REQUIRE(MatchesStd<Derived&, Base&, const Derived&>());
  STATIC_REQUIRE(MatchesStd<char, short, int, long, long long>());
  STATIC_REQUIRE(MatchesStd<void, const void, void>());
  // Failure in the first, middle and last position.
  STATIC_REQUIRE(!HasType<int, int*, long>);
  STATIC_REQUIRE(!HasType<int, long, int*, int>);
  STATIC_REQUIRE(!HasType<int, long, int*>);
  // Order matters.
  STATIC_REQUIRE(!HasType<int*, long*, void*>);
  STATIC_REQUIRE(IsSameV<CommonReferenceT<void*, int*, long*>, void*>);
  STATIC_REQUIRE(MatchesStd<int*, long*, void*>());
  STATIC_REQUIRE(MatchesStd<void*, int*, long*>());
}

TEST_CASE("CommonReference unusual types", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(MatchesStd<int (&)[3], int (&)[3]>());        // NOLINT
  STATIC_REQUIRE(MatchesStd<int (&)[3], const int (&)[3]>());  // NOLINT
  STATIC_REQUIRE(MatchesStd<int (&)[3], int (&)[5]>());        // NOLINT
  STATIC_REQUIRE(MatchesStd<int (&&)[3], int*>());             // NOLINT
  STATIC_REQUIRE(MatchesStd<void (&)(), void (&)()>());
  STATIC_REQUIRE(MatchesStd<void (&)(), void (*)()>());
  STATIC_REQUIRE(MatchesStd<int*&, const int*&>());
  STATIC_REQUIRE(MatchesStd<std::nullptr_t, int*&>());
  STATIC_REQUIRE(MatchesStd<Unscoped&, int&>());
  STATIC_REQUIRE(MatchesStd<Scoped&, const Scoped&>());
  STATIC_REQUIRE(MatchesStd<MoveOnly&, MoveOnly&&>());
  STATIC_REQUIRE(MatchesStd<MoveOnly, MoveOnly>());
  STATIC_REQUIRE(MatchesStd<Incomplete&, const Incomplete&>());
  STATIC_REQUIRE(MatchesStd<int Base::*&, int Derived::*&>());
}

TEST_CASE("CommonReference matches std across qualifiers", "[mystic][traits][common_reference]") {
  STATIC_REQUIRE(PairsMatch(Quals<int>{}, Quals<int>{}));
  STATIC_REQUIRE(PairsMatch(Quals<int>{}, Quals<long>{}));
  STATIC_REQUIRE(PairsMatch(Quals<long>{}, Quals<int>{}));
  STATIC_REQUIRE(PairsMatch(Quals<Base>{}, Quals<Base>{}));
  STATIC_REQUIRE(PairsMatch(Quals<Base>{}, Quals<Derived>{}));
  STATIC_REQUIRE(PairsMatch(Quals<Derived>{}, Quals<Base>{}));
  STATIC_REQUIRE(PairsMatch(Quals<Base>{}, Quals<Unrelated>{}));
  STATIC_REQUIRE(PairsMatch(Quals<int*>{}, Quals<const int*>{}));
}
