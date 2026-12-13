cmake_minimum_required(VERSION 3.16)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(frogcorder)

# bring in the libs (we need source...)
add_subdirectory(vendor/SDL EXCLUDE_FROM_ALL)
#add_subdirectory(vendor/SDL_image EXCLUDE_FROM_ALL)

# add my file
add_executable(frogcorder src/main.cpp)
target_compile_features(frogcorder PRIVATE cxx_std_11)

target_link_libraries(frogcorder SDL3::SDL3)

add_custom_command(TARGET frogcorder POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
  ${CMAKE_SOURCE_DIR}/resources
  $<TARGET_FILE_DIR:frogcorder>
)
