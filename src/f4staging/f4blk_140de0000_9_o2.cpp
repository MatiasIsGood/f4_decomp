// src/f4staging/f4blk_140de0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140de9010
namespace f4m_140de9010 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140de9010(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140de9010

// @f4 0x140de90a0
namespace f4m_140de90a0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140de90a0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140de90a0

// @f4 0x140de9150
namespace f4m_140de9150 {
extern "C" void  FUN_1400244d0(BSSpinLock* pLock, uint32_t uiUnused);
extern "C" void* FUN_140ac34e0(void* pOwner, void* pParam);
extern "C" void  FUN_140dee680(void* pTarget, void* pParam);

// The lazily created shared object the value is written into.  src: reasoned name
extern "C" void* DAT_145a66370;
extern "C" char  DAT_145a66650[];
extern "C" char* DAT_1458cec18;

// The state block this update runs on: a value, its enable flag and the lock.
// src: reasoned name
struct StateBlock
{
    uint8_t    m_auGap00[0x08];
    uint32_t   m_uiValue08;   // +0x08
    uint8_t    m_ucEnabled0c; // +0x0c
    uint8_t    m_auGap0d[0x03];
    BSSpinLock m_lock;        // +0x10
};

// What the shared object stores: a value and whether it is set.  src: reasoned name
struct SetParam
{
    int32_t m_iValue;     // +0x00
    bool    m_bEnabled;   // +0x04
};

// Returns the shared object, creating it on first use.  src: reasoned name
static __forceinline void* GetSharedTarget()
{
    void* pTarget = DAT_145a66370;
    if (pTarget == 0)
    {
        pTarget = FUN_140ac34e0(DAT_145a66650, DAT_1458cec18 + 0x10);
        DAT_145a66370 = pTarget;
    }
    return pTarget;
}

// Drops one reference from the lock, clearing the owner with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Publishes the state value to the shared object under the lock.  src: reasoned name
void FUN_140de9150(StateBlock* self)
{
    BSSpinLock* pLock = &self->m_lock;
    FUN_1400244d0(pLock, 0);

    if (self->m_ucEnabled0c != 0)
    {
        SetParam param;
        param.m_iValue = self->m_uiValue08;
        param.m_bEnabled = true;
        FUN_140dee680((char*)GetSharedTarget() + 0x10, &param);
    }
    else
    {
        SetParam param;
        param.m_bEnabled = false;
        FUN_140dee680((char*)GetSharedTarget() + 0x10, &param);
    }

    if (pLock != 0)
        Unlock(pLock);
}
}   // namespace f4m_140de9150

// @f4 0x140de9220
namespace f4m_140de9220 {
// Does nothing (an empty override or callback).
void FUN_140de9220()
{
}
}   // namespace f4m_140de9220

// @f4 0x140de9230
namespace f4m_140de9230 {
// FUN_140de9230: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140de9230 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray_140de9230 {
    void FUN_140de9230(bool a_freeMemory);

    SmallArrayAllocator_140de9230 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140de9230::FUN_140de9230(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140de9230

// @f4 0x140de9270
namespace f4m_140de9270 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorCPMEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9270

// @f4 0x140de92a0
namespace f4m_140de92a0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSFootstepEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de92a0

// @f4 0x140de92d0
namespace f4m_140de92d0 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorItemEquipped_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de92d0

// @f4 0x140de9300
namespace f4m_140de9300 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9300

// @f4 0x140de9330
namespace f4m_140de9330 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAssaultCrime_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9330

// @f4 0x140de9360
namespace f4m_140de9360 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAttachReference_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9360

// @f4 0x140de9390
namespace f4m_140de9390 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisarmedEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9390

// @f4 0x140de93c0
namespace f4m_140de93c0 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFactionRankChange_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de93c0

// @f4 0x140de93f0
namespace f4m_140de93f0 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGrandTheftHorse_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de93f0

// @f4 0x140de9420
namespace f4m_140de9420 {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMurderCrime_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9420

// @f4 0x140de9450
namespace f4m_140de9450 {
struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void FUN_141b111f0(EntryArray* array);

void FUN_140de9450(EntryArray* array, bool releaseStorage)
{
    if (array->entries)
    {
        if (releaseStorage)
            FUN_141b111f0(array);
        array->count = 0;
    }
}
}   // namespace f4m_140de9450

// @f4 0x140de9480
namespace f4m_140de9480 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de9480

// @f4 0x140de94b0
namespace f4m_140de94b0 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140de94b0

// @f4 0x140de94e0
namespace f4m_140de94e0 {
// FUN_140de94e0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140de94e0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140de94e0 {
    void FUN_140de94e0(bool a_freeMemory);

    SmallArrayAllocator_140de94e0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140de94e0::FUN_140de94e0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140de94e0

// @f4 0x140de9520
namespace f4m_140de9520 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140de9520(bool enable);
};

void NiCamera::FUN_140de9520(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140de9520

// @f4 0x140de9550
namespace f4m_140de9550 {
// A reference-counted object: vtable at +0x00, count at +0x08.
// src: reasoned name
struct RefObject {
    virtual void Delete(int freeMemory);
    long refCount;   // +0x08
};

// One 0x10-byte slot in the tracked array; the object is at +0x08.
// src: reasoned name
struct Slot {
    uint64_t  pad000;
    RefObject* object;   // +0x08
};

// The owner holding the tracked array at +0x08 and its count at +0x18.
// src: reasoned name
struct Owner {
    uint64_t pad000;
    Slot*    slots;     // +0x08
    uint64_t pad010;
    uint32_t count;     // +0x18
};

extern "C" void FUN_141b114b0(Owner* self);

// Releases every tracked object and optionally frees the array.
// src: reasoned name
void FUN_140de9550(Owner* self, bool a2)
{
    if (self->slots != NULL)
    {
        uint32_t count = self->count;
        Slot* slots = self->slots;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject* object = slots[i].object;
            if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }

        if (a2)
            FUN_141b114b0(self);

        self->count = 0;
    }
}
}   // namespace f4m_140de9550

// @f4 0x140de95d0
namespace f4m_140de95d0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void FUN_14249c4f0(BSPathingSolution*) throw();

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* pad00;
    void* data;         // 0x08
    uint64_t pad10;     // 0x10
};

struct PathSolutionPtr_140de95d0 {
    BSPathingSolution* ptr;
    ~PathSolutionPtr_140de95d0() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
};

struct SolutionTuple_140de95d0 {
    BSPathingSolution* key;
    PathSolutionPtr_140de95d0 value;
};

template <class T, class Allocator>
struct BSTArrayBody_140de95d0 : public Allocator {
    uint32_t size;      // 0x18
    void FUN_140de95d0(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140de95d0
template <class T, class Allocator>
void BSTArrayBody_140de95d0<T, Allocator>::FUN_140de95d0(bool abFreeMemory)
{
    if (this->data)
    {
        uint32_t count = size;
        if (count)
        {
            T* items = (T*)this->data;
            for (uint32_t i = 0; i < count; i++)
                items[i].~T();
        }
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}

template struct BSTArrayBody_140de95d0<SolutionTuple_140de95d0, BSScrapArrayAllocator>;
}   // namespace f4m_140de95d0

// @f4 0x140de9690
namespace f4m_140de9690 {
// One 16-byte slot of the list; the live object is its second word.
// src: reasoned name
struct ListEntry {
    uint64_t unused00; // +0x00
    void* object;      // +0x08
};

// A growable list of objects that owns its heap block.  src: reasoned name
struct ObjectList {
    void* heap;        // +0x00
    ListEntry* data;   // +0x08
    uint32_t capacity; // +0x10
    uint8_t pad14[4];
    uint32_t count;    // +0x18

    void Clear(bool freeMemory);
};

// The object's fourth vtable slot reports whether it is still wanted; the first
// is its deleting destructor.  src: reasoned name
typedef int (*IsWantedFn)(void* object);
typedef void (*DeleteObjectFn)(void* object, int flags);

// Releases the list's heap block.  src: reasoned name
extern "C" void FUN_141b114b0(void* list);

// Deletes every object the list still holds, then optionally releases the
// storage and resets the count.  src: reasoned name
void ObjectList::Clear(bool freeMemory)
{
    ListEntry* entries = data;
    if (entries == NULL)
        return;

    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i) {
        void* object = entries[i].object;
        if (object != NULL && !((IsWantedFn)(*(void***)object)[3])(object)) {
            void** vtable = *(void***)object;
            ((DeleteObjectFn)vtable[0])(object, 1);
        }
    }

    if (freeMemory)
        FUN_141b114b0(this);

    count = 0;
}
}   // namespace f4m_140de9690

// @f4 0x140de9730
namespace f4m_140de9730 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);

void FUN_140de9730(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            FUN_141b11be0(object);
        }
        object->value = 0;
    }
}
}   // namespace f4m_140de9730

