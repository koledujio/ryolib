# User-facing ryolib CMake options and validation.

include_guard(GLOBAL)

if(NOT DEFINED RYO_DEBUG)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(_ryolib_debug_default ON)
    else()
        set(_ryolib_debug_default OFF)
    endif()
endif()

option(RYO_DEBUG
    "Enable ryolib debug assertions (abort on invalid use)"
    ${_ryolib_debug_default}
)

option(RYO_SAFETY
    "Enable ryolib runtime safety checks (report an error and return instead of crashing)"
    ON
)

option(RYOLIB_BUILD_C_BINDING
    "Build the C ABI binding target (ryolibc)"
    ON
)

option(RYOLIB_BUILD_SHARED
    "Build ryolib as a shared library instead of a static library"
    OFF
)

option(RYOLIBC_BUILD_SHARED
    "Build the C binding as a shared library instead of a static library"
    OFF
)

option(RYOLIB_COMBINED_SHARED
    "Combine ryolib and ryolibc into one shared library when both shared builds are requested"
    OFF
)

option(RYO_SDL3_DYNAMIC
    "Link SDL3 dynamically instead of statically"
    OFF
)

option(RYO_SDL3_TTF_DYNAMIC
    "Link SDL3_ttf dynamically instead of statically"
    OFF
)

option(RYO_SDL3_MIXER_DYNAMIC
    "Link SDL3_mixer dynamically instead of statically"
    OFF
)

if(VITA)
    # Newer vita-elf-create needs reserved space for SCE metadata. Without this,
    # linking can fail with "Cannot allocate [...] for SCE data [...] segment overlaps".
    add_link_options("-Wl,--defsym,__sce_headroom=0x10000")
endif()

set(RYOLIB_OUTPUT_DIR "${CMAKE_BINARY_DIR}/dist" CACHE STRING
    "Directory for final application outputs (executables, bundles, VPKs)"
)

set(RYO_SDL3_TAG "release-3.4.20" CACHE STRING
    "SDL3 git tag used by FetchContent"
)

set(RYO_SDL3_TTF_TAG "release-3.2.2" CACHE STRING
    "SDL3_ttf git tag used by FetchContent"
)

set(RYO_SDL3_MIXER_TAG "release-3.2.4" CACHE STRING
    "SDL3_mixer git tag used by FetchContent"
)

get_property(_ryolib_output_dir_type CACHE RYOLIB_OUTPUT_DIR PROPERTY TYPE)

if(_ryolib_output_dir_type STREQUAL "PATH"
   AND "${RYOLIB_OUTPUT_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    set(RYOLIB_OUTPUT_DIR "${CMAKE_BINARY_DIR}/dist" CACHE STRING
        "Directory for final application outputs (executables, bundles, VPKs)"
        FORCE
    )
endif()

if(RYO_SDL3_TTF_DYNAMIC OR RYO_SDL3_MIXER_DYNAMIC)
    if(NOT RYO_SDL3_DYNAMIC)
        message(STATUS "[ryolib] Dynamic SDL3_ttf/SDL3_mixer requires dynamic SDL3; enabling RYO_SDL3_DYNAMIC")
        set(RYO_SDL3_DYNAMIC ON CACHE BOOL "" FORCE)
    endif()
endif()

function(_ryolib_combined_shared_enabled OUT_VAR)
    if(RYOLIB_BUILD_C_BINDING
       AND RYOLIB_BUILD_SHARED
       AND RYOLIBC_BUILD_SHARED
       AND RYOLIB_COMBINED_SHARED)
        set(${OUT_VAR} TRUE PARENT_SCOPE)
    else()
        set(${OUT_VAR} FALSE PARENT_SCOPE)
    endif()
endfunction()

function(_ryolib_validate_options)
    if(NOT RYOLIB_BUILD_C_BINDING)
        if(RYOLIBC_BUILD_SHARED)
            message(FATAL_ERROR
                "[ryolib] RYOLIBC_BUILD_SHARED requires RYOLIB_BUILD_C_BINDING"
            )
        endif()

        if(RYOLIB_COMBINED_SHARED)
            message(FATAL_ERROR
                "[ryolib] RYOLIB_COMBINED_SHARED requires RYOLIB_BUILD_C_BINDING"
            )
        endif()
    endif()

    if(RYOLIB_COMBINED_SHARED
       AND NOT (RYOLIB_BUILD_SHARED AND RYOLIBC_BUILD_SHARED))
        message(STATUS
            "[ryolib] RYOLIB_COMBINED_SHARED requires RYOLIB_BUILD_SHARED and "
            "RYOLIBC_BUILD_SHARED; building separate libraries"
        )
    endif()

    if(RYOLIB_BUILD_SHARED OR (RYOLIB_BUILD_C_BINDING AND RYOLIBC_BUILD_SHARED))
        if(VITA)
            message(FATAL_ERROR "[ryolib] Shared builds are not supported on Vita")
        endif()
    endif()

    if(RYO_SDL3_DYNAMIC OR RYO_SDL3_TTF_DYNAMIC OR RYO_SDL3_MIXER_DYNAMIC)
        if(VITA OR IOS)
            message(FATAL_ERROR
                "[ryolib] Dynamic backend linking is not supported on Vita or iOS"
            )
        endif()
    endif()
endfunction()
