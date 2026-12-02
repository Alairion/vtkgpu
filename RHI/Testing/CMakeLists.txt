vtk_add_test_cxx(vtkRHICxxTests tests
    TestRHIDevice.cxx,NO_VALID
)

vtk_test_cxx_executable(vtkRHICxxTests tests)

target_link_libraries(vtkGPUCxxTests PRIVATE vtkRHIVulkan)

# On Windows, add vtk binary directory to the paths so tests can run correctly
if(WIN32)
    set_tests_properties(VTKGPU::RHICxx-TestRHIDevice PROPERTIES ENVIRONMENT_MODIFICATION
        "PATH=path_list_append:$<TARGET_FILE_DIR:VTK::CommonCore>"
    )
endif()