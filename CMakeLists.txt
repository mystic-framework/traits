cmake_minimum_required(VERSION 3.30)

# Import CMake modules
include(cmake/MysticImportCMake.cmake)
mystic_import_cmake()

# Banner
include(MysticAsciiBanner)
mystic_ascii_banner("Mystic FWK: Traits")

# Project Configuration
include(MysticProject)
mystic_project()
project(${MYSTICTRAITS_PROJECT_ARGUMENTS})

# Setup Options
include(MysticSetupOptions)
mystic_setup_options()
mystic_setup_third_party_options()

# Setup Dependencies
include(MysticDependency)
mystic_generate_dependencies()

# Target
add_library(mystic_traits ${MYSTICTRAITS_LIB_TYPE})
add_library(Mystic::Traits ALIAS mystic_traits)

# File Groups
# Public Modules and Headers
file(GLOB_RECURSE MYSTICTRAITS_PUBLIC_MODULES  CONFIGURE_DEPENDS "source/public/*.cppm")
file(GLOB_RECURSE MYSTICTRAITS_PUBLIC_HEADERS  CONFIGURE_DEPENDS "source/public/*.hpp")

# Private Module Files
file(GLOB_RECURSE MYSTICTRAITS_PRIVATE_MODULES CONFIGURE_DEPENDS "source/private/*.cppm")

# Private Sources
file(GLOB_RECURSE MYSTICTRAITS_PRIVATE_SOURCES CONFIGURE_DEPENDS "source/private/*.cpp")

# Test Sources
file(GLOB_RECURSE MYSTICTRAITS_TEST_FILES "test/*.test.cpp")

# Compilation Units
target_sources(mystic_traits
  PUBLIC
    FILE_SET CXX_MODULES FILES
      ${MYSTICTRAITS_PUBLIC_MODULES}
      ${MYSTICTRAITS_PRIVATE_MODULES}
    FILE_SET HEADERS FILES
      ${MYSTICTRAITS_PUBLIC_HEADERS}
  PRIVATE
    ${MYSTICTRAITS_PRIVATE_SOURCES}
)

# Include Directories
include(GNUInstallDirs)
target_include_directories(mystic_traits
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/source/public>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/mystic>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/source/private
)

# Compile Options
include(MysticCompileOptions)
mystic_compile_options(mystic_traits)

# Export Controls
include(MysticExports)
mystic_exports(mystic_traits
  EXPORT_MACRO_NAME "MYSTIC_TRAITS_EXPORTS"
  STATIC_MACRO_NAME "MYSTIC_TRAITS_STATIC"
)

# Testing
include(MysticTest)
mystic_enable_testing()
mystic_test(mystic_traits_test
  SOURCES ${MYSTICTRAITS_TEST_FILES}
  DEPENDENCIES Mystic::Traits
)

# Coverage
include(MysticCoverage)
mystic_coverage(mystic_traits mystic_traits_test)

# Linting
include(MysticLint)
mystic_lint(mystic_traits)

# Sanitizers
include(MysticSanitizers)
mystic_sanitizers(mystic_traits)

# Installation
include(MysticInstall)
mystic_install(mystic_traits)
