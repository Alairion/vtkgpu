// SPDX-FileCopyrightText: Copyright (c) Ken Martin, Will Schroeder, Bill Lorensen
// SPDX-License-Identifier: BSD-3-Clause

// SPDX-FileCopyrightText: Copyright (c) Ken Martin, Will Schroeder, Bill Lorensen
// SPDX-License-Identifier: BSD-3-Clause
/**
 * @class   vtkTestArrayTemplate
 * @brief   Array-Of-Structs implementation of
 * vtkGenericDataArray.
 *
 *
 * vtkGenericDataArray specialization that stores data array in the traditional
 * VTK memory layout where a 3 component is stored in contiguous memory as
 * \c A1A2A3B1B2B3C1C2C3 ... where A,B,C,... are tuples.
 *
 * This replaces vtkDataArrayTemplate.
 *
 * @sa
 * vtkGenericDataArray vtkSOADataArrayTemplate
 */

#ifndef vtkTestArrayTemplate_h
#define vtkTestArrayTemplate_h

#include "vtkBuffer.h"           // For storage buffer.
#include "vtkBuild.h"            // For VTK_BUILD_SHARED_LIBS
#include "vtkCommonCoreModule.h" // For export macro
#include "vtkCompiler.h"         // for VTK_USE_EXTERN_TEMPLATE
#include "vtkDataArrayMeta.h"    // For vtkDataArrayMeta::ComponentType
#include "vtkGenericDataArray.h"

namespace vtk
{
    namespace detail
    {
        VTK_ABI_NAMESPACE_BEGIN
            template <typename ArrayType, ComponentIdType TupleSize>
        struct TupleRange;
        template <typename ArrayType, ComponentIdType TupleSize,
            typename ForceValueTypeForVtkDataArray = double>
        struct ValueRange;
        VTK_ABI_NAMESPACE_END
    } // namespace detail
} // namespace vtk

