cmake_minimum_required(VERSION 3.20)
project(lsw2-native VERSION 0.6.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_custom_target(lsw2_git_commit ALL
    COMMAND "${CMAKE_COMMAND}"
        "-DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DOUTPUT=${CMAKE_CURRENT_BINARY_DIR}/lsw2_git_commit.h"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/GenGitCommit.cmake"
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/lsw2_git_commit.h"
    VERBATIM
)

set(LSW2_COMMON_WARNINGS
    -Wall
    -Wextra
    -Wno-unused-parameter
    -Wno-sign-compare
    -Werror=return-type
    -Werror=pointer-to-int-cast
    -Werror=int-to-pointer-cast
)

set(LSW2_C_WARNINGS
    ${LSW2_COMMON_WARNINGS}
    -Werror=implicit-function-declaration
    -Werror=int-conversion
    -Werror=incompatible-pointer-types
)

# --------------------------------------------------------------------------
# Core Native Runtime (32-bit NDS Virtual Arena, MMIO, Hardware Math, Dispatch)
# --------------------------------------------------------------------------
add_library(lsw2runtime STATIC
    src/hle/ds_runtime.c
    src/hle/ds_host_file.c
    src/hle/ds_boot.c
    src/hle/ds_mi.c
    src/hle/ds_fx.c
    src/hle/ds_libc.c
    src/hle/ds_rom.c
    src/hle/ds_fs.c
    src/hle/ds_card.c
    src/hle/ds_os.c
    src/hle/ds_parity.c
    src/hle/ds_debug.c
    src/hle/ds_heap.c
    src/hle/ds_input.c
    src/hle/ds_gx.c
    src/hle/ds_g3d.c
    src/hle/ds_engine_sdk.c
    src/hle/ds_snd.c
    src/hle/ds_tp.c
    src/hle/ds_net.c
)
target_include_directories(lsw2runtime PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(lsw2runtime PRIVATE ${LSW2_C_WARNINGS})

# --------------------------------------------------------------------------
# Pure Native Game Functions Archive (src/game/*.c / *.cpp)
# --------------------------------------------------------------------------
file(GLOB LSW2_GAME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game/*.cpp"
)

if(LSW2_GAME_SOURCES)
    add_library(lsw2game STATIC ${LSW2_GAME_SOURCES})
    target_include_directories(lsw2game PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(lsw2game PUBLIC lsw2runtime)
    target_compile_options(lsw2game PRIVATE
        $<$<COMPILE_LANGUAGE:C>:${LSW2_C_WARNINGS}>
        $<$<COMPILE_LANGUAGE:CXX>:${LSW2_COMMON_WARNINGS}>
    )

    add_library(lsw2ctors STATIC
        src/hle/ds_ctors.c
    )
    target_include_directories(lsw2ctors PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(lsw2ctors PUBLIC lsw2game lsw2runtime)
    target_compile_options(lsw2ctors PRIVATE ${LSW2_C_WARNINGS})

    add_library(lsw2fntable STATIC
        src/hle/ds_fn_table.c
    )
    target_include_directories(lsw2fntable PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(lsw2fntable PUBLIC lsw2game lsw2ctors lsw2runtime)
    target_compile_options(lsw2fntable PRIVATE ${LSW2_C_WARNINGS})
endif()

# --------------------------------------------------------------------------
# Native platform executables (M4.4)
# --------------------------------------------------------------------------
option(LSW2_BUILD_SDL "Build the SDL3 desktop executable" ON)
option(LSW2_MACOS_BUNDLE "Build the desktop executable as a macOS app bundle" ON)
add_library(lsw2platform STATIC
    src/platform/crash_log.c
    src/platform/hardware.c
    src/platform/ppu.c
    src/platform/gx.c
    src/platform/texture_pack.c
    src/platform/audio.c
)
add_dependencies(lsw2platform lsw2_git_commit)
target_include_directories(lsw2platform PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(lsw2platform PRIVATE lsw2runtime)
target_compile_definitions(lsw2platform PRIVATE
    LSW2_VERSION="${PROJECT_VERSION}"
    LSW2_HAS_GIT_COMMIT_H=1
)
target_compile_options(lsw2platform PRIVATE ${LSW2_C_WARNINGS})

add_executable(lsw2-native-headless src/platform/main.c src/platform/headless.c)
target_link_libraries(lsw2-native-headless PRIVATE lsw2platform lsw2fntable)
target_compile_options(lsw2-native-headless PRIVATE ${LSW2_C_WARNINGS})

if(LSW2_BUILD_SDL)
    find_package(SDL3 3.2 CONFIG REQUIRED)
    add_library(lsw2desktop STATIC src/platform/config.c src/platform/layout.c)
    target_link_libraries(lsw2desktop PUBLIC SDL3::SDL3 PRIVATE lsw2runtime)
    target_include_directories(lsw2desktop PUBLIC src/platform)
    target_compile_options(lsw2desktop PRIVATE ${LSW2_C_WARNINGS})
    add_executable(lsw2-native src/platform/main.c src/platform/sdl3.c)
    target_compile_definitions(lsw2-native PRIVATE LSW2_DESKTOP)
    target_link_libraries(lsw2-native PRIVATE lsw2platform lsw2fntable lsw2desktop)
    target_compile_options(lsw2-native PRIVATE ${LSW2_C_WARNINGS})
    if(APPLE)
        target_sources(lsw2-native PRIVATE
            src/platform/settings_window.c
            src/platform/debug_window.c
        )
        target_link_libraries(lsw2-native PRIVATE
            "-framework CoreFoundation" "-framework CoreGraphics" "-framework CoreText")
        set(metal_source "${CMAKE_CURRENT_BINARY_DIR}/gx_metal_source.h")
        add_custom_command(OUTPUT "${metal_source}"
            COMMAND "${CMAKE_COMMAND}" "-DSOURCE=${CMAKE_CURRENT_SOURCE_DIR}/src/platform/gx_metal.metal"
                "-DOUTPUT=${metal_source}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedMetal.cmake"
            DEPENDS src/platform/gx_metal.metal cmake/EmbedMetal.cmake
            VERBATIM)
        add_library(lsw2metal STATIC src/platform/gx_metal.c "${metal_source}")
        target_include_directories(lsw2metal PRIVATE "${CMAKE_CURRENT_BINARY_DIR}" include)
        target_link_libraries(lsw2metal PRIVATE SDL3::SDL3)
        target_compile_options(lsw2metal PRIVATE ${LSW2_C_WARNINGS})
        target_link_libraries(lsw2-native PRIVATE lsw2metal)
        target_compile_definitions(lsw2-native PRIVATE LSW2_METAL_GX)
    endif()
    get_target_property(LSW2_SDL_TYPE SDL3::SDL3 TYPE)
    if(APPLE AND LSW2_MACOS_BUNDLE)
        set_target_properties(lsw2-native PROPERTIES
            MACOSX_BUNDLE TRUE
            MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Info.plist.in"
            BUILD_WITH_INSTALL_RPATH TRUE
            INSTALL_RPATH "@executable_path/../Frameworks"
        )
        target_compile_definitions(lsw2-native PRIVATE LSW2_MACOS_BUNDLE)
        if(LSW2_SDL_TYPE STREQUAL "SHARED_LIBRARY")
            add_custom_command(TARGET lsw2-native POST_BUILD
                COMMAND "${CMAKE_COMMAND}" "-DAPP=$<TARGET_BUNDLE_DIR:lsw2-native>"
                    "-DEXECUTABLE=$<TARGET_FILE:lsw2-native>" "-DSDL=$<TARGET_FILE:SDL3::SDL3>"
                    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BundleSDL.cmake"
                VERBATIM)
        endif()
    endif()
    install(TARGETS lsw2-native BUNDLE DESTINATION . RUNTIME DESTINATION bin)
endif()

# --------------------------------------------------------------------------
# M1 Canary & Core Runtime Unit/Differential Tests
# --------------------------------------------------------------------------
enable_testing()
find_package(Python3 3.9 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(NAME function_naming_tools
        COMMAND "${Python3_EXECUTABLE}" -B
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_function_names.py")
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/canary_tests.c" AND TARGET lsw2game)
    add_executable(lsw2_canary_tests tests/canary_tests.c)
    target_link_libraries(lsw2_canary_tests PRIVATE lsw2game lsw2runtime)
    target_compile_options(lsw2_canary_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME canary_tests COMMAND lsw2_canary_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/m2_tests.c" AND TARGET lsw2game)
    add_executable(lsw2_m2_tests tests/m2_tests.c)
    target_link_libraries(lsw2_m2_tests PRIVATE lsw2game lsw2runtime)
    target_compile_options(lsw2_m2_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME m2_tests COMMAND lsw2_m2_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/boot_contract_tests.c")
    add_executable(lsw2_boot_contract_tests
        tests/boot_contract_tests.c
        src/game/AutoloadCallback.c
        src/game/func_01ffd2c8.c
    )
    target_link_libraries(lsw2_boot_contract_tests PRIVATE lsw2runtime)
    target_compile_options(lsw2_boot_contract_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME boot_contract_tests COMMAND lsw2_boot_contract_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/sbc_fifo_tests.c")
    add_executable(lsw2_sbc_fifo_tests
        tests/sbc_fifo_tests.c
        src/game/G3d_RenderSBCCommands.c
        src/game/func_01ffb658.c
        src/game/func_01ffb680.c
        src/game/func_01ffbd40.c
        src/game/func_01ffbe94.c
        src/game/NNSi_G3dFuncSbc_SHP_InternalDefault.c
        src/game/NNS_G3dGeBufferOP_N.c
        src/game/NNS_G3dGeFlushBuffer.c
        src/game/func_01ffc450.c
        src/game/func_0205e6e0.c
    )
    target_link_libraries(lsw2_sbc_fifo_tests PRIVATE lsw2runtime)
    target_compile_options(lsw2_sbc_fifo_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME sbc_fifo_tests COMMAND lsw2_sbc_fifo_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/m4_1_tests.c" AND TARGET lsw2ctors)
    add_executable(lsw2_m4_1_tests tests/m4_1_tests.c)
    target_link_libraries(lsw2_m4_1_tests PRIVATE lsw2ctors lsw2game lsw2runtime)
    target_compile_options(lsw2_m4_1_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME m4_1_tests COMMAND lsw2_m4_1_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/m4_2_tests.c" AND TARGET lsw2ctors)
    add_executable(lsw2_m4_2_tests
        tests/m4_2_tests.c
        src/game/AutoloadCallback.c
    )
    target_link_libraries(lsw2_m4_2_tests PRIVATE lsw2ctors lsw2game lsw2runtime)
    target_compile_options(lsw2_m4_2_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME m4_2_tests COMMAND lsw2_m4_2_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/m4_3a_tests.c")
    add_executable(lsw2_m4_3a_tests tests/m4_3a_tests.c)
    target_link_libraries(lsw2_m4_3a_tests PRIVATE lsw2runtime)
    target_compile_options(lsw2_m4_3a_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME m4_3a_tests COMMAND lsw2_m4_3a_tests)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/m4_3b_tests.c")
    add_executable(lsw2_m4_3b_tests tests/m4_3b_tests.c)
    target_link_libraries(lsw2_m4_3b_tests PRIVATE lsw2runtime)
    target_compile_options(lsw2_m4_3b_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME m4_3b_tests COMMAND lsw2_m4_3b_tests)
endif()

add_executable(lsw2_m4_3c_tests tests/m4_3c_tests.c)
target_link_libraries(lsw2_m4_3c_tests PRIVATE lsw2fntable)
target_compile_options(lsw2_m4_3c_tests PRIVATE ${LSW2_C_WARNINGS})
add_test(NAME m4_3c_tests COMMAND lsw2_m4_3c_tests)

add_executable(lsw2_m4_4_tests tests/m4_4_tests.c)
target_include_directories(lsw2_m4_4_tests PRIVATE src/platform)
target_link_libraries(lsw2_m4_4_tests PRIVATE lsw2platform lsw2fntable)
target_compile_options(lsw2_m4_4_tests PRIVATE ${LSW2_C_WARNINGS})
add_test(NAME m4_4_tests COMMAND lsw2_m4_4_tests)

add_executable(lsw2_save_tests tests/save_tests.c)
target_link_libraries(lsw2_save_tests PRIVATE lsw2runtime)
target_compile_options(lsw2_save_tests PRIVATE ${LSW2_C_WARNINGS})
add_test(NAME save_tests COMMAND lsw2_save_tests)

add_executable(lsw2_render_tests tests/render_tests.c)
target_include_directories(lsw2_render_tests PRIVATE src/platform)
target_link_libraries(lsw2_render_tests PRIVATE lsw2platform lsw2runtime)
target_compile_options(lsw2_render_tests PRIVATE ${LSW2_C_WARNINGS})
add_test(NAME render_tests COMMAND lsw2_render_tests)
if(TARGET lsw2metal)
    target_link_libraries(lsw2_render_tests PRIVATE lsw2metal SDL3::SDL3)
    target_compile_definitions(lsw2_render_tests PRIVATE LSW2_TEST_METAL)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/metal-tests")
    add_test(NAME metal_tests COMMAND lsw2_render_tests --metal)
    set_tests_properties(metal_tests PROPERTIES SKIP_RETURN_CODE 77
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/metal-tests")
endif()

if(LSW2_BUILD_SDL)
    add_executable(lsw2_desktop_tests tests/desktop_tests.c)
    target_link_libraries(lsw2_desktop_tests PRIVATE lsw2desktop lsw2runtime)
    target_compile_options(lsw2_desktop_tests PRIVATE ${LSW2_C_WARNINGS})
    add_test(NAME desktop_tests COMMAND lsw2_desktop_tests)
endif()

add_executable(lsw2_crash_log_tests tests/crash_log_tests.c)
target_include_directories(lsw2_crash_log_tests PRIVATE src/platform)
target_link_libraries(lsw2_crash_log_tests PRIVATE lsw2platform lsw2runtime)
target_compile_options(lsw2_crash_log_tests PRIVATE ${LSW2_C_WARNINGS})
add_test(NAME crash_log_tests COMMAND lsw2_crash_log_tests)
