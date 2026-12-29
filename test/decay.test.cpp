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
/// @file decay.test.cpp
/// @brief This file contains tests for the `Decay` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.decay;

using mystic::traits::Decay;
using mystic::traits::DecayT;

namespace {

struct SampleStruct {
  int value;
};

union SampleUnion {
  int i;
  double d;
};

enum class ScopedEnum { A };  // NOLINT
enum UnscopedEnum { B };      // NOLINT

struct Incomplete;

void FreeFunction(int i) {}
int ReturningFunction(int d) {
  return d;
}

template <typename T>
concept HasTypeMember = requires { typename T::Type; };

}  // namespace

TEST_CASE("Decay strips cv-qualifiers and references on object types", "[mystic][traits][decay]") {
  STATIC_REQUIRE(std::is_same_v<Decay<int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<const int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<volatile int>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<const volatile int>::Type, int>);

  STATIC_REQUIRE(std::is_same_v<Decay<int&>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<const int&>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<int&&>::Type, int>);
  STATIC_REQUIRE(std::is_same_v<Decay<const int&&>::Type, int>);

  STATIC_REQUIRE(std::is_same_v<Decay<SampleStruct>::Type, SampleStruct>);
  STATIC_REQUIRE(std::is_same_v<Decay<const SampleStruct&>::Type, SampleStruct>);
  STATIC_REQUIRE(std::is_same_v<Decay<SampleUnion>::Type, SampleUnion>);
  STATIC_REQUIRE(std::is_same_v<Decay<ScopedEnum>::Type, ScopedEnum>);
  STATIC_REQUIRE(std::is_same_v<Decay<UnscopedEnum>::Type, UnscopedEnum>);
}

TEST_CASE("Decay decays arrays and references to arrays into element pointers",
          "[mystic][traits][decay]") {
  STATIC_REQUIRE(std::is_same_v<Decay<int[3]>::Type, int*>);                    // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<const int[3]>::Type, const int*>);        // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<int (&)[3]>::Type, int*>);                // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<const int (&)[3]>::Type, const int*>);    // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<int (&&)[3]>::Type, int*>);               // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<int[]>::Type, int*>);                     // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<const int[]>::Type, const int*>);         // NOLINT
  STATIC_REQUIRE(std::is_same_v<Decay<SampleStruct[2]>::Type, SampleStruct*>);  // NOLINT
}

TEST_CASE("Decay decays function types and references to function pointers",
          "[mystic][traits][decay]") {
  STATIC_REQUIRE(std::is_same_v<Decay<void(int)>::Type, void (*)(int)>);
  STATIC_REQUIRE(std::is_same_v<Decay<void (&)(int)>::Type, void (*)(int)>);
  STATIC_REQUIRE(std::is_same_v<Decay<decltype(FreeFunction)>::Type, void (*)(int)>);
  STATIC_REQUIRE(std::is_same_v<Decay<int(double)>::Type, int (*)(double)>);
  STATIC_REQUIRE(std::is_same_v<Decay<int (&)(double)>::Type, int (*)(double)>);
  STATIC_REQUIRE(std::is_same_v<Decay<decltype(ReturningFunction)>::Type, int (*)(int)>);
}

TEST_CASE("Decay preserves pointers, member pointers, and incomplete types",
          "[mystic][traits][decay]") {
  STATIC_REQUIRE(std::is_same_v<Decay<int*>::Type, int*>);
  STATIC_REQUIRE(std::is_same_v<Decay<const int*>::Type, const int*>);
  STATIC_REQUIRE(std::is_same_v<Decay<int* const>::Type, int*>);
  STATIC_REQUIRE(std::is_same_v<Decay<int SampleStruct::*>::Type, int SampleStruct::*>);
  STATIC_REQUIRE(
      std::is_same_v<Decay<void (SampleStruct::*)(int)>::Type, void (SampleStruct::*)(int)>);
  STATIC_REQUIRE(std::is_same_v<Decay<Incomplete>::Type, Incomplete>);
  STATIC_REQUIRE(std::is_same_v<Decay<Incomplete*>::Type, Incomplete*>);
}

TEST_CASE("DecayT matches Decay<T>::Type", "[mystic][traits][decay]") {
  STATIC_REQUIRE(std::is_same_v<DecayT<int>, Decay<int>::Type>);
  STATIC_REQUIRE(std::is_same_v<DecayT<const int&>, Decay<const int&>::Type>);
  STATIC_REQUIRE(std::is_same_v<DecayT<int&&>, Decay<int&&>::Type>);
  STATIC_REQUIRE(std::is_same_v<DecayT<int[3]>, Decay<int[3]>::Type>);  // NOLINT
  STATIC_REQUIRE(
      std::is_same_v<DecayT<const int (&)[3]>, Decay<const int (&)[3]>::Type>);  // NOLINT
  STATIC_REQUIRE(std::is_same_v<DecayT<void(int)>, Decay<void(int)>::Type>);
  STATIC_REQUIRE(std::is_same_v<DecayT<Incomplete>, Decay<Incomplete>::Type>);
  STATIC_REQUIRE(HasTypeMember<Decay<int>>);
}
