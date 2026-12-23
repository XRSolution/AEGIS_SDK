cmake_minimum_required(VERSION 3.16)
project(vuesample LANGUAGES CXX)

# Folder of the vuesdk package: include/vuesdk/*.h, lib/vuesdk.lib and bin/*.dll
set(VUESDK_DIR "" CACHE PATH "Folder of the vuesdk package")
if(NOT EXISTS "${VUESDK_DIR}/include/vuesdk/vuesdk.hpp")
    message(FATAL_ERROR "Set the SDK folder: cmake -B build -DVUESDK_DIR=C:/AEGIS/vuesdk")
endif()
find_library(VUESDK_LIBRARY vuesdk PATHS "${VUESDK_DIR}/lib" NO_DEFAULT_PATH REQUIRED)

add_executable(vuesample main.cpp 01_info.cpp 02_solids.cpp 03_tree.cpp 04_export_obj.cpp 05_async.cpp)
target_compile_features(vuesample PRIVATE cxx_std_17)
target_include_directories(vuesample PRIVATE "${VUESDK_DIR}/include")
target_link_libraries(vuesample PRIVATE "${VUESDK_LIBRARY}")

if(MSVC)
    target_compile_options(vuesample PRIVATE /utf-8 /W4)
endif()
if(WIN32)   # vuesdk.dll, xrdlicense.dll and aegis.lic must be beside the program
    add_custom_command(TARGET vuesample POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${VUESDK_DIR}/bin" "$<TARGET_FILE_DIR:vuesample>")
endif()
