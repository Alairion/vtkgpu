cmake_minimum_required(VERSION 3.21)

project(VTKVulkan)

find_package(VTK REQUIRED)

option(BUILD_TESTING "" OFF)
option(BUILD_SHARED_LIBS "" ON)
include(CTest)

add_subdirectory(tephra)

if(BUILD_TESTING)
	set(module_build_args ENABLE_TESTS ON)
endif()

# Used by VTK macros
include(GNUInstallDirs)
vtk_module_find_modules(module_files ${CMAKE_CURRENT_SOURCE_DIR})
vtk_module_scan(
  MODULE_FILES        ${module_files}
  REQUEST_MODULES     VTKGPU::POC
  PROVIDES_MODULES    modules
  ${module_build_args}
)
vtk_module_build(
  MODULES             ${modules}
  INSTALL_EXPORT      VTKVulkan
  CMAKE_DESTINATION   "cmake/VTKVulkan"
  VERSION             "${PROJECT_VERSION}"
  SOVERSION           "1"
)
