# =============================================================
# Copyright (c) 2026-2027 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/ldpc-matrix-generator
# =============================================================
# Path /cmake/Deps.cmake
# Download dependencies.


include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
        PhiARC_VersionManager
        GIT_REPOSITORY https://github.com/phiarc-org/version-manager.git
        GIT_TAG v1.0.0-rc.1
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(PhiARC_VersionManager)
list(APPEND CMAKE_MODULE_PATH "${phiarc_versionmanager_SOURCE_DIR}/cmake/modules")

FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
)

set(SPDLOG_HEADER_ONLY ON CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "" FORCE)

set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(spdlog)


FetchContent_Declare(
        ctrlc
        GIT_REPOSITORY https://github.com/phiarc-org/ctrlc.git
        GIT_TAG v1.1.3
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(ctrlc)


FetchContent_Declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_TAG v3.4.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(tomlplusplus)


FetchContent_Declare(
        CLI11
        GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
        GIT_TAG v2.7.2
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(CLI11)

