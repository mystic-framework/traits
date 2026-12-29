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
/// @file is_standard_layout.test.cpp
/// @brief This file contains tests for the `IsStandardLayout` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include <catch2/catch_test_macros.hpp>

#include <type_traits>

import mystic.traits.integral_constant;
import mystic.traits.is_standard_layout;

using mystic::traits::BoolConstant;
using mystic::traits::IsStandardLayout;
using mystic::traits::IsStandardLayoutV;

namespace {

struct StandardLayoutStruct {
  int a;
  double b;
};

struct EmptyStruct {};

struct MixedAccess {
 public:
  int a;

 private:
  int b_;
};

struct SameAccess {
 public:
  int a;
  int b;
};

struct VirtualMethod {
  virtual ~VirtualMethod() = default;
  virtual void Foo() {}
};

struct BaseA {
  int a;
};
struct DerivedSameMembers : BaseA {
  int b;
};
struct DerivedWithOwnMembers : BaseA {
  int b;
};
struct NonStandardBase : DerivedWithOwnMembers {
  int c;
};

struct VirtualBaseA {
  int a;
};
struct VirtualDerived : virtual VirtualBaseA {  // NOLINT
  int b;
};

struct MemberWithNonStandardLayout {
  VirtualMethod m;
};

union StandardUnion {
  int i;
  double d;
};

enum class ScopedEnum { A };  // NOLINT
enum UnscopedEnum { B };      // NOLINT

struct Incomplete;

}  // namespace

TEST_CASE("IsStandardLayout returns true for standard-layout types",
          "[mystic][traits][is_standard_layout]") {
  STATIC_REQUIRE(IsStandardLayout<int>::Value);
  STATIC_REQUIRE(IsStandardLayout<double>::Value);
  STATIC_REQUIRE(IsStandardLayout<int*>::Value);
  STATIC_REQUIRE(IsStandardLayout<const int>::Value);
  STATIC_REQUIRE(IsStandardLayout<StandardLayoutStruct>::Value);
  STATIC_REQUIRE(IsStandardLayout<EmptyStruct>::Value);
  STATIC_REQUIRE(IsStandardLayout<SameAccess>::Value);
  STATIC_REQUIRE(IsStandardLayout<StandardUnion>::Value);
  STATIC_REQUIRE(IsStandardLayout<ScopedEnum>::Value);
  STATIC_REQUIRE(IsStandardLayout<UnscopedEnum>::Value);
  STATIC_REQUIRE(IsStandardLayout<int[3]>::Value);                   // NOLINT
  STATIC_REQUIRE(IsStandardLayout<StandardLayoutStruct[3]>::Value);  // NOLINT
}

TEST_CASE("IsStandardLayout returns false for non-standard-layout types",
          "[mystic][traits][is_standard_layout]") {
  STATIC_REQUIRE(!IsStandardLayout<void>::Value);
  STATIC_REQUIRE(!IsStandardLayout<const void>::Value);
  STATIC_REQUIRE(!IsStandardLayout<void()>::Value);
  STATIC_REQUIRE(!IsStandardLayout<int&>::Value);
  STATIC_REQUIRE(!IsStandardLayout<int&&>::Value);
  STATIC_REQUIRE(!IsStandardLayout<MixedAccess>::Value);
  STATIC_REQUIRE(!IsStandardLayout<VirtualMethod>::Value);
  STATIC_REQUIRE(!IsStandardLayout<DerivedSameMembers>::Value);
  STATIC_REQUIRE(!IsStandardLayout<NonStandardBase>::Value);
  STATIC_REQUIRE(!IsStandardLayout<VirtualDerived>::Value);
  STATIC_REQUIRE(!IsStandardLayout<MemberWithNonStandardLayout>::Value);
}

TEST_CASE("IsStandardLayout inherits from BoolConstant", "[mystic][traits][is_standard_layout]") {
  STATIC_REQUIRE(IsStandardLayout<int>::Type::Value == true);
  STATIC_REQUIRE(IsStandardLayout<VirtualMethod>::Type::Value == false);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<true>, IsStandardLayout<int>>);
  STATIC_REQUIRE(std::is_base_of_v<BoolConstant<false>, IsStandardLayout<VirtualMethod>>);
}

TEST_CASE("IsStandardLayoutV matches IsStandardLayout<T>::Value",
          "[mystic][traits][is_standard_layout]") {
  STATIC_REQUIRE(IsStandardLayoutV<int> == IsStandardLayout<int>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<StandardLayoutStruct> ==
                 IsStandardLayout<StandardLayoutStruct>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<MixedAccess> == IsStandardLayout<MixedAccess>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<DerivedSameMembers> ==
                 IsStandardLayout<DerivedSameMembers>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<VirtualMethod> == IsStandardLayout<VirtualMethod>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<NonStandardBase> == IsStandardLayout<NonStandardBase>::Value);
  STATIC_REQUIRE(IsStandardLayoutV<void> == IsStandardLayout<void>::Value);
}
