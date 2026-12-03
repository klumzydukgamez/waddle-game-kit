# Copyright (c) 2026 Klumzy Duk Gamez
# See LICENSE.md for terms.

cmake_minimum_required(VERSION 3.25)
project(waddle-game-kit)

set(WGK_CONFIG_PROJECT_NAME "wgk" CACHE STRING "")

set(WGK_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/source")
set(WGK_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")

set(CMAKE_CXX_STANDARD          23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(
	GLOB_RECURSE WGK_SOURCES CONFIGURE_DEPENDS
	"${WGK_SOURCE}/*.cpp"
)

add_executable(${WGK_CONFIG_PROJECT_NAME})

target_sources(
	${WGK_CONFIG_PROJECT_NAME} PRIVATE

	${WGK_SOURCES}
)

target_include_directories(
	${WGK_CONFIG_PROJECT_NAME} PRIVATE

	"${WGK_SOURCE}"
)

target_compile_options(
	${WGK_CONFIG_PROJECT_NAME} PRIVATE

	"--embed-dir=${WGK_ASSETS}"
	"-Wno-c++26-extensions"
	"-Wno-c23-extensions"
	"-Wno-c99-designator"

	"--target=wasm32-unknown-emscripten"
	"--sysroot=$ENV{EMSDK}/upstream/emscripten/cache/sysroot"

	"-fsanitize=null"

	"-sUSE_SDL=3"
)

target_link_options(
	${WGK_CONFIG_PROJECT_NAME} PRIVATE

	"-fsanitize=null"

	"-sUSE_SDL=3"
	"-sMAX_WEBGL_VERSION=2"
    "-sMIN_WEBGL_VERSION=2"

	"-sALLOW_MEMORY_GROWTH=1"
	"-sEXIT_RUNTIME=1"
)

target_compile_definitions(
	${WGK_CONFIG_PROJECT_NAME} PRIVATE

	_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH

	WGK_PROJECT_NAME="${WGK_CONFIG_PROJECT_NAME}"
)

install(
	FILES
		"$<TARGET_FILE_DIR:${WGK_CONFIG_PROJECT_NAME}>/index.html"
		"$<TARGET_FILE_DIR:${WGK_CONFIG_PROJECT_NAME}>/$<TARGET_FILE_BASE_NAME:${WGK_CONFIG_PROJECT_NAME}>.js"
		"$<TARGET_FILE_DIR:${WGK_CONFIG_PROJECT_NAME}>/$<TARGET_FILE_BASE_NAME:${WGK_CONFIG_PROJECT_NAME}>.wasm"
	DESTINATION "."
)
