// src/f4staging/f4blk_1400a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400a8db0
namespace f4m_1400a8db0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};

struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAttachedArrows3D : BSExtraData { Arr arr; unsigned int extra; ExtraAttachedArrows3D(); virtual ~ExtraAttachedArrows3D(); };
ExtraAttachedArrows3D::ExtraAttachedArrows3D() : BSExtraData(0x98), extra(0) {}
}   // namespace f4m_1400a8db0

// @f4 0x1400a8fe0
namespace f4m_1400a8fe0 {
void FUN_141b10fd0(void* self) throw();
void FUN_141b10d00(void* self) throw();
void FUN_1400a8400(void* self, uint32_t initialCount);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

extern char DAT_1436d13e0;

class __declspec(novtable) BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData();

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

struct ScatterTable_1400a8fe0
{
    ScatterTable_1400a8fe0(uint32_t count) { FUN_1400a8400(this, count); }
    char data[0x28];
};

struct CombinedRefIDMap_1400a8fe0
{
    CombinedRefIDMap_1400a8fe0(uint32_t count) : table(count) {}
    char pad00[8];
    ScatterTable_1400a8fe0 table;       // 0x08
};

struct UIntArray_1400a8fe0
{
    UIntArray_1400a8fe0(uint32_t reserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, 4);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraCombinedRefs : public BSExtraData
{
public:
    ExtraCombinedRefs(uint32_t auiInitialRefCount, uint32_t auiInitialKeyCount);
    virtual ~ExtraCombinedRefs();

    CombinedRefIDMap_1400a8fe0 CombinedRefIDMap;    // 0x18
    UIntArray_1400a8fe0 KeyA;                       // 0x48
    char pad60[0x6c - 0x60];
    uint32_t setCount;                              // 0x6c
    uint32_t setFree;                               // 0x70
    uint32_t setIndex;                              // 0x74
    void* setSentinel;                              // 0x78
    void* setField80;                               // 0x80
    void* setEntries;                               // 0x88
};

// src: PC_PDB_2019 0x1400a8fe0
ExtraCombinedRefs::ExtraCombinedRefs(uint32_t auiInitialRefCount, uint32_t auiInitialKeyCount)
    : BSExtraData(0xc5), CombinedRefIDMap(auiInitialRefCount), KeyA(auiInitialKeyCount)
{
    setCount = 0;
    setFree = 0;
    setIndex = 0;
    setSentinel = &DAT_1436d13e0;
    setEntries = 0;
}
}   // namespace f4m_1400a8fe0
