// src/f4staging/f4blk_141b00000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b0cf80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141b0cf80 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141b0cf80
extern char DAT_142e0a8c0;
void FUN_141b67230(void* self);

struct PublicAllocator_141b0cf80 : public BSTArrayHeapAllocator
{
    PublicAllocator_141b0cf80() {}
    ~PublicAllocator_141b0cf80() {}
};
struct PublicArrayBase_141b0cf80 : public BSTArrayBase
{
    PublicArrayBase_141b0cf80() {}
    ~PublicArrayBase_141b0cf80() {}
};
struct EventArray_141b0cf80
{
    PublicAllocator_141b0cf80 allocator;
    PublicArrayBase_141b0cf80 base;
};
struct PublicSpinLock_141b0cf80 : public BSSpinLock
{
    PublicSpinLock_141b0cf80() { owningThread = 0; lockCount = 0; }
};
struct EventSource_141b0cf80
{
    PublicSpinLock_141b0cf80 mLock;
    EventArray_141b0cf80 pSinksA;
    EventArray_141b0cf80 pPendingRegistersA;
    EventArray_141b0cf80 pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad[7];

    EventSource_141b0cf80()
        : mLock(), pSinksA(), pPendingRegistersA(), pPendingUnregistersA(), cNotifying(0)
    {
    }
};
struct BSSocket_141b0cf80
{
    void* vtable;
    uint64_t socket;
    BSSocket_141b0cf80()
    {
        FUN_141b67230(this);
        vtable = &DAT_142e0a8c0;
    }
};
class BSCompanionSocket_141b0cf80 : public BSSocket_141b0cf80
{
public:
    EventSource_141b0cf80 onDisconnectedEventSource;
    volatile uint8_t bisConnected;
    uint8_t pad69[7];

    BSCompanionSocket_141b0cf80(uint64_t socket);
};
BSCompanionSocket_141b0cf80::BSCompanionSocket_141b0cf80(uint64_t socket)
    : onDisconnectedEventSource()
{
    bisConnected = (socket != (uint64_t)-1);
    this->socket = socket;
}
}   // namespace f4m_141b0cf80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
