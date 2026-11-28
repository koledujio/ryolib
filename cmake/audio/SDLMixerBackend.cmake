include(DynamicLinking)

function(setup_sdl_mixer_backend TARGET_NAME)
    file(GLOB_RECURSE SDL_MIXER_SOURCES CONFIGURE_DEPENDS
        "src/backend/audio/sdl_mixer/*.cpp"
    )

    target_sources(${TARGET_NAME} PRIVATE ${SDL_MIXER_SOURCES})

    include(FetchContent)

    # Fetch SDL3 if not already defined (so that SDL_mixer can find it)
    if(NOT TARGET SDL3::SDL3-static AND NOT TARGET SDL3::SDL3)
        set(SDL_TESTS OFF CACHE BOOL "" FORCE)
        set(SDL_TEST  OFF CACHE BOOL "" FORCE)
        set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

        if(RYO_SDL3_DYNAMIC)
            set(SDL_SHARED ON CACHE BOOL "" FORCE)
            set(SDL_STATIC OFF CACHE BOOL "" FORCE)
        else()
            set(SDL_SHARED OFF CACHE BOOL "" FORCE)
            set(SDL_STATIC ON CACHE BOOL "" FORCE)
        endif()

        FetchContent_Declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL
            GIT_TAG ${RYO_SDL3_TAG}
        )
        FetchContent_MakeAvailable(SDL3)

        foreach(target SDL3-static SDL3-shared SDL3_test)
            if(TARGET ${target})
                target_include_directories(${target} BEFORE PRIVATE "${SDL3_SOURCE_DIR}/include")
            endif()
        endforeach()

        target_include_directories(${TARGET_NAME} BEFORE PRIVATE "${SDL3_SOURCE_DIR}/include")
    endif()

    if(RYO_SDL3_DYNAMIC)
        if(TARGET SDL3::SDL3-shared)
            set(RYOLIB_SDL3_TARGET SDL3::SDL3-shared)
        elseif(TARGET SDL3::SDL3)
            set(RYOLIB_SDL3_TARGET SDL3::SDL3)
        else()
            message(FATAL_ERROR "[ryolib] Dynamic SDL3 requested but no shared SDL3 target exists")
        endif()
    elseif(TARGET SDL3::SDL3-static)
        set(RYOLIB_SDL3_TARGET SDL3::SDL3-static)
    elseif(TARGET SDL3::SDL3)
        set(RYOLIB_SDL3_TARGET SDL3::SDL3)
    else()
        message(FATAL_ERROR "[ryolib] Failed to create an SDL3 target")
    endif()

    target_link_libraries(${TARGET_NAME} PUBLIC ${RYOLIB_SDL3_TARGET})

    # Fetch SDL_mixer (SDL3_mixer) unless the parent project already provides it.
    if(NOT TARGET SDL3_mixer::SDL3_mixer)
        set(_ryolib_previous_build_shared_libs "${BUILD_SHARED_LIBS}")

        if(RYO_SDL3_MIXER_DYNAMIC)
            set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
        else()
            set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
        endif()

        set(SDLMIXER_TESTS OFF CACHE BOOL "" FORCE)
        set(SDLMIXER_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(SDLMIXER_INSTALL OFF CACHE BOOL "" FORCE)
        set(SDLMIXER_VENDORED ON CACHE BOOL "" FORCE)
        set(SDLMIXER_MP3_MPG123 OFF CACHE BOOL "" FORCE)
        set(SDLMIXER_MP3_MINIMP3 ON CACHE BOOL "" FORCE)
        set(SDLMIXER_MIDI OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            SDL3_mixer
            GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
            GIT_TAG ${RYO_SDL3_MIXER_TAG}
        )

        FetchContent_MakeAvailable(SDL3_mixer)

        if(DEFINED CACHE{BUILD_SHARED_LIBS})
            set(BUILD_SHARED_LIBS "${_ryolib_previous_build_shared_libs}" CACHE BOOL "" FORCE)
        else()
            unset(BUILD_SHARED_LIBS CACHE)
        endif()
    endif()

    if(RYO_SDL3_MIXER_DYNAMIC)
        if(TARGET SDL3_mixer::SDL3_mixer-shared)
            set(RYOLIB_SDL3_MIXER_TARGET SDL3_mixer::SDL3_mixer-shared)
        elseif(TARGET SDL3_mixer::SDL3_mixer)
            set(RYOLIB_SDL3_MIXER_TARGET SDL3_mixer::SDL3_mixer)
        else()
            message(FATAL_ERROR "[ryolib] Dynamic SDL3_mixer requested but no shared SDL3_mixer target exists")
        endif()

        _ryolib_register_shared_library(${RYOLIB_SDL3_MIXER_TARGET})
    elseif(TARGET SDL3_mixer::SDL3_mixer-static)
        set(RYOLIB_SDL3_MIXER_TARGET SDL3_mixer::SDL3_mixer-static)
    elseif(TARGET SDL3_mixer::SDL3_mixer)
        set(RYOLIB_SDL3_MIXER_TARGET SDL3_mixer::SDL3_mixer)
    else()
        message(FATAL_ERROR "[ryolib] Failed to create an SDL3_mixer target")
    endif()

    target_link_libraries(${TARGET_NAME} PUBLIC ${RYOLIB_SDL3_MIXER_TARGET})
endfunction()