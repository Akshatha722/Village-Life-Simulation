cmake_minimum_required(VERSION 3.15)
project(VillageSimulation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ensure proper include directory
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

find_package(OpenGL REQUIRED)

set(PROJECT_SOURCES
    src/main.cpp
    src/TerrainLayer.cpp
    src/VillageLayer.cpp
    src/TimeController.cpp
)

# On Windows, use our robust zero-dependency native FreeGLUT Win32 implementation
if(WIN32)
    list(APPEND PROJECT_SOURCES src/glut_win32.cpp)
    set(SYSTEM_LIBS opengl32 glu32 gdi32 user32)
else()
    find_package(GLUT REQUIRED)
    include_directories(${GLUT_INCLUDE_DIR})
    set(SYSTEM_LIBS ${GLUT_LIBRARIES})
endif()

add_executable(village_simulation ${PROJECT_SOURCES})

target_link_libraries(village_simulation
    PRIVATE
    OpenGL::GL
    ${SYSTEM_LIBS}
)

target_include_directories(village_simulation PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Set compile options for warnings and optimization
if(MSVC)
    target_compile_options(village_simulation PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(village_simulation PRIVATE -Wall -Wextra -pedantic)
endif()
