cmake_minimum_required(VERSION 3.23)

# this is so zeds LSP doesn't go insane
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(frogcorder)

# bring in the libs (we need source...)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/SDL EXCLUDE_FROM_ALL)


# create the executable
add_executable(frogcorder MACOSX_BUNDLE src/main.cpp)
target_compile_features(frogcorder PRIVATE cxx_std_17)

# add assets
target_link_libraries(frogcorder SDL3::SDL3-static)

add_custom_command(TARGET frogcorder POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
  ${CMAKE_SOURCE_DIR}/resources
  $<TARGET_BUNDLE_CONTENT_DIR:frogcorder>/Resources
)

# do the macos plist bullshit
set_target_properties(frogcorder PROPERTIES MACOSX_BUNDLE_INFO_PLIST
  ${CMAKE_SOURCE_DIR}/Info.plist
)
