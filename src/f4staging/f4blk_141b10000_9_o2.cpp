// src/f4staging/f4blk_141b10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141b192e0
namespace f4m_141b192e0 {
unsigned char FUN_141b192e0(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned char v1020;
    unsigned char v1021;
    unsigned char t1;
    unsigned char t5;
    unsigned char t13;
    unsigned char t23;
    unsigned char t25;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    t1 = (unsigned char)((unsigned char)(v1002) & (unsigned char)1);
    if (t1 != (unsigned char)0) {
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 16)) goto L141b193b5;
        v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1003)) goto L141b193b5;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 600));
        v1006 = (unsigned int)((unsigned char)(v1004));
        v1007 = (unsigned char)((unsigned char)(v1006) - (unsigned char)(v1005));
        t5 = (unsigned char)(v1007 & (unsigned char)15);
        if (t5 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1004) < (unsigned __int64)(v1005)) goto L141b193b5;
        if ((unsigned __int64)(v1004) >= (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 40)) goto L141b193b5;
        v1008 = (__int64)(*(__int64*)((char*)(v1004)));
        v1009 = (__int64)(v1008 - (__int64)16);
        if (v1009 != (__int64)(a1)) goto L141b193b5;
        v1010 = (unsigned int)((int)(-4));
        v1011 = (__int64)(v1002 & v1010);
        v1012 = (__int64)(v1011 + (__int64)(a1));
        if ((unsigned __int64)(v1012) > (unsigned __int64)(v1003)) goto L141b193b5;
    } else {
        v1013 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)(v1013)) goto L141b193b5;
        v1014 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1014)) goto L141b193b5;
        t13 = (unsigned char)((unsigned char)(v1002) & (unsigned char)3);
        if (t13 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1002) < (unsigned __int64)24) goto L141b193b5;
        if ((unsigned __int64)(v1002) > (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 648)) goto L141b193b5;
        v1015 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
        if ((unsigned __int64)(v1015) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1015) > (unsigned __int64)(v1014)) goto L141b193b5;
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        if ((unsigned __int64)(v1016) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1016) > (unsigned __int64)(v1014)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1015) + 8) != (__int64)(a1)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1016) + 16) != (__int64)(a1)) goto L141b193b5;
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1016)) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto L141b193b5;
        t25 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1015)) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto L141b193b5;
        v1017 = (unsigned int)((int)(-4));
        v1018 = (__int64)(v1002 & v1017);
        v1019 = (__int64)(v1018 + (__int64)(a1));
        if ((unsigned __int64)(v1019) > (unsigned __int64)(v1014)) goto L141b193b5;
    }
    v1020 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1020);
    L141b193b5:;
    v1021 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1021);
}
}   // namespace f4m_141b192e0

// @f4 0x141b193c0
namespace f4m_141b193c0 {
// src: reasoned (a heap block: its size in the header word, the low two bits are flags)
struct Block_141b193c0
{
    uint32_t sizeAndFlags; // 0x00
};

// src: reasoned
struct Heap_141b193c0
{
    bool FUN_141b193c0(Block_141b193c0* block);
    bool FUN_141b192e0(Block_141b193c0* block);

    uint8_t          unk00[0x20];
    Block_141b193c0* end; // 0x20
};

// Whether the block after this one is the end of the heap, or passes the check.
bool Heap_141b193c0::FUN_141b193c0(Block_141b193c0* block)
{
    Block_141b193c0* next = reinterpret_cast<Block_141b193c0*>(reinterpret_cast<uint8_t*>(block) + (block->sizeAndFlags & ~3u));
    if (next == end || FUN_141b192e0(next))
        return true;
    return false;
}
}   // namespace f4m_141b193c0

