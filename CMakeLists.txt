cmake_minimum_required(VERSION 3.15)
project(Sudocu)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(FLTK 1.3.8 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CAIRO REQUIRED IMPORTED_TARGET cairo)

set(APP_RC "")
if(WIN32 AND EXISTS "${CMAKE_SOURCE_DIR}/app.rc")
    set(APP_RC ${CMAKE_SOURCE_DIR}/app.rc)
    if(MINGW)
        set_source_files_properties(${APP_RC} PROPERTIES LANGUAGE RC)
    endif()
endif()

add_executable(Sudocu
    main.cpp
    src/menu_window.cpp
    src/game_window.cpp
    src/sudoku_grid.cpp
    src/GameController.cpp
    Backend/Board.cpp
    Backend/Generator.cpp
    Backend/Solver.cpp
    Backend/Sudoku.cpp
    ${APP_RC}
)

target_include_directories(Sudocu PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/Backend
    ${FLTK_INCLUDE_DIR}
)

target_link_libraries(Sudocu ${FLTK_LIBRARIES} PkgConfig::CAIRO)

if(MINGW)
    target_link_options(Sudocu PRIVATE -mwindows)
endif()