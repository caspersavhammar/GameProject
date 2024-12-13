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

target_compile_options(game PRIVATE -Wextra -Wpedantic -Wall)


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

