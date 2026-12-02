cmake_minimum_required(VERSION 3.21)

project(VTKVulkan)

find_package(VTK REQUIRED)

option(BUILD_TESTING "" OFF)
option(BUILD_SHARED_LIBS "" ON)
include(CTest)

include(CMakeDependentOption)
cmake_dependent_option(VTK_GPU_ENABLE_VULKAN "Enable Vulkan backend." ON [[NOT APPLE]] OFF)
if(VTK_GPU_ENABLE_VULKAN)
	add_subdirectory(tephra)
endif()

if(BUILD_TESTING)
	set(module_build_args ENABLE_TESTS ON)
endif()

# Used by VTK macros
include(GNUInstallDirs)
vtk_module_find_modules(module_files ${CMAKE_CURRENT_SOURCE_DIR})
vtk_module_scan(
  MODULE_FILES        ${module_files}
  REQUEST_MODULES     VTKGPU::POC VTKGPU::RHI VTKGPU::RHIVulkan
  PROVIDES_MODULES    modules
  ${module_build_args}
)
vtk_module_build(
  MODULES             ${modules}
  INSTALL_EXPORT      VTKGPU
  CMAKE_DESTINATION   "cmake/VTKGPU"
  VERSION             "${PROJECT_VERSION}"
  SOVERSION           "1"
)
if(VTK_WRAP_PYTHON)
  # Wrap modules without installing headers as this is a runtime only package
  vtk_module_wrap_python(
    MODULES             ${modules}
    PYTHON_PACKAGE      "VTKGPU"
    SOABI               "${Python${VTK_PYTHON_VERSION}_SOABI}"
    BUILD_STATIC        OFF
    BUILD_PYI_FILES     ON
    INSTALL_HEADERS     OFF
    LIBRARY_DESTINATION "." # this generate warnings, but we can't do anything else...
    MODULE_DESTINATION  "."
  )
endif()