// src/f4staging/f4blk_1416a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1416aa020
namespace f4m_1416aa020 {
class hkClass;

class hkReferencedObject1416aa020 {
public:
    virtual ~hkReferencedObject1416aa020();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416aa020 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416aa020 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416aa020(hkReferencedObject1416aa020*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416aa020* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416aa020

// @f4 0x1416aa140
namespace f4m_1416aa140 {
extern void FUN_1416aa1b0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1416aa140(BSTArrayHeapAllocator* self)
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
}   // namespace f4m_1416aa140

// @f4 0x1416aa1b0
namespace f4m_1416aa1b0 {
struct RefCounted
{
    virtual void Delete(uint32_t flags);
    long count;
};

struct FixedString
{
    const char* text;
};

struct Resource;

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct DeferredRelease
{
    char state[0x22700];
    DeferredQueue queues[32];
    volatile uint32_t currentQueue;
};

extern DeferredRelease* DAT_1438ccfd0;
bool FUN_141b6e100(Resource* resource);
void FUN_140005280(DeferredQueue* queue, Resource* resource);
void FUN_141b41e60(FixedString* string);

struct ResourceBinding
{
    FixedString name;
    FixedString path;
    Resource* resource;
    RefCounted* source;
    RefCounted* target;

    void FUN_1416aa1b0();
};

inline void Release(RefCounted* object)
{
    if (object && !_InterlockedDecrement(&object->count))
        object->Delete(1);
}

void ResourceBinding::FUN_1416aa1b0()
{
    Release(target);
    Release(source);

    Resource* pending = resource;
    if (pending)
    {
        DeferredRelease* release = DAT_1438ccfd0;
        if (FUN_141b6e100(pending))
        {
            uint32_t previous = release->currentQueue + 31;
            previous &= 31;
            FUN_140005280(&release->queues[previous], pending);
        }
    }

    FUN_141b41e60(&path);
    return FUN_141b41e60(&name);
}
}   // namespace f4m_1416aa1b0

// @f4 0x1416aa260
namespace f4m_1416aa260 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1416aa260(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416aa260

// @f4 0x1416aa2b0
namespace f4m_1416aa2b0 {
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

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class TArgs>
class Entry : public EntryBase
{
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits
{
public:
    struct CArgs;
};

template <class TEntry>
struct EntryQueue
{
    uint64_t aPad00[3];
    void Push(TEntry* apEntry);
};

typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

template <>
class EntryDB<BShkbHkxDB::DBTraits>
{
public:
    uint8_t aPad00[0x22700];
    EntryQueue<AnimEntry> aQueues[32];
    uint32_t uiCurQueue;
};

template <class TEntry, class TDB>
class RHandleType
{
public:
    mutable TEntry* pEntry;

    RHandleType& operator=(const RHandleType& arRhs);
};

}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

// src: PC_PDB_2019 0x1416aa2b0
template <>
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(
    const BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >& arRhs)
{
    AnimEntry* pNew = arRhs.pEntry;
    AnimEntry* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs.pEntry = nullptr;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB<BShkbHkxDB::DBTraits>* pDB = DAT_1438ccfd0;
            if (EntryDBBaseUtil::ReleaseEntryAction(pOld))
            {
                uint32_t uiIdx = pDB->uiCurQueue + 31u;
                const uint32_t* pIdx = &uiIdx;
                pDB->aQueues[*pIdx & 31u].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace f4m_1416aa2b0

// @f4 0x1416aa340
namespace f4m_1416aa340 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416aa340(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416aa340

// @f4 0x1416aa3d0
namespace f4m_1416aa3d0 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_1416aa3d0 {
    RefCountedObject* object;
};

void FUN_1416aa3d0(RefPtr_1416aa3d0* self, RefPtr_1416aa3d0* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_1416aa3d0

// @f4 0x1416aa470
namespace f4m_1416aa470 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1416aa470(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416aa470

// @f4 0x1416aa5e0
namespace f4m_1416aa5e0 {
class AnimationFileManagerSingleton;
extern AnimationFileManagerSingleton* DAT_1459db6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton() throw() {}
};

class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    ~AnimationFileManagerSingleton() throw()
    {
        DAT_1459db6a8 = 0;
    }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* FUN_1416aa5e0(uint32_t flags);
};

void* AnimationFileManagerSingleton::FUN_1416aa5e0(uint32_t flags)
{
    this->AnimationFileManagerSingleton::~AnimationFileManagerSingleton();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_1416aa5e0

// @f4 0x1416aa640
namespace f4m_1416aa640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationClipLoaderSingleton, vtable slot 0 is its scalar deleting destructor)
class IAnimationClipLoaderSingleton
{
public:
	virtual ~IAnimationClipLoaderSingleton() {}

	void* FUN_1416aa640(unsigned int flags);
};

void* IAnimationClipLoaderSingleton::FUN_1416aa640(unsigned int flags)
{
	this->IAnimationClipLoaderSingleton::~IAnimationClipLoaderSingleton();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416aa640

// @f4 0x1416aa690
namespace f4m_1416aa690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416aa090(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416aa690(void* apArg1, int apArg2)
{
    FUN_1416aa090(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416aa690

// @f4 0x1416aa6f0
namespace f4m_1416aa6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1416aa1b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1416aa6f0(void* apArg1, int apArg2)
{
    FUN_1416aa1b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1416aa6f0

// @f4 0x1416aa750
namespace f4m_1416aa750 {
extern void FUN_1416a9390(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize28(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x28);
    if (index != UINT32_MAX) {
        FUN_1416a9390(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1416aa750

// @f4 0x1416aa910
namespace f4m_1416aa910 {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace f4m_1416aa910

// @f4 0x1416aa950
namespace f4m_1416aa950 {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadingIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace f4m_1416aa950

// @f4 0x1416aa990
namespace f4m_1416aa990 {
extern "C" void FUN_1416aa090(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1416aa990(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1416aa090(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1416aa990

// @f4 0x1416aaa00
namespace f4m_1416aaa00 {
extern "C" void FUN_1416aa1b0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1416aaa00(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1416aa1b0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1416aaa00

// @f4 0x1416aaa70
namespace f4m_1416aaa70 {
void FUN_1416aa1b0(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1416aaa70(int64_t *argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *argument1;

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);

      do {

        FUN_1416aa1b0((uint64_t)(value1));

        value1 = value1 + 0x28;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    FUN_141b111f0((uint64_t)(argument1));

    *(uint32_t *)(argument1 + 2) = 0;

  }

  return;

}
}   // namespace f4m_1416aaa70

// @f4 0x1416aaae0
namespace f4m_1416aaae0 {
struct LoadingIdleAnimData;
extern void FUN_1416aa090(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { FUN_1416aa090(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aaae0
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace f4m_1416aaae0

// @f4 0x1416aab20
namespace f4m_1416aab20 {
struct LoadingIdleAnimData;
extern void FUN_1416aa1b0(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { FUN_1416aa1b0(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void FUN_1416aab20(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aab20
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::FUN_1416aab20(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace f4m_1416aab20

// @f4 0x1416aabc0
namespace f4m_1416aabc0 {
// src: PC_PDB_2019 0x1416aabc0
// LoadingHandleQueue::IsLoading: reports whether a load for this animation file and graph manager is queued.

struct BSAnimationGraphManager;

struct BSTSmartPointerAnimationGraphManager {
    BSAnimationGraphManager* pObject;
};

struct LoadingHandle {
    uint64_t handle;
    BSFixedString animationFilename;
    uint64_t requestData;
    uint64_t reserved;
    BSTSmartPointerAnimationGraphManager spManager;
};

struct LoadingHandleQueue {
    LoadingHandle* pEntries;
    uint32_t capacity;
    uint32_t padding;
    uint32_t count;

    bool FUN_1416aabc0(const BSFixedString& arAnimationFilename,
                       const BSTSmartPointerAnimationGraphManager& aspManager) const;
};

bool LoadingHandleQueue::FUN_1416aabc0(const BSFixedString& arAnimationFilename,
                                       const BSTSmartPointerAnimationGraphManager& aspManager) const
{
    bool found = false;
    for (uint32_t index = 0; !found && index < count; ++index) {
        const LoadingHandle& entry = pEntries[index];
        found = entry.spManager.pObject == aspManager.pObject &&
                entry.animationFilename.pData == arAnimationFilename.pData;
    }
    return found;
}
}   // namespace f4m_1416aabc0

// @f4 0x1416aac10
namespace f4m_1416aac10 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationFileManagerSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDM::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac10

// @f4 0x1416aac40
namespace f4m_1416aac40 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>
struct AnimationFileManagerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDMBase::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac40

// @f4 0x1416aac70
namespace f4m_1416aac70 {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace f4m_1416aac70

// @f4 0x1416aaca0
namespace f4m_1416aaca0 {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadingIdleAnimDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace f4m_1416aaca0

// @f4 0x1416aacd0
namespace f4m_1416aacd0 {
struct Elem_1416aacd0
{
    char pad00[0x20];
    uint64_t key;               // 0x20
};

void FUN_1416aa1b0(Elem_1416aacd0* elem) throw();
struct Array_1416aacd0
{
    Elem_1416aacd0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

void FUN_1416aacd0(Array_1416aacd0* array, const uint64_t* key)
{
    uint32_t i = 0;
    while (i < array->base.size)
    {
        Elem_1416aacd0* e = &array->data[i];
        if (e->key == *key)
        {
            if (array->base.size == 1)
            {
                if (array->data)
                {
                    Elem_1416aacd0* p = array->data;
                    for (uint32_t n = array->base.size; n >= 1; --n)
                    {
                        FUN_1416aa1b0(p);
                        ++p;
                    }
                    array->base.size = 0;
                }
            }
            else
            {
                FUN_1416aa1b0(e);
                BSTArrayBase* b = &array->base;
                b->MoveItems(array->data, i, i + 1, b->size - i - 1, sizeof(Elem_1416aacd0));
                --b->size;
            }
        }
        else
        {
            ++i;
        }
    }
}
}   // namespace f4m_1416aacd0

// @f4 0x1416aadf0
namespace f4m_1416aadf0 {
class Element_FUN_1416aa090 {
public:
    ~Element_FUN_1416aa090() throw();
    char data[0x28];
};

class ElementArray_1416aadf0 {
public:
    Element_FUN_1416aa090* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void FUN_1416aadf0(uint32_t index, uint32_t count);
};

void ElementArray_1416aadf0::FUN_1416aadf0(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        Element_FUN_1416aa090* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element_FUN_1416aa090();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element_FUN_1416aa090* e = &data[index];
    if (count)
    {
        uint64_t i = count;
        do
        {
            e->~Element_FUN_1416aa090();
            ++e;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 0x28);
    base.size -= count;
}
}   // namespace f4m_1416aadf0

// @f4 0x1416aaeb0
namespace f4m_1416aaeb0 {
struct Elem_1416aaeb0 {
    uint8_t unk00[0x28];
};

struct Arr_1416aaeb0 {
    Elem_1416aaeb0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void FUN_1416aa1b0(Elem_1416aaeb0* elem);

void FUN_1416aaeb0(Arr_1416aaeb0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Elem_1416aaeb0* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    FUN_1416aa1b0(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_1416aaeb0* p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                FUN_1416aa1b0(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(Elem_1416aaeb0));
        arr->base.size -= count;
    }
}
}   // namespace f4m_1416aaeb0

// @f4 0x1416aaf70
namespace f4m_1416aaf70 {
extern void FUN_1416aadf0(void* self, uint32_t index, uint32_t count);

uint8_t** FUN_1416aaf70(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    FUN_1416aadf0(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1416aaf70
