cmake_minimum_required(VERSION 3.16)

project(ModernOpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()
set(DOWNLOAD_EXTRACT_TIMESTAMP TRUE)

# Ensure debug symbols are generated for MSVC debug builds.
if(MSVC)
    set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} /Zi")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Zi")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG} /DEBUG")
    set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "${CMAKE_SHARED_LINKER_FLAGS_DEBUG} /DEBUG")
    set(CMAKE_MODULE_LINKER_FLAGS_DEBUG "${CMAKE_MODULE_LINKER_FLAGS_DEBUG} /DEBUG")
endif()

find_package(OpenGL REQUIRED)

include(FetchContent)

set(BUILD_UTILS OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glew
    URL "https://github.com/nigels-com/glew/releases/download/glew-2.3.1/glew-2.3.1.zip"
    URL_HASH "SHA256=09E0083AE46930ABA9B53E72C92EE1A557E24ED393526FEC26CB0EBABD834720"
)
FetchContent_Populate(glew)
add_subdirectory("${glew_SOURCE_DIR}/build/cmake" "${glew_BINARY_DIR}")

fetchcontent_declare(
    glm
    GIT_REPOSITORY "https://github.com/g-truc/glm"
    GIT_TAG "1.0.3"
    GIT_SHALLOW TRUE)
fetchcontent_makeavailable(glm)

fetchcontent_declare(
    glfw
    GIT_REPOSITORY "https://github.com/glfw/glfw"
    GIT_TAG "3.5.1"
    GIT_SHALLOW TRUE)
fetchcontent_makeavailable(glfw)

fetchcontent_declare(
    microsoft-gsl
    GIT_REPOSITORY "https://github.com/microsoft/gsl.git"
    GIT_TAG "v5.0.0"
    GIT_SHALLOW TRUE)
fetchcontent_makeavailable(microsoft-gsl)

fetchcontent_declare(
    spdlog
    GIT_REPOSITORY "https://github.com/gabime/spdlog.git"
    GIT_TAG "v1.17.0"
    GIT_SHALLOW TRUE)
fetchcontent_makeavailable(spdlog)

#file(GLOB_RECURSE ModernOpengl CONFIGURE_DEPENDS
	#"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
	#"${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
#)

add_executable(ModernOpenGL
    src/main.cpp
    src/shader.cpp
    src/mesh.cpp
    src/Window.cpp
    src/Camera.cpp
)
target_include_directories(ModernOpenGL PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    "${glew_SOURCE_DIR}/include"
)

# Copy the GLEW DLL next to the executable so it can be loaded at runtime.
if(WIN32)
    add_custom_command(TARGET ModernOpenGL POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:glew>"
            "$<TARGET_FILE_DIR:ModernOpenGL>"
    )
endif()


target_link_libraries(ModernOpenGL PRIVATE OpenGL::GL)
target_link_libraries(ModernOpenGL PRIVATE glfw)
target_link_libraries(ModernOpenGL PRIVATE glew)
target_link_libraries(ModernOpenGL PRIVATE glm)
target_link_libraries(ModernOpenGL PRIVATE Microsoft.GSL::GSL)
target_link_libraries(ModernOpenGL PRIVATE spdlog)
