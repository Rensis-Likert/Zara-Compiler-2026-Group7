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

set(ZARA_WEEKS
    week01
)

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

set(ZARA_PREVIOUS_TARGET "")

function(zara_set_warning_options target scope)
  if(MSVC)
    target_compile_options(${target} ${scope} ${ZARA_MSVC_WARNING_FLAGS})
  else()
    target_compile_options(${target} ${scope} ${ZARA_WARNING_FLAGS})
  endif()
endfunction()

function(zara_add_week week)
  set(week_dir "${CMAKE_CURRENT_SOURCE_DIR}/${week}")
  set(src_dir "${week_dir}/src")
  set(include_dir "${week_dir}/include")
  set(tests_dir "${week_dir}/tests")

  file(GLOB main_sources CONFIGURE_DEPENDS
        "${src_dir}/main.cpp"
    )

  file(GLOB week_sources CONFIGURE_DEPENDS
        "${src_dir}/*.cpp"
    )
  list(REMOVE_ITEM week_sources ${main_sources})

  file(GLOB test_sources CONFIGURE_DEPENDS
        "${tests_dir}/*.cpp"
    )

  set(library_target "zara_${week}")

  if(week_sources)
    set(library_link_scope PUBLIC)
    set(library_compile_scope PRIVATE)
    add_library(${library_target} STATIC ${week_sources})
    target_include_directories(${library_target} PUBLIC "${include_dir}")
  else()
    set(library_link_scope INTERFACE)
    set(library_compile_scope INTERFACE)
    add_library(${library_target} INTERFACE)
    target_include_directories(${library_target} INTERFACE "${include_dir}")
  endif()

  zara_set_warning_options(${library_target} ${library_compile_scope})

  if(ZARA_PREVIOUS_TARGET)
    target_link_libraries(${library_target} ${library_link_scope} ${ZARA_PREVIOUS_TARGET})
  endif()

  if(main_sources)
    set(demo_target "${week}_demo")
    add_executable(${demo_target} ${main_sources})
    target_link_libraries(${demo_target} ${library_target})
    zara_set_warning_options(${demo_target} PRIVATE)
  endif()

  if(ZARA_BUILD_TESTS AND test_sources)
    set(test_target "${week}_tests")
    add_executable(${test_target} ${test_sources})
    target_link_libraries(${test_target} ${library_target} GTest::gtest_main)
    zara_set_warning_options(${test_target} PRIVATE)
    gtest_discover_tests(${test_target})
  endif()

  set(ZARA_PREVIOUS_TARGET ${library_target} PARENT_SCOPE)
endfunction()

foreach(week IN LISTS ZARA_WEEKS)
  zara_add_week(${week})
endforeach()
