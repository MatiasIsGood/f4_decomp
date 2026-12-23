// src/f4staging/f4blk_1424e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1424e4960
namespace f4m_1424e4960 {
// src: PDB 1.10.155

extern "C" void FUN_141b10fd0(void* p);
extern "C" void FUN_141b10d00(void* p);
extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct RawBSTArray_1424e4960 {
    uint8_t alloc[0x10];
    uint8_t base[0x08];
    __forceinline RawBSTArray_1424e4960() {
        FUN_141b10fd0(alloc);
        FUN_141b10d00(base);
    }
};

struct DynamicNavmesh {
    struct OperationRecord {
        uint8_t unk00[0x4c];
        float f4c;
        uint8_t unk50[0x20];
        uint64_t f70;
        uint8_t unk78[0x18];
        RawBSTArray_1424e4960 arr1;
        RawBSTArray_1424e4960 arr2;
        __forceinline OperationRecord() : f4c(1.0f), f70(0), arr1(), arr2() {}
    };
};

struct LocalFunctor_1424e4960 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1424e4960(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1424e4960() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1424e4960();
};

template <>
uint32_t BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Add_1424e4960() {
    uint32_t idx;
    {
        LocalFunctor_1424e4960 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DynamicNavmesh::OperationRecord));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<DynamicNavmesh::OperationRecord*>(data) + idx) DynamicNavmesh::OperationRecord();
    }
    return idx;
}
}   // namespace f4m_1424e4960
