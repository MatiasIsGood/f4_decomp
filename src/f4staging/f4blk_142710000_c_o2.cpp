// src/f4staging/f4blk_142710000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x14271c440
namespace f4m_14271c440 {
struct StructTypeInfo_14271c440 {
    void* vptr;
    volatile long refCount;
};

struct TypePtr { StructTypeInfo_14271c440* ptr; };
struct S { unsigned int refCount; BSSpinLock lock; TypePtr pType; bool bConstructed; bool bValid; };

#pragma pack(push, 4)
struct LockView { unsigned int refCount; volatile uint64_t lockWord; };
#pragma pack(pop)

// BSScript::Struct::Struct — src: PC_PDB_2019 0x14271c440
S* FUN_14271c440(S* self, const TypePtr* apType)
{
    self->refCount = 0;
    self->lock.owningThread = 0;
    self->lock.lockCount = 0;
    (void)((LockView*)self)->lockWord;
    self->pType.ptr = apType->ptr;
    if (apType->ptr != nullptr)
        _InterlockedIncrement(&apType->ptr->refCount);
    self->bConstructed = false;
    self->bValid = true;
    return self;
}
}   // namespace f4m_14271c440

// @f4 0x14271c470
namespace f4m_14271c470 {
struct Source_14271c470 {
    char pad00[0x68];
    int32_t state;  // 68
};
struct Object_14271c470 {
    char pad00[0x10];
    Source_14271c470* source;  // 10
    bool done;                 // 18
    bool ready;                // 19
    char pad1a[6];
    char result[8];            // 20
};
void FUN_14271a270(Source_14271c470* source, void* result);

// Marks the object ready when its source is in state 3, then fetches the result through FUN_14271a270.
void FUN_14271c470(Object_14271c470* object)
{
    object->ready = object->source->state == 3;
    if (object->ready) {
        FUN_14271a270(object->source, object->result);
        object->done = true;
    }
}
}   // namespace f4m_14271c470

// @f4 0x14271c4b0
namespace f4m_14271c4b0 {
void FUN_1426f0960(uint64_t);
void FUN_14271a270(uint64_t, uint64_t);

void FUN_14271c4b0(int64_t argument1)



{

  uint32_t value1;

  int64_t value2;

  uint64_t value3;

  bool value4;

  

  if (*(char *)(argument1 + 0x18) != '\0') {

    value1 = *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x30);

    if (value1 != 0) {

      value3 = (uint64_t)value1;

      value2 = argument1 + 0x20;

      do {

        FUN_1426f0960((uint64_t)(value2));

        value2 = value2 + 0x10;

        value3 = value3 - 1;

      } while (value3 != 0);

    }

    *(uint8_t *)(argument1 + 0x18) = 0;

  }

  value4 = *(int *)(*(int64_t *)(argument1 + 0x10) + 0x68) == 3;

  *(bool *)(argument1 + 0x19) = value4;

  if (value4) {

    FUN_14271a270((uint64_t)(*(int64_t *)(argument1 + 0x10)),(uint64_t)(argument1 + 0x20));

    *(uint8_t *)(argument1 + 0x18) = 1;

  }

  return;

}
}   // namespace f4m_14271c4b0

// @f4 0x14271c530
namespace f4m_14271c530 {
uint64_t FUN_1426f0960(uint64_t);

void FUN_14271c530(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (value61 == 0) {
        return;
    } else {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value151 + 0x30);
        if (value191 == 0) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x18) = 0;
            return;
        } else {
            uint64_t loopValue1 = arg1 + 0x20;
            uint64_t loopValue2 = static_cast<uint64_t>(value191);
            for (;;) {
                FUN_1426f0960(loopValue1);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = 0;
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_14271c530

// @f4 0x14271c670
namespace f4m_14271c670 {
uint64_t FUN_1426f0ad0(uint64_t, uint64_t);

uint64_t FUN_14271c670(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value61 + 0x30);
    if (value131 == 0) {
        return value61;
    } else {
        uint64_t loopValue1 = arg1 + 0x20;
        uint64_t loopValue2 = static_cast<uint64_t>(value131);
        for (;;) {
            const uint64_t callResult421 = FUN_1426f0ad0(loopValue1, arg1);
            loopValue1 = (loopValue1 + 16);
            loopValue2 = (loopValue2 - 1);
            if (loopValue2 != 0) {
                continue;
            } else {
                return callResult421;
            }
        }
    }
}
}   // namespace f4m_14271c670

// @f4 0x14271c6c0
namespace f4m_14271c6c0 {
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        // Whether the variable's value can hold references to other script data (objects, arrays, variants, structs).
        bool QHoldsReferences(TypeInfo::RawType aeRawType) const
        {
            return kVarType.IsArray() || aeRawType == TypeInfo::kObject || aeRawType == TypeInfo::kVar || aeRawType == TypeInfo::kStruct;
        }

    private:
        friend class Struct;

        void ClearRefVariables();

    public:
        TypeInfo kVarType;   // 0x00
        void* pValue;        // 0x08
    };

    // src: PC_PDB_2019 (BSScript::StructTypeInfo: its variable count at 0x30)
    class StructTypeInfo
    {
    public:
        char cData00[0x30];
        unsigned int uiVariableCount;   // 0x30
    };

    // src: PC_PDB_2019 (BSScript::Struct, 32 bytes; its variables follow it)
    class Struct
    {
    private:
        void ClearRefVariables();

        Variable* QVariables() { return reinterpret_cast<Variable*>(this + 1); }

        unsigned int uiRefCount;                    // 0x00
        BSSpinLock StructLock;                      // 0x04
        BSTSmartPointer<StructTypeInfo> pType;      // 0x10
        bool bConstructed;                          // 0x18
        bool bValid;                                // 0x19
    };

    // Clears the references the struct's variables hold.
    // src: PC_PDB_2019 0x14271c6c0
    void Struct::ClearRefVariables()
    {
        const unsigned int uiCount = pType->uiVariableCount;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            Variable& rVariable = QVariables()[i];
            const TypeInfo::RawType eRawType = rVariable.kVarType.GetRawType();
            if (eRawType != TypeInfo::kNone && (!rVariable.QHoldsReferences(eRawType) || rVariable.pValue))
                rVariable.ClearRefVariables();
        }
    }
}
}   // namespace f4m_14271c6c0

// @f4 0x14271cd50
namespace f4m_14271cd50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307c098;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_7f4e4e03 {
    explicit ScriptArrayCallbackImpl_7f4e4e03(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_14307c098), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_7f4e4e03_ResetAlloc_14271cd50(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_7f4e4e03));
    function->impl = new (block) ScriptArrayCallbackImpl_7f4e4e03(*lambda);
}
}   // namespace f4m_14271cd50

// @f4 0x14271cdf0
namespace f4m_14271cdf0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307c098;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_7f4e4e03 {
    explicit ScriptArrayCallbackImpl_7f4e4e03(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_14307c098), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_7f4e4e03_ResetAlloc_14271cdf0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_7f4e4e03));
    function->impl = new (block) ScriptArrayCallbackImpl_7f4e4e03(*lambda);
}
}   // namespace f4m_14271cdf0

// @f4 0x14271cf60
namespace f4m_14271cf60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14271cf60(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14271cf60

// @f4 0x14271cfd0
namespace f4m_14271cfd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_14307c098;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_7f4e4e03_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_14307c098;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_14271cfd0
