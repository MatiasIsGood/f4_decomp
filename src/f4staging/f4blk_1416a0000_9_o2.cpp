// src/f4staging/f4blk_1416a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a9680
namespace f4m_1416a9680 {
uint32_t FUN_1416a9680(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 40ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 32) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_1416a9680

// @f4 0x1416a9a50
namespace f4m_1416a9a50 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // thread-local load marker

extern "C" void FUN_1400244d0(BSSpinLock* apLock, const void* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" bool FUN_1416216e0(void* apGraph, const void* apEvent, void* apUnused); // BShkbAnimationGraph::ReceiveRequestImpl  // src: PDB 1.10.155

struct SendEventData {
    uint8_t pad0[0x18];
    void* spAnimGraph;
};

struct SendEventFunctor {
    SendEventData* arSendEvent;
    bool* bSent;
};

struct GraphArray {
    uint32_t flags;      // 0x00
    uint32_t pad;        // 0x04
    union {
        void** pExternal;   // 0x08
        void* internal[1];  // 0x08
    } buffer;
    uint32_t size;       // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
    BSSpinLock slDependentManagerLock; // 0xd0
    uint32_t uiActiveGraph;            // 0xd8
};

// Saves the thread-local marker on entry.
struct MarkerGuard {
    int saved;
    MarkerGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// Visits the active graph under the manager's update lock.
// BSAnimationGraphManager::VisitActiveGraph<SendEventForLoadedIdles lambda>  // src: PDB 1.10.155
void FUN_1416a9a50(BSAnimationGraphManager* apManager, const SendEventFunctor* apFunctor)
{
    MarkerGuard guard;
    LockHolder holder(apManager);
    FUN_1400244d0(holder.lock, nullptr);

    uint32_t uiActiveGraph = apManager->uiActiveGraph;
    if (uiActiveGraph < apManager->spGraphA.size)
    {
        void** graphs = (apManager->spGraphA.flags & 0x80000000u)
            ? (void**)((uint8_t*)apManager + 0x48)
            : apManager->spGraphA.buffer.pExternal;
        void* pGraph = apFunctor->arSendEvent->spAnimGraph;
        if (graphs[uiActiveGraph] == pGraph)
            *apFunctor->bSent = FUN_1416216e0(pGraph, apFunctor->arSendEvent, nullptr);
    }

    if (holder.lock != nullptr)
    {
        unsigned int uiLockCount = holder.lock->lockCount;
        unsigned int uiDecremented = uiLockCount - 1;
        if (uiDecremented == 0)
        {
            holder.lock->owningThread = uiDecremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, uiDecremented, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_1416a9a50

// @f4 0x1416a9b20
namespace f4m_1416a9b20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1416a9b20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1416a9b20

// @f4 0x1416a9b40
namespace f4m_1416a9b40 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416a9b40: construct the array allocator and base, then return it.
void* FUN_1416a9b40(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416a9b40

// @f4 0x1416a9d00
namespace f4m_1416a9d00 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

class BSAnimationDBData;
namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Data, class Args> class Entry;

template <class EntryType, class DB>
class RHandleType
{
public:
    RHandleType(const RHandleType& source) : entry(source.release()) {}
    ~RHandleType();

private:
    EntryType* release() const
    {
        EntryType* ownedEntry = entry;
        entry = nullptr;
        return ownedEntry;
    }

    mutable EntryType* entry;
};
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;
typedef BSResource::RHandleType<IdleEntry, IdleDB> IdleHandle;

class LoadedIdleAnimData
{
public:
    LoadedIdleAnimData(const BSFixedString&, const IdleHandle&, unsigned __int64);
    ~LoadedIdleAnimData();

private:
    BSFixedString animationName;
    IdleHandle resource;
    hkRefPtr<hkReferencedObject> animation;
    unsigned __int64 animationIndex;
    unsigned __int64 animationID;
};

// src: PDB 1.10.155
LoadedIdleAnimData::LoadedIdleAnimData(const BSFixedString& name, const IdleHandle& handle, unsigned __int64 id)
    : animationName(name), resource(handle), animation(), animationIndex(0xffffffffU), animationID(id)
{}
}   // namespace f4m_1416a9d00

// @f4 0x1416a9d50
namespace f4m_1416a9d50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1416a9d50: construct the array allocator and base, then return it.
void* FUN_1416a9d50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416a9d50

// @f4 0x1416a9d70
namespace f4m_1416a9d70 {
struct FixedString
{
    const char* text;

    FixedString();
};

void FUN_141b41ca0(FixedString* string);
void FUN_141b41ed0(FixedString* destination, const FixedString* source);

inline FixedString::FixedString()
{
    FUN_141b41ca0(this);
}

struct ResourceNames
{
    FixedString name;
    FixedString path;
};

struct OwnedResource;
struct ResourceOwner
{
    OwnedResource* resource;

    ResourceOwner() : resource(0) {}
};

void FUN_1416aa2b0(ResourceOwner* destination, ResourceOwner* source);

struct SharedResource;
struct SharedResourceDispatch
{
    void (*destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceDispatch* dispatch;
    volatile long references;
};

struct SharedResourcePtr
{
    SharedResource* resource;

    SharedResourcePtr() : resource(0) {}

    void Assign(SharedResource* replacement)
    {
        SharedResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct ResourceBinding
{
    ResourceNames names;
    ResourceOwner owner;
    SharedResourcePtr resource;
    SharedResourcePtr dependency;

    ResourceBinding() {}

    ResourceBinding* FUN_1416a9d70(ResourceBinding&& source);
};

ResourceBinding* ResourceBinding::FUN_1416a9d70(ResourceBinding&& source)
{
    this->ResourceBinding::ResourceBinding();
    FUN_141b41ed0(&names.name, &source.names.name);
    FUN_141b41ed0(&names.path, &source.names.path);
    FUN_1416aa2b0(&owner, &source.owner);
    resource.Assign(source.resource.resource);
    dependency.Assign(source.dependency.resource);
    return this;
}
}   // namespace f4m_1416a9d70

// @f4 0x1416a9e50
namespace f4m_1416a9e50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    Object6* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void FUN_141b41d70(void*, void*);

void* FUN_1416a9e50(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, Object3* apArg5, Object5* apArg6)
{
    FUN_141b41d70(apArg1, apArg2);
    FUN_141b41d70(&apArg1->m8, apArg3);
    void* value = apArg4->m0;
    apArg4->m0 = 0;
    apArg1->m10 = value;
    apArg1->m18 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m20 = apArg6->m0;
    if (apArg6->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg6->m0->m8);
    }
    return apArg1;
}
}   // namespace f4m_1416a9e50

// @f4 0x1416a9ed0
namespace f4m_1416a9ed0 {
extern void FUN_1416aa090(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1416a9ed0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1416aa090(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1416a9ed0

// @f4 0x1416a9f40
namespace f4m_1416a9f40 {
extern void FUN_1416aa1b0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1416a9f40(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1416aa1b0(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1416a9f40
