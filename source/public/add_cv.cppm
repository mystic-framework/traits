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
/// @file add_cv.cppm
/// @brief This module contains the implementation of a type trait to add cv-qualification to a
/// type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.add_cv;

import mystic.traits.add_const;
import mystic.traits.add_volatile;

namespace mystic::traits {

/// @brief Type trait to add cv-qualification to a type.
/// @tparam T The type to add cv-qualification to.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY AddCv {
  using Type = AddConstT<AddVolatileT<T>>;
};

/// @brief Type alias for AddCv.
/// @tparam T The type to add cv-qualification to.
export template <typename T>
using AddCvT = AddCv<T>::Type;

}  // namespace mystic::traits
