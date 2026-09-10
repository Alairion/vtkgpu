function(compile_slang_shader source output profile target entry_point)
	find_program(SLANG_COMPILER slangc PATHS "$ENV{VULKAN_SDK}/Bin" REQUIRED)
	execute_process(COMMAND "${SLANG_COMPILER}" ${source}
		-profile "${profile}"
		-target "${target}"
		-entry "${entry_point}"
		-o "${output}"
		-reflection-json "${output}-reflection.json"
	)
endfunction()
function(compile_slang_module source output)
	find_program(SLANG_COMPILER slangc PATHS "$ENV{VULKAN_SDK}/Bin" REQUIRED)
	execute_process(COMMAND "${SLANG_COMPILER}" ${source}
		-o "${output}"
	)
endfunction()
function(reflect_slang_shader source output target)
	find_program(SLANG_COMPILER slangc PATHS "$ENV{VULKAN_SDK}/Bin" REQUIRED)
	execute_process(COMMAND "${SLANG_COMPILER}" ${source}
		-target "${target}"
		-no-codegen
		-reflection-json "${output}-reflection.json"
	)
endfunction()

foreach(class_name IN ITEMS 
	Actor
	Light
	PolyDataMapper
	Renderer
	RenderWindow
)
	vtk_object_factory_declare(
		BASE "vtk${class_name}"
		OVERRIDE "vtkGPU${class_name}"
	)
endforeach()

vtk_object_factory_configure(
  SOURCE_FILE vtk_object_factory_source
  HEADER_FILE vtk_object_factory_header
  EXPORT_MACRO "VTKGPUPOC_EXPORT"
)

vtk_module_add_module(VTKGPU::POC
  CLASSES
  	vtkGPUActor
  	vtkGPUBuffer
	vtkGPUContext
	vtkGPUFuture
	vtkGPULight
	vtkGPUPolyDataMapper
	vtkGPURenderer
	vtkGPURenderWindow
  SOURCES
	${vtk_object_factory_source}
  PRIVATE_HEADERS
	${vtk_object_factory_header}
)

vtk_module_link(VTKGPU::POC PUBLIC Tephra) # XXX: Private or replaced

compile_slang_module(${CMAKE_CURRENT_SOURCE_DIR}/shaders/vtk.slang ${CMAKE_CURRENT_BINARY_DIR}/vtk.slang-module)
compile_slang_shader(${CMAKE_CURRENT_SOURCE_DIR}/shaders/test.slang ${CMAKE_CURRENT_BINARY_DIR}/test.spirv glsl_450 spirv computeMain)