// The export macro below makes no sense, but is necessary for older compilers
// when we export instantiations of this class from vtkCommonCore.
VTK_ABI_NAMESPACE_BEGIN
template <class ValueTypeT>
class vtkTestArrayTemplate
#ifndef __VTK_WRAP__
    : public vtkGenericDataArray<vtkTestArrayTemplate<ValueTypeT>, ValueTypeT,
    vtkArrayTypes::VTK_DATA_ARRAY>
{
  using GenericDataArrayType = vtkGenericDataArray<vtkTestArrayTemplate<ValueTypeT>, ValueTypeT,
    vtkArrayTypes::VTK_DATA_ARRAY>;
#else // Fake the superclass for the wrappers.
  : public vtkDataArray
{
  using GenericDataArrayType = vtkDataArray;
#endif

// Friendship required by vtkDataArray(Value/Tuple)Range so that it can access the memory buffer
// which is required to avoid accessing raw pointers that might no longer be valid.
template <typename ArrayType, vtk::ComponentIdType TupleSize>
friend struct vtk::detail::TupleRange;
template <typename ArrayType, vtk::ComponentIdType TupleSize,
  typename ForceValueTypeForVtkDataArray>
friend struct vtk::detail::ValueRange;

public:
  using SelfType = vtkTestArrayTemplate<ValueTypeT>;
  vtkTemplateTypeMacro(SelfType, GenericDataArrayType);
#ifndef __VTK_WRAP__
  using typename Superclass::ArrayTypeTag;
  using typename Superclass::DataTypeTag;
  using typename Superclass::ValueType;
#else
  using ValueType = ValueTypeT;
#endif

  enum DeleteMethod
  {
    VTK_DATA_ARRAY_FREE = vtkAbstractArray::VTK_DATA_ARRAY_FREE,
    VTK_DATA_ARRAY_DELETE = vtkAbstractArray::VTK_DATA_ARRAY_DELETE,
    VTK_DATA_ARRAY_ALIGNED_FREE = vtkAbstractArray::VTK_DATA_ARRAY_ALIGNED_FREE,
    VTK_DATA_ARRAY_USER_DEFINED = vtkAbstractArray::VTK_DATA_ARRAY_USER_DEFINED
  };

  static vtkTestArrayTemplate* New();

  /**
   * Get the value at @a valueIdx. @a valueIdx assumes AOS ordering.
   */
  ValueType GetValue(vtkIdType valueIdx) const
    VTK_EXPECTS(0 <= valueIdx && valueIdx < GetNumberOfValues())
  {
    return this->Buffer->GetBuffer()[valueIdx];
  }

  /**
   * Set the value at @a valueIdx to @a value. @a valueIdx assumes AOS ordering.
   */
  void SetValue(vtkIdType valueIdx, ValueType value)
    VTK_EXPECTS(0 <= valueIdx && valueIdx < GetNumberOfValues())
  {
    this->Buffer->GetBuffer()[valueIdx] = value;
  }

  ///@{
  /**
   * Copy the tuple at @a tupleIdx into @a tuple.
   */
  void GetTypedTuple(vtkIdType tupleIdx, ValueType* tuple) const
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples())
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    std::copy(this->Buffer->GetBuffer() + valueIdx,
      this->Buffer->GetBuffer() + valueIdx + this->NumberOfComponents, tuple);
  }
  ///@}

  ///@{
  /**
   * Set this array's tuple at @a tupleIdx to the values in @a tuple.
   */
  void SetTypedTuple(vtkIdType tupleIdx, const ValueType* tuple)
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples())
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    std::copy(tuple, tuple + this->NumberOfComponents, this->Buffer->GetBuffer() + valueIdx);
  }
  ///@}

  void GetIntegerTuple(vtkIdType tupleIdx, vtkTypeInt64* tuple)
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples()) override
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    for(vtkIdType ii = 0; ii < this->NumberOfComponents; ++ii)
    {
      tuple[ii] = static_cast<vtkTypeInt64>((this->Buffer->GetBuffer())[valueIdx + ii]);
    }
  }

  void SetIntegerTuple(vtkIdType tupleIdx, vtkTypeInt64* tuple)
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples()) override
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    for(vtkIdType ii = 0; ii < this->NumberOfComponents; ++ii)
    {
      this->Buffer->GetBuffer()[valueIdx + ii] = static_cast<ValueType>(tuple[ii]);
    }
  }

  void GetUnsignedTuple(vtkIdType tupleIdx, vtkTypeUInt64* tuple)
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples()) override
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    for(vtkIdType ii = 0; ii < this->NumberOfComponents; ++ii)
    {
      tuple[ii] = static_cast<vtkTypeUInt64>((this->Buffer->GetBuffer())[valueIdx + ii]);
    }
  }

  void SetUnsignedTuple(vtkIdType tupleIdx, vtkTypeUInt64* tuple)
    VTK_EXPECTS(0 <= tupleIdx && tupleIdx < GetNumberOfTuples()) override
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
    for(vtkIdType ii = 0; ii < this->NumberOfComponents; ++ii)
    {
      this->Buffer->GetBuffer()[valueIdx + ii] = static_cast<ValueType>(tuple[ii]);
    }
  }

  /**
   * Get component @a comp of the tuple at @a tupleIdx.
   */
  ValueType GetTypedComponent(vtkIdType tupleIdx, int comp) const
    VTK_EXPECTS(0 <= tupleIdx && GetNumberOfComponents() * tupleIdx + comp < GetNumberOfValues())
      VTK_EXPECTS(0 <= comp && comp < GetNumberOfComponents())
  {
    return this->Buffer->GetBuffer()[this->NumberOfComponents * tupleIdx + comp];
  }

  ///@{
  /**
   * Set component @a comp of the tuple at @a tupleIdx to @a value.
   */
  void SetTypedComponent(vtkIdType tupleIdx, int comp, ValueType value)
    VTK_EXPECTS(0 <= tupleIdx && GetNumberOfComponents() * tupleIdx + comp < GetNumberOfValues())
      VTK_EXPECTS(0 <= comp && comp < GetNumberOfComponents())
  {
    const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents + comp;
    this->SetValue(valueIdx, value);
  }
  ///@}

  ///@{
  /**
   * Set component @a comp of all tuples to @a value.
   */
  void FillTypedComponent(int compIdx, ValueType value) override;
  ///@}

  ///@{
  /**
   * Set all the values in array to @a value.
   */
  void FillValue(ValueType value) override;
  void Fill(double value) override;
  ///@}

  ///@{
  /**
   * Get the address of a particular data index. Make sure data is allocated
   * for the number of items requested. Set MaxId according to the number of
   * data values requested.
   */
  ValueType* WritePointer(vtkIdType valueIdx, vtkIdType numValues);
  VTK_DEPRECATED_IN_9_7_0("Use SetNumberOfValues() and GetPointer() on AOS arrays")
  void* WriteVoidPointer(vtkIdType valueIdx, vtkIdType numValues) override;
  ///@}

  ///@{
  /**
   * Get the address of a particular data index. Performs no checks
   * to verify that the memory has been allocated etc.
   * Use of this method is discouraged, as newer arrays require a deep-copy of
   * the array data in order to return a suitable pointer. See vtkArrayDispatch
   * for a safer alternative for fast data access.
   */
  ValueType* GetPointer(vtkIdType valueIdx);
  void* GetVoidPointer(vtkIdType valueIdx) override;
  ///@}

  /**
   * Return the underlying buffer object. This can be used for zero-copy
   * access to the array data, particularly useful for Python buffer protocol
   * support.
   */
