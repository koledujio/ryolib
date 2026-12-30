cmake_minimum_required(VERSION 3.20)

if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif()

project(ryolib
    VERSION 0.1.0
    DESCRIPTION "Cross-platform graphics, windowing, text, image and audio library"
    LANGUAGES C CXX
)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(Options)
include(DynamicLinking)

_ryolib_validate_options()

if(RYOLIB_BUILD_SHARED OR (RYOLIB_BUILD_C_BINDING AND RYOLIBC_BUILD_SHARED))
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# Library

set(RYOLIB_SOURCES
    src/math/matrix4.cpp
    src/math/vector3.cpp
    src/math/vector2.cpp

    src/timing/timer.cpp

    src/debug/error/error.cpp

    src/runtime/object.cpp
    src/runtime/object_control.cpp
        src/backend/graphics/stub/stencil/public/stencil.cpp
)

set(RYOLIBC_SOURCES
    src/binding_c/ryo.cpp
    src/binding_c/debug.cpp
    src/binding_c/math.cpp
    src/binding_c/audio.cpp
    src/binding_c/image.cpp
    src/binding_c/text.cpp
    src/binding_c/windowing.cpp
    src/binding_c/graphics.cpp
    src/binding_c/timing.cpp
)

_ryolib_combined_shared_enabled(_ryolib_combined_shared)

if(_ryolib_combined_shared)
    add_library(ryolib SHARED ${RYOLIB_SOURCES} ${RYOLIBC_SOURCES})
    target_compile_definitions(ryolib PRIVATE RYOLIB_BUILD RYOLIBC_BUILD)

    if(WIN32)
        set_target_properties(ryolib PROPERTIES
            WINDOWS_EXPORT_ALL_SYMBOLS ON
        )

        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            target_link_options(ryolib PRIVATE -Wl,--export-all-symbols)
        endif()
    endif()

    add_library(ryolib::ryolib ALIAS ryolib)
    add_library(ryolibc::ryolibc ALIAS ryolib)
    _ryolib_register_shared_library(ryolib)
