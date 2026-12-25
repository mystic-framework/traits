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
/// @file add_rvalue_reference.cppm
/// @brief This module contains the implementation of a type trait to add rvalue
/// reference-qualification to a type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.add_rvalue_reference;

import mystic.traits.detail.referenceable;

namespace mystic::traits {

/// @brief Type trait to add rvalue reference-qualification to a type.
/// @tparam T The type to which rvalue reference-qualification will be added.
export template <typename T, bool = detail::ReferenceableV<T>>
struct MYSTIC_TRAITS_TYPE_VISIBILITY AddRvalueReference {
  using Type = T;
};

/// @brief Specialization of AddRvalueReference for referenceable types.
/// @tparam T The referenceable type to which rvalue reference-qualification will be added.
template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY AddRvalueReference<T, true> {
  using Type = T&&;
};

/// @brief Type alias for AddRvalueReference.
/// @tparam T The type to which rvalue reference-qualification will be added.
export template <typename T>
using AddRvalueReferenceT = AddRvalueReference<T>::Type;

}  // namespace mystic::traits
