// src/f4staging/f4blk_142560000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x142565f50
namespace f4m_142565f50 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142565f50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142565f50(Source142565f50* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142565f50

// @f4 0x142565f80
namespace f4m_142565f80 {
class BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle>*>: a BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>.
class BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace f4m_142565f80

// @f4 0x142565ff0
namespace f4m_142565ff0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshVertHandle>: a BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>.
class BSFastNavmeshVertHandleScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshVertHandleScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshVertHandleScrapArray* BSFastNavmeshVertHandleScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace f4m_142565ff0
