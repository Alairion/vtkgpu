// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkVulkanInstance_h
#define vtkVulkanInstance_h

#include <memory> // for unique_ptr

#include "vtkObjectBase.h"
#include "vtkVulkanContextModule.h" // For export macro
#include "vtkParametrizedNew.h"

VTK_ABI_NAMESPACE_BEGIN

class vtkVulkanInstancePrivate;

/**
 * @class   vtkVulkanInstance
 * @brief   vtkVulkanInstance represent a Vulkan instance, the link between an
 * application and the system Vulkan loader.
 *
 * None.
 */
class VTKVULKANCONTEXT_EXPORT vtkVulkanInstance : public vtkObjectBase
{
public:
    vtkTypeWithParametrizedNewMacro(vtkVulkanInstance, vtkObjectBase);

    static vtkVulkanInstance* New(const std::string& application_name);
     void PrintSelf(std::ostream& os, vtkIndent indent) override;

    // Return true if we are able to find a Vulkan loader on host.
    // Note that this doesn't mean a Vulkan-capable device exists,
    // this can only be known once a Vulkan instance is queries for its physical devices!
    static bool CheckVulkanLoaderAvailability() noexcept;

    vtkVulkanInstancePrivate* GetImpl() noexcept
    {
        return this->Impl.get();
    }

    const vtkVulkanInstancePrivate* GetImpl() const noexcept
    {
        return this->Impl.get();
    }

protected:
    vtkVulkanInstance(const std::string& application_name);
    ~vtkVulkanInstance() override;

private:
    vtkVulkanInstance(const vtkVulkanInstance&) = delete;
    void operator=(const vtkVulkanInstance&) = delete;

    std::unique_ptr<vtkVulkanInstancePrivate> Impl;
};

VTK_ABI_NAMESPACE_END
#endif
