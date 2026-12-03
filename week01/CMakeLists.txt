set(week_dir "${CMAKE_CURRENT_SOURCE_DIR}")
set(src_dir "${week_dir}/src")
set(include_dir "${week_dir}/include")

file(GLOB main_sources CONFIGURE_DEPENDS "${src_dir}/main.cpp")
file(GLOB week_sources CONFIGURE_DEPENDS "${src_dir}/*.cpp")
list(REMOVE_ITEM week_sources ${main_sources})

add_library(zara_week01 STATIC ${week_sources})
target_include_directories(zara_week01 PRIVATE "${include_dir}")
zara_set_warning_options(zara_week01 PRIVATE)

if(main_sources)
  add_executable(week01_demo ${main_sources})
  target_include_directories(week01_demo PRIVATE "${include_dir}")
  target_link_libraries(week01_demo PRIVATE zara_week01)
  target_compile_definitions(week01_demo PRIVATE
    ZARA_DEMOS_DIR="${week_dir}/demos"
  )
  zara_set_warning_options(week01_demo PRIVATE)
endif()

zara_add_tests(week01 zara_week01)
