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
/// @file type_identity.cppm
/// @brief This file contains the implementation of the `type_identity` utility.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.type_identity;

namespace mystic::traits {

/// @brief A utility that provides a type identity for a given type.
/// @tparam T The type for which to provide an identity.
export template <typename T>
struct MYSTIC_TRAITS_TYPE_VISIBILITY TypeIdentity {
  using Type = T;
};

/// @brief Type alias for TypeIdentity.
/// @tparam T The type for which to provide an identity.
export template <typename T>
using TypeIdentityT = TypeIdentity<T>::Type;

}  // namespace mystic::traits
