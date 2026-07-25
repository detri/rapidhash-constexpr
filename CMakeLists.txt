cmake_minimum_required(VERSION 3.23)

project(
        rapidhash
        VERSION 0.1.0
        DESCRIPTION "A constexpr-capable C++20 implementation of rapidhash V3"
        LANGUAGES CXX
)

include(GNUInstallDirs)

option(RAPIDHASH_INSTALL "Generate rapidhash installation rules" "${PROJECT_IS_TOP_LEVEL}")

add_library(rapidhash INTERFACE)
add_library(rapidhash::rapidhash ALIAS rapidhash)

target_sources(
        rapidhash
        INTERFACE
        FILE_SET HEADERS
        TYPE HEADERS
        BASE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/include"
        FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/include/rapidhash/rapidhash.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/rapidhash/hashed_string.hpp"
)

target_compile_features(rapidhash INTERFACE cxx_std_20)

target_include_directories(
        rapidhash
        INTERFACE
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

if(RAPIDHASH_INSTALL)
    include(CMakePackageConfigHelpers)

    set(
            RAPIDHASH_INSTALL_CMAKEDIR
            "${CMAKE_INSTALL_LIBDIR}/cmake/rapidhash"
            CACHE STRING
            "Installation directory for rapidhash CMake package files"
    )

    install(
            TARGETS rapidhash
            EXPORT rapidhashTargets
            FILE_SET HEADERS
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )

    install(
            EXPORT rapidhashTargets
            FILE rapidhashTargets.cmake
            NAMESPACE rapidhash::
            DESTINATION "${RAPIDHASH_INSTALL_CMAKEDIR}"
    )

    configure_package_config_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/rapidhashConfig.cmake.in"
            "${CMAKE_CURRENT_BINARY_DIR}/rapidhashConfig.cmake"
            INSTALL_DESTINATION "${RAPIDHASH_INSTALL_CMAKEDIR}"
    )

    write_basic_package_version_file(
            "${CMAKE_CURRENT_BINARY_DIR}/rapidhashConfigVersion.cmake"
            VERSION "${PROJECT_VERSION}"
            COMPATIBILITY SameMinorVersion
            ARCH_INDEPENDENT
    )

    install(
            FILES
            "${CMAKE_CURRENT_BINARY_DIR}/rapidhashConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/rapidhashConfigVersion.cmake"
            DESTINATION "${RAPIDHASH_INSTALL_CMAKEDIR}"
    )
endif()