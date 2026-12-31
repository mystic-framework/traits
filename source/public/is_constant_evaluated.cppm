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
/// @file is_constant_evaluated.cppm
/// @brief This module contains the implementation of a function to check if the current evaluation
/// context is a constant expression.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.is_constant_evaluated;

namespace mystic::traits {

/// @brief Checks if the current evaluation context is a constant expression.
/// @return true if the current evaluation context is a constant expression, false otherwise.
export MYSTIC_TRAITS_API constexpr bool IsConstantEvaluated() noexcept {
#if defined(__cpp_if_consteval) && __cpp_if_consteval >= 202106L
  if consteval {
    return true;
  } else {
    return false;
  }
#else
  return __builtin_is_constant_evaluated();
#endif
}

}  // namespace mystic::traits