#ifdef __VTK_WRAP__
  vtkAbstractBuffer* GetBuffer() { return this->Buffer; }
#else
  vtkBuffer<ValueTypeT>* GetBuffer() { return this->Buffer; }
#endif // __VTK_WRAP__

#ifndef __VTK_WRAP__
  /**
   * Use this API to pass an existing vtkBuffer to this instance.
   * The buffer's reference count will be incremented (Register is called).
   * If updateMaxId is true, the array's MaxId will be updated based on
   * the buffer's size.
   */
  void SetBuffer(vtkBuffer<ValueType>* buffer, bool updateMaxId = false);
#endif

  /**
   * Use this API to pass an existing vtkAbstractBuffer to this instance.
   * The buffer's data type must match the array's data type.
   * The buffer's reference count will be incremented (Register is called).
   * If updateMaxId is true, the array's MaxId will be updated based on
   * the buffer's size.
   */
  void SetBuffer(vtkAbstractBuffer* buffer, bool updateMaxId = false);

  ///@{
  /**
   * This method lets the user specify data to be held by the array.  The
   * array argument is a pointer to the data. Size is the size of the
   * array supplied by the user (as number of values, not in bytes).
   * Set save to 1 to prevent the class from
   * deleting the array when it cleans up or reallocates memory.  The class
   * uses the actual array provided; it does not copy the data from the
   * supplied array. If specified, the delete method determines how the data
   * array will be deallocated. If the delete method is
   * VTK_DATA_ARRAY_FREE, free() will be used. If the delete method is
   * VTK_DATA_ARRAY_DELETE, delete[] will be used. If the delete method is
   * VTK_DATA_ARRAY_ALIGNED_FREE _aligned_free() will be used on Windows, while
   * free() will be used everywhere else. The default is FREE.
   */
  void SetArray(VTK_ZEROCOPY ValueType* array, vtkIdType size, int save, int deleteMethod);
  void SetArray(VTK_ZEROCOPY ValueType* array, vtkIdType size, int save);
  void SetVoidArray(void* array, vtkIdType size, int save) override;
  void SetVoidArray(void* array, vtkIdType size, int save, int deleteMethod) override;
  ///@}

  /**
   * This method allows the user to specify a custom free function to be
   * called when the array is deallocated. Calling this method will implicitly
   * mean that the given free function will be called when the class
   * cleans up or reallocates memory.
   **/
  void SetArrayFreeFunction(void (*callback)(void*)) override;

  // Overridden for optimized implementations:
  void SetTuple(vtkIdType tupleIdx, const float* tuple) override;
  void SetTuple(vtkIdType tupleIdx, const double* tuple) override;
  // MSVC doesn't like 'using' here (error C2487). Just forward instead:
  // using Superclass::SetTuple;
  void SetTuple(vtkIdType dstTupleIdx, vtkIdType srcTupleIdx, vtkAbstractArray* source) override
  {
    this->Superclass::SetTuple(dstTupleIdx, srcTupleIdx, source);
  }
  void InsertTuple(vtkIdType tupleIdx, const float* source) override;
  void InsertTuple(vtkIdType tupleIdx, const double* source) override;
  // MSVC doesn't like 'using' here (error C2487). Just forward instead:
  // using Superclass::InsertTuple;
  void InsertTuple(vtkIdType dstTupleIdx, vtkIdType srcTupleIdx, vtkAbstractArray* source) override
  {
    this->Superclass::InsertTuple(dstTupleIdx, srcTupleIdx, source);
  }
  void InsertComponent(vtkIdType tupleIdx, int compIdx, double value) override;
  vtkIdType InsertNextTuple(const float* tuple) override;
  vtkIdType InsertNextTuple(const double* tuple) override;
  // MSVC doesn't like 'using' here (error C2487). Just forward instead:
  // using Superclass::InsertNextTuple;
  vtkIdType InsertNextTuple(vtkIdType srcTupleIdx, vtkAbstractArray* source) override
  {
    return this->Superclass::InsertNextTuple(srcTupleIdx, source);
  }
  void GetTuple(vtkIdType tupleIdx, double* tuple) override;
  double* GetTuple(vtkIdType tupleIdx) override;

  /**
   * Tell the array explicitly that a single data element has
   * changed. Like DataChanged(), then is only necessary when you
   * modify the array contents without using the array's API.
   * @note This is a legacy method from vtkDataArrayTemplate, and is only
   * implemented for array-of-struct arrays. It currently just calls
   * DataChanged() and does nothing clever.
   * TODO this is only defined for AOS (vtkDataArrayTemplate leftover).
   * Deprecate to favor DataChanged?
   */
  VTK_DEPRECATED_IN_9_7_0("Use DataChanged() instead")
  void DataElementChanged(vtkIdType) { this->DataChanged(); }

  /**
   * Legacy support for array-of-structs value iteration.
   * TODO Deprecate?
   */
  typedef ValueType* Iterator;
  Iterator Begin() { return Iterator(this->GetPointer(0)); }
  Iterator End() { return Iterator(this->GetPointer(this->MaxId + 1)); }

  VTK_DEPRECATED_IN_9_7_0("Use vtk::DataArrayValueRange, or the array directly")
  VTK_NEWINSTANCE vtkArrayIterator* NewIterator() override;
  bool HasStandardMemoryLayout() const override { return true; }
  void ShallowCopy(vtkDataArray* other) override;
  using vtkAbstractArray::ShallowCopy;

  // Reimplemented for efficiency:
  void InsertTuples(
    vtkIdType dstStart, vtkIdType n, vtkIdType srcStart, vtkAbstractArray* source) override;
  // MSVC doesn't like 'using' here (error C2487). Just forward instead:
  // using Superclass::InsertTuples;
  void InsertTuples(vtkIdList* dstIds, vtkIdList* srcIds, vtkAbstractArray* source) override
  {
    this->Superclass::InsertTuples(dstIds, srcIds, source);
  }
  void InsertTuplesStartingAt(
    vtkIdType dstStart, vtkIdList* srcIds, vtkAbstractArray* source) override
  {
    this->Superclass::InsertTuplesStartingAt(dstStart, srcIds, source);
  }

