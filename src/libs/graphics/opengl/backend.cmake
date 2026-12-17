# Copyright (c) 2026 The reone project contributors

target_sources(graphics PRIVATE
    ${CMAKE_SOURCE_DIR}/extern/glad/src/gl.c
    opengl/context.cpp
    opengl/framebuffer.cpp
    opengl/mesh.cpp
    opengl/pixelutil.cpp
    opengl/renderbuffer.cpp
    opengl/shader.cpp
    opengl/shaderprogram.cpp
    opengl/texture.cpp
    opengl/uniformbuffer.cpp
    opengl/window.cpp)
set_source_files_properties(${CMAKE_SOURCE_DIR}/extern/glad/src/gl.c PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
target_include_directories(graphics PRIVATE ${GLAD_INCLUDE_DIR})
target_link_libraries(graphics PRIVATE ${OPENGL_LIBRARIES} ${CMAKE_DL_LIBS})
