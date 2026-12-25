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
/// @file remove_cvref.cppm
/// @brief This module contains the implementation of a type trait to remove reference-qualification
/// (lvalue and rvalue) and cv-qualification from a type.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.remove_cvref;

import mystic.traits.remove_cv;
import mystic.traits.remove_reference;

namespace mystic::traits {

/// @brief Type trait to remove reference-qualification (lvalue and rvalue) and cv-qualification
/// from a type.
/// @tparam T The type from which reference-qualification and cv-qualification will be removed.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY RemoveCvref {
  using Type = RemoveCvT<RemoveReferenceT<T>>;
};

/// @brief Type alias for RemoveCvref.
/// @tparam T The type from which reference-qualification and cv-qualification will be removed.
export template <typename T>
using RemoveCvrefT = RemoveCvref<T>::Type;

}  // namespace mystic::traits
