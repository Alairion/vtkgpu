# VTK GPU external module

This is an experiment to make GPUs first-class citizens of VTK.

## The idea

VTK default use-case is what I condider being "simplicity and compatibility" that is great for research purpose,
which is the original use of VTK.  
But when it comes to industrial end-user application, this becomes an issue because it is too limited
to get good performances for real-time visualization applications, and also lack some shiny modern features.

This is maily due to a major flaw core VTK has: the single-threaded-synchronous API.  
Those are lots of buzz words but let's dive into a few of them:
- Currently VTK Rendering module has a synchronous single-threaded execution model looks roughly like this:
`Inputs <- Algos <- Mapper <- Renderers`. Everything before "mapper" is CPU-sided (even tho things like vtkm/viscores exists, it is still downloaded back to CPU), mapper
then upload on GPU when needed. Trying to do anything not supported by a mapper is a dead-end, unless you write a custom one from
scratch, or if you are lucky, sometimes a shader replacement can do the trick.
- VTK default rendering backend needs maximum compatibility, and sometimes you pay the price with performances. VTK uses OpenGL since
it is widely available since a very long time, on desktops, embeded, mobile, web etc. But OpenGL is too old and ill-designed for 2026.
VTK is moving toward a WebGPU backend, which is great for maximum compatibility while having a much better API and overall design.
But WebGPU will always be limited by the common limiting factor: web and mobile, as it designed to work on them.
You want mesh shaders? Hardware raytracing? 64-bits primitives? Low-level features, like buffer addresses?
Then you can't, and that completely fine.
Using OpenGL or WebGPU is a logical choice for VTK, as compatibility is a very important criteria. 
- Some features are fully synchronous and you have to deal with it even if you don't need to have them synchronous.
For example, you want to use `vtkHardwarePicker`, you pick, it send rendering commands to the GPU, then wait,
download the results, and return them. In some cases picking could be async, or even stay in the GPU pipeline
if it is used to manipulate GPU sided information only.
That an example of something almost impossible to do with current VTK execution and memory model.

## What I would like

This is a proof of concept that tries to bring to VTK the following features, concepts and goodies:
- A custom VTK-based Rendering Hardware Interface (RHI),
which is a cross-platform graphics API that abstract platform-specific APIs.
- A GPU-aware pipeline execution model for VTK, based on the RHI.
- A GPU-aware data-model, for the GPU-aware pipelines, based on the RHI.
- Asynchronous execution model that enable waiting (and polling) when needed,
instead of the synchronous model of VTK.

Something that is still to determine: how to handle shader languages?
I went with slang, as it is the newest brand new language, so it must be the best, right?

## Problems to solve

### GPU Data Pipelines

Modern (2020+) GPUs are very capable on their own, the CPU no longer needs to babysit them 24/24h.
Indirect dispatch, buffer device addrress, GPU generated commands (very recent).

This should be possible to have much more GPU centric data and execution model.

### RenderingCore API

VTK RenderingCore API suffers from its age. It has been defined at a time where OpenGL was the only viable non-Windows-only API
and so is mainly made for it. The API itself has the same flaws as VTK as a whole:  
synchronous and single-threaded approach, delayed and chaotic initialization patterns, state-machines everywhere, the window-centric context...

VTK rendering engine is also built in a way that is really original. The actor-mapper relationship, the renderer soup, everything
is pretty different from a regular, modern, rendering engine.

I'm still not sure if this POC should have its own RenderingCore API...

### CPU bound operation, that are expected to be instantly resolved

vtkRenderingCore classes except things to be updated at any point.
For example before rendering, the vtkRenderer will update all actors to compute their bounds to reset the camera.
Computing bounds will by default call `vtkActor::GetBounds()`,
which calls `vtkMapper::GetBounds`,
which update the whole pipeline then call `vtkDataSet::GetBounds()` or similar.
This will break the "full" GPU pipeline.
While some algorithm could probably estimate bounds, getting the right value might be complex.

## Non goals

- VTK classic object, data and executions models (the CPU sided ones) are its strenghs, I won't change any of that.
- Web. Unless WebGPU gets enough features, for now I want the shiny 2020+ features, that don't belong to WebGPU drafts (2026).
- Non-breaking changes.
- Coding style: it will follow VTK coding style and structure as long as I think they are non-problematic.

## Code organization of the POC

None, this is pure madness.

## Code organization to be if this must become a thing

This repository is split into two libraries, there are the VTK modules, Tephra and NotEnoughStandards.  

Tephra is a C\+\+20 API that provide an API similar to Vulkan, but with quick and easy to use syntaxes for the use cases we want to support.  
It was initially made for my (=Alexy Pellegrini) game engine, Captal.  
Tephra has its own coding convensions and style.  
NotEnoughStandards is also from me, I only use one of its file as Tephra originally used it.

### TODO

- [ ] Replace nes::shared_library with whatever VTK provides (vtksys or vtkDynamicLoader)
- [ ] Replace custom memory allocator with VMA (or at least provides the two implementations)
- [ ] Tephra could be entirely removed, all classes need PIMPL and eventually platform specific implementations (metal, vulkan)

## Contributing

This repo uses the same contributing rules as VTK.

## License

Tephra and NotEnoughStandards are licensed under the MIT License.
The VTK modules are licensed under BSD-3 Clause.
