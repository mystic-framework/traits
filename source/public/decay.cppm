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
/// @file decay.cppm
/// @brief This file contains the implementation of the decay utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.decay;

import mystic.traits.add_pointer;
import mystic.traits.conditional;
import mystic.traits.is_const;
import mystic.traits.remove_cv;
import mystic.traits.remove_reference;

namespace mystic::traits {

namespace detail {

/// @brief Helper for Decay.
/// @tparam T The type to decay.
template <typename T>
struct DecayHelper : ConditionalT<IsConstV<const T>,  // False for functions
                                  RemoveCv<T>,        // N.B. DR 705
                                  AddPointer<T>>      // Functions decays to pointers
{};

// NOLINTBEGIN(google-runtime-int,modernize-avoid-c-arrays)

/// @brief Specialization for bounded arrays.
/// @tparam T The type of the array elements.
/// @tparam N The size of the array.
template <typename T, unsigned long long N>
struct DecayHelper<T[N]> {
  using Type = T*;
};

/// @brief Specialization for unbounded arrays.
/// @tparam T The type of the array elements.
template <typename T>
struct DecayHelper<T[]> {
  using Type = T*;
};

// NOLINTEND(google-runtime-int,modernize-avoid-c-arrays)

}  // namespace detail

/// @brief Decays a type to its corresponding type after applying the decay rules.
/// @tparam T The type to decay.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY Decay {
  using T1 = RemoveReferenceT<T>;
  using Type = detail::DecayHelper<T1>::Type;
};

/// @brief Type alias for Decay.
/// @tparam T The type to decay.
export template <typename T>
using DecayT = Decay<T>::Type;

}  // namespace mystic::traits
