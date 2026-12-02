implementing vtk;



public struct vtkImageData<T, let N : int>
{
    // Geometry
    public vector<float, N> origin;
    public vector<float, N> spacing;
    public matrix<float, N, N> direction;

    // Topology (inclusive extent along each axis)
    public vector<int, N> extentMin;
    public vector<int, N> extentMax;

    // Attributes (Scalars, Vectors, Normals, Tensors, etc.)
    public vtkDataSetAttributes pointData;
    public vtkDataSetAttributes cellData;

    // Equivalent to vtkImageData::GetDimensions()
    public vector<int, N> getDimensions()
    {
        return extentMax - extentMin + vector<int, N>(1);
    }

    // Equivalent to vtkStructuredData::GetNumberOfPoints()
    public uint getNumberOfPoints()
    {
        vector<int, N> dims = getDimensions();
        uint count = 1;
        for (int c = 0; c < N; ++c)
        {
            count *= dims[c] > 0 ? uint(dims[c]) : 0;
        }
        return count;
    }

    // Equivalent to vtkStructuredData::GetNumberOfCells()
    public uint getNumberOfCells()
    {
        vector<int, N> dims = getDimensions();
        uint count = 1;
        for (int c = 0; c < N; ++c)
        {
            count *= dims[c] != 0 ? uint(max(dims[c] - 1, 1)) : 0;
        }
        return count;
    }

    // Equivalent to vtkImageData::ComputePointId()
    public uint getPointId(vector<int, N> ijk)
    {
        vector<int, N> lijk = ijk - extentMin;
        vector<int, N> dims = getDimensions();
        uint id = 0;
        for (int c = N - 1; c >= 0; --c)
        {
            id = id * uint(dims[c]) + uint(lijk[c]);
        }
        return id;
    }

    // Equivalent to vtkImageData::ComputeCellId()
    public uint getCellId(vector<int, N> ijk)
    {
        vector<int, N> lijk = ijk - extentMin;
        vector<int, N> dims = getDimensions();
        uint id = 0;
        for (int c = N - 1; c >= 0; --c)
        {
            uint dim = dims[c] != 0 ? uint(max(dims[c] - 1, 1)) : 0;
            id = id * dim + uint(lijk[c]);
        }
        return id;
    }

    // Equivalent to vtkImageData::TransformContinuousIndexToPhysicalPoint()
    public vector<float, N> transformContinuousIndexToPhysicalPoint(vector<float, N> ijk)
    {
        vector<float, N> xyz = origin;
        for (int c = 0; c < N; ++c)
        {
            for (int r = 0; r < N; ++r)
            {
                xyz[c] += ijk[r] * spacing[r] * direction[c][r];
            }
        }
        return xyz;
    }

    // Equivalent to vtkImageData::TransformIndexToPhysicalPoint()
    public vector<float, N> transformIndexToPhysicalPoint(vector<int, N> ijk)
    {
        return transformContinuousIndexToPhysicalPoint(vector<float, N>(ijk));
    }

    // Read a component of the point scalars at the given structured coordinates
    public T getPointScalar(vector<int, N> ijk, uint component = 0, uint arrayIndex = 0)
    {
        vtkDataArray* array = pointData.getArray(arrayIndex);
        return array.Get<T>(getPointId(ijk) * array.getNumberOfComponents() + component);
    }

    // Read a component of the cell scalars at the given structured coordinates
    public T getCellScalar(vector<int, N> ijk, uint component = 0, uint arrayIndex = 0)
    {
        vtkDataArray* array = cellData.getArray(arrayIndex);
        return array.Get<T>(getCellId(ijk) * array.getNumberOfComponents() + component);
    }
};
