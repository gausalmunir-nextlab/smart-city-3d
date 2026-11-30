cmake_minimum_required(VERSION 3.16)

project(SmartCity3D VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Dependencies: OpenGL, GLU, FreeGLUT
# ---------------------------------------------------------------------------
find_package(OpenGL REQUIRED)

# Prefer FreeGLUT's own CMake package (MSYS2, vcpkg), fall back to FindGLUT.
find_package(FreeGLUT CONFIG QUIET)
if(TARGET FreeGLUT::freeglut)
    set(SC_GLUT_TARGET FreeGLUT::freeglut)
elseif(TARGET FreeGLUT::freeglut_static)
    set(SC_GLUT_TARGET FreeGLUT::freeglut_static)
else()
    find_package(GLUT REQUIRED)
    set(SC_GLUT_TARGET GLUT::GLUT)
endif()
message(STATUS "Smart City 3D: using GLUT target ${SC_GLUT_TARGET}")

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
file(GLOB_RECURSE SC_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE SC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")

add_executable(SmartCity3D ${SC_SOURCES} ${SC_HEADERS})

target_include_directories(SmartCity3D PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(SmartCity3D PRIVATE ${SC_GLUT_TARGET} OpenGL::GLU OpenGL::GL)

if(WIN32)
    target_compile_definitions(SmartCity3D PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _USE_MATH_DEFINES)
endif()

if(MSVC)
    target_compile_options(SmartCity3D PRIVATE /W4 /permissive-)
else()
    target_compile_options(SmartCity3D PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MINGW)
    # Link the MinGW runtime (libgcc, libstdc++, libwinpthread) statically so the
    # executable does not need MSYS2 DLLs on PATH. FreeGLUT stays a DLL (its import
    # library is linked by full path) and is copied next to the executable below.
    target_link_options(SmartCity3D PRIVATE -static)
endif()

# Copy runtime DLLs (e.g. libfreeglut.dll) next to the executable so it runs
# outside the development shell.
if(WIN32 AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.21)
    add_custom_command(TARGET SmartCity3D POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:SmartCity3D> $<TARGET_FILE_DIR:SmartCity3D>
        COMMAND_EXPAND_LISTS)
endif()
