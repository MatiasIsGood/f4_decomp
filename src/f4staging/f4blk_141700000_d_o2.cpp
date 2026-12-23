// src/f4staging/f4blk_141700000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x14170d010
namespace f4m_14170d010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVClipAddingFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class ClipAddingFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ClipAddingFunctor() {}
};

// src: RTTI (slot 0 of ClipAddingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ClipAddingFunctor* object, unsigned int flags)
{
    object->ClipAddingFunctor::~ClipAddingFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14170d010

// @f4 0x14170d060
namespace f4m_14170d060 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVCompileExpressionFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~CompileExpressionFunctor() {}
};

// src: RTTI (slot 0 of CompileExpressionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompileExpressionFunctor* object, unsigned int flags)
{
    object->CompileExpressionFunctor::~CompileExpressionFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14170d060

// @f4 0x14170d0b0
namespace f4m_14170d0b0 {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x44e0];

        EntryBucketQueue<AnimationEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

namespace
{
    class BSResourceAssetLoader
    {
    public:
        class Entry
        {
        public:
            void* pUnk00;
            BSResource::AnimationEntry* pEntry;

            void* FUN_14170d0b0(unsigned int uiFlags);
        };
    };
}

// src: PC_PDB_2019 0x14170d0b0
void* BSResourceAssetLoader::Entry::FUN_14170d0b0(unsigned int uiFlags)
{
    BSResource::AnimationEntry* pResource = pEntry;
    if (pResource)
    {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDatabase = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace f4m_14170d0b0

// @f4 0x14170d160
namespace f4m_14170d160 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14170d160(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14170d160

// @f4 0x14170d1c0
namespace f4m_14170d1c0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_14170ea10(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_14170d1c0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_14170ea10(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_14170d1c0

// @f4 0x14170d1f0
namespace f4m_14170d1f0 {
extern "C" void* FUN_14170eaa0(void* self);
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_14170d1f0 {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct Cls_14170d1f0_arg {
    uint8_t unk00[8];
    uint32_t field08;
};

extern "C" uint32_t FUN_14170d1f0(Cls_14170d1f0* self, Cls_14170d1f0_arg* arg)
{
    void* obj = FUN_14170eaa0(self);
    if (obj != nullptr) {
        FUN_141b41d70(obj, arg);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = arg->field08;
    }
    return self->count - 1;
}
}   // namespace f4m_14170d1f0

// @f4 0x14170d240
namespace f4m_14170d240 {
uint64_t FUN_14170ec50();
uint64_t FUN_1418843d0(uint64_t, uint64_t);

uint32_t FUN_14170d240(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14170ec50();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    FUN_1418843d0(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_14170d240

// @f4 0x14170d280
namespace f4m_14170d280 {
// A 0x20-byte record of four pointer-sized fields.
struct Record
{
    void* fields[4];
};

// Pool of records; the live count sits at 0x38.
struct RecordPool
{
    uint8_t header[0x38];
    int count;  // 0x38

    Record* FUN_14170ece0();
    int FUN_14170d280(const Record* record);
};

// Adds a copy of the record and returns its index.
int RecordPool::FUN_14170d280(const Record* record)
{
    Record* slot = FUN_14170ece0();
    if (slot)
        new (slot) Record(*record);
    return count - 1;
}
}   // namespace f4m_14170d280

// @f4 0x14170d2d0
namespace f4m_14170d2d0 {
uint64_t FUN_14170ed70();
uint64_t FUN_14170bb60(uint64_t, uint64_t);

uint32_t FUN_14170d2d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14170ed70();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    FUN_14170bb60(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_14170d2d0

// @f4 0x14170d330
namespace f4m_14170d330 {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBoneLODSettingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSBoneLODSetting) */);
}
}   // namespace f4m_14170d330

// @f4 0x14170d370
namespace f4m_14170d370 {
struct BShkbUtils_StateRecursionData;  // BShkbUtils::StateRecursionData
class ScrapHeap;

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
struct BShkbUtils_StateRecursionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_StateRecursionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
}
}   // namespace f4m_14170d370

// @f4 0x14170d3b0
namespace f4m_14170d3b0 {
struct HkRefPtrHkbBehaviorGraph;  // hkRefPtr<hkbBehaviorGraph>
class ScrapHeap;

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
struct HkRefPtrHkbBehaviorGraphArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHkbBehaviorGraphArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
}
}   // namespace f4m_14170d3b0

// @f4 0x14170d3f0
namespace f4m_14170d3f0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_14170d3f0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_14170d3f0

// @f4 0x14170d440
namespace f4m_14170d440 {
uint64_t FUN_14170ebc0();

uint64_t FUN_14170d440()
{
    const uint64_t callResult1 = FUN_14170ebc0();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_14170d440

// @f4 0x14170d460
namespace f4m_14170d460 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14170d460(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14170d460

// @f4 0x14170d4b0
namespace f4m_14170d4b0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14170d4b0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14170d4b0

// @f4 0x14170d520
namespace f4m_14170d520 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14170d520();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14170d520() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14170d520

// @f4 0x14170d590
namespace f4m_14170d590 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14170d590();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14170d590() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14170d590

// @f4 0x14170d600
namespace f4m_14170d600 {
struct Pair_14170d600
{
    uint64_t first;
    uint64_t second;
    Pair_14170d600(uint64_t a, uint64_t b) : first(a), second(b) {}
    Pair_14170d600(const Pair_14170d600& o) : first(o.first), second(o.second) {}
};

struct Owner_14170d600
{
    char pad[0x200];
    uint64_t limit;
};

struct Range_14170d600
{
    char pad0[8];
    uint64_t link;
    char pad1[0x18 - 0x10];
    Owner_14170d600* owner;
    char pad2[0x28 - 0x20];
    uint64_t begin;
    uint64_t cur;

    uint64_t Resolve() const
    {
        uint64_t r = begin;
        if (owner)
        {
            const uint64_t* lim = &owner->limit;
            if (r >= (uint64_t)lim)
            {
                uint64_t v = *lim;
                if (v)
                    r = v;
            }
        }
        return r;
    }

    Pair_14170d600 FUN_14170d600();
};

Pair_14170d600 Range_14170d600::FUN_14170d600()
{
    return cur == begin ? Pair_14170d600(Resolve(), 0) : Pair_14170d600(link ? cur : 0, link);
}
}   // namespace f4m_14170d600

// @f4 0x14170d6a0
namespace f4m_14170d6a0 {
// A reference-counted Havok object referenced by hkRefPtr. src: PDB 1.10.155
struct hkbBehaviorGraphRef {
    void** vtable;                 // +0
    long references;               // +8, packed: low word = refcount, high word = allocated size
};

// A single smart pointer slot in the array. src: PDB 1.10.155
typedef hkbBehaviorGraphRef* hkRefPtr_hkbBehaviorGraph;

// Lowers only the 16-bit reference count, leaving the allocated size intact.
static inline long StepRefCount(long value)
{
    return (value & 0xFFFF0000u) | ((value - 1) & 0xFFFFu);
}

// Stand-in for BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x14170d6a0
class BSTArrayScrapArray {
public:
    char pad0[8];
    hkRefPtr_hkbBehaviorGraph* pBuffer;   // +8
    char pad1[0x8];
    uint32_t size;                        // +0x18 (BSTArrayBase)
};

// BSScrapArrayAllocator::Deallocate. src: call graph
extern "C" void FUN_141b114b0(BSTArrayScrapArray* p);

void FUN_14170d6a0(BSTArrayScrapArray* p, bool abFreeMemory)  // src: PC_PDB_2019 0x14170d6a0
{
    hkRefPtr_hkbBehaviorGraph* pBuffer = p->pBuffer;
    if (pBuffer != nullptr) {
        uint32_t iSize = p->size;
        if (iSize != 0) {
            uint64_t i;
            for (i = iSize; i != 0; --i) {
                hkbBehaviorGraphRef* pElem = *pBuffer;
                if (pElem != nullptr && *(uint16_t*)((char*)pElem + 0xa) != 0) {
                    long oldRefs;
                    long newRefs;
                    do {
                        oldRefs = pElem->references;
                        newRefs = StepRefCount(oldRefs);
                    } while (_InterlockedCompareExchange(
                                 &pElem->references, newRefs, oldRefs) != oldRefs);
                    if ((uint16_t)newRefs == 0) {
                        ((void (*)(hkbBehaviorGraphRef*))pElem->vtable[3])(pElem);
                    }
                }
                *pBuffer++ = nullptr;
            }
        }
        if (abFreeMemory) {
            FUN_141b114b0(p);
        }
        p->size = 0;
    }
}
}   // namespace f4m_14170d6a0

// @f4 0x14170d750
namespace f4m_14170d750 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14170d750 {
    uint64_t a;
    uint64_t b;
    ~Item_14170d750() {
        FUN_141b41e60(this);
    }
};

struct Page_14170d750 {
    Item_14170d750 items[32];
    Page_14170d750* next;
};

struct ChunkQueue_14170d750 {
    uint64_t unk00;
    Page_14170d750* head;
    Page_14170d750** tailNext;
    Page_14170d750* tail;
    Page_14170d750* freeList;
    Item_14170d750* headPtr;
    Item_14170d750* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170d750* cur, Page_14170d750* next, bool freePages) {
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

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14170d750::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14170d750();
        Page_14170d750* cur = head;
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
            Page_14170d750* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14170d750

// @f4 0x14170d8a0
namespace f4m_14170d8a0 {
// The real name is BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Clear,
// but the element type lives in an anonymous namespace, so this stand-in is spelled with a placeholder name.
struct EntryBase;
struct EntryQueue { char Storage[24]; };

struct EntryBase;
void FUN_140005280(EntryQueue* apQueue, EntryBase* apEntry);
struct EntryQueueSet {
    char Pad[0x22700];
    EntryQueue aQueues[32];
    volatile unsigned int uiIndex;
    void Push(EntryBase* apEntry) {
        unsigned int s = uiIndex + (32U - 1U);
        FUN_140005280(&aQueues[static_cast<size_t>(s) & (32U - 1U)], apEntry);
    }
};

class BSTObjectArenaScrapAlloc {
public:
    void Deallocate(void* p) const;
    void* pAllocatorState;
};

struct AssetLoaderEntry {
    void* pOwner;
    EntryBase* pEntry;
};

struct ArenaPage {
    char Data[0x200];
    ArenaPage* pNext;
};

extern EntryQueueSet* DAT_1438ccfd0;
bool FUN_141b6e100(EntryBase* apEntry);


class AssetEntryArena : public BSTObjectArenaScrapAlloc {
public:
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void ReleasePage(ArenaPage* apPage, bool abFreeMemory)
    {
        if (abFreeMemory) {
            Deallocate(apPage);
        } else {
            apPage->pNext = pAvail;
            pAvail = pHead;
        }
    }

    // FUN_14170d8a0
    void Clear(bool abFreeMemory);
};

void AssetEntryArena::Clear(bool abFreeMemory)
{
    while (Size) {
        AssetLoaderEntry* pItem = (AssetLoaderEntry*)pCurrHeadPos;
        EntryBase* pEntry = pItem->pEntry;
        if (pEntry) {
            EntryQueueSet* pSet = DAT_1438ccfd0;
            if (FUN_141b6e100(pEntry)) {
                pSet->Push(pEntry);
            }
        }
        pCurrHeadPos += sizeof(AssetLoaderEntry);
        ArenaPage* pPage = pHead;
        if (pCurrHeadPos >= (char*)pPage + 0x200) {
            ArenaPage* pNext = pPage->pNext;
            if (pPage == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = (char*)pNext;
            }
            ReleasePage(pPage, abFreeMemory);
            pHead = pNext;
        }
        --Size;
    }
    while (pHead) {
        ArenaPage* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        ReleasePage(pHead, abFreeMemory);
        pHead = pNext;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            ArenaPage* pNext = pAvail->pNext;
            Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace f4m_14170d8a0

// @f4 0x14170da30
namespace f4m_14170da30 {
// A 16-byte entry whose two reference-tracked pointers are released by the
// engine's reference helper.  src: reasoned (release helper only reads the
// first pointer and never advances past the entry).
struct RefEntry {
    void* resource;
    void* owner;
};

// A page of entries plus the link to the next page.  The link sits directly
// after the 32 entries, which is the address the cursor is compared against.
struct RefPage {
    RefEntry entries[32];
    RefPage* next;
};

// Cursor over a paged array of reference-tracked entries.  src: reasoned
// (release-current-then-advance shape shared with the neighbouring helpers).
struct RefCursor {
    void* unk00;
    RefPage* page;
    void** unk10;
    RefPage* unk18;
    RefPage* freePage;
    void* unk28;
    RefEntry* cursor;
    uint32_t liveCount;
};

// Releases the reference held by one entry.
void FUN_141b41e60(RefEntry* entry);

// Moves the cursor to the next page; recycles or frees the page just left.
void FUN_14170e870(RefCursor* self, bool releasePage);

void FUN_14170da30(RefCursor* self, bool releasePage)
{
    FUN_141b41e60(self->cursor);
    self->cursor += 1;
    if (self->cursor >= self->page->entries + 32)
        FUN_14170e870(self, releasePage);
    self->liveCount--;
}
}   // namespace f4m_14170da30

// @f4 0x14170da80
namespace f4m_14170da80 {
class BSAnimationDBData;
namespace BShkbHkxDB {struct DBTraits;}
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {public:static bool ReleaseEntryAction(EntryBase*);};
template<class Traits>class EntryDB;
template<class Traits,class DB>struct EntryDBTraits {struct CArgs;};
template<class T,class Args>class Entry:public EntryBase {};
template<class T>class EntryQueue {public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int Count>struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned int uiStep;
    void Push(T* entry) {
        unsigned int index=uiStep+Count-1;
        index&=Count-1;
        Buckets[index].Push(entry);
    }
};
}
typedef BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;
struct AnimationDBABI {
    unsigned char databaseState[0x22700];
    BSResource::EntryBucketQueue<AnimationEntry,32> ReleaseQueue;
};
extern AnimationDBABI* DAT_1438ccfd0;
namespace BSResource {
template<class T,class DB>class RHandleType {
public:
    T* pEntry;
    ~RHandleType() {
        T* entry=pEntry;
        if(entry) {
            AnimationDBABI* database=DAT_1438ccfd0;
            if(EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                database->ReleaseQueue.Push(entry);
            }
        }
    }
};
}
namespace {
class BSResourceAssetLoader {
public:
    struct Entry {
        Entry* pNext;
        BSResource::RHandleType<AnimationEntry,BSResource::EntryDB<BShkbHkxDB::DBTraits> > Handle;
    };
};
}
class ScrapHeap;
class BSTObjectArenaScrapAlloc {public:ScrapHeap* heap;};
void FUN_14170e8f0(void*,bool);
template<class T,class Allocator,unsigned int Count>class BSTObjectArena:public Allocator {
public:
    struct Page {unsigned char Buffer[sizeof(T)*Count];Page* pNext;};
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    void ClearFront(bool abFreeMemory);
};
// src: PC_PDB_2019 0x14170da80
 template<>void BSTObjectArena<BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::ClearFront(bool abFreeMemory) {
    reinterpret_cast<BSResourceAssetLoader::Entry*>(pCurrHeadPos)->~Entry();
    pCurrHeadPos+=sizeof(BSResourceAssetLoader::Entry);
    if(pCurrHeadPos>=reinterpret_cast<char*>(pHead)+32*sizeof(BSResourceAssetLoader::Entry)) {
        FUN_14170e8f0(this,abFreeMemory);
    }
    --Size;
}
}   // namespace f4m_14170da80

// @f4 0x14170db70
namespace f4m_14170db70 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void FUN_14170db70(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_14170db70

// @f4 0x14170dbb0
namespace f4m_14170dbb0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14170dbb0 {
    void* data;
};

struct FUN_14170dbb0_Struct {
    BSFixedString_14170dbb0 str0;
    BSFixedString_14170dbb0 str8;
    void* ptr10;
};

extern "C" void FUN_14170dbb0(FUN_14170dbb0_Struct* self, void* a2, const void* a3, const void* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str0, a3);
    FUN_141b41d70(&self->str8, a4);
    self->ptr10 = a2;
}
}   // namespace f4m_14170dbb0

// @f4 0x14170dc10
namespace f4m_14170dc10 {
extern "C" {
    void FUN_141b41e60(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void FUN_14170dc10(TargetObject* self) {
    self->unk_field_0x10 = 0;
    FUN_141b41e60((uint8_t*)self + 0x08);
    FUN_141b41e60(self);
}
}   // namespace f4m_14170dc10

// @f4 0x14170dc40
namespace f4m_14170dc40 {
struct HavokClass;
struct StatisticsCollector;

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector*) const;
    virtual void DeleteThisReferencedObject() const;

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
        struct
        {
            unsigned long count : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void RemoveReference()
    {
        if (state.halves.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.count;
                next = updated.word;
            }
            while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (!static_cast<uint16_t>(next))
                DeleteThisReferencedObject();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    HavokObject** entries;

    void FUN_14170dc40(uint32_t start, uint32_t count);
};

void ReferenceArray::FUN_14170dc40(uint32_t start, uint32_t count)
{
    HavokObject** entry = entries + start;
    if (!count)
        return;

    size_t remaining = count;
    do
    {
        if (*entry)
            (*entry)->RemoveReference();
        *entry = 0;
        ++entry;
    }
    while (--remaining);
}
}   // namespace f4m_14170dc40

// @f4 0x14170dda0
namespace f4m_14170dda0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14170dda0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14170dda0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14170dda0

// @f4 0x14170de00
namespace f4m_14170de00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14170de00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14170de00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14170de00

// @f4 0x14170de60
namespace f4m_14170de60 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
// short,BSTScatterTableDefaultKVStorage> >,8> >::GetAtImpl  // src: PC_PDB_2019 0x14170de60

// Key and value of one table slot.  // src: PDB 1.10.155
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key_;     // +0x00  // src: PDB 1.10.155
    Value Value_; // +0x08  // src: PDB 1.10.155
};

// Composes a keyed table's storage, hash policy and allocator types.  // src: PDB 1.10.155
template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          int Size>
struct BSTScatterTableTraits
{
};

// Hashes a key.  // src: PDB 1.10.155
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// One slot: the key/value pair plus the chain link to the next slot in the bucket.
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry<Key, Value, Storage>* pNext; // +0x10  // src: PDB 1.10.155
};

// Hands out slots from a scrap heap.  // src: PDB 1.10.155
template <class Entry>
struct BSTScatterTableScrapAllocator
{
    void* pThreadScrapHeap; // +0x00  // src: PDB 1.10.155
};

// Bucket and free counts plus the sentinel that ends every chain.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::HashPolicy
{
    bool hasValue;                           // +0x00
    unsigned int uiSize;                     // +0x04  // src: PDB 1.10.155
    unsigned int uiFree;                     // +0x08  // src: PDB 1.10.155
    unsigned int uiLastFree;                 // +0x0c  // src: PDB 1.10.155
    typename Traits::EntryType* pTerminator; // +0x10  // src: PDB 1.10.155
};

// The table itself: the above plus the bucket array.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::Allocator
{
    typename Traits::EntryType* pTable; // +0x20  // src: PDB 1.10.155

protected:
    bool GetAtImpl(BSFixedString const& aKey, short& aValue) const; // src: PC_PDB_2019 0x14170de60
};

// The entry and allocator shapes this table uses.  // src: PDB 1.10.155
typedef BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> FixedStringShortEntry;

// Pins the traits of the table the caller holds.  // src: reasoned
struct FixedStringShortTraits
{
    typedef FixedStringShortEntry EntryType;
    typedef BSTScatterTableDefaultHashPolicy<BSFixedString> HashPolicy;
    typedef BSTScatterTableScrapAllocator<FixedStringShortEntry> Allocator;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
unsigned int* FUN_141b10830(unsigned int* pOut, void* pData, unsigned int uiSeed);

// Looks aKey up in the table and hands its value back through aValue.  // src: PC_PDB_2019 0x14170de60
template <class Traits>
bool BSTScatterTableBase<Traits>::GetAtImpl(BSFixedString const& aKey, short& aValue) const
{
    unsigned int uiHash;
    FUN_141b10830(&uiHash, aKey.pData, 0);

    FixedStringShortEntry* pTable = this->pTable;
    FixedStringShortEntry* pFound = nullptr;
    if (pTable != nullptr) {
        FixedStringShortEntry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr) {
            while (pEntry->Key_.pData != aKey.pData) {
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                    goto done;
                if (pEntry != this->pTerminator)
                    continue;
                goto done;
            }
            pFound = pEntry;
        }
    }
done:
    bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->Value_;
    return bFound;
}

// The one instantiation this unit needs.
template struct BSTScatterTableBase<FixedStringShortTraits>;
}   // namespace f4m_14170de60

// @f4 0x14170df00
namespace f4m_14170df00 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14170df00(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b41ed0(destination, &found->value);
    return result;
}
}   // namespace f4m_14170df00

// @f4 0x14170dfa0
namespace f4m_14170dfa0 {
// BSTScatterTableEntry<ushort, hkbStateMachine*>: one slot of the hash table.
struct UshortHkbStateMachineEntry {
    uint16_t key;
    void* value;
    UshortHkbStateMachineEntry* next;
};

// BSTScatterTableKernel for keys ushort and values hkbStateMachine*: the counts of a hash table.
struct UshortHkbStateMachineEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortHkbStateMachineEntry* GetNewEntry(UshortHkbStateMachineEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortHkbStateMachineEntry* UshortHkbStateMachineEntryKernel::GetNewEntry(UshortHkbStateMachineEntry* entries)
{
    UshortHkbStateMachineEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14170dfa0
