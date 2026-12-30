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
/// @file declval.cppm
/// @brief This module contains private declval helper for traits.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

export module mystic.traits.detail.declval;

import mystic.traits.add_rvalue_reference;

namespace mystic::traits::detail {

/// @brief Helper function to obtain a reference to a type without constructing it.
/// @tparam T The type to obtain a reference to.
/// @return A reference to the type T.
export template <typename T>
AddRvalueReferenceT<T> Declval() noexcept {
  static_assert(false,
                "mystic::traits::detail::Declval() is only allowed in unevaluated contexts.");
}

}  // namespace mystic::traits::detail
