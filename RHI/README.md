# VTK Rendering Hardware Interface (RHI)

This module contains non-VTK objects types that defines a RHI,
intended to be used as an implementation detail for the VTK::GPU module.

## Design

The API has three levels: front RHI API, implementation interfaces and backend.

### The front API

The front API mostly consists of calling the implementation, `this->Impl->XXX()`.  
All objects have an "adoption constructor", that takes an [implementation](#the-implementation-API) to initialize the object
using a concrete backend instance of their implementation interface.
```cpp
vtkRHIXXX(<args>...);
vtkRHIXXX(std::unique_ptr<vtkRHIXXX> impl);
```

Most objects are supposed to be allocated through the vtkRHIDevice:
```cpp
vtkRHIBuffer = device->CreateBuffer(...);
```

Object can give you access to their implemenration using `GetImpl()`.  

### The implementation API 

The implementations are not expected to be wrappable or use VTK object model. Most types a simple C++ classes.

#### Interfaces
 
Defined in [`vtkRHIBackend.h`](vtkRHIBackend.h).  
A collection of interfaces (virtual pure classes without member variables) defining the real APIs, e.g. vtkRHIBufferImpl.  
This API only references other interfaces, standard types, and common enums and structures [`vtkTypes.h`](vtkTypes.h).

### The backends

The concrete implementation of the implementation API, one per supported API. e.g. vtkVulkanBuffer.

## Implementation

This module only depends on the VTK::CommonCore module.

### vtkRHIInstance

This class is special as it is the only one instantiated using a "constructor" (static `New` with parameters).
It can be used to list physical devices (vtkRHIPhysicalDevice) and create a device from it (vtkRHIDevice) from them.  
It also controls global-level parameters.

```
auto instance = vtkSmartPointer<vtkRHIInstance>::New(); // use default backend with default params
```

### vtkRHIDevice

This class is obtained through an vtkRHIInstance.
It serves as a "context" for all device operations,
including creating device objects, such as buffers, textures and more.

```
vtkSmartPointer<vtkRHIDevice> device = instance->CreateDevice(); // default device, from now on, everything is instantiated through the device.
```

## Compatibility

### Instance and Device boundaries

Giving an object that has been created by another instance or device to an object (implementation or frontend) is erroneous unless specified otherwise.
