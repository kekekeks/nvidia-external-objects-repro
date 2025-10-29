cmake_minimum_required(VERSION 3.20)
project(repro)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Vulkan REQUIRED)

pkg_search_module(GLFW REQUIRED glfw3)

add_executable(repro
    src/main.cpp
        src/GlExternals.cpp
        src/GlExternals.h
        src/VulkanContent.cpp
        src/VulkanContent.h
        src/GlQuad.cpp
        src/GlQuad.h
        src/GlUtils.cpp
)

target_include_directories(repro PRIVATE ${GLEW_INCLUDE_DIRS} ${GLFW_INCLUDE_DIRS})

# Ensure we have a usable OpenGL target/variable for linking across platforms
if (TARGET OpenGL::GL)
    set(OPENGL_TARGET OpenGL::GL)
elseif (DEFINED OPENGL_gl_LIBRARY)
    set(OPENGL_TARGET ${OPENGL_gl_LIBRARY})
elseif (DEFINED OPENGL_LIBRARY)
    set(OPENGL_TARGET ${OPENGL_LIBRARY})
else()
    # fallback - rely on linker to find -lGL
    set(OPENGL_TARGET GL)
endif()

target_link_libraries(repro PRIVATE ${OPENGL_TARGET} ${GLEW_LIBRARIES} ${GLFW_LIBRARIES} Vulkan::Vulkan)
