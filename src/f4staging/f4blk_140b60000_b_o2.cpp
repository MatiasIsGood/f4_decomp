// src/f4staging/f4blk_140b60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b6be60
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_140b6be60 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool FUN_141b10f40(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145a67b10;
extern Scaleform::GFx::Value_140b6be60 DAT_145a67a60;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (FUN_141b10f40(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 DAT_145a67b18;

namespace ModManager {
void FUN_140b6be60();
}

void ModManager::FUN_140b6be60()
{
    if (DAT_145a67b18.alloc.data) {
        DAT_145a67b18.alloc.Deallocate();
        DAT_145a67b18.base.size = 0;
    }
    DAT_145a67b18.AddZeros(DAT_145a67b10);
    DAT_145a67a60.Invoke("onEULAPopulated");
}
}   // namespace f4m_140b6be60
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")
