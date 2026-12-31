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
/// @file unwrap_ref_decay.cppm
/// @brief This module contains the implementation of a type trait to unwrap
/// mystic::ReferenceWrapper type to its decayed underlying type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.unwrap_ref_decay;

import mystic.traits.decay;
import mystic.traits.unwrap_reference;

namespace mystic::traits {

/// @brief Type trait to unwrap mystic::ReferenceWrapper type to its decayed underlying type.
/// @tparam T The type to unwrap and decay.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY UnwrapRefDecay : UnwrapReference<DecayT<T>> {};

/// @brief Type alias for UnwrapRefDecay.
/// @tparam T The type to unwrap and decay.
export template <typename T>
using UnwrapRefDecayT = UnwrapRefDecay<T>::Type;

}  // namespace mystic::traits
