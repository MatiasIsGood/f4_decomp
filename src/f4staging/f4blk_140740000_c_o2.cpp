// src/f4staging/f4blk_140740000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14074c030
namespace f4m_14074c030 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14074c030(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14074c030

// @f4 0x14074c060
namespace f4m_14074c060 {
struct RefObj_14074c060 {
    virtual ~RefObj_14074c060();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Arr_14074c060 {
    RefObj_14074c060** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void FUN_14074c060(Arr_14074c060* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        RefObj_14074c060** p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    RefObj_14074c060* obj = *p;
                    if (obj) {
                        if (_InterlockedDecrement(&obj->refCount) == 0) {
                            delete obj;
                        }
                    }
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        RefObj_14074c060** p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                RefObj_14074c060* obj = *p;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        delete obj;
                    }
                }
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(RefObj_14074c060*));
        arr->base.size -= count;
    }
}
}   // namespace f4m_14074c060

// @f4 0x14074c1b0
namespace f4m_14074c1b0 {
void FUN_14250e270(void* apThis);

void* FUN_14074c1b0(void* apThis)
{
	FUN_14250e270(apThis);
	return apThis;
}
}   // namespace f4m_14074c1b0

// @f4 0x14074c1d0
namespace f4m_14074c1d0 {
struct FUN_14074c1d0_Object
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct FUN_14074c1d0_Target
{
    uint8_t unk00[0x1e8];
    uint64_t unk1e8;
};

extern "C" void FUN_14250e300();

extern "C" void FUN_14074c1d0(FUN_14074c1d0_Object* rcx)
{
    void* target = rcx->unk40;

    if (target != nullptr)
    {
        FUN_14074c1d0_Target* obj = (FUN_14074c1d0_Target*)target;
        obj->unk1e8 = 0;
        return FUN_14250e300();
    }
    else
    {
        return FUN_14250e300();
    }
}
}   // namespace f4m_14074c1d0

// @f4 0x14074cd50
namespace f4m_14074cd50 {
struct TargetStruct
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct DataStruct
{
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void FUN_14074cd50(TargetStruct* self, DataStruct* data)
{
    if (data != nullptr)
    {
        self->unk40 = (void*)((uintptr_t)data + 0x28);
        return;
    }

    self->unk40 = nullptr;
}
}   // namespace f4m_14074cd50

// @f4 0x14074cd70
namespace f4m_14074cd70 {
// Does nothing (an empty override or callback).
void FUN_14074cd70()
{
}
}   // namespace f4m_14074cd70
