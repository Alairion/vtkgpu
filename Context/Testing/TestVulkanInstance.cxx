// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include <vtkVulkanInstance.h>
#include <vtkSmartPointer.h>

#include <iostream>

int TestVulkanInstance(int, char*[])
{
    if(!vtkVulkanInstance::CheckVulkanLoaderAvailability())
    {
        std::cerr << "Can not load vulkan loader." << std::endl;
        return 1;
    }

    auto instance = vtkSmartPointer<vtkVulkanInstance>::New("VTK tests");
    return 0;
}
