
cmake_minimum_required(VERSION 3.16)

project(zaz LANGUAGES CXX)

set(EXECUTABLE_NAME zaz)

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

add_executable(${EXECUTABLE_NAME} ${ZAZ_SRC})

if(APPLE)
    # Silence OpenGL deprecation warnings
    target_compile_definitions(${EXECUTABLE_NAME} PRIVATE GL_SILENCE_DEPRECATION)
endif()


target_link_libraries(${EXECUTABLE_NAME} PRIVATE
    SDL::SDL
    PkgConfig::FTGL
    PkgConfig::VORBIS
    PkgConfig::THEORA
    PkgConfig::SDL_IMAGE
    PkgConfig::VORBISENC
    OpenGL::GL
)

target_compile_definitions(${EXECUTABLE_NAME} PRIVATE
    PACKAGE_NAME="${EXECUTABLE_NAME}"
    PACKAGE_DATA_DIR="${CMAKE_INSTALL_FULL_DATADIR}"
)

# make app bundle on macOS
if(APPLE)
    set_target_properties(${EXECUTABLE_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        OUTPUT_NAME "Zaz"
        MACOSX_BUNDLE_BUNDLE_NAME "Zaz"
        MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.m0rekz.Zaz"
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0.1"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0.1"
        MACOSX_BUNDLE_ICON_FILE zaz.icns
    )

    # copy icon
    add_custom_target(ZAZ_APP_ICON_MACOS ALL
        COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}/extra/zaz.icns $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/zaz.icns
    )

    set(ZAZ_DATA_COPY_DEST $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/data)
else()
    set(ZAZ_DATA_COPY_DEST ${CMAKE_BINARY_DIR}/data)
endif()

# copy data
add_custom_target(ZAZ_DATA ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/ ${ZAZ_DATA_COPY_DEST}/
)
