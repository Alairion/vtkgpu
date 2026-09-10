// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkParametrizedNew_h
#define vtkParametrizedNew_h

#include <vtkLogger.h>

#include <stdexcept>

// Parametrized version of vtkAbstractTypeMacroWithNewInstanceType
// A type constructed with parameters does not have NewInstance
#define vtkTypeWithParametrizedNewMacro(thisClass, superclass)                                     \
protected:                                                                                         \
  const char* GetClassNameInternal() const override                                                \
  {                                                                                                \
    return #thisClass;                                                                             \
  }                                                                                                \
                                                                                                   \
public:                                                                                            \
  typedef superclass Superclass;                                                                   \
  static vtkTypeBool IsTypeOf(const char* type)                                                    \
  {                                                                                                \
    if (!strcmp(#thisClass, type))                                                                 \
    {                                                                                              \
      return 1;                                                                                    \
    }                                                                                              \
    return superclass::IsTypeOf(type);                                                             \
  }                                                                                                \
  vtkTypeBool IsA(const char* type) override                                                       \
  {                                                                                                \
    return this->thisClass::IsTypeOf(type);                                                        \
  }                                                                                                \
  static thisClass* SafeDownCast(vtkObjectBase* o)                                                 \
  {                                                                                                \
    if (o && o->IsA(#thisClass))                                                                   \
    {                                                                                              \
      return static_cast<thisClass*>(o);                                                           \
    }                                                                                              \
    return nullptr;                                                                                \
  }                                                                                                \
  static vtkIdType GetNumberOfGenerationsFromBaseType(const char* type)                            \
  {                                                                                                \
    if (!strcmp(#thisClass, type))                                                                 \
    {                                                                                              \
      return 0;                                                                                    \
    }                                                                                              \
    return 1 + superclass::GetNumberOfGenerationsFromBaseType(type);                               \
  }                                                                                                \
  vtkIdType GetNumberOfGenerationsFromBase(const char* type) override                              \
  {                                                                                                \
    return this->thisClass::GetNumberOfGenerationsFromBaseType(type);                              \
  }

#define vtkParametrizedNewMacroBody(thisClass, ...)                                                \
  {                                                                                                \
    try                                                                                            \
    {                                                                                              \
      auto output = new thisClass{ __VA_ARGS__ };                                                  \
      output->InitializeObjectBase();                                                              \
      return output;                                                                               \
    }                                                                                              \
    catch (const std::exception& e)                                                                \
    {                                                                                              \
      vtkLogF(ERROR, "Failed to create instance of " #thisClass ".\n Error: %s", e.what());        \
      return nullptr;                                                                              \
    }                                                                                              \
  }

#define vtkParametrizedNewMacroImpl1(thisClass, t1)                                                \
  thisClass* thisClass::New(t1 a1) vtkParametrizedNewMacroBody(thisClass, a1);

#define vtkParametrizedNewMacroImpl2(thisClass, t1, t2)                                            \
  thisClass* thisClass::New(t1 a1, t2 a2) vtkParametrizedNewMacroBody(thisClass, a1, a2);

#define vtkParametrizedNewMacroImpl3(thisClass, t1, t2, t3)                                        \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3) vtkParametrizedNewMacroBody(thisClass, a1, a2, a3);

#define vtkParametrizedNewMacroImpl4(thisClass, t1, t2, t3, t4)                                    \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4)                                            \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4);

#define vtkParametrizedNewMacroImpl5(thisClass, t1, t2, t3, t4, t5)                                \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5)                                     \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5);

#define vtkParametrizedNewMacroImpl6(thisClass, t1, t2, t3, t4, t5, t6)                            \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6)                              \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6);

#define vtkParametrizedNewMacroImpl7(thisClass, t1, t2, t3, t4, t5, t6, t7)                        \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7)                       \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7);

#define vtkParametrizedNewMacroImpl8(thisClass, t1, t2, t3, t4, t5, t6, t7, t8)                    \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7, t8 a8)                \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7, a8);

#define vtkParametrizedNewMacroImpl9(thisClass, t1, t2, t3, t4, t5, t6, t7, t8, t9)                \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7, t8 a8, t9 a9)         \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7, a8, a9);

#define vtkParametrizedNewMacroImpl10(thisClass, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10)          \
  thisClass* thisClass::New(t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7, t8 a8, t9 a9,         \
    t10 a10) vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);

#define vtkParametrizedNewMacroImpl11(thisClass, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11)     \
  thisClass* thisClass::New(                                                                       \
    t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7, t8 a8, t9 a9, t10 a10, t11 a11)               \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);

#define vtkParametrizedNewMacroImpl12(                                                             \
  thisClass, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12)                                    \
  thisClass* thisClass::New(                                                                       \
    t1 a1, t2 a2, t3 a3, t4 a4, t5 a5, t6 a6, t7 a7, t8 a8, t9 a9, t10 a10, t11 a11, t12 a12)      \
    vtkParametrizedNewMacroBody(thisClass, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);

#define VTK_PP_CAT_IMPL(a, b) a##b
#define VTK_PP_CAT(a, b) VTK_PP_CAT_IMPL(a, b)
#define VTK_PP_NARGS_SEQ(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, N, ...) N
#define VTK_PP_NARGS(...) VTK_PP_NARGS_SEQ(__VA_ARGS__, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)

#define vtkParametrizedNewMacro(thisClass, ...) \
    VTK_PP_CAT(vtkParametrizedNewMacroImpl, VTK_PP_NARGS(__VA_ARGS__))(thisClass, __VA_ARGS__)

#endif
