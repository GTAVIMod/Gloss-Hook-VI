cmake_minimum_required(VERSION 3.20)
project(ScriptHookVI VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "ARM")
    message(FATAL_ERROR "The offline SDK sample host targets Windows x64. The Python package probe runs independently.")
endif()

add_library(ScriptHookVI SHARED src/runtime.cpp src/asi_loader.cpp)
target_compile_definitions(ScriptHookVI PRIVATE SHVI_BUILD_RUNTIME)
if(MSVC)
    target_compile_options(ScriptHookVI PRIVATE /utf-8)
endif()
target_include_directories(ScriptHookVI PUBLIC include)
target_compile_features(ScriptHookVI PUBLIC cxx_std_17)
target_sources(ScriptHookVI PRIVATE include/shvi/asi_loader.h include/natives.h include/shvi/native_call.hpp include/shvi/game_native.h)
install(TARGETS ScriptHookVI RUNTIME DESTINATION bin ARCHIVE DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)
install(FILES profiles/xbox-1.0.2.1-natives.tsv profiles/xbox-1.0.2.1-handle-abi.tsv
        DESTINATION share/ScriptHookVI)

add_library(shvi_counter SHARED examples/counter/counter.cpp examples/counter/counter_exports.cpp)
set_target_properties(shvi_counter PROPERTIES SUFFIX ".asi")
target_link_libraries(shvi_counter PRIVATE ScriptHookVI)
target_compile_definitions(shvi_counter PRIVATE SHVI_BUILD_PLUGIN)

add_library(shvi_coordinates SHARED examples/coordinates/coordinates.cpp)
set_target_properties(shvi_coordinates PROPERTIES SUFFIX ".asi")
target_link_libraries(shvi_coordinates PRIVATE ScriptHookVI)
target_compile_definitions(shvi_coordinates PRIVATE SHVI_BUILD_PLUGIN)
install(TARGETS shvi_coordinates RUNTIME DESTINATION bin ARCHIVE DESTINATION lib)

option(SHVI_BUILD_IMGUI_PREVIEW "Build the Win32/DX11 coordinates HUD preview" OFF)
if(SHVI_BUILD_IMGUI_PREVIEW)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    FetchContent_Declare(shvi_imgui
        URL https://codeload.github.com/ocornut/imgui/zip/refs/tags/v1.91.9b
        URL_HASH SHA256=fd37507c8476a6d14cc7c4b352401f31bcbd0f0d995d35390811e968c466f46e)
    FetchContent_MakeAvailable(shvi_imgui)
    add_executable(shvi_coordinates_preview examples/coordinates/coordinates_preview.cpp
        ${shvi_imgui_SOURCE_DIR}/imgui.cpp ${shvi_imgui_SOURCE_DIR}/imgui_draw.cpp
        ${shvi_imgui_SOURCE_DIR}/imgui_tables.cpp ${shvi_imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${shvi_imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
        ${shvi_imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp)
    target_include_directories(shvi_coordinates_preview PRIVATE
        ${shvi_imgui_SOURCE_DIR} ${shvi_imgui_SOURCE_DIR}/backends)
    target_link_libraries(shvi_coordinates_preview PRIVATE ScriptHookVI d3d11 dxgi d3dcompiler dwmapi)
    add_dependencies(shvi_coordinates_preview shvi_coordinates)
    add_custom_command(TARGET shvi_coordinates_preview POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${shvi_imgui_SOURCE_DIR}/LICENSE.txt" "$<TARGET_FILE_DIR:shvi_coordinates_preview>/imgui-LICENSE.txt")
    install(TARGETS shvi_coordinates_preview RUNTIME DESTINATION bin)
    install(FILES "${shvi_imgui_SOURCE_DIR}/LICENSE.txt" DESTINATION bin RENAME imgui-LICENSE.txt)
endif()

include(CTest)
if(BUILD_TESTING)
    add_library(asi_failure_plugin SHARED tests/asi_failure_plugin.cpp)
    set_target_properties(asi_failure_plugin PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-plugins")
    target_compile_definitions(asi_failure_plugin PRIVATE SHVI_BUILD_PLUGIN)
    target_link_libraries(asi_failure_plugin PRIVATE ScriptHookVI)
    add_executable(runtime_tests tests/runtime_tests.cpp)
    target_link_libraries(runtime_tests PRIVATE ScriptHookVI)
    add_test(NAME sdk.lifecycle COMMAND runtime_tests)
    add_test(NAME sdk.asi_failures COMMAND runtime_tests "$<TARGET_FILE:asi_failure_plugin>")
    add_executable(coordinates_tests tests/coordinates_tests.cpp)
    target_link_libraries(coordinates_tests PRIVATE ScriptHookVI)
    add_dependencies(coordinates_tests shvi_coordinates)
    add_test(NAME sdk.coordinates COMMAND coordinates_tests "$<TARGET_FILE:shvi_coordinates>")
    if(SHVI_BUILD_IMGUI_PREVIEW)
        add_test(NAME sdk.coordinates_imgui COMMAND shvi_coordinates_preview --smoke)
    endif()
    add_executable(native_sdk_tests tests/native_sdk_tests.cpp)
    target_link_libraries(native_sdk_tests PRIVATE ScriptHookVI)
    add_test(NAME sdk.game_natives COMMAND native_sdk_tests)
    find_package(Python3 3.9 COMPONENTS Interpreter REQUIRED)
    add_test(NAME xbox.compatibility COMMAND "${Python3_EXECUTABLE}" -m unittest discover
             -s "${CMAKE_CURRENT_SOURCE_DIR}/tests" -p test_xbox_package.py -v)
    set(SHVI_XBOX_DIR "" CACHE PATH "Optional local Xbox package for the offline integration test")
    if(SHVI_XBOX_DIR)
        add_test(NAME xbox.local_package COMMAND "${Python3_EXECUTABLE}"
                 "${CMAKE_CURRENT_SOURCE_DIR}/tools/shvi.py" run-sample "${SHVI_XBOX_DIR}"
                 --bin-dir "$<TARGET_FILE_DIR:shvi_counter>" --ticks 3)
    endif()
    add_test(NAME sdk.asi_loader COMMAND "${Python3_EXECUTABLE}"
             "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_asi_loader.py" "$<TARGET_FILE_DIR:shvi_counter>")
    add_test(NAME sdk.package_host COMMAND "${Python3_EXECUTABLE}"
             "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_package_host.py" "$<TARGET_FILE_DIR:shvi_counter>")
endif()
