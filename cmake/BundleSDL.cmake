set(frameworks "${APP}/Contents/Frameworks")
file(MAKE_DIRECTORY "${frameworks}")
if(SDL MATCHES "^(.*/([^/]+\\.framework))/(.*)$")
    file(COPY "${CMAKE_MATCH_1}" DESTINATION "${frameworks}")
    set(relative "${CMAKE_MATCH_2}/${CMAKE_MATCH_3}")
else()
    get_filename_component(relative "${SDL}" NAME)
    configure_file("${SDL}" "${frameworks}/${relative}" COPYONLY)
endif()
execute_process(COMMAND otool -D "${SDL}" OUTPUT_VARIABLE dylib_id
    OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
string(REGEX REPLACE "^[^\n]*:\n" "" dylib_id "${dylib_id}")
set(bundled_id "@rpath/${relative}")
if(NOT dylib_id STREQUAL bundled_id)
    execute_process(COMMAND codesign --display "${frameworks}/${relative}"
        RESULT_VARIABLE signed OUTPUT_QUIET ERROR_QUIET)
    if(signed EQUAL 0)
        execute_process(COMMAND codesign --remove-signature "${frameworks}/${relative}"
            COMMAND_ERROR_IS_FATAL ANY)
    endif()
    execute_process(COMMAND install_name_tool -id "${bundled_id}" "${frameworks}/${relative}"
        COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND install_name_tool -change "${dylib_id}" "${bundled_id}" "${EXECUTABLE}"
        COMMAND_ERROR_IS_FATAL ANY)
endif()
execute_process(COMMAND codesign --force --sign - "${frameworks}/${relative}"
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND codesign --force --sign - "${APP}" COMMAND_ERROR_IS_FATAL ANY)
