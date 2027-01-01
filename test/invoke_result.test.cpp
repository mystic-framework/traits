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
/// @file invoke_result.test.cpp
/// @brief This file contains tests for the `InvokeResult` trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.invoke_result;

using mystic::traits::InvokeResult;
using mystic::traits::InvokeResultT;

namespace {

int FreeAdd(int a, int b) {
  return a + b;
}
void FreeVoid() {}
int& FreeRef(int& x) {
  return x;
}

struct Functor {
  int operator()(int x) const { return x * 2; }
  double operator()(double x, double y) { return x + y; }
};

struct CallableObject {
  int value = 10;
};

struct MemberFunctions {
  int ConstMethod(int x) const { return x + 1; }
  int& RefMethod(int& x) { return x; }
  int data = 7;
};

struct Base {
  int value = 3;
};

struct Derived : Base {};

struct Unrelated {
  int value = 9;
};

template <typename T, typename... Args>
constexpr bool kHasTypeMember = requires { typename InvokeResult<T, Args...>::Type; };

}  // namespace

TEST_CASE("InvokeResult deduces return types for callables", "[mystic][traits][invoke_result]") {
  STATIC_REQUIRE(std::is_same_v<InvokeResult<decltype(&FreeAdd), int, int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&FreeVoid)>, void>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&FreeRef), int&>, int&>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<Functor, int>, int>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<Functor, double, double>, double>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<const Functor&, int>, int>);

  const auto lambda = [](int a) -> const int& {
    static int storage = 0;
    storage = a;
    return storage;
  };
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(lambda), int>, const int&>);
}

TEST_CASE("InvokeResult handles member pointers and object references",
          "[mystic][traits][invoke_result]") {
  STATIC_REQUIRE(
      std::is_same_v<
          InvokeResultT<decltype(&MemberFunctions::ConstMethod), const MemberFunctions&, int>,
          int>);
  STATIC_REQUIRE(
      std::is_same_v<
          InvokeResultT<decltype(&MemberFunctions::ConstMethod), const MemberFunctions*, int>,
          int>);
  STATIC_REQUIRE(
      std::is_same_v<InvokeResultT<decltype(&MemberFunctions::RefMethod), MemberFunctions&, int&>,
                     int&>);
  STATIC_REQUIRE(
      std::is_same_v<InvokeResultT<decltype(&MemberFunctions::data), MemberFunctions&>, int&>);
  STATIC_REQUIRE(
      std::is_same_v<InvokeResultT<decltype(&MemberFunctions::data), const MemberFunctions&>,
                     const int&>);
  STATIC_REQUIRE(
      std::is_same_v<InvokeResultT<decltype(&MemberFunctions::data), MemberFunctions*>, int&>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&Base::value), Derived&>, int&>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&Base::value), Derived*>, int&>);
}

TEST_CASE("InvokeResult omits Type for non-invocable or mismatched signatures",
          "[mystic][traits][invoke_result]") {
  STATIC_REQUIRE_FALSE(kHasTypeMember<decltype(&FreeAdd)>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<decltype(&FreeAdd), int>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<decltype(&FreeAdd), int, int, int>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<decltype(&FreeVoid), int>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<Functor>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<const Functor&, double, double>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<decltype(&Base::value), Unrelated&>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<int>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<CallableObject, int>);
  STATIC_REQUIRE_FALSE(kHasTypeMember<void>);
}

TEST_CASE("InvokeResultT matches InvokeResult::Type", "[mystic][traits][invoke_result]") {
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&FreeAdd), int, int>,
                                typename InvokeResult<decltype(&FreeAdd), int, int>::Type>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&FreeRef), int&>,
                                typename InvokeResult<decltype(&FreeRef), int&>::Type>);
  STATIC_REQUIRE(
      std::is_same_v<
          InvokeResultT<decltype(&MemberFunctions::data), const MemberFunctions&>,
          typename InvokeResult<decltype(&MemberFunctions::data), const MemberFunctions&>::Type>);
  STATIC_REQUIRE(std::is_same_v<InvokeResultT<decltype(&FreeVoid)>,
                                typename InvokeResult<decltype(&FreeVoid)>::Type>);
}
