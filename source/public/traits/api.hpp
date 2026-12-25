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
/// @file api.hpp
/// @brief This file contains API marker for the Traits module.
/// @author thedevmystic (Surya) <thedevmystic@gmail.com>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#ifndef MYSTIC_TRAITS_PUBLIC_TRAITS_API_HPP_
#define MYSTIC_TRAITS_PUBLIC_TRAITS_API_HPP_

#if defined(MYSTIC_TRAITS_STATIC)
#  define MYSTIC_TRAITS_API
#elif defined(_WIN32)
#  if defined(MYSTIC_TRAITS_EXPORTS)
#    define MYSTIC_TRAITS_API __declspec(dllexport)
#  else
#    define MYSTIC_TRAITS_API __declspec(dllimport)
#  endif
#else
#  define MYSTIC_TRAITS_API __attribute__((visibility("default")))
#endif

#if defined(_WIN32)
#  define MYSTIC_TRAITS_TYPE_VISIBILITY
#elif defined(__clang__)
#  define MYSTIC_TRAITS_TYPE_VISIBILITY __attribute__((type_visibility("default")))
#else
#  define MYSTIC_TRAITS_TYPE_VISIBILITY __attribute__((visibility("default")))
#endif

#endif  // MYSTIC_TRAITS_PUBLIC_TRAITS_API_HPP_
