cmake_minimum_required(VERSION 3.27)

project(Tephra)

include(CMakeDependentOption) # Set a default value for each platform
cmake_dependent_option(TEPHRA_USE_PLATFORM_ANDROID "If on, enable the Android surface extension" ON "${CMAKE_SYSTEM_NAME} STREQUAL Android" OFF)
cmake_dependent_option(TEPHRA_USE_PLATFORM_WIN32 "If on, enable the Windows surface extension" ON "${CMAKE_SYSTEM_NAME} STREQUAL Windows" OFF)
cmake_dependent_option(TEPHRA_USE_PLATFORM_XLIB "If on, enable the Linux Xlib surface extension" ON "${CMAKE_SYSTEM_NAME} STREQUAL Linux" OFF)
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    option(TEPHRA_USE_PLATFORM_XCB "If on, enable the Linux XCB surface extension" OFF)
    option(TEPHRA_USE_PLATFORM_WAYLAND "If on, enable the Linux Wayland surface extension" OFF)
endif()
cmake_dependent_option(TEPHRA_USE_PLATFORM_IOS "If on, enable the IOS surface extension" ON "${CMAKE_SYSTEM_NAME} STREQUAL iOS" OFF)
cmake_dependent_option(TEPHRA_USE_PLATFORM_MACOS "If on, enable the OSX surface extension" ON "${CMAKE_SYSTEM_NAME} STREQUAL Darwin" OFF)

find_package(Vulkan REQUIRED)

if(TEPHRA_USE_PLATFORM_XLIB)
    find_package(X11 REQUIRED)
endif()

add_library(Tephra
    tephra/tphvk/helper.cpp
    tephra/tphvk/memory.cpp
    tephra/tphvk/vulkan_functions.cpp
    tephra/tphvk/vulkan.cpp

    tephra/application.cpp
    tephra/buffer.cpp
    tephra/commands.cpp
    tephra/debug_utils.cpp
    tephra/descriptor.cpp
    tephra/device.cpp
    tephra/hardware.cpp
    tephra/pipeline.cpp
    tephra/query.cpp
    tephra/render_target.cpp
    tephra/shader.cpp
    tephra/surface.cpp
    tephra/swapchain.cpp
    tephra/synchronization.cpp
    tephra/texture.cpp
)

include(GenerateExportHeader)
generate_export_header(Tephra
    EXPORT_MACRO_NAME "TEPHRA_API"
    EXPORT_FILE_NAME "tephra_export.hpp"
)

target_sources(Tephra PUBLIC FILE_SET HEADERS
    BASE_DIRS 
        ${CMAKE_CURRENT_BINARY_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/tephra_export.hpp
        nes/shared_library.hpp
        tephra/tphvk/helper.hpp
        tephra/tphvk/memory.hpp
        tephra/tphvk/vulkan_functions.hpp
        tephra/tphvk/vulkan.hpp
        tephra/application.hpp
        tephra/bits.hpp
        tephra/buffer.hpp
        tephra/commands.hpp
        tephra/debug_utils.hpp
        tephra/descriptor.hpp
        tephra/device.hpp
        tephra/enum_operations.hpp
        tephra/enumerations.hpp
        tephra/hardware.hpp
        tephra/optional_ref.hpp
        tephra/pipeline.hpp
        tephra/query.hpp
        tephra/read_file.hpp
        tephra/render_target.hpp
        tephra/shader.hpp
        tephra/stack_allocator.hpp
        tephra/surface.hpp
        tephra/swapchain.hpp
        tephra/synchronization.hpp
        tephra/texture.hpp
        tephra/underlying_cast.hpp
        tephra/version.hpp
)

target_compile_definitions(Tephra PUBLIC VK_NO_PROTOTYPES)
if(WIN32)
    target_compile_definitions(Tephra PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
    set_target_properties(Tephra PROPERTIES MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    target_compile_options(Tephra PUBLIC /wd4251)
endif()
target_compile_features(Tephra PUBLIC cxx_std_20)

target_link_libraries(Tephra
    PUBLIC
        Vulkan::Headers
    PRIVATE
        $<$<BOOL:${TEPHRA_USE_PLATFORM_XLIB}>:X11::X11>
)

target_compile_definitions(Tephra PUBLIC
    $<$<BOOL:${TEPHRA_USE_PLATFORM_ANDROID}>:TPH_PLATFORM_ANDROID>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_IOS}>:TPH_PLATFORM_IOS>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_WIN32}>:TPH_PLATFORM_WIN32>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_MACOS}>:TPH_PLATFORM_MACOS>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_XLIB}>:TPH_PLATFORM_XLIB>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_XCB}>:TPH_PLATFORM_XCB>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_WAYLAND}>:TPH_PLATFORM_WAYLAND>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_ANDROID}>:VK_USE_PLATFORM_ANDROID_KHR>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_IOS}>:VK_USE_PLATFORM_IOS_MVK>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_WIN32}>:VK_USE_PLATFORM_WIN32_KHR>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_MACOS}>:VK_USE_PLATFORM_MACOS_MVK>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_XLIB}>:VK_USE_PLATFORM_XLIB_KHR>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_XCB}>:VK_USE_PLATFORM_XCB_KHR>
    $<$<BOOL:${TEPHRA_USE_PLATFORM_WAYLAND}>:VK_USE_PLATFORM_WAYLAND_KHR>
)

target_include_directories(Tephra
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_BINARY_DIR}
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)

set_target_properties(Tephra PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    # Mimic VTK output directories
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR}
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}
)

install(TARGETS Tephra EXPORT TephraTargets
    FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDE_DIR})
install(EXPORT TephraTargets DESTINATION cmake)
export(EXPORT TephraTargets)