// @f4 0x141b19420
namespace f4m_141b19420 {
struct IMemoryStoreBase141b19420 {
    uint8_t pad00[8];
};

struct BSNonReentrantSpinLock141b19420 {
    uint8_t pad00[8];
};

struct CompactingStoreBlockHeader141b19420 {
    uint64_t size;
    uint64_t prev;
    uint64_t next;
};

struct CompactingStoreFreeBlock141b19420 {
    uint64_t fields[3];
};

struct CompactingStoreStoreBlock141b19420 {
    uint64_t fields[3];
};

struct CompactingStoreStore141b19420 {
    IMemoryStoreBase141b19420 base;
    BSNonReentrantSpinLock141b19420 Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    CompactingStoreBlockHeader141b19420* pLastBlock;
    CompactingStoreFreeBlock141b19420* pSmallFreeA[66];
    CompactingStoreFreeBlock141b19420* pCurrentFree;
    CompactingStoreFreeBlock141b19420* pNextMerge;
    CompactingStoreStoreBlock141b19420* pStoreBlockMin;
    CompactingStoreStoreBlock141b19420* pNextStoreBlock;
    CompactingStoreStoreBlock141b19420* pFreeStoreBlockList;
    uint32_t CurrentThread;
    uint32_t pad274;
    uint64_t uiAllocated;
    uint32_t uiNumAllocatedBlocks;
    uint32_t pad284;
    uint64_t uiFree;
    uint32_t uiNumFreeBlocks;
    uint32_t uiCompacted;
    uint32_t uiBatchDeallocateTlsSlot;
};

namespace CompactingStore {

class Store {
public:
    void ValidateBlocks() const;
};

}

extern const char DAT_142e0b038[];

int BSprintf(const char* format, ...);

// src: PC_PDB_2019 0x141b19420
void CompactingStore::Store::ValidateBlocks() const
{
    const CompactingStoreStore141b19420* store = (const CompactingStoreStore141b19420*)this;

    CompactingStoreBlockHeader141b19420* current = (CompactingStoreBlockHeader141b19420*)store->pAllocBase;
    CompactingStoreBlockHeader141b19420* end = (CompactingStoreBlockHeader141b19420*)store->pAllocEnd;
    CompactingStoreBlockHeader141b19420* previous = 0;
    uint64_t alignMask = 0xfffffffcu;

    while (current < end) {
        uint64_t size = current->size;
        bool valid;

        if (size & 1) {
            uint64_t owner;
            uint64_t base;
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && ((owner = (uint64_t)current->prev, base = (uint64_t)store->pStoreBlockMin),
                     (((uint8_t)(owner - base)) & 0xf) == 0)
                 && owner >= base
                 && owner < (uint64_t)store->pStoreEnd
                 && ((CompactingStoreBlockHeader141b19420*)owner)->size - 0x10 == (uint64_t)current
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }
        else {
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && (size & 3) == 0
                 && size >= 0x18
                 && size <= store->uiFree
                 && current->next >= (uint64_t)store->pAllocBase
                 && current->next <= (uint64_t)store->pAllocEnd
                 && current->prev >= (uint64_t)store->pAllocBase
                 && current->prev <= (uint64_t)store->pAllocEnd
                 && ((CompactingStoreBlockHeader141b19420*)current->next)->prev == (uint64_t)current
                 && ((CompactingStoreBlockHeader141b19420*)current->prev)->next == (uint64_t)current
                 && (((CompactingStoreBlockHeader141b19420*)current->prev)->size & 1) == 0
                 && (((CompactingStoreBlockHeader141b19420*)current->next)->size & 1) == 0
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }

        if (!valid)
            BSprintf(DAT_142e0b038, current, previous);

        size &= alignMask;
        previous = current;
        current = (CompactingStoreBlockHeader141b19420*)((uint8_t*)current + size);
    }
}
}   // namespace f4m_141b19420

// @f4 0x141b19570
namespace f4m_141b19570 {
// src: PC_PDB_2019 0x141b19570

// Base allocator whose constructor is shared with the other arena types.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* arenaStorage;  // +0x00
};

class CompactingStore;
class IMemoryTracker;

// The handle arena kept by a batch-deallocate operation.  Its fields form a
// small intrusive list headed by the node at offset eight.
class BatchDeallocateHandleArena : public BSTObjectArenaScrapAllocBase {
public:
    BatchDeallocateHandleArena()
        : node(nullptr),
          head(&node),
          tail(nullptr),
          field20(nullptr),
          field28(nullptr),
          field30(nullptr),
          count(0) {}

    void* node;         // +0x08
    void* head;         // +0x10
    void* tail;         // +0x18
    void* field20;      // +0x20
    void* field28;      // +0x28
    void* field30;      // +0x30
    uint32_t count;     // +0x38
};

class CompactingStore {
public:
    class BatchDeallocateOperation {
    public:
        BatchDeallocateOperation();  // src: PC_PDB_2019 0x141b19570

