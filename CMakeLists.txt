cmake_minimum_required(VERSION 3.20)

project(ZaraCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ZARA_BUILD_TESTS "Build GoogleTest-based tests for each week" ON)

set(ZARA_WARNING_FLAGS
    -Wall
    -Wextra
    -Werror
    -freflection
)

set(ZARA_MSVC_WARNING_FLAGS
    /W4
    /WX
)

function(zara_set_warning_options target scope)
  if(MSVC)
    target_compile_options(${target} ${scope} ${ZARA_MSVC_WARNING_FLAGS})
  else()
    target_compile_options(${target} ${scope} ${ZARA_WARNING_FLAGS})
  endif()
endfunction()

function(zara_add_tests week library_target)
  if(NOT ZARA_BUILD_TESTS)
    return()
  endif()

  set(tests_dir "${CMAKE_CURRENT_SOURCE_DIR}/tests")
  file(GLOB test_sources CONFIGURE_DEPENDS "${tests_dir}/*.cpp")
  if(NOT test_sources)
    return()
  endif()

  set(test_target "${week}_tests")
  add_executable(${test_target} ${test_sources})
  target_include_directories(${test_target} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  )
  target_link_libraries(${test_target} PRIVATE ${library_target} GTest::gtest_main)
  zara_set_warning_options(${test_target} PRIVATE)
  gtest_discover_tests(${test_target})
endfunction()

if(ZARA_BUILD_TESTS)
  find_package(GTest QUIET)

  if(NOT GTest_FOUND)
    include(FetchContent)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
      googletest
      GIT_REPOSITORY https://github.com/google/googletest.git
      GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)
  endif()

  enable_testing()
  include(GoogleTest)
endif()

set(ZARA_WEEKS
  week01
)

foreach(week IN LISTS ZARA_WEEKS)
  add_subdirectory(${week})
endforeach()
