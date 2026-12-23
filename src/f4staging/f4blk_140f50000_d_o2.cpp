// src/f4staging/f4blk_140f50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "intrin.h"

// @f4 0x140f5d120
namespace f4m_140f5d120 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5d120(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5d120

// @f4 0x140f5d170
namespace f4m_140f5d170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5d170(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f5d170

// @f4 0x140f5d1d0
namespace f4m_140f5d1d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f5d1d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f5d1d0

// @f4 0x140f5d200
namespace f4m_140f5d200 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f5d200(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f5d200

// @f4 0x140f5d560
namespace f4m_140f5d560 {
// The refcounted object stored in the array.  src: reasoned name
class RefObject
{
public:
    virtual void Slot0();                          // 0x00
    virtual void Slot1();                          // 0x08
    virtual void Slot2();                          // 0x10
    virtual void Slot3();                          // 0x18
    virtual void OnRemoved(void* pOwner);          // 0x20
};

// The pointer array (BSTArray layout).  src: reasoned name
struct RefArray
{
    RefObject** m_ppData;  // 0x00
    uint32_t m_uiCapacity; // 0x08
    uint32_t m_auUnk00C;   // 0x0c
    uint32_t m_uiSize;     // 0x10
};

// The owner of the array and its lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x30];
    RefArray m_kArray;     // 0x30
    uint8_t m_auUnk048[0x08];
    BSSpinLock m_kLock;    // 0x50
};

extern "C" void FUN_1400244d0(BSSpinLock* pLock, uint32_t uiFlags);
extern "C" void FUN_140f5f350(RefArray* pArray, uint32_t uiIndex, uint32_t uiCount);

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

struct LockRef
{
    BSSpinLock* m_pLock;
};

void FUN_140f5d560(Owner* pOwner, RefObject* pObject)
{
    {
        LockRef kLock = { &pOwner->m_kLock };
        FUN_1400244d0(kLock.m_pLock, 0);
        RefArray* pArray = &pOwner->m_kArray;
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < pArray->m_uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pArray->m_ppData[i] == pObject)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            pObject->OnRemoved(pOwner);
            FUN_140f5f350(pArray, uiIndex, 1);
        }
        if (kLock.m_pLock != NULL)
            Unlock(kLock.m_pLock);
    }
}
}   // namespace f4m_140f5d560

// @f4 0x140f5d770
namespace f4m_140f5d770 {
extern float DAT_145ac7a08;

struct Timestamp
{
    float seconds;
};

struct TimedTarget
{
    uint8_t unk00[0x48];
    Timestamp expiry;
};

struct TimedOwner
{
    uint8_t unk00[0x28];
    TimedTarget* target;

    bool FUN_140f5d770();
};

bool TimedOwner::FUN_140f5d770()
{
    if (target)
    {
        Timestamp t = target->expiry;
        if (!(DAT_145ac7a08 - t.seconds > 0.0f))
            return false;
    }
    return true;
}
}   // namespace f4m_140f5d770

// @f4 0x140f5d7b0
namespace f4m_140f5d7b0 {
extern "C" void FUN_140f5e030(void* self);
extern "C" float DAT_142c4b1f4;

struct RefCounted_140f5d7b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_140f5d7b0 {
    uint8_t unk00[0x28];
    RefCounted_140f5d7b0* ptr28;
    uint8_t unk30[0x10];
    uint32_t field40;
    uint8_t unk44[8];
    uint32_t field4c;
};

extern "C" void FUN_140f5d7b0(Cls_140f5d7b0* self, RefCounted_140f5d7b0* ptr)
{
    RefCounted_140f5d7b0* old = self->ptr28;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        self->ptr28 = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                reinterpret_cast<void(*)(RefCounted_140f5d7b0*)>(old->vtable[1])(old);
            }
        }
    }
    float f = DAT_142c4b1f4;
    self->field4c = *reinterpret_cast<uint32_t*>(&f);
    if (self->field40 != 0) {
        FUN_140f5e030(self);
    }
}
}   // namespace f4m_140f5d7b0

// @f4 0x140f5d820
namespace f4m_140f5d820 {
// An intrusively reference-counted object: the vtable sits at offset zero and
// the reference count follows it. Releasing the last reference disposes it.
struct RefCountedObject {
    virtual void Unk0() = 0;
    virtual void Dispose() = 0;

