import vtk;

[shader("compute")]
[numthreads(1, 1, 1)]
void computeMain(uint3 threadId: SV_DispatchThreadID, ConstantBuffer<vtkMesh> mesh)
{
    uint index = threadId.x;
    
}
