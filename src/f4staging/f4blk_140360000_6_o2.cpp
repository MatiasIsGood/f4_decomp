// src/f4staging/f4blk_140360000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140366410
namespace f4m_140366410 {
// src: PC_PDB_2019 0x140366410
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_1403684f0(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        FUN_1403684f0(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x140366410
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* FUN_140366410(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_140366410

// @f4 0x1403664a0
namespace f4m_1403664a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c82738[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1403664a0(void** self, uint32_t flags) {
    self[7312] = nullptr;
    self[0] = DAT_142c82738;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403664a0

// @f4 0x140366500
namespace f4m_140366500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c827b0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140366500(void** self, uint32_t flags) {
    self[49296] = nullptr;
    self[0] = DAT_142c827b0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140366500

// @f4 0x140366560
namespace f4m_140366560 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c82738;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140366560(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c82738;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140366560

// @f4 0x1403665b0
namespace f4m_1403665b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c827b0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403665b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c827b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403665b0

// @f4 0x140366600
namespace f4m_140366600 {
// Deleting destructor: clears +0x10, releases the intrusive reference at +0x08 and, when bit 0 of the flags is set,
// frees the object to the game heap; returns the object.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class BSIntrusiveRefCounted
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	long refCount;  // 08
};

struct Holder140366600
{
	Holder140366600* FUN_140366600(uint32_t a_flags);

	uint64_t unk00;                // 00
	BSIntrusiveRefCounted* object; // 08
	void* unk10;                   // 10
};

Holder140366600* Holder140366600::FUN_140366600(uint32_t a_flags)
{
	unk10 = 0;
	BSIntrusiveRefCounted* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, false);
	}
	return this;
}
}   // namespace f4m_140366600

// @f4 0x140366670
namespace f4m_140366670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140366670(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(ref + 1)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140366670

// @f4 0x1403666e0
namespace f4m_1403666e0 {
extern "C" void FUN_141b0f450(void* lock, void* a);
extern "C" void FUN_141b0f2e0(void* memoryManager, void* ptr, bool flag);
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

struct RefCounted_1403666e0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

struct Object_1403666e0 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1403666e0* ptr;
};

extern "C" Object_1403666e0* FUN_1403666e0(Object_1403666e0* self, uint32_t flags)
{
    RefCounted_1403666e0* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFunc)(RefCounted_1403666e0*, int);
            DtorFunc dtor = reinterpret_cast<DtorFunc>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1403666e0

// @f4 0x140366750
namespace f4m_140366750 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140365160(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140366750(void* object, uint32_t flags)
{
    FUN_140365160(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366750

// @f4 0x1403667b0
namespace f4m_1403667b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140365220(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403667b0(void* object, uint32_t flags)
{
    FUN_140365220(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403667b0

// @f4 0x140366810
namespace f4m_140366810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140366810(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140366810

// @f4 0x140366870
namespace f4m_140366870 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct Member_141b59da0
{
    void FUN_141b59da0(); // destructor
};

class BGSCombinedCellGeometryDB
{
public:
    class CDX;
};

extern BGSCombinedCellGeometryDB::CDX* DAT_1458e3f88; // the singleton

// src: RTTI
class BGSCombinedCellGeometryDB::CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    CDX() {}
    virtual ~CDX() {}

    CDX* FUN_140366870(uint32_t flags);

    uint8_t          unk08[0xC];
    Member_141b59da0 member; // 0x14
};

// Deleting destructor: destroys the member, clears the singleton, runs the sink destructor and frees when bit 0 is set.
BGSCombinedCellGeometryDB::CDX* BGSCombinedCellGeometryDB::CDX::FUN_140366870(uint32_t flags)
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->CDX::CDX();
    member.FUN_141b59da0();
    DAT_1458e3f88 = NULL;
    this->BSTEventSink<BSResource::Archive2::ClearRegistryEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140366870

// @f4 0x1403668f0
namespace f4m_1403668f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Intrusively counted object; DeleteThis runs on the last release.
class CountedObject
{
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Object with two owned containers and a counted reference.
struct OwnedLists
{
    void* vtable;
    uint8_t first[0x30];   // 0x08
    uint8_t second[0x28];  // 0x38
    CountedObject* shared;  // 0x60

    OwnedLists* FUN_1403668f0(uint32_t flags);
};

void FUN_140364d90(void* list);
void FUN_140364e60(void* list);

// Deleting destructor: drops the reference, destroys both containers and frees the object when asked to.
OwnedLists* OwnedLists::FUN_1403668f0(uint32_t flags)
{
    CountedObject* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    FUN_140364d90(second);
    FUN_140364e60(first);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1403668f0

// @f4 0x140366970
namespace f4m_140366970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140366970(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140366970

// @f4 0x1403669c0
namespace f4m_1403669c0 {
struct Bucket_1403669c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Registry_1403669c0 {
    uint8_t unk00[0x90700];
    Bucket_1403669c0 buckets[4];
    volatile uint32_t nextIndex;
};

extern Registry_1403669c0* DAT_1458d08a8;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void FUN_141b41e60(void* apString);
extern "C" bool FUN_141b6e100(void* apObject);
extern "C" void FUN_1400f04e0(void* apBucket, void* apObject);
extern "C" void FUN_141b0f450(uint64_t* apBuffer, int* apFence);
extern "C" void FUN_141b0f2e0(uint64_t* apBuffer, void* apObject, bool abFlag);

struct NativeClosure_1403669c0 {
    void* data;
    uint64_t name;

    void* FUN_1403669c0(uint32_t flags);
};

void* NativeClosure_1403669c0::FUN_1403669c0(uint32_t flags)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = data;
    if (object != 0) {
        Registry_1403669c0* registry = DAT_1458d08a8;
        if (FUN_141b6e100(object)) {
            uint32_t index = registry->nextIndex + 3;
            index &= 3;
            FUN_1400f04e0(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1403669c0

// @f4 0x140366a70
namespace f4m_140366a70 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140365760(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140366a70(void* object, uint32_t flags)
{
    FUN_140365760(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366a70

// @f4 0x140366ad0
namespace f4m_140366ad0 {
struct MemoryManager;
struct SharedResource;

struct SharedResourceVTable
{
    void (*Destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceVTable* vtable;
    uint64_t resourceState[5];
    long referenceCount;
};

struct ResourceOwner
{
    void* vtable;
    void* owner;
    SharedResource* resource;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ResourceOwner* FUN_140366ad0(ResourceOwner* owner, uint32_t flags)
{
    SharedResource* resource = owner->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
    {
        resource->vtable->Destroy(resource, 1);
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_140366ad0

// @f4 0x140366b40
namespace f4m_140366b40 {
// FUN_140366b40: BGSCombinedCellGeometryDB::PreloadTask, virtual function slot 0 (the deleting
// destructor). Drops the pending request, tears down the request queue and the BSTask base, then
// returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    unsigned char pad08[0xe478];
};

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask;
}

void FUN_141ca4d80(BGSCombinedCellGeometryDB::PreloadTask* a_task);

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask
    {
    public:
        struct PreloadRequest
        {
            void* unk00;
        };

        virtual ~PreloadTask() {}

        PreloadTask* FUN_140366b40(unsigned int a_flags);

        unsigned char pad08[0x78];
        BSTMessageQueue<PreloadRequest> requests;
        void* pending;
    };
}

BGSCombinedCellGeometryDB::PreloadTask* BGSCombinedCellGeometryDB::PreloadTask::FUN_140366b40(unsigned int a_flags)
{
    this->PreloadTask::~PreloadTask();
    pending = 0;
    requests.BSTMessageQueue<PreloadRequest>::~BSTMessageQueue();
    FUN_141ca4d80(this);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140366b40

// @f4 0x140366bc0
namespace f4m_140366bc0 {
// The queue's vtables (primary, then the notify base's).  src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
extern void* DAT_142c82478[];
extern void* DAT_142c82530[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_1403684f0(HandleArray* array, bool freeMemory) throw();   // BSTArray<...>::Clear
void FUN_141b10fc0(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: RTTI BSResource::IEntryDB<PostFlushNotify>
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_1403684f0(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142c82478;
        LockBase::vtable = DAT_142c82530;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* FUN_140366bc0(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140366bc0

// @f4 0x140366c70
namespace f4m_140366c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140366c70(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m30);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140366c70

// @f4 0x140366d00
namespace f4m_140366d00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b159c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140366d00(void* object, uint32_t flags)
{
    FUN_141b159c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366d00

// @f4 0x140366d60
namespace f4m_140366d60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140365a70(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140366d60(void* object, uint32_t flags)
{
    FUN_140365a70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366d60

// @f4 0x140366e30
namespace f4m_140366e30 {
extern "C" void FUN_141b41ed0(void* a, void* b);

extern "C" void* FUN_140366e30(void* self, void* a2, void* a3)
{
    uint8_t* p2 = static_cast<uint8_t*>(a2);
    void* saved = *reinterpret_cast<void**>(p2 + 0x38);
    uint8_t* slot = p2 + 0x38;
    uint8_t* p1 = static_cast<uint8_t*>(self);
    int64_t diff = static_cast<int64_t>(reinterpret_cast<uintptr_t>(a2) - reinterpret_cast<uintptr_t>(self));
    diff += -0x80;
    diff >>= 6;
    uint32_t idx = static_cast<uint32_t>(diff);
    uint8_t* dst = p1 + 0x608 + static_cast<uint64_t>(idx) * 0x10;
    FUN_141b41ed0(reinterpret_cast<uint8_t*>(a3) + 8, dst);
    *reinterpret_cast<void**>(slot) = nullptr;
    return saved;
}
}   // namespace f4m_140366e30

// @f4 0x140366e80
namespace f4m_140366e80 {
struct _140366e80_VolInt {
    volatile long v;
    _140366e80_VolInt() {}
    explicit _140366e80_VolInt(long x) : v(x) {}
};

static __forceinline long _140366e80_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140366e80_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140366f30(_140366e80_Lock* self, void* arg);
}


struct _140366e80_Lock {
    _140366e80_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140366e80_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140366e80_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140366e80(void* arg);
};


void _140366e80_Lock::WithReadLock_140366e80(void* arg) {
    LockRead();
    FUN_140366f30(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140366e80

// @f4 0x140366f30
namespace f4m_140366f30 {
struct _140366f30_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140366f30_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4358[];
_140366f30_Key** FUN_140370560(void* self, const _140366f30_Key* key, void* sentinel);
uint32_t FUN_14036f1c0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140366f30(void* self, const _140366f30_Key* key) {
    _140366f30_Key** p = FUN_140370560(self, key, DAT_1436d4358);
    if (p && *p && *p != (_140366f30_Key*)DAT_1436d4358) {
        if (*key == **p) {
            return FUN_14036f1c0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140366f30

// @f4 0x140366fb0
namespace f4m_140366fb0 {
struct _140366fb0_VolInt {
    volatile long v;
    _140366fb0_VolInt() {}
    explicit _140366fb0_VolInt(long x) : v(x) {}
};

static __forceinline long _140366fb0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140366fb0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_140367060(_140366fb0_Lock* self, void* arg);
}


struct _140366fb0_Lock {
    _140366fb0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140366fb0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140366fb0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140366fb0(void* arg);
};


void _140366fb0_Lock::WithReadLock_140366fb0(void* arg) {
    LockRead();
    FUN_140367060(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140366fb0
