implementing vtk;

// Define the output vertex format
struct VertexOut
{
    float4 position : SV_Position;
    float3 color : COLOR; // Example attribute
};

ParameterBlock<vtkMesh> mesh;

[shader("mesh")]
[numthreads(32, 1, 1)]
[outputtopology("triangle")]
void renderVTKCells(
    uint3 groupId: SV_GroupID,
    uint groupThreadId: SV_GroupIndex,
    // 32 threads * 4 verts (Quad) = 128 verts, 64 indices
    OutputVertices<VertexOut, 128> outVerts,
    OutputIndices<uint3, 64> outIndices)
{
    // 1. Identify this thread's cell
    uint cellId = (groupId.x * 32) + groupThreadId;
    bool validCell = cellId < mesh.cells.numCells;

    uint cellType = 0;
    if (validCell)
        cellType = mesh.cells.getCellType(cellId);

    // Determine resource requirements for this specific thread
    uint numVerts = 0;
    uint numPrims = 0;
    if (cellType == VTK_TRIANGLE)
    {
        numVerts = 3;
        numPrims = 1;
    }
    else if (cellType == VTK_QUAD)
    {
        numVerts = 4;
        numPrims = 2;
    }
    // etc
    // WavePrefixSum gives the exclusive sum.
    uint vertOffset = WavePrefixSum(numVerts);
    uint primOffset = WavePrefixSum(numPrims);
    // WaveActiveSum gets the total required by the entire group.
    uint totalVerts = WaveActiveSum(numVerts);
    uint totalPrims = WaveActiveSum(numPrims);
    if (groupThreadId == 0)
    {
        SetMeshOutputCounts(totalVerts, totalPrims);
    }

    // If this thread has nothing to draw, exit early
    if (numVerts == 0)
    { 
        return;
    }

    uint *pointIds = mesh.cells.getPointIds(cellId);

    if (cellType == VTK_TRIANGLE)
    {
        // Write Vertices
        outVerts[vertOffset + 0] = generateVertex(pointIds[0]);
        outVerts[vertOffset + 1] = generateVertex(pointIds[1]);
        outVerts[vertOffset + 2] = generateVertex(pointIds[2]);

        // Write Primitive Indices (note: indices are relative to vertOffset!)
        outIndices[primOffset + 0] = uint3(vertOffset, vertOffset + 1, vertOffset + 2);
    }
    else if (cellType == VTK_QUAD)
    {
        // Write Vertices
        outVerts[vertOffset + 0] = generateVertex(pointIds[0]);
        outVerts[vertOffset + 1] = generateVertex(pointIds[1]);
        outVerts[vertOffset + 2] = generateVertex(pointIds[2]);
        outVerts[vertOffset + 3] = generateVertex(pointIds[3]);

        // Write Primitive Indices (splitting the quad into 2 triangles)
        outIndices[primOffset + 0] = uint3(vertOffset, vertOffset + 1, vertOffset + 2);
        outIndices[primOffset + 1] = uint3(vertOffset, vertOffset + 2, vertOffset + 3);
    }
}

// Helper to fetch/transform vertex data
VertexOut generateVertex(uint pointId)
{
    VertexOut v;
    float3 pos = mesh.points.Get<float3>(pointId);
    v.position = float4(pos, 1.0);
    // Fetch attributes from pointData if needed...
    v.color = float3(1, 0, 0);
    return v;
}
