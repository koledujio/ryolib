if(NOT DEFINED RYOLIB_SOURCE_PATTERN OR NOT DEFINED RYOLIB_DESTINATION_DIR)
    message(FATAL_ERROR "CopySharedLibrary.cmake requires RYOLIB_SOURCE_PATTERN and RYOLIB_DESTINATION_DIR")
endif()

file(GLOB _candidates "${RYOLIB_SOURCE_PATTERN}")
file(MAKE_DIRECTORY "${RYOLIB_DESTINATION_DIR}")

foreach(_candidate IN LISTS _candidates)
    if(IS_DIRECTORY "${_candidate}")
        continue()
    endif()

    get_filename_component(_name "${_candidate}" NAME)
    if(NOT (_name MATCHES "\\.dylib$" OR _name MATCHES "\\.so(\\..*)?$" OR _name MATCHES "\\.dll$"))
        continue()
    endif()
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${_candidate}"
            "${RYOLIB_DESTINATION_DIR}/${_name}"
    )
endforeach()
