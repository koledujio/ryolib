# Shared-library registration helpers.

include_guard(GLOBAL)

include(Options)

function(_ryolib_register_shared_library TARGET_NAME)
    if(NOT TARGET ${TARGET_NAME})
        message(FATAL_ERROR
            "[ryolib] _ryolib_register_shared_library: unknown target '${TARGET_NAME}'"
        )
    endif()

    get_target_property(_actual_target ${TARGET_NAME} ALIASED_TARGET)
    if(NOT _actual_target)
        set(_actual_target "${TARGET_NAME}")
    endif()

    get_target_property(_target_type ${_actual_target} TYPE)
    if(NOT _target_type STREQUAL "SHARED_LIBRARY")
        message(FATAL_ERROR
            "[ryolib] '${TARGET_NAME}' is not a shared library (type: ${_target_type})"
        )
    endif()

    set_property(GLOBAL APPEND PROPERTY RYOLIB_SHARED_LIBRARIES "${_actual_target}")

    if(APPLE AND NOT IOS)
        set_target_properties(${_actual_target} PROPERTIES
            MACOSX_RPATH ON
        )

        get_target_property(_build_rpath ${_actual_target} BUILD_RPATH)
        if(NOT _build_rpath)
            set(_build_rpath "")
        endif()
        list(APPEND _build_rpath "@loader_path")
        list(REMOVE_DUPLICATES _build_rpath)

        get_target_property(_install_rpath ${_actual_target} INSTALL_RPATH)
        if(NOT _install_rpath)
            set(_install_rpath "")
        endif()
        list(APPEND _install_rpath "@loader_path")
        list(REMOVE_DUPLICATES _install_rpath)

        set_target_properties(${_actual_target} PROPERTIES
            BUILD_RPATH "${_build_rpath}"
            INSTALL_RPATH "${_install_rpath}"
        )
    endif()
endfunction()

function(_ryolib_shared_libraries OUT_VAR)
    get_property(_libraries GLOBAL PROPERTY RYOLIB_SHARED_LIBRARIES)
    if(NOT _libraries)
        set(_libraries "")
    endif()

    list(REMOVE_DUPLICATES _libraries)
    set(${OUT_VAR} "${_libraries}" PARENT_SCOPE)
endfunction()

function(_ryolib_find_mingw_runtime_dll OUT_VAR DLL_NAME)
    execute_process(
        COMMAND "${CMAKE_CXX_COMPILER}" "-print-file-name=${DLL_NAME}"
        OUTPUT_VARIABLE _dll
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    if(IS_ABSOLUTE "${_dll}" AND EXISTS "${_dll}")
        set(${OUT_VAR} "${_dll}" PARENT_SCOPE)
        return()
    endif()

    execute_process(
        COMMAND "${CMAKE_CXX_COMPILER}" "-print-sysroot"
        OUTPUT_VARIABLE _sysroot
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    execute_process(
        COMMAND "${CMAKE_CXX_COMPILER}" "-dumpmachine"
        OUTPUT_VARIABLE _machine
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    get_filename_component(_compiler_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)

    string(MAKE_C_IDENTIFIER "${DLL_NAME}" _dll_id)
    set(_found_var "_RYOLIB_MINGW_RUNTIME_${_dll_id}")
    unset(${_found_var} CACHE)
    find_file(${_found_var}
        NAMES "${DLL_NAME}"
        HINTS
            "${_sysroot}/${_machine}/bin"
            "${_sysroot}/${_machine}/lib"
            "${_sysroot}/bin"
            "${_sysroot}/lib"
            "${_compiler_dir}/../bin"
            "${_compiler_dir}/../lib"
        NO_DEFAULT_PATH
    )

    set(${OUT_VAR} "${${_found_var}}" PARENT_SCOPE)
endfunction()

function(_ryolib_mingw_runtime_dlls OUT_VAR)
    set(${OUT_VAR} "" PARENT_SCOPE)

    if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        return()
    endif()

    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(_libgcc_names libgcc_s_seh-1.dll)
    else()
        set(_libgcc_names libgcc_s_dw2-1.dll)
    endif()

    set(_dlls "")
    foreach(_name IN LISTS _libgcc_names)
        _ryolib_find_mingw_runtime_dll(_dll "${_name}")
        if(_dll)
            list(APPEND _dlls "${_dll}")
        endif()
    endforeach()

    foreach(_name IN ITEMS libstdc++-6.dll libwinpthread-1.dll)
        _ryolib_find_mingw_runtime_dll(_dll "${_name}")
        if(_dll)
            list(APPEND _dlls "${_dll}")
        endif()
    endforeach()

    list(REMOVE_DUPLICATES _dlls)
    set(${OUT_VAR} "${_dlls}" PARENT_SCOPE)
endfunction()

function(_ryolib_stage_mingw_runtime TARGET_NAME DESTINATION_DIR)
    _ryolib_mingw_runtime_dlls(_dlls)

    foreach(_dll IN LISTS _dlls)
        get_filename_component(_name "${_dll}" NAME)
        add_custom_command(
            TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${DESTINATION_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_dll}" "${DESTINATION_DIR}/${_name}"
            COMMENT "Copying ${_name} to ${DESTINATION_DIR}"
            VERBATIM
        )
    endforeach()
endfunction()
