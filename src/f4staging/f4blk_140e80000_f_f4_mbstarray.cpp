// src/f4staging/f4blk_140e80000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e8f250
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e8f250 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e8f250
extern char DAT_142c4df38;
extern char DAT_142d42ac0;
extern void* DAT_145aa4718;
void FUN_140d3e560(void* self);

struct PublicAllocator_140e8f250 : public BSTArrayHeapAllocator
{
    PublicAllocator_140e8f250() {}
    ~PublicAllocator_140e8f250() {}
};
struct PublicArrayBase_140e8f250 : public BSTArrayBase
{
    PublicArrayBase_140e8f250() {}
    ~PublicArrayBase_140e8f250() {}
};
struct EventArray_140e8f250
{
    PublicAllocator_140e8f250 allocator;
    PublicArrayBase_140e8f250 base;
};
struct PublicSpinLock_140e8f250 : public BSSpinLock
{
    PublicSpinLock_140e8f250() { owningThread = 0; lockCount = 0; }
};
struct EventSource_140e8f250
{
    PublicSpinLock_140e8f250 mLock;
    EventArray_140e8f250 pSinksA;
    EventArray_140e8f250 pPendingRegistersA;
    EventArray_140e8f250 pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad[7];

    __forceinline EventSource_140e8f250()
        : mLock(), pSinksA(), pPendingRegistersA(), pPendingUnregistersA()
    {
        *(void**)((char*)this - 8) = &DAT_142c4df38;
        cNotifying = 0;
    }
};
struct Sink_140e8f250
{
    void* vptr;
    Sink_140e8f250() {}
};
struct Singleton_140e8f250
{
    void* ptr;
    Singleton_140e8f250()
    {
        void* p = this;
        if (p)
            DAT_145aa4718 = (char*)p - 0x60;
        else
            DAT_145aa4718 = 0;
    }
};
class BGSFootstepManager : public Sink_140e8f250, public EventSource_140e8f250, public Singleton_140e8f250
{
public:
    BGSFootstepManager();
};

BGSFootstepManager::BGSFootstepManager()
{
    *(void**)this = &DAT_142d42ac0;
    FUN_140d3e560(this);
}
}   // namespace f4m_140e8f250
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
