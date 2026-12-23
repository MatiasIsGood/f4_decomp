// src/f4staging/f4blk_1406f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1406f1d20
namespace f4m_1406f1d20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingLocation {
public:
    // src: PC_PDB_2019
    BSPathingLocation(const BSPathingLocation& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 0x1406f1d20
template <>
uint32_t BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(const BSPathingLocation& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingLocation));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingLocation*>(data) + index) BSPathingLocation(value);
    }
    return index;
}
}   // namespace f4m_1406f1d20

// @f4 0x1406f1e80
namespace f4m_1406f1e80 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406f1e80
{
    UnkArray_1406f1e80()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406f1e80
{
    UnkList_1406f1e80() { unk18 = false; }

    UnkArray_1406f1e80 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406f1e80 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePatrol();
};

BGSProcedureBase* FUN_1406f1e80()
{
    return new BGSProcedurePatrol();
}
}   // namespace f4m_1406f1e80