// @f4 0x140de9770
namespace f4m_140de9770 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140de9770(bool enable);
};

void NiCamera::FUN_140de9770(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140de9770

// @f4 0x140de97a0
namespace f4m_140de97a0 {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    ~NiObjectPointer() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct PointerEntry {
    uint64_t key;
    NiObjectPointer object;
};

struct PointerEntryArray;
void FUN_141b114b0(PointerEntryArray* array);

struct PointerEntryArray {
    void FUN_140de97a0(bool freeMemory);

    uint64_t unk00;
    PointerEntry* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every entry, optionally frees the storage, and empties the array.
void PointerEntryArray::FUN_140de97a0(bool freeMemory) {
    PointerEntry* entry = data;
    if (entry) {
        uint32_t count = size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~PointerEntry();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            FUN_141b114b0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140de97a0

// @f4 0x140de9820
namespace f4m_140de9820 {
// The reference type released through vtable slot 1.  src: reasoned name
class RefTypeA {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_count;  // +0x08
};

// The reference type deleted through vtable slot 0 with a flag.  src: reasoned name
class RefTypeB {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long m_count;  // +0x08
};

// One entry of the managed array.  src: reasoned name
struct ManagedElement {
    RefTypeB* m_pB;   // +0x00
    uint8_t m_pad08[0x10];
    RefTypeA* m_pA;   // +0x18
};

// The managed array: the block at +0x08 and the element count at +0x18.
// src: reasoned name
struct ManagedArray {
    uint8_t m_pad00[8];
    void* m_pData;      // +0x08
    uint8_t m_pad10[8];
    uint32_t m_uiCount; // +0x18
};

// Releases the block that holds the array's elements.  src: reasoned name
extern "C" void FUN_141b114b0(void* array);

// Releases one reference-counted object through slot 1.  src: reasoned name
static __forceinline void ReleaseRefA(RefTypeA* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->m_count);
        if (remaining == 0)
            ref->Release();
    }
}

// Releases one reference-counted object through slot 0 with the deleting flag.
// src: reasoned name
static __forceinline void ReleaseRefB(RefTypeB* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->m_count);
        if (remaining == 0)
            ref->DeleteThis(1);
    }
}

// Drops every element's references, optionally releases the block and clears
// the element count.  src: reasoned name
void ClearArray(ManagedArray* self, bool releaseBlock)
{
    void* data = self->m_pData;
    if (data == NULL)
        return;

    uint32_t count = self->m_uiCount;
    if (count != 0) {
        size_t remaining = count;
        ManagedElement* element = (ManagedElement*)((char*)data + 8);
        do {
            ReleaseRefA(element->m_pA);
            ReleaseRefB(element->m_pB);
            element = (ManagedElement*)((char*)element + 0x28);
        } while (--remaining);
    }

    if (releaseBlock)
        FUN_141b114b0(self);

    self->m_uiCount = 0;
}
}   // namespace f4m_140de9820

// @f4 0x140de98b0
namespace f4m_140de98b0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140de98b0(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140de98b0

// @f4 0x140de9a00
namespace f4m_140de9a00 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_140de9a00 {
    void* str;
    uint64_t unk08;

    ~Item_140de9a00() {
        FUN_141b41e60(this);
    }
};

struct Page_140de9a00 {
    Item_140de9a00 items[32];
    Page_140de9a00* next;
};

struct ChunkQueue_140de9a00 {
    uint64_t unk00;
    Page_140de9a00* head;
    Page_140de9a00** tailNext;
    Page_140de9a00* tail;
    Page_140de9a00* freeList;
    Item_140de9a00* headPtr;
    Item_140de9a00* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de9a00* cur, Page_140de9a00* next, bool freePages) {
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

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140de9a00::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140de9a00();
        Page_140de9a00* cur = head;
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
            Page_140de9a00* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140de9a00

// @f4 0x140de9b50
namespace f4m_140de9b50 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefBase_140de9b50 {
    virtual ~RefBase_140de9b50();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_140de9b50 {
    uint8_t pad[0x20];
    RefBase_140de9b50 ref;
};

struct Item_140de9b50 {
    TargetObj_140de9b50* ptr;

    ~Item_140de9b50() {
        TargetObj_140de9b50* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_140de9b50 {
    Item_140de9b50 items[32];
    Page_140de9b50* next;
};

struct ChunkQueue_140de9b50 {
    uint64_t unk00;
    Page_140de9b50* head;
    Page_140de9b50** tailNext;
    Page_140de9b50* tail;
    Page_140de9b50* freeList;
    Item_140de9b50* headPtr;
    Item_140de9b50* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de9b50* cur, Page_140de9b50* next, bool freePages) {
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

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140de9b50::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140de9b50();
        Page_140de9b50* cur = head;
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
            Page_140de9b50* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140de9b50

// @f4 0x140de9cc0
namespace f4m_140de9cc0 {
extern "C" void FUN_141b14580(void* alloc, void* page);

struct Page_140de9cc0 {
    uint32_t items[32];
    Page_140de9cc0* next;
};

struct ChunkQueue_140de9cc0 {
    void* alloc;
    Page_140de9cc0* head;
    Page_140de9cc0** tailNext;
    Page_140de9cc0* tail;
    Page_140de9cc0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140de9cc0* cur, Page_140de9cc0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b14580(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint32 entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140de9cc0::Clear(bool freePages) {
    while (count != 0) {
        Page_140de9cc0* cur = head;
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
            Page_140de9cc0* next = freeList->next;
            FUN_141b14580(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140de9cc0

// @f4 0x140de9e20
namespace f4m_140de9e20 {
void FUN_140e785f0(void*, uint8_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140de9e20(void* p0)
{
    uint8_t l38;
    l38 = 0x0;
    FUN_140e785f0(p0, &l38);
}
}   // namespace f4m_140de9e20

// @f4 0x140de9f40
namespace f4m_140de9f40 {
// FUN_140de9f40: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140de9f40(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140de9f40(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140de9f40

// @f4 0x140de9fd0
namespace f4m_140de9fd0 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void FUN_140df25e0(Object* object, bool flag);

void FUN_140de9fd0(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        FUN_140df25e0(object, flag);
    --object->count;
}
}   // namespace f4m_140de9fd0
