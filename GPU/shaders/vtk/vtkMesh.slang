implementing vtk;

public enum vtkDataTypes : uint
{
    Float32 = 1,
    Float64 = 2,
    Int8 = 3,
    Int16 = 4,
    Int32 = 5,
    Int64 = 6,
    UInt8 = 7,
    UInt16 = 8,
    UInt32 = 9,
    UInt64 = 10,
}

public struct vtkDataArray
{
    private const uint64_t addr;
    private const vtkDataTypes value_type;
    private const uint tuple_size;
    private const uint capacity;
    private uint tuple_count;

    public T Get<T>(uint index)
    {
        return ((T *)addr)[index];
    }

    public void Set<T>(uint index, T value)
    {
        (((T *)addr)[index]) = value;
    }

    public vtkDataTypes getValueType()
    {
        return value_type;
    }

    public uint getNumberOfComponents()
    {
        return tuple_size;
    }

    public uint getNumberOfTuples()
    {
        return tuple_count;
    }
};

public static const uint VTK_LINE = 3;
public static const uint VTK_TRIANGLE = 5;
public static const uint VTK_QUAD = 9;
public static const uint VTK_HEXAHEDRON = 12;

public struct vtkCellArray
{
    public uint numCells;
    public uint *offsets;
    public uint *connectivity;
    public uint8_t *cellTypes;

    public uint getCellType(uint cellId)
    {
        return cellTypes[cellId];
    }

    // Equivalent to vtkCellArray::GetCellSize()
    public uint getNumberOfPoints(uint cellId)
    {
        // The size of the cell is the difference between this offset and the next
        return offsets[cellId + 1] - offsets[cellId];
    }

    // Equivalent to vtkCellArray::GetCellAtId()
    // Returns a pointer to the start of the point IDs for a given cell
    public uint* getPointIds(uint cellId)
    {
        return connectivity + offsets[cellId];
    }
};

public struct vtkDataSetAttributes
{
    // A buffer containing a list of uint64_t device addresses
    public uint64_t *arrays;
    public uint numberOfArrays;

    public vtkDataArray* getArray(uint arrayIndex)
    {
        return (vtkDataArray*)arrays[arrayIndex];
    }
};

public struct vtkMesh
{
    // Geometry
    public vtkDataArray points;
    // Topology
    public vtkCellArray cells;

    // Attributes (Scalars, Vectors, Normals, Tensors, etc.)
    public vtkDataSetAttributes pointData;
    public vtkDataSetAttributes cellData;
};