#ifdef __VTK_WRAP__
  // Add APIs inherited from vtkGenericDataArray, which is excluded from wrapping
  vtkCreateGenericWrappedArrayInterface(ValueType);
#endif

protected:
  vtkTestArrayTemplate();
  ~vtkTestArrayTemplate() override;

  /**
   * Allocate space for numTuples. Old data is not preserved. If numTuples == 0,
   * all data is freed.
   */
  VTK_DEPRECATED_IN_9_7_0("No longer needed")
  bool AllocateTuples(vtkIdType numTuples);

  /**
   * Allocate space for numTuples. Old data is preserved. If numTuples == 0,
   * all data is freed.
   */
  bool ReallocateTuples(vtkIdType numTuples);

  vtkBuffer<ValueType>* Buffer;

private:
  vtkTestArrayTemplate(const vtkTestArrayTemplate&) = delete;
  void operator=(const vtkTestArrayTemplate&) = delete;

  friend class vtkGenericDataArray<SelfType, ValueType, ArrayTypeTag::value>;
};

VTK_ABI_NAMESPACE_END

#endif // header guard

#ifndef vtkTestArrayTemplate_txx
#define vtkTestArrayTemplate_txx

#include "vtkArrayIteratorTemplate.h"
#include "vtkCommand.h"

