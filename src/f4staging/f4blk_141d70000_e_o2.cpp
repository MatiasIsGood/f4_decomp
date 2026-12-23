// src/f4staging/f4blk_141d70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"
#include <stdint.h>
#include <new>

// @f4 0x141d7e000
namespace f4m_141d7e000 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141d7e000(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e000

// @f4 0x141d7e070
namespace f4m_141d7e070 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141d7e070(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e070

// @f4 0x141d7e0e0
namespace f4m_141d7e0e0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141d7e0e0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d7e0e0

// @f4 0x141d7e150
namespace f4m_141d7e150 {
struct FUN_141d7e150_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

struct FUN_141d7e150_Pointer {
    FUN_141d7e150_Object* object;
};

// Assigns a new object to the pointer: atomically drops the low 16-bit count of the previous one, destroying it at zero.
void FUN_141d7e150(FUN_141d7e150_Pointer* pointer, FUN_141d7e150_Object* object)
{
    FUN_141d7e150_Object* previous = pointer->object;
    if (previous && previous != object && *((uint16_t*)&previous->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = previous->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&previous->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            previous->Destroy();
        }
    }
    pointer->object = object;
}
}   // namespace f4m_141d7e150

// @f4 0x141d7e280
namespace f4m_141d7e280 {
struct hknpBodyQualityId {
    unsigned char m_value;
};

class hknpBodyQuality {
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_motionWeldTolerance;
};

class hkString {
public:
    static int memCmp(const void* left, const void* right, int numBytes);
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const unsigned char&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality);

private:
    hkSignal1<hknpBodyQualityId> m_entryModifiedSignal;
    unsigned char m_entryAlignment[8];
    hknpBodyQuality m_entries[32];
};

// src: PC_PDB_2019 0x141d7e280
void hknpBodyQualityLibrary::updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality)
{
    if (hkString::memCmp(&m_entries[id.m_value], &quality, sizeof quality) != 0) {
        const unsigned char index = id.m_value;
        m_entries[index] = quality;
        const hknpBodyQualityId modifiedId = {index};
        m_entryModifiedSignal._fire(modifiedId);
    }
}
}   // namespace f4m_141d7e280

// @f4 0x141d7e8b0
namespace f4m_141d7e8b0 {
uint64_t FUN_142971c20();
class DispatchInterface141d7e8b0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141d7e8b0_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141d7e8b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_142971c20();
    const uint16_t value291 = *reinterpret_cast<const uint16_t*>(arg1 + 0x18);
    *reinterpret_cast<uint16_t*>(arg2 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value291));
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value371 == 0)) {
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value371);
        const uint64_t callResult521 = reinterpret_cast<DispatchInterface141d7e8b0_34*>(value371)->Invoke(arg3);
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
        if (!(value581 == callResult521)) {
            if (!(callResult521 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult521)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x20) = callResult521;
            if (!(value581 == 0)) {
                const uint32_t atomicValue851 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
                if (!(atomicValue851 != 0)) {
                    const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value581);
                    reinterpret_cast<DispatchInterface141d7e8b0_5e*>(value581)->Invoke();
                }
            }
        }
        const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
        *reinterpret_cast<uint32_t*>(arg2 + 0x28) = value971;
    }
}
}   // namespace f4m_141d7e8b0

// @f4 0x141d7e930
namespace f4m_141d7e930 {
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunks are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiOffset; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[8];
    unsigned int m_uiField08;   // +0x08
    char pad0C[0x38C];
    ChunkWriter* m_pWriter;     // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x18];
    unsigned short m_usFlags18;  // +0x18
    char pad1A[0x0E];
    unsigned int m_uiField28;    // +0x28
};

void FUN_142971c30(void* aChunk, ChunkRecord* aRecord);
void FUN_141bb9fe0(ChunkRecord* aRecord);

// Writes the chunk's two blocks into the record's writer.
// src: reasoned name
void FUN_141d7e930(Chunk* aChunk, ChunkRecord* aRecord)
{
    FUN_142971c30(aChunk, aRecord);

    ChunkWriter* writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x18, 2);

    if (aRecord->m_uiField08 < 0x78)
        FUN_141bb9fe0(aRecord);
    aChunk->m_usFlags18 |= 0x80;
    FUN_141bb9fe0(aRecord);

    writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x28, 4);
}
}   // namespace f4m_141d7e930

