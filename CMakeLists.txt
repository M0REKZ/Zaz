
cmake_minimum_required(VERSION 3.16)

project(zaz LANGUAGES CXX)

include(GNUInstallDirs)

# Libraries

## pkg-config
find_package(PkgConfig REQUIRED)

## SDL 1.2
find_package(SDL REQUIRED)

## OpenGL
find_package(OpenGL REQUIRED)

## SDL_image 1.2
pkg_check_modules(SDL_IMAGE REQUIRED IMPORTED_TARGET SDL_image)

## FTGL
pkg_check_modules(FTGL REQUIRED IMPORTED_TARGET ftgl)

## libvorbis
pkg_check_modules(VORBIS REQUIRED IMPORTED_TARGET vorbis vorbisfile)

## vorbisenc
pkg_check_modules(VORBISENC REQUIRED IMPORTED_TARGET vorbisenc)

## theora
pkg_check_modules(THEORA REQUIRED IMPORTED_TARGET theoraenc)


file(GLOB ZAZ_SRC CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(zaz ${ZAZ_SRC})

target_compile_definitions(zaz PRIVATE
    PACKAGE_NAME="zaz"
    PACKAGE_DATA_DIR="${CMAKE_INSTALL_FULL_DATADIR}"
)

if(APPLE)
    # Silence OpenGL deprecation warnings
    target_compile_definitions(zaz PRIVATE GL_SILENCE_DEPRECATION)
endif()


target_link_libraries(zaz PRIVATE
    SDL::SDL
    PkgConfig::FTGL
    PkgConfig::VORBIS
    PkgConfig::THEORA
    PkgConfig::SDL_IMAGE
    PkgConfig::VORBISENC
    OpenGL::GL
)

# copy data
add_custom_target(ZAZ_DATA ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/ ${CMAKE_BINARY_DIR}/data/
)
