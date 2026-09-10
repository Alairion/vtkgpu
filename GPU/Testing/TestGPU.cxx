// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause

#include <vtkSmartPointer.h>
#include <vtkGPUContext.h>
#include <vtkGPUBuffer.h>

#include <vtkHardwareWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkSphereSource.h>
#include <vtkLogger.h>
#include <vtkPolyDataNormals.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkStreamingDemandDrivenPipeline.h>
#include <vtkObjectFactory.h>
#include <vtkInformation.h>
#include <vtkInformationKey.h>
#include <vtkInformationRequestKey.h>
#include <vtkInformationObjectBaseKey.h>
#include <vtkInformationVector.h>
#include <vtkInformationIntegerKey.h>
#include <vtkWarpVector.h>
#include <vtkFloatArray.h>
#include <vtkDataSetAttributes.h>
#include <vtkPointData.h>

#include <vtkGPURenderWindow.h>

#include <iostream>

class vtkGPUDataObject : public vtkObject
{
public:


private:

};

class vtkGPUExecutive : public vtkStreamingDemandDrivenPipeline
{
public:
    static vtkGPUExecutive* New();
    vtkTypeMacro(vtkGPUExecutive, vtkStreamingDemandDrivenPipeline);
    void PrintSelf(ostream& os, vtkIndent indent) override
    {
        this->Superclass::PrintSelf(os, indent.GetNextIndent());
    }

    static vtkInformationRequestKey* REQUEST_ACQUIRE_GPU_CONTEXT();
    static vtkInformationObjectBaseKey* GPU_CONTEXT_KEY();
    
    /*
    Let CPU be a standard vtk algorithm, let say a subclass of vtkPolyDataAlgorithm
    Let GPU be our vtkGPUAlgorithm subclass
    "producer -> consumer" denotes "a is an input of b"
    The following configuration may appear:
    A -> A: this is VTK, nothing to do.
    B -> A: producer must callback data to A memory for the VTK filter
    A -> B: consumer must upload data from input to B memory and then use it
    B -> B: consumer can use input directly

    A -> A: this is VTK, nothing to do.
    B -> bubble -> A: bubble must callback data to A memory for the VTK filter
    A -> bubble -> B: bubble must upload data from input to B memory and then use it
    B -> B: consumer can use input directly
    */

    static vtkInformationIntegerKey* QUERY_OUTPUT_GPU_OBJECT_KEY();
    static vtkInformationIntegerKey* REPLY_OUTPUT_GPU_OBJECT_KEY();

    vtkTypeBool ProcessRequest(vtkInformation* request, vtkInformationVector** inInfo,
      vtkInformationVector* outInfo) override
    {
      // The algorithm should not invoke anything on the executive.
      if (!this->CheckAlgorithm("vtkGPUExecutive", request))
      {
        return 0;
      }

      if (this->Algorithm && request->Has(REQUEST_ACQUIRE_GPU_CONTEXT()))
      {
        // Forward the GPU context to all inputs
        if (!this->ForwardUpstream(request))
        {
          return 0;
        }

        // Then to our own algorithm
        return this->CallAlgorithm(request, vtkExecutive::RequestUpstream, inInfo, outInfo);
      }

      return Superclass::ProcessRequest(request, inInfo, outInfo);
    }

    void SetGPUContext(vtkGPUContext* context)
    {
        this->Context = context;
    }

    vtkTypeBool Update(int port, vtkInformationVector* requests) override
    {
        if(!this->UpdateGPUContext())
        {
            return 0;
        }

        return vtkStreamingDemandDrivenPipeline::Update(port, requests);
    }

protected:
    virtual vtkTypeBool UpdateGPUContext()
    {
        // The algorithm should not invoke anything on the executive.
        if(!this->CheckAlgorithm("UpdateGPUContext", nullptr))
        {
            return 0;
        }

        vtkLog(TRACE, "vtkGPUExecutive::UpdateGPUContext");
        // Setup the request for information.
        if(!this->ContextRequest)
        {
            this->ContextRequest = vtkSmartPointer<vtkInformation>::New();
            this->ContextRequest->Set(vtkGPUExecutive::REQUEST_ACQUIRE_GPU_CONTEXT());
            // The request is forwarded upstream through the pipeline.
            this->ContextRequest->Set(vtkExecutive::FORWARD_DIRECTION(), vtkExecutive::RequestUpstream);
            // Algorithms process this request after it is forwarded.
            this->ContextRequest->Set(vtkExecutive::ALGORITHM_AFTER_FORWARD(), 1);
        }

        this->ContextRequest->Set(vtkGPUExecutive::GPU_CONTEXT_KEY(), this->Context);
        
        return this->ProcessRequest(
            this->ContextRequest, this->GetInputInformation(), this->GetOutputInformation());
    }

private:
    vtkSmartPointer<vtkGPUContext> Context{};
    vtkSmartPointer<vtkInformation> ContextRequest{};
};