// @f4 0x141d7e9d0
namespace f4m_141d7e9d0 {
// An object whose flags live at offset 0x108.
struct FlagValue {
    uint64_t reserved[33];   // 0x00 .. 0x107
    volatile uint64_t flags; // 0x108
};

// Reference-counted object: vtable at 0, count at 8.
struct RefObject {
    virtual void First();
    virtual void DeleteThis();
    volatile long refCount;  // 0x08
};

// First argument: owns a flags object at 0x10 and a reference at 0x20.
struct FlagOwner {
    uint64_t reserved0;      // 0x00
    uint64_t reserved1;      // 0x08
    FlagValue* flagValue;    // 0x10
    uint64_t reserved2;      // 0x18
    RefObject* refPtr;       // 0x20
};

// Second argument: has a 32-bit count at offset 8.
struct Counted {
    uint64_t reserved0;      // 0x00
    uint32_t count;          // 0x08
};

void FUN_142971c60(void* obj);
RefObject* FUN_141bba1a0(void* obj);

// Refreshes the owner: updates its flags object (clears bit 4, sets bits 1 and 2), then replaces its held reference
// with the one looked up from the counted object.
void FUN_141d7e9d0(FlagOwner* owner, Counted* counted) {
    FUN_142971c60(owner);

    FlagValue* fv = owner->flagValue;
    if (fv) {
        uint64_t flags = fv->flags;
        fv->flags = (flags & ~0x10ull) | 6ull;
    }

    if (counted->count < 0x78u) {
        FUN_141bba1a0(counted);
    }
    RefObject* newValue = FUN_141bba1a0(counted);

    RefObject* oldValue = owner->refPtr;
    if (oldValue != newValue) {
        if (newValue) {
            _InterlockedIncrement(&newValue->refCount);
        }
        owner->refPtr = newValue;
        if (oldValue) {
            long remaining = _InterlockedDecrement(&oldValue->refCount);
            if (remaining == 0) {
                oldValue->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_141d7e9d0

// @f4 0x141d7ea60
namespace f4m_141d7ea60 {
struct Event;
struct EventTarget;

struct EventDispatch {
    void (*otherMethods[29])();
    void (*onEvent)(EventTarget*, const Event*);
};

struct EventTarget {
    const EventDispatch* dispatch;
};

struct EventForwarder {
    const void* dispatch;
    void* context;
    EventTarget* primaryTarget;
    void* handlerState;
    EventTarget* secondaryTarget;

    bool FUN_142971ca0(const Event*);
    void FUN_141d7ea60(const Event*);
};

void EventForwarder::FUN_141d7ea60(const Event* event)
{
    if (FUN_142971ca0(event)) {
        EventTarget* target = secondaryTarget;
        if (target) {
            target->dispatch->onEvent(target, event);
        }
    }
}
}   // namespace f4m_141d7ea60

// @f4 0x141d7eaa0
namespace f4m_141d7eaa0 {
uint64_t FUN_142971cf0();
class DispatchInterface141d7eaa0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141d7eaa0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141d7eaa0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141d7eaa0(uint64_t arg1, uint64_t arg2)
{
    FUN_142971cf0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141d7eaa0_31*>(value2)->Invoke(arg1 + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface141d7eaa0_42*>(arg2)->Invoke(value7);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141d7eaa0_5c*>(value9)->Invoke(arg1 + 0x28, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141d7eaa0

// @f4 0x141d7eb20
namespace f4m_141d7eb20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* pool, int* initState) throw();
void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObjectBase() : flags(0) {}
    virtual ~bhkNPCollisionObjectBase() {}

    uint8_t unknown08[0x10];
    uint16_t flags;
};

// Reference-counted pointer to the physics system the body lives in.
struct bhkPhysicsSystemPtr {
    bhkPhysicsSystemPtr() : system(0) {}
    void* system;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject() : bodyId(0xffffffff) {}
    virtual ~bhkNPCollisionObject() {}

    bhkPhysicsSystemPtr physicsSystem;
    uint32_t bodyId;
};

void FUN_142971eb0(bhkNPCollisionObject* object) throw();

// Switches the per-thread memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI bhkNPCollisionObject (NiRTTI CreateObject: allocates and default-constructs one under memory context 0x41)
bhkNPCollisionObject* bhkNPCollisionObject_CreateObject()
{
    ScopedMemoryContext context(0x41);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    if (memory) {
        FUN_142971eb0(static_cast<bhkNPCollisionObject*>(memory));
        return new (memory) bhkNPCollisionObject;
    }
    return 0;
}
}   // namespace f4m_141d7eb20

// @f4 0x141d7ef70
namespace f4m_141d7ef70 {
struct ForceNoSyncArgs_141d7ef70
{
    float unk00;
    void* unk08;
    void* unk10;
    unsigned int unk18;
};

class bhkNPCollisionObject
{
public:
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148(ForceNoSyncArgs_141d7ef70* args);

    void ForceNoSync();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned short flags;
};

// src: PC_PDB_2019 0x141d7ef70
void bhkNPCollisionObject::ForceNoSync()
{
    flags |= 0xc0;
    ForceNoSyncArgs_141d7ef70 args = { 0.0f, 0, 0, 0 };
    unk148(&args);
    flags &= 0xffbf;
    bool synced = (flags >> 11) & 1;
    unsigned short* p = &flags;
    if (synced)
        *p |= 0x80;
    else
        *p &= 0xff7f;
}
}   // namespace f4m_141d7ef70

// @f4 0x141d7eff0
namespace f4m_141d7eff0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned short m18; // +0x18
    uint8_t pad1a[0x6];
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern unsigned char DAT_142e3dfd8[];
void FUN_142971eb0(void*, int, void*);

void* FUN_141d7eff0(Object* apArg1, int apArg2, Object2* apArg3)
{
    FUN_142971eb0(apArg1, apArg2, apArg3);
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142e3dfd8;
    (&apArg1->m20)[0] = apArg3;
    if (apArg3 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m8);
    }
    (&apArg1->m28)[0] = apArg2;
    apArg1->m18 &= 0xffbf;
    apArg1->m18 |= 0x80;
    return apArg1;
}
}   // namespace f4m_141d7eff0
