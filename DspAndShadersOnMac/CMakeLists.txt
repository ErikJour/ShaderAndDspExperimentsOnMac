cmake_minimum_required(VERSION 4.5.1)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

project(DspAndShaders
        VERSION 0.1.0
        LANGUAGES
        CXX
        C
        OBJC
        OBJCXX
)

set(CMAKE_CXX_STANDARD 23)

add_executable(DspAndShaders MACOSX_BUNDLE
        main.cpp
        UI/AnimatedDelegate.mm
        UI/AnimatedRenderer.cpp
        UI/AnimatedView.cpp
        UI/MouseHandler.mm
        Audio/AudioRenderer.mm
        Geometries/RectangleGeo.h
        Geometries/glyphGeometry.h
        Components/AnimatedGraph.cpp
        Components/AnimatedGraph.h
        Components/AnimatedButton.cpp
        Components/AnimatedButton.h
        Components/AnimatedBorder.cpp
        Components/AnimatedBorder.h
        DataStructures/AnimatedRcu.cpp
        DataStructures/AnimatedRcu.h
        Text/TextRenderer.cpp
        Text/TextRenderer.h
        Components/AnimatedLine.cpp
        Components/AnimatedLine.h
        Geometries/LineGeo.h
        Components/AnimatedLine.cpp
        Components/AnimatedLine.h
        DataStructures/AnimatedMailbox.h
        DataStructures/AnimatedMailbox.cpp
        DataStructures/AnimatedShared.h
        DataStructures/SPSCQueue.h
        DataStructures/SPSCQueue.cpp
)

set_target_properties(DspAndShaders PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER "Erik-Jourgensen.DspAndShadersOnMacApp"
        MACOSX_BUNDLE_BUNDLE_NAME "DspAndShaders"
)

target_compile_options(DspAndShaders PRIVATE
#        -fobjc-arc
        -Wall
        -Wextra
        -Wpedantic
        -pedantic-errors
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2 -Wimplicit-fallthrough)


target_link_libraries(DspAndShaders
        PRIVATE
        "-framework AppKit"         #Window and input events
        "-framework Metal"          #Talking to the gpu
        "-framework CoreAudio"      #Audio layer
        "-framework Foundation"     #Provides memory management
        #EJ Note -> Drop these two frameworks
        "-framework MetalKit"       #Drop this one
        "-framework AudioToolbox"   #Drop this one
)

target_include_directories(DspAndShaders SYSTEM PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/metal-cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/metal-cpp-extensions
)

set_property(TARGET DspAndShaders PROPERTY COMPILE_WARNING_AS_ERROR ON)


#=========================================================
#Metal
#=========================================================
set(METAL_AIR
        ${CMAKE_CURRENT_BINARY_DIR}/shaders.air
)

set(METALLIB
        ${CMAKE_CURRENT_BINARY_DIR}/default.metallib
)

add_custom_command(
        OUTPUT ${METALLIB}

        COMMAND xcrun -sdk macosx metal
#        -c
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/fragment.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/vertex.metal
        -o ${METALLIB}

#        COMMAND xcrun -sdk macosx metallib
#        ${METAL_AIR}
#        -o ${METALLIB}

        DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/vertex.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/fragment.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/sharedShader.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/squareShader.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/circleShader.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/gridShader.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/sineShader.metal
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/Helpers/PerlinNoise.h
        ${CMAKE_CURRENT_SOURCE_DIR}/UI/Common.h

        COMMENT "Compiling Metal shaders"
)

target_sources(DspAndShaders PRIVATE
        ${METALLIB}
)

set_source_files_properties(
        ${METALLIB}
        PROPERTIES
        MACOSX_PACKAGE_LOCATION Resources
        GENERATED TRUE
)

set_source_files_properties(
        Shaders/fragment.metal
        Shaders/vertex.metal
        PROPERTIES
        HEADER_FILE_ONLY TRUE
)

option(ENABLE_ASAN "Build with AddressSanitizer" OFF)
option(ENABLE_TSAN "Build with ThreadSanitizer" OFF)

if (ENABLE_ASAN AND ENABLE_TSAN)
    message(FATAL_ERROR "ASan and TSan can't be enabled together")
endif()

if (ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address)
elseif (ENABLE_TSAN)
    add_compile_options(-fsanitize=thread -g)
    add_link_options(-fsanitize=thread)
endif()

#Font=========================================================================
set(FONT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/Text/Arial.ttf")

configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/Text/FontConfig.h.in"
        "${CMAKE_CURRENT_BINARY_DIR}/generated/FontConfig.h"
        @ONLY
)

target_include_directories(DspAndShaders PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/generated"
)