vtkStandardNewMacro(vtkGPUExecutive);
vtkInformationKeyMacro(vtkGPUExecutive, REQUEST_ACQUIRE_GPU_CONTEXT, Request);
vtkInformationKeyMacro(vtkGPUExecutive, GPU_CONTEXT_KEY, ObjectBase);
vtkInformationKeyMacro(vtkGPUExecutive, QUERY_OUTPUT_GPU_OBJECT_KEY, Integer);
vtkInformationKeyMacro(vtkGPUExecutive, REPLY_OUTPUT_GPU_OBJECT_KEY, Integer);


class vtkGPUAlgorithm : public vtkAlgorithm
{
public:
    static vtkGPUAlgorithm* New();
    vtkTypeMacro(vtkGPUAlgorithm, vtkAlgorithm);

    void PrintSelf(ostream& os, vtkIndent indent) override
    {
        os << indent << "Context: " << (this->GPUContext ? this->GPUContext->GetObjectDescription() : "nullptr") << "\n";
        this->Superclass::PrintSelf(os, indent.GetNextIndent());
    }

    vtkGPUContext* GetGPUContext() const
    {
        return this->GPUContext;
    }

    virtual bool UpdateWithGPUContext(vtkGPUContext* context)
    {
        int port = -1;
        if(this->GetNumberOfOutputPorts())
        {
            port = 0;
        }

        return this->UpdateWithGPUContext(context, port);
    }

    virtual bool UpdateWithGPUContext(vtkGPUContext* context, int port)
    {
        return this->GetExecutive()->Update(port);
    }
    
    vtkTypeBool Update(int port, vtkInformationVector* requests) override
    {
        if(!this->UpdateInformation())
        {
            return 0;
        }
        
        return Superclass::Update(port, requests);
    }
    using vtkAlgorithm::Update;

protected:
    vtkGPUAlgorithm() = default;
    ~vtkGPUAlgorithm() override = default;

    vtkTypeBool ProcessRequest(vtkInformation* request, vtkInformationVector** inInfo,
      vtkInformationVector* outInfo) override
    {
      vtkLog(TRACE, "vtkGPUAlgorithm::ProcessRequest");
      if (request->Has(vtkGPUExecutive::REQUEST_ACQUIRE_GPU_CONTEXT()))
      {
        return this->AquireGPUContext(request, inInfo, outInfo);
      }

      return Superclass::ProcessRequest(request, inInfo, outInfo);
    }

    vtkExecutive* CreateDefaultExecutive() override
    {
        vtkLog(TRACE, "vtkGPUAlgorithm::CreateDefaultExecutive");
        return vtkGPUExecutive::New();
    }

private:
    int AquireGPUContext(
      vtkInformation* request, vtkInformationVector** inInfo, vtkInformationVector* outInfo)
    {
      vtkLog(TRACE, "vtkGPUAlgorithm::RequestAquireGPUContext");
      this->GPUContext =
        vtkGPUContext::SafeDownCast(request->Get(vtkGPUExecutive::GPU_CONTEXT_KEY()));
      return 1;
    }

    vtkSmartPointer<vtkGPUContext> GPUContext{};
};
vtkStandardNewMacro(vtkGPUAlgorithm)


int TestGPU(int, char*[])
{
    /*
    vtkNew<vtkGPUContext> context;


    vtkNew<vtkSphereSource> source;
    source->SetPhiResolution(1024);
    source->SetThetaResolution(1024);
    source->Update();
    vtkNew<vtkPolyDataNormals> normals;
    normals->SetInputConnection(source->GetOutputPort());
    normals->ComputePointNormalsOn();
    normals->Update();

    auto* poly = normals->GetOutput();


    vtkLogger::SetStderrVerbosity(vtkLogger::VERBOSITY_TRACE);
    vtkNew<vtkGPUAlgorithm> algo;
    //algo->SetInputConnection(source->GetOutputPort());
    algo->UpdateWithGPUContext(context);
    algo->PrintSelf(std::cout, vtkIndent{});
    */
    vtkNew<vtkGPURenderWindow> window;
    window->SetSize(640, 480);
    window->SetWindowName("VTK GPU Prototype");
    vtkNew<vtkRenderWindowInteractor> interactor;
    window->SetInteractor(interactor);
    interactor->Start();

    return 0;
}