else()
    if(RYOLIB_BUILD_SHARED)
        add_library(ryolib SHARED ${RYOLIB_SOURCES})
        target_compile_definitions(ryolib PRIVATE RYOLIB_BUILD)

        if(WIN32)
            set_target_properties(ryolib PROPERTIES
                WINDOWS_EXPORT_ALL_SYMBOLS ON
            )
        endif()

        _ryolib_register_shared_library(ryolib)
    else()
        add_library(ryolib STATIC ${RYOLIB_SOURCES})
    endif()

    add_library(ryolib::ryolib ALIAS ryolib)

    if(RYOLIB_BUILD_C_BINDING)
        if(RYOLIBC_BUILD_SHARED)
            add_library(ryolibc SHARED ${RYOLIBC_SOURCES})
            target_compile_definitions(ryolibc PRIVATE RYOLIBC_BUILD)
            set_target_properties(ryolibc PROPERTIES
                CXX_VISIBILITY_PRESET hidden
                VISIBILITY_INLINES_HIDDEN ON
            )

            if(APPLE)
                set_target_properties(ryolibc PROPERTIES
                    LINK_OPTIONS "-Wl,-exported_symbols_list,${CMAKE_CURRENT_SOURCE_DIR}/cmake/binding_c/exports_apple.txt"
                )
            elseif(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
                target_link_options(ryolibc PRIVATE -Wl,--exclude-all-symbols)
            endif()

            _ryolib_register_shared_library(ryolibc)
        else()
            add_library(ryolibc STATIC ${RYOLIBC_SOURCES})
            target_compile_definitions(ryolibc PUBLIC RYOLIBC_STATIC)
        endif()

        add_library(ryolibc::ryolibc ALIAS ryolibc)

        if(VITA)
            set(RYOLIBC_PIC OFF)
        else()
            set(RYOLIBC_PIC ON)
        endif()

        set_target_properties(ryolibc PROPERTIES
            LINKER_LANGUAGE CXX
            POSITION_INDEPENDENT_CODE ${RYOLIBC_PIC}
        )

        target_include_directories(ryolibc PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>
        )

        target_link_libraries(ryolibc PRIVATE ryolib)
    endif()
endif()

# PIC is unnecessary for a static library, and the Vita ELF loader cannot
# handle the R_ARM_BASE_PREL/GOT relocations that -fPIC generates.
if(NOT VITA)
    set_target_properties(ryolib PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )
endif()

if(RYOLIB_BUILD_C_BINDING AND RYOLIBC_BUILD_SHARED AND NOT RYOLIB_BUILD_SHARED)
    set_target_properties(ryolib PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
    )
endif()

# Make sure consumers compile with at least the same C++ standard.
target_compile_features(ryolib PUBLIC cxx_std_17)

target_include_directories(ryolib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(RYO_DEBUG)
    target_compile_definitions(ryolib PRIVATE RYO_DEBUG)
endif()

if(RYO_SAFETY)
    target_compile_definitions(ryolib PRIVATE RYO_SAFETY)
endif()

if(APPLE)
    if(IOS)
        target_compile_definitions(ryolib PUBLIC RYO_APPLE_IOS=1)
    else()
        target_compile_definitions(ryolib PUBLIC RYO_APPLE_MAC=1)
    endif()

    include(graphics/MetalBackend)
    setup_metal_backend(ryolib)

    include(windowing/SDLBackend)
    setup_sdl_backend(ryolib)

    include(text/SDLBackend)
    setup_sdl_ttf_backend(ryolib)

    include(image/StbImageBackend)
    setup_stb_image_backend(ryolib)

    include(audio/MiniaudioBackend)
    setup_miniaudio_backend(ryolib)
elseif(WIN32)
    target_compile_definitions(ryolib PUBLIC RYO_WIN32=1)

    include(graphics/D3D11Backend)
    setup_d3d11_backend(ryolib)

    include(windowing/SDLBackend)
    setup_sdl_backend(ryolib)

    include(text/SDLBackend)
    setup_sdl_ttf_backend(ryolib)

    include(image/StbImageBackend)
    setup_stb_image_backend(ryolib)

    include(audio/MiniaudioBackend)
    setup_miniaudio_backend(ryolib)
elseif(VITA)
    target_compile_definitions(ryolib PUBLIC RYO_VITA=1)

    include("${VITASDK}/share/vita.cmake")

    target_link_libraries(ryolib PRIVATE
        pthread
        SceLibKernel_stub
    )

    include(graphics/GxmBackend)
    setup_gxm_backend(ryolib)

    include(windowing/SDLBackend)
    setup_sdl_backend(ryolib)

    include(text/SDLBackend)
    setup_sdl_ttf_backend(ryolib)

    include(image/StbImageBackend)
    setup_stb_image_backend(ryolib)

    include(audio/SDLMixerBackend)
    setup_sdl_mixer_backend(ryolib)
elseif(LINUX)
    target_compile_definitions(ryolib PUBLIC RYO_LINUX=1)

    include(graphics/StubBackend)
    setup_stub_graphics_backend(ryolib)

    include(windowing/SDLBackend)
    setup_sdl_backend(ryolib)

    include(text/SDLBackend)
    setup_sdl_ttf_backend(ryolib)

    include(image/StbImageBackend)
    setup_stb_image_backend(ryolib)

    include(audio/MiniaudioBackend)
    setup_miniaudio_backend(ryolib)
else()
    message(FATAL_ERROR
        "[ryolib] Unsupported platform ${CMAKE_SYSTEM_NAME}.\n"
        "[ryolib] You're most likely building for Linux or BSD, none of which "
        "currently have a supported graphics backend.\n"
        "[ryolib] Currently supported graphics backends are: Metal, D3D11, GXM."
    )
endif()
