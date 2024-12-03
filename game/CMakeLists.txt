cmake_minimum_required ( VERSION 3.10)
project (game
  VERSION 0.1
  DESCRIPTION "Totally not vampire survivors"
  LANGUAGES CXX)


add_executable (game

main.cc
src/src/entities/Sprite.cc
src/src/entities/Entity.cc
src/src/entities/Movable.cc
src/src/states/State.cc
src/src/states/StateManager.cc
src/src/states/MainMenuState.cc
src/src/player/Player.cc
src/src/Game.cc
src/src/Common.cc
)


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