//-----------------------------------------------------------------------------
VTK_ABI_NAMESPACE_BEGIN
template <class ValueTypeT>
vtkTestArrayTemplate<ValueTypeT>* vtkTestArrayTemplate<ValueTypeT>::New()
{
    VTK_STANDARD_NEW_BODY(vtkTestArrayTemplate<ValueType>);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
vtkTestArrayTemplate<ValueTypeT>::vtkTestArrayTemplate()
{
    this->Buffer = vtkBuffer<ValueType>::New();
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
vtkTestArrayTemplate<ValueTypeT>::~vtkTestArrayTemplate()
{
    this->Buffer->Delete();
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetArray(
    ValueType* array, vtkIdType size, int save, int deleteMethod)
{
    if(this->Buffer->GetBuffer() == array && this->Buffer->GetSize() == size)
    {
        return;
    }
    this->Buffer->SetBuffer(array, size);

    if(deleteMethod == VTK_DATA_ARRAY_DELETE)
    {
        this->Buffer->SetFreeFunction(save != 0, ::operator delete[]);
    }
    else if(deleteMethod == VTK_DATA_ARRAY_ALIGNED_FREE)
    {
#ifdef _WIN32
        this->Buffer->SetFreeFunction(save != 0, _aligned_free);
#else
        this->Buffer->SetFreeFunction(save != 0, free);
#endif
    }
    else if(deleteMethod == VTK_DATA_ARRAY_USER_DEFINED || deleteMethod == VTK_DATA_ARRAY_FREE)
    {
        this->Buffer->SetFreeFunction(save != 0, free);
    }

    this->Capacity = size;
    this->MaxId = this->Capacity - 1;
    this->DataChanged();
    this->InvokeEvent(vtkCommand::BufferChangedEvent);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetArray(ValueType* array, vtkIdType size, int save)
{
    this->SetArray(array, size, save, VTK_DATA_ARRAY_FREE);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetVoidArray(void* array, vtkIdType size, int save)
{
    this->SetArray(static_cast<ValueType*>(array), size, save);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetVoidArray(
    void* array, vtkIdType size, int save, int deleteMethod)
{
    this->SetArray(static_cast<ValueType*>(array), size, save, deleteMethod);
}

//-----------------------------------------------------------------------------
template <class ValueType>
void vtkTestArrayTemplate<ValueType>::SetArrayFreeFunction(void (*callback)(void*))
{
    this->Buffer->SetFreeFunction(false, callback);
}

//-----------------------------------------------------------------------------
template <class ValueType>
void vtkTestArrayTemplate<ValueType>::SetBuffer(vtkAbstractBuffer* buffer, bool updateMaxId)
{
    if(buffer == nullptr)
    {
        vtkErrorMacro("Cannot set a null buffer.");
        return;
    }

    vtkBuffer<ValueType>* typedBuffer = vtkBuffer<ValueType>::SafeDownCast(buffer);
    if(typedBuffer == nullptr)
    {
        vtkErrorMacro("Buffer type does not match array type. Expected vtkBuffer<"
            << this->GetDataTypeAsString() << ">.");
        return;
    }

    this->SetBuffer(typedBuffer, updateMaxId);
}

//-----------------------------------------------------------------------------
template <class ValueType>
void vtkTestArrayTemplate<ValueType>::SetBuffer(vtkBuffer<ValueType>* buffer, bool updateMaxId)
{
    if(buffer == nullptr)
    {
        vtkErrorMacro("Cannot set a null buffer.");
        return;
    }

    // Replace the old buffer with the new one
    if(this->Buffer != buffer)
    {
        this->Buffer->Delete();
        this->Buffer = buffer;
        buffer->Register(nullptr);
    }

    if(updateMaxId)
    {
        this->Size = buffer->GetSize();
        this->MaxId = this->Size - 1;
    }

    this->DataChanged();
    this->InvokeEvent(vtkCommand::BufferChangedEvent);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetTuple(vtkIdType tupleIdx, const float* tuple)
{
    // While std::copy is the obvious choice here, it kills performance on MSVC
    // debugging builds as their STL calls are poorly optimized. Just use a for
    // loop instead.
    ValueTypeT* data = this->Buffer->GetBuffer() + tupleIdx * this->NumberOfComponents;
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        data[i] = static_cast<ValueType>(tuple[i]);
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::SetTuple(vtkIdType tupleIdx, const double* tuple)
{
    // See note in SetTuple about std::copy vs for loops on MSVC.
    ValueTypeT* data = this->Buffer->GetBuffer() + tupleIdx * this->NumberOfComponents;
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        data[i] = static_cast<ValueType>(tuple[i]);
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::InsertTuple(vtkIdType tupleIdx, const float* tuple)
{
    if(this->EnsureAccessToTuple(tupleIdx))
    {
        // See note in SetTuple about std::copy vs for loops on MSVC.
        const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
        ValueTypeT* data = this->Buffer->GetBuffer() + valueIdx;
        for(int i = 0; i < this->NumberOfComponents; ++i)
        {
            data[i] = static_cast<ValueType>(tuple[i]);
        }

        // Update the MaxId only if actually larger.
        // NB: for thread safety, don't use std::max here because it would write unconditionally.
        vtkIdType localMax = valueIdx + this->NumberOfComponents - 1;
        if(localMax > this->MaxId) // NOLINT(readability-use-std-min-max)
        {
            this->MaxId = localMax;
        }
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::InsertTuple(vtkIdType tupleIdx, const double* tuple)
{
    if(this->EnsureAccessToTuple(tupleIdx))
    {
        // See note in SetTuple about std::copy vs for loops on MSVC.
        const vtkIdType valueIdx = tupleIdx * this->NumberOfComponents;
        ValueTypeT* data = this->Buffer->GetBuffer() + valueIdx;
        for(int i = 0; i < this->NumberOfComponents; ++i)
        {
            data[i] = static_cast<ValueType>(tuple[i]);
        }

        // Update the MaxId only if actually larger.
        // NB: for thread safety, don't use std::max here because it would write unconditionally.
        vtkIdType localMax = valueIdx + this->NumberOfComponents - 1;
        if(localMax > this->MaxId) // NOLINT(readability-use-std-min-max)
        {
            this->MaxId = localMax;
        }
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::InsertComponent(
    vtkIdType tupleIdx, int compIdx, double value)
{
    const vtkIdType newMaxId = tupleIdx * this->NumberOfComponents + compIdx;
    if(newMaxId >= this->Capacity)
    {
        if(!this->ReserveTuples(newMaxId / this->NumberOfComponents + 1))
        {
            return;
        }
    }

    this->Buffer->GetBuffer()[newMaxId] = static_cast<ValueTypeT>(value);

    // Update the MaxId only if actually larger.
    // NB: for thread safety, don't use std::max here because it would write unconditionally.
    if(newMaxId > this->MaxId) // NOLINT(readability-use-std-min-max)
    {
        this->MaxId = newMaxId;
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
vtkIdType vtkTestArrayTemplate<ValueTypeT>::InsertNextTuple(const float* tuple)
{
    vtkIdType newMaxId = this->MaxId + this->NumberOfComponents;
    const vtkIdType tupleIdx = newMaxId / this->NumberOfComponents;
    if(newMaxId >= this->Capacity)
    {
        if(!this->ReserveTuples(tupleIdx + 1))
        {
            return -1;
        }
    }

    // See note in SetTuple about std::copy vs for loops on MSVC.
    ValueTypeT* data = this->Buffer->GetBuffer() + this->MaxId + 1;
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        data[i] = static_cast<ValueType>(tuple[i]);
    }
    this->MaxId = newMaxId;
    return tupleIdx;
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
vtkIdType vtkTestArrayTemplate<ValueTypeT>::InsertNextTuple(const double* tuple)
{
    vtkIdType newMaxId = this->MaxId + this->NumberOfComponents;
    const vtkIdType tupleIdx = newMaxId / this->NumberOfComponents;
    if(newMaxId >= this->Capacity)
    {
        if(!this->ReserveTuples(tupleIdx + 1))
        {
            return -1;
        }
    }

    // See note in SetTuple about std::copy vs for loops on MSVC.
    ValueTypeT* data = this->Buffer->GetBuffer() + this->MaxId + 1;
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        data[i] = static_cast<ValueType>(tuple[i]);
    }
    this->MaxId = newMaxId;
    return tupleIdx;
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::GetTuple(vtkIdType tupleIdx, double* tuple)
{
    ValueTypeT* data = this->Buffer->GetBuffer() + tupleIdx * this->NumberOfComponents;
    // See note in SetTuple about std::copy vs for loops on MSVC.
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        tuple[i] = static_cast<double>(data[i]);
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
double* vtkTestArrayTemplate<ValueTypeT>::GetTuple(vtkIdType tupleIdx)
{
    ValueTypeT* data = this->Buffer->GetBuffer() + tupleIdx * this->NumberOfComponents;
    double* tuple = this->LegacyTuple.data();
    // See note in SetTuple about std::copy vs for loops on MSVC.
    for(int i = 0; i < this->NumberOfComponents; ++i)
    {
        tuple[i] = static_cast<double>(data[i]);
    }
    return this->LegacyTuple.data();
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
vtkArrayIterator* vtkTestArrayTemplate<ValueTypeT>::NewIterator()
{
    vtkArrayIterator* iter = vtkArrayIteratorTemplate<ValueType>::New();
    iter->Initialize(this);
    return iter;
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::ShallowCopy(vtkDataArray* other)
{
    SelfType* o = SelfType::FastDownCast(other);
    if(o)
    {
        this->Capacity = o->Capacity;
        this->MaxId = o->MaxId;
        this->SetName(o->Name);
        this->SetNumberOfComponents(o->NumberOfComponents);
        this->CopyComponentNames(o);
        if(this->Buffer != o->Buffer)
        {
            this->SetBuffer(o->Buffer);
        }
        this->DataChanged();
    }
    else
    {
        this->Superclass::ShallowCopy(other);
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::InsertTuples(
    vtkIdType dstStart, vtkIdType n, vtkIdType srcStart, vtkAbstractArray* source)
{
    // First, check for the common case of typeid(source) == typeid(this). This
    // way we don't waste time redoing the other checks in the superclass, and
    // can avoid doing a dispatch for the most common usage of this method.
    SelfType* other = vtkArrayDownCast<SelfType>(source);
    if(!other)
    {
        // Let the superclass handle dispatch/fallback.
        this->Superclass::InsertTuples(dstStart, n, srcStart, source);
        return;
    }

    if(n == 0)
    {
        return;
    }

    int numComps = this->GetNumberOfComponents();
    if(other->GetNumberOfComponents() != numComps)
    {
        vtkErrorMacro("Number of components do not match: Source: "
            << other->GetNumberOfComponents() << " Dest: " << this->GetNumberOfComponents());
        return;
    }

    vtkIdType maxSrcTupleId = srcStart + n - 1;
    vtkIdType maxDstTupleId = dstStart + n - 1;

    if(maxSrcTupleId >= other->GetNumberOfTuples())
    {
        vtkErrorMacro("Source array too small, requested tuple at index "
            << maxSrcTupleId << ", but there are only " << other->GetNumberOfTuples()
            << " tuples in the array.");
        return;
    }

    vtkIdType newSize = (maxDstTupleId + 1) * this->NumberOfComponents;
    if(this->Capacity < newSize)
    {
        if(!this->ReserveTuples(maxDstTupleId + 1))
        {
            vtkErrorMacro("ReserveTuples failed.");
            return;
        }
    }

    // Update the MaxId only if actually larger.
    // NB: for thread safety, don't use std::max here because it would write unconditionally.
    vtkIdType localMax = newSize - 1;
    if(localMax > this->MaxId) // NOLINT(readability-use-std-min-max)
    {
        this->MaxId = localMax;
    }

    ValueType* srcBegin = other->GetPointer(srcStart * numComps);
    ValueType* srcEnd = srcBegin + (n * numComps);
    ValueType* dstBegin = this->GetPointer(dstStart * numComps);

    std::copy(srcBegin, srcEnd, dstBegin);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::FillTypedComponent(int compIdx, ValueType value)
{
    if(this->NumberOfComponents <= 1)
    {
        this->FillValue(value);
    }
    else
    {
        this->Superclass::FillTypedComponent(compIdx, value);
    }
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::FillValue(ValueType value)
{
    std::ptrdiff_t offset = this->MaxId + 1;
    std::fill(this->Buffer->GetBuffer(), this->Buffer->GetBuffer() + offset, value);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void vtkTestArrayTemplate<ValueTypeT>::Fill(double value)
{
    this->FillValue(static_cast<ValueType>(value));
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
typename vtkTestArrayTemplate<ValueTypeT>::ValueType*
vtkTestArrayTemplate<ValueTypeT>::WritePointer(vtkIdType valueIdx, vtkIdType numValues)
{
    vtkIdType newSize = valueIdx + numValues;
    if(newSize > this->Capacity)
    {
        if(!this->ReserveTuples(newSize / this->NumberOfComponents + 1))
        {
            return nullptr;
        }
        this->MaxId = (newSize - 1);
    }

    // For extending the in-use ids but not the size:
    // Update the MaxId only if actually larger.
    // NB: for thread safety, don't use std::max here because it would write unconditionally.
    vtkIdType localMax = newSize - 1;
    if(localMax > this->MaxId) // NOLINT(readability-use-std-min-max)
    {
        this->MaxId = localMax;
    }

    this->DataChanged();
    return this->GetPointer(valueIdx);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void* vtkTestArrayTemplate<ValueTypeT>::WriteVoidPointer(vtkIdType valueIdx, vtkIdType numValues)
{
    return this->WritePointer(valueIdx, numValues);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
typename vtkTestArrayTemplate<ValueTypeT>::ValueType*
vtkTestArrayTemplate<ValueTypeT>::GetPointer(vtkIdType valueIdx)
{
    return this->Buffer->GetBuffer() + valueIdx;
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
void* vtkTestArrayTemplate<ValueTypeT>::GetVoidPointer(vtkIdType valueIdx)
{
    return this->GetPointer(valueIdx);
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
bool vtkTestArrayTemplate<ValueTypeT>::AllocateTuples(vtkIdType numTuples)
{
    vtkIdType numValues = numTuples * this->GetNumberOfComponents();
    if(this->Buffer->Allocate(numValues))
    {
        this->Capacity = this->Buffer->GetSize();
        this->InvokeEvent(vtkCommand::BufferChangedEvent);
        return true;
    }
    return false;
}

//-----------------------------------------------------------------------------
template <class ValueTypeT>
bool vtkTestArrayTemplate<ValueTypeT>::ReallocateTuples(vtkIdType numTuples)
{
    vtkIdType newSize = numTuples * this->GetNumberOfComponents();
    if(newSize == this->Size)
    {
        return true;
    }

    if(this->Buffer->Reallocate(newSize))
    {
        this->Capacity = this->Buffer->GetSize();
        // Notify observers that the buffer may have changed
        this->InvokeEvent(vtkCommand::BufferChangedEvent);
        return true;
    }
    return false;
}

VTK_ABI_NAMESPACE_END
#endif // header guard
