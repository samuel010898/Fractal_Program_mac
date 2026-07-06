cmake_minimum_required(VERSION 3.10)
project(FractalViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_path(SDL2_TTF_INCLUDE_DIR SDL2/SDL_ttf.h)
find_library(SDL2_TTF_LIBRARY NAMES SDL2_ttf SDL2_ttf-2.0)

if(NOT SDL2_TTF_INCLUDE_DIR)
    message(FATAL_ERROR "SDL2_ttf headers not found")
endif()
if(NOT SDL2_TTF_LIBRARY)
    message(FATAL_ERROR "SDL2_ttf library not found")
endif()

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIR} src)

set(SOURCES
    src/main.cpp
    src/renderer.cpp
    src/fractals.cpp
    src/colormaps.cpp
)

add_executable(FractalViewer MACOSX_BUNDLE ${SOURCES})

set_target_properties(FractalViewer PROPERTIES
    OUTPUT_NAME "Fractal Viewer"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
    MACOSX_BUNDLE_BUNDLE_NAME "Fractal Viewer"
)

target_link_libraries(FractalViewer ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARY} m)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(FractalViewer PRIVATE "$<$<CONFIG:Release>:-O3>")
endif()

if(APPLE)
    target_link_libraries(FractalViewer "-framework Cocoa")
endif()
