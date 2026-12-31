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
/// @file common_type.test.cpp
/// @brief This file contains tests for the `CommonType` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <cstddef>
#include <type_traits>

import mystic.traits.common_type;
import mystic.traits.is_same;

using mystic::traits::CommonType;
using mystic::traits::CommonTypeT;
using mystic::traits::IsSameV;

// NOLINTBEGIN
namespace {

template <typename... Ts>
concept HasType = requires { typename CommonType<Ts...>::Type; };

template <typename... Ts>
concept StdHasType = requires { typename std::common_type<Ts...>::type; };

/// Both lack a type, or both have the same one.
template <typename... Ts>
consteval bool MatchesStd() {
  if constexpr (HasType<Ts...> && StdHasType<Ts...>) {
    return IsSameV<CommonTypeT<Ts...>, std::common_type_t<Ts...>>;
  } else {
    return HasType<Ts...> == StdHasType<Ts...>;
  }
}

struct Unrelated1 {};
struct Unrelated2 {};

struct Base {};
struct Derived : Base {};

struct Source {};
struct Target {
  Target(Source);
};

struct ToInt {
  operator int() const;
};

struct Q;
struct P {
  P() = default;
  P(const Q&);
};
struct Q {
  Q() = default;
  Q(const P&);
};

struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(MoveOnly&&) = default;
};

// Only resolvable through the const lvalue path.
struct RefSource {
  operator MoveOnly&() const;
};

enum Unscoped { kUnscoped };
enum class Scoped { kValue };

// Types for user specializations.
struct users {};
struct UserB {};
struct UserC {};

}  // namespace
// NOLINTEND

template <>
struct mystic::traits::CommonType<users, UserB> {
  using Type = UserC;
};

TEST_CASE("CommonType arity", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(!HasType<>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int, long>, long>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int, long, double>, double>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<char, short, int, long, long long>, long long>);
  STATIC_REQUIRE(MatchesStd<>());
}

TEST_CASE("CommonType decays its arguments", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(IsSameV<CommonTypeT<int&>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<const volatile int&&>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int[3]>, int*>);  // NOLINT
  STATIC_REQUIRE(IsSameV<CommonTypeT<void()>, void (*)()>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<const int, volatile int>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int&, const int&>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int[3], int[5]>, int*>);            // NOLINT
  STATIC_REQUIRE(IsSameV<CommonTypeT<int[3], const int*>, const int*>);  // NOLINT
  STATIC_REQUIRE(IsSameV<CommonTypeT<void(), void()>, void (*)()>);
  STATIC_REQUIRE(MatchesStd<int[3], int*>());  // NOLINT
}

TEST_CASE("CommonType conversions", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(IsSameV<CommonTypeT<char, short>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<char, char>, char>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<float, int>, float>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int, unsigned>, unsigned>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<Base*, Derived*>, Base*>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int*, const int*>, const int*>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<int*, void*>, void*>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<std::nullptr_t, int*>, int*>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<Unscoped, int>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<Scoped, Scoped>, Scoped>);
  STATIC_REQUIRE(MatchesStd<int, unsigned long>());
}

TEST_CASE("CommonType has no Type on failure", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(!HasType<Unrelated1, Unrelated2>);
  STATIC_REQUIRE(!HasType<int, int*>);
  STATIC_REQUIRE(!HasType<Scoped, int>);
  STATIC_REQUIRE(!HasType<int*, long*>);
  STATIC_REQUIRE(!HasType<int, int*, long>);
  STATIC_REQUIRE(!HasType<int, long, int*>);
  STATIC_REQUIRE(!HasType<int, long, double, Unrelated1, int>);
}

TEST_CASE("CommonType with void", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(IsSameV<CommonTypeT<void>, void>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<void, void>, void>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<void, const void>, void>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<void, void, void>, void>);
  STATIC_REQUIRE(!HasType<void, int>);
  STATIC_REQUIRE(!HasType<int, void>);
}

TEST_CASE("CommonType with class types", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(IsSameV<CommonTypeT<Source, Target>, Target>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<Target, Source>, Target>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<ToInt, int>, int>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<Base, Derived>, Base>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<MoveOnly, MoveOnly>, MoveOnly>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<MoveOnly, RefSource>, MoveOnly>);
  STATIC_REQUIRE(!HasType<P, Q>);
  STATIC_REQUIRE(MatchesStd<MoveOnly, RefSource>());
  STATIC_REQUIRE(MatchesStd<P, Q>());
}

TEST_CASE("CommonType depends on order", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(!HasType<int*, long*, void*>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<void*, int*, long*>, void*>);
  STATIC_REQUIRE(MatchesStd<int*, long*, void*>());
  STATIC_REQUIRE(MatchesStd<void*, int*, long*>());
}

TEST_CASE("CommonType user specializations", "[mystic][traits][common_type]") {
  STATIC_REQUIRE(IsSameV<CommonTypeT<users, UserB>, UserC>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<users&, const UserB&>, UserC>);
  STATIC_REQUIRE(IsSameV<CommonTypeT<users, UserB, UserC>, UserC>);
  STATIC_REQUIRE(!HasType<UserB, users>);
}
