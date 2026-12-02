// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause

#include <vtkRHIBuffer.h>
#include <vtkRHIDevice.h>
#include <vtkRHIInstance.h>
#include <vtkRHITimelineSemaphore.h>
#include <vtkSmartPointer.h>

#include <iostream>

int main()
{
    auto instance = vtkSmartPointer<vtkRHIInstance>::New();
    instance->ValidationEnabled = false;
    instance->DebugMessengerEnabled = false;
    instance->Initialize();
    if (!instance->GetImpl())
    {
        std::cerr << "Failed to create the RHI instance." << std::endl;
        return 1;
    }

    auto device = vtkSmartPointer<vtkRHIDevice>::New();
    device->Initialize(instance);
    if (!device->GetImpl())
    {
        std::cerr << "Failed to create the RHI device." << std::endl;
        return 1;
    }

    bool valid = true;

    auto* buffer = device->CreateBuffer(1024, vtkRHIBufferUsage::Uniform);
    valid = valid && buffer != nullptr && buffer->GetSize() == 1024;
    if (buffer)
    {
        buffer->Delete();
    }

    auto* semaphore = device->CreateTimelineSemaphore();
    semaphore->Signal(1);
    valid = valid && semaphore->GetValue() == 1;
    valid = valid && semaphore->TryWait(1);
    semaphore->Delete();

    device->WaitIdle();

    std::cout << (valid ? "RHI smoke test passed." : "RHI smoke test failed.") << std::endl;
    return valid ? 0 : 1;
}