        BatchDeallocateHandleArena HandleArena;  // +0x00
        CompactingStore* pStore;                 // +0x40
        IMemoryTracker* pTrack;                  // +0x48
        bool bTrack;                             // +0x50
    };
};

CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation()
    : HandleArena(), pStore(nullptr), pTrack(nullptr), bTrack(false) {}
}   // namespace f4m_141b19570

// @f4 0x141b195c0
namespace f4m_141b195c0 {
// Kernel32 thread-local slot store (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct ThreadRecord;

// Registry of threads: the thread-local slot that points at the calling thread's record.
struct ThreadRegistry
{
    uint8_t unk000[0x298];
    unsigned long tlsSlot;  // 0x298
};

// Per-thread record linked to its registry.
struct ThreadRecord
{
    uint8_t unk00[0x40];
    ThreadRegistry* registry;  // 0x40

    void FUN_141b195c0();
};

void FUN_141b18490(ThreadRegistry* registry, ThreadRecord* record);
void FUN_141b197a0(ThreadRecord* record);

// Unregisters the record from its registry and clears the thread's slot, then finishes the teardown.
void ThreadRecord::FUN_141b195c0()
{
    ThreadRegistry* owner = registry;
    if (owner)
    {
        FUN_141b18490(owner, this);
        TlsSetValue(owner->tlsSlot, 0);
    }
    FUN_141b197a0(this);
}
}   // namespace f4m_141b195c0

// @f4 0x141b19660
namespace f4m_141b19660 {
// src: PC_PDB_2019 0x141b19660
// Moves one compacting-store allocation. The size word carries flags in its low two bits; the block has a 16-byte
// header. Blocks with a move callback (flag 2) keep the callback pointer in their last 8 bytes: the callback moves the
// payload and the pointer is carried over to the new place. Plain blocks are moved with memmove_s.

namespace CompactingStore
{
    // src: RTTI (CompactingStore::MoveCallback)
    class MoveCallback
    {
    public:
        virtual void Move(void* apDest, void* apSrc, size_t auiSize) = 0;
        virtual ~MoveCallback();
    };

    void ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags);
}

void CompactingStore::ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags)
{
    size_t uiSize = (auiSizeFlags & ~3u) - 0x10;
    if (auiSizeFlags & 2)
    {
        size_t uiPayload = uiSize - 8;
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSrc + uiPayload);
        pCallback->Move(apDest, apSrc, uiPayload);
        *(MoveCallback**)((char*)apDest + uiPayload) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiSize, apSrc, uiSize);
    }
}
}   // namespace f4m_141b19660

// @f4 0x141b196d0
namespace f4m_141b196d0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141b196d0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141b196d0

// @f4 0x141b197a0
namespace f4m_141b197a0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141b197a0 {
    void* ptr;

    ~Item_141b197a0() {
        ptr = NULL;
    }
};

struct Page_141b197a0 {
    Item_141b197a0 items[32];
    Page_141b197a0* next;
};

struct ChunkQueue_141b197a0 {
    uint64_t unk00;
    Page_141b197a0* head;
    Page_141b197a0** tailNext;
    Page_141b197a0* tail;
    Page_141b197a0* freeList;
    Item_141b197a0* headPtr;
    Item_141b197a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141b197a0* cur, Page_141b197a0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_141b197a0();
};