    volatile long refCount;
};

// Owner of a counted pointer. The pointer lives at 0x28; 0x40 gates a refresh.
struct CountedPointerOwner {
    char pad00[0x28];
    RefCountedObject* pointer;
    char pad30[0x40 - 0x28 - sizeof(RefCountedObject*)];
    int refresh;
    char pad44[0x48 - 0x40 - sizeof(int)];
};

void FUN_140f5e030(CountedPointerOwner* owner);

// Replaces the owned reference, disposing the old object when its last
// reference goes away, and refreshes the owner when requested.
void FUN_140f5d820(CountedPointerOwner* owner, RefCountedObject* newValue)
{
    RefCountedObject* oldValue = owner->pointer;
    if (oldValue != newValue) {
        if (newValue) {
            _InterlockedIncrement(&newValue->refCount);
        }
        owner->pointer = newValue;
        if (oldValue) {
            if (_InterlockedDecrement(&oldValue->refCount) == 0) {
                oldValue->Dispose();
            }
        }
    }
    if (owner->refresh) {
        FUN_140f5e030(owner);
    }
}
}   // namespace f4m_140f5d820

// @f4 0x140f5d870
namespace f4m_140f5d870 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject_140882d70 {
public:
    virtual ~CountedObject_140882d70();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x28.
struct HolderAt18_140882d70 {
    char unk00[0x28];
    CountedObject_140882d70* object;  // 28
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x28 and releases it.
void FUN_140f5d870(HolderAt18_140882d70* holder)
{
    CountedObject_140882d70* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140f5d870

// @f4 0x140f5d9e0
namespace f4m_140f5d9e0 {
struct MemoryManager;
struct SaveStream;
// Small state block restored by FUN_140e8f200.
struct LoadedState
{
    uint8_t data[4];
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void FUN_14001de60(SaveStream* stream, uint32_t* formID);
void FUN_140d06e20(SaveStream* stream, void* data, uint32_t size, uint32_t elementSize);
void FUN_140e8f200(LoadedState* state, SaveStream* stream);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Reference-counted engine object (NiRefObject: count at 0x08, slot 1 deletes it).
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 0x08
};

// Optional sub-record (0x58 bytes, game heap).
struct SubRecord : NiRefObject
{
    uint8_t pad10[0x58 - 0x10];
};

SubRecord* FUN_140f61e20(SubRecord* memory);
void FUN_140f62420(SubRecord* record, SaveStream* stream);

// Counted pointer (NiPointer).
template <class T>
struct NiPointer
{
    T* object;

    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && !_InterlockedDecrement(&oldObject->refCount))
                oldObject->DeleteThis();
        }
        return *this;
    }
};

// A record restored from a save game.
struct SavedRecord
{
    uint8_t pad00[0x10];
    uint32_t firstID;              // 0x10
    uint32_t secondID;             // 0x14
    uint8_t pad18[0x28 - 0x18];
    NiPointer<SubRecord> sub;      // 0x28
    uint8_t pad30[0x48 - 0x30];
    uint32_t value;                // 0x48
    LoadedState state;             // 0x4c

    void FUN_140f5d9e0(SaveStream* stream);
};

// Loads the record's ids, value and state, then the optional sub-record.
void SavedRecord::FUN_140f5d9e0(SaveStream* stream)
{
    FUN_14001de60(stream, &firstID);
    FUN_14001de60(stream, &secondID);
    FUN_140d06e20(stream, &value, 4, 4);
    FUN_140e8f200(&state, stream);
    bool hasSub = false;
    FUN_140d06e20(stream, &hasSub, 1, 1);
    if (hasSub)
    {
        SubRecord* memory = (SubRecord*)GameHeapAllocate(sizeof(SubRecord));
        sub = memory ? FUN_140f61e20(memory) : 0;
        FUN_140f62420(sub.object, stream);
    }
}
}   // namespace f4m_140f5d9e0

// @f4 0x140f5de00
namespace f4m_140f5de00 {
struct Arg {
    void* p;
};

extern void* DAT_145ad4930;

bool FUN_140f60810(void*, Arg, uint32_t);

bool FUN_140f5de00(Arg a, uint32_t b)
{
    return FUN_140f60810(DAT_145ad4930, a, b);
}
}   // namespace f4m_140f5de00
