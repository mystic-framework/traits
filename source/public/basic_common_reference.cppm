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
/// @file basic_common_reference.cppm
/// @brief This module contains the implementation of `BasicCommonReference` type trait which
/// influences `CommonReference` type trait.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

module;

#include "traits/api.hpp"

export module mystic.traits.basic_common_reference;

namespace mystic::traits {

/// @brief A type trait to influence the `CommonReference`.
/// @tparam T The first type.
/// @tparam U The second type.
/// @tparam TQual The qualifier of the first type.
/// @tparam UQual The qualifier of the second type.
export template <typename T,
                 typename U,
                 template <typename> typename TQual,
                 template <typename> typename UQual>
struct MYSTIC_TRAITS_TYPE_VISIBILITY BasicCommonReference {};

}  // namespace mystic::traits
