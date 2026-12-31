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
/// @file forward.cppm
/// @brief This module contains private forward helper for traits.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

export module mystic.traits.detail.forward;

import mystic.traits.is_lvalue_reference;
import mystic.traits.remove_reference;

namespace mystic::traits::detail {

/// @brief Function to forward a value of type T.
/// @tparam T The type of the value to forward.
/// @param value The value to forward.
/// @return The forwarded value of type T.
export template <typename T>
constexpr T&& Forward(RemoveReferenceT<T>& value) noexcept {
  return static_cast<T&&>(value);
}

export template <typename T>
// NOLINTNEXTLINE(cppcoreguidelines-rvalue-reference-param-not-moved)
constexpr T&& Forward(RemoveReferenceT<T>&& value) noexcept {
  static_assert(
      !IsLvalueReferenceV<T>,
      "mystic::traits::detail::Forward() must not convert an rvalue to an lvalue reference.");
  return static_cast<T&&>(value);
}

}  // namespace mystic::traits::detail
