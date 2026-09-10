vtk_add_test_cxx(vtkVulkanInstanceCxxTests tests
    TestVulkanInstance.cxx,NO_VALID
)

vtk_test_cxx_executable(vtkVulkanInstanceCxxTests tests)

# On Windows, add vtk binary directory to the paths so tests can run correctly
if(WIN32)
    set_tests_properties(VTKVulkan::ContextCxx-TestVulkanInstance PROPERTIES ENVIRONMENT_MODIFICATION
        "PATH=path_list_append:$<TARGET_FILE_DIR:VTK::CommonCore>"
    )
endif()