cmake_minimum_required ( VERSION 3.10)
set (  CMAKE_BUILD_TYPE RELEASE
)
project (game
  VERSION 0.1
  DESCRIPTION "Totally not vampire survivors"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

FILE(GLOB_RECURSE ccfiles *.cc)

add_executable (game
${ccfiles}
)

if(MSVC)
  target_compile_options(game PRIVATE /W4 /O2 /Ot /GL)
  target_link_options(game PRIVATE /LTCG)
else()
  target_compile_options(game PRIVATE -Wextra -Wpedantic -Wall)
endif()

if(APPLE)
  set(CMAKE_PREFIX_PATH "/opt/homebrew")
endif()

if(MSVC)
  set(CMAKE_PREFIX_PATH "${CMAKE_PREFIX_PATH}" "$ENV{USERPROFILE}/Documents/SFML-2.6.2")
endif()

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

set_target_properties( game
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

target_include_directories(game PUBLIC

src
src/src
src/include
)

target_link_libraries (game
  sfml-graphics
  sfml-window
  sfml-system
  ${SFML_DEPENDENCIES})