// Clears queued pointer slots and frees all active and free-list pages.
// src: reasoned name
ChunkQueue_141b197a0::~ChunkQueue_141b197a0() {
    while (count != 0) {
        curItem->~Item_141b197a0();
        Page_141b197a0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141b197a0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141b197a0

// @f4 0x141b19970
namespace f4m_141b19970 {
// Does nothing (an empty override or callback).
void FUN_141b19970()
{
}
}   // namespace f4m_141b19970

// @f4 0x141b19980
namespace f4m_141b19980 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b19980 {
    void* ptr;
};

extern "C" Cls_141b19980* FUN_141b19980(Cls_141b19980* self, uint8_t flags)
{
    self->ptr = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b19980

// @f4 0x141b199d0
namespace f4m_141b199d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0afb8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b199d0(void** self, uint32_t flags) {
    *self = DAT_142e0afb8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b199d0

// @f4 0x141b19a20
namespace f4m_141b19a20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0afb8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b19a20(void** self, uint32_t flags) {
    *self = DAT_142e0afb8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b19a20

// @f4 0x141b19a70
namespace f4m_141b19a70 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class StoreBase;
void FUN_141b1dfa0(StoreBase* store) throw();

// The base of the store.  Its own destructor is out of line in the game; here it is the one call.
class __declspec(novtable) StoreBase {
public:
    virtual ~StoreBase() throw() { FUN_141b1dfa0(this); }

    uint64_t unk08;
};

class CompactingStore {
public:
    // The memory store behind a compacting heap: one reserved address range and a thread-local slot.  src: RTTI
    class Store : public StoreBase {
    public:
        enum { ReleaseRange = 0x8000 };

        Store();

        // Gives back the address range and the thread-local slot.
        virtual ~Store() throw()
        {
            VirtualFree(range, 0, ReleaseRange);
            TlsFree(tlsIndex);
        }

        void operator delete(void* block) { FUN_141b0f2e0(GetMemoryManager(), block, false); }

        void* range;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
        uint64_t unk138;
        uint64_t unk140;
        uint64_t unk148;
        uint64_t unk150;
        uint64_t unk158;
        uint64_t unk160;
        uint64_t unk168;
        uint64_t unk170;
        uint64_t unk178;
        uint64_t unk180;
        uint64_t unk188;
        uint64_t unk190;
        uint64_t unk198;
        uint64_t unk1A0;
        uint64_t unk1A8;
        uint64_t unk1B0;
        uint64_t unk1B8;
        uint64_t unk1C0;
        uint64_t unk1C8;
        uint64_t unk1D0;
        uint64_t unk1D8;
        uint64_t unk1E0;
        uint64_t unk1E8;
        uint64_t unk1F0;
        uint64_t unk1F8;
        uint64_t unk200;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint32_t tlsIndex;
    };
};

// The destructor above is virtual, so deleting a store goes through the function the compiler writes for it:
// destroy, then free when asked to.  That function is the one at this address.  Nothing else in this file uses the
// class, so the template below exists only to have the class's virtual functions emitted; it is not game code.
template <class Tag>
void EmitStore()
{
    CompactingStore::Store store;
}

template void EmitStore<int>();
}   // namespace f4m_141b19a70

// @f4 0x141b19af0
namespace f4m_141b19af0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_141b19e80(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_141b19af0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_141b19e80(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141b19af0

// @f4 0x141b19b80
namespace f4m_141b19b80 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141b19b80(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141b19b80

// @f4 0x141b19bf0
namespace f4m_141b19bf0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct Page_141b19bf0 {
    uint64_t items[32];
    Page_141b19bf0* next;
};

struct ChunkQueue_141b19bf0 {
    uint64_t unk00;
    Page_141b19bf0* head;
    Page_141b19bf0** tailNext;
    Page_141b19bf0* tail;
    Page_141b19bf0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_141b19bf0* cur, Page_141b19bf0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint64 items and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue_141b19bf0::Clear(bool freePages) {
    while (count != 0) {
        *curItem = 0;
        Page_141b19bf0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_141b19bf0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_141b19bf0

// @f4 0x141b19d40
namespace f4m_141b19d40 {
extern "C" void FUN_141b19e00(void* self);

struct Cls_141b19d40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
};

extern "C" void FUN_141b19d40(Cls_141b19d40* self)
{
    *self->unk30 = 0;
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 = self->unk30 + 1;
    if (self->unk30 >= reinterpret_cast<uint64_t*>(limit)) {
        FUN_141b19e00(self);
    }
    --self->unk38;
}
}   // namespace f4m_141b19d40

// @f4 0x141b19e00
namespace f4m_141b19e00 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_141b19e00(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141b19e00

// @f4 0x141b19e80
namespace f4m_141b19e80 {
struct PoolBlock_141b19e80
{
    void* items[32];
    PoolBlock_141b19e80* next;
};

struct BlockPool_141b19e80
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141b19e80** tailLink;
    PoolBlock_141b19e80* current;
    PoolBlock_141b19e80* freeList;
    void** cursor;
    PoolBlock_141b19e80* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_141b19e80* pool, size_t size);

void** FUN_141b19e80(BlockPool_141b19e80* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141b19e80* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141b19e80*)FUN_141b138a0(pool, sizeof(PoolBlock_141b19e80));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141b19e80
