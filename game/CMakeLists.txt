cmake_minimum_required ( VERSION 3.10)
set (  CMAKE_BUILD_TYPE DEBUG
)
project (game
  VERSION 0.1
  DESCRIPTION "Totally not vampire survivors"
  LANGUAGES CXX)


FILE(GLOB_RECURSE ccfiles *.cc)

add_executable (game
${ccfiles}
)

add_compile_options(-Wextra -Wpedantic -Wall)


set_target_properties( game
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

target_include_directories(game PUBLIC

src
src/src
src/src/entities
src/src/weapons
src/src/enemy
src/src/states
src/src/player
src/src/world
src/src/input
src/include
src/include/entities
src/include/weapons
src/include/enemy
src/include/states
src/include/player
game/src/include/world
)

target_link_libraries (game
  sfml-graphics
  sfml-window
  sfml-system
  ${SFML_DEPENDENCIES})

