cmake_minimum_required(VERSION 3.15)
project(MHope VERSION 1.0.0 LANGUAGES CXX)

option(BUILD_SHARED_LIBS "Build shared library" OFF)
option(BUILD_TESTING "Build testing (required googletest)" OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCES
    src/Keyboard.cpp
)

add_library(MHopeLib ${SOURCES})

set_target_properties(MHopeLib PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

target_compile_features(MHopeLib PUBLIC cxx_std_23)
target_compile_options(MHopeLib PRIVATE "/Zc:preprocessor")

target_include_directories(MHopeLib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)


# -----------Install for find_package()---------

# ----------------------------------------------

# --------Enable test if BUILD_TESTING=ON-------
if (BUILD_TESTING)
    message(STATUS "Building tests")

    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY  https://github.com/google/googletest.git
        GIT_TAG         v1.14.0
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_subdirectory(tests)
endif()
# ----------------------------------------------
