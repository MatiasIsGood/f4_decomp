// src/f4staging/f4blk_140190000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1401950e0
namespace f4m_1401950e0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1401950e0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1401950e0

// @f4 0x140195230
namespace f4m_140195230 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140197350(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140195230(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140197350(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140195230

// @f4 0x1401952f0
namespace f4m_1401952f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140197360(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1401952f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140197360(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1401952f0

// @f4 0x1401953b0
namespace f4m_1401953b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140197370(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1401953b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140197370(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1401953b0

// @f4 0x1401955a0
namespace f4m_1401955a0 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_14007afa0(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { FUN_14007afa0(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace f4m_1401955a0

// @f4 0x1401955f0
namespace f4m_1401955f0 {
class NiNode;
template <class T> class NiPointer;

namespace BSModelDB {
struct DBTraits;
}

namespace BSResource {
struct EntryBase {};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T_DBTraits> class EntryDB;

template <class T_DBTraits, class T_EntryDB> struct EntryDBTraits {
    struct CArgs;
};

template <class T_Data, class T_CArgs> class Entry : public EntryBase {};

template <class T_Entry> class EntryQueue {
public:
    void Push(T_Entry* entry);

    T_Entry* head;
    T_Entry* tail;
    uint64_t lock;
};
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
template <> class EntryDB<BSModelDB::DBTraits> {
public:
    char pad0[0x88700];
    EntryQueue<ModelEntry> releaseQueues[512];
    uint32_t currentQueue;
};
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

class GrassType {
public:
    ~GrassType();

    void* unk00;
    ModelEntry* model;
};

// src: PC_PDB_2019 0x1401955f0
GrassType::~GrassType() {
    ModelEntry* entry = model;
    if (entry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* db = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            const uint32_t current = db->currentQueue;
            const uint32_t previous = current + 0x1ff;
            __assume(previous >= 0x1ff);
            db->releaseQueues[previous % 0x200].Push(entry);
        }
    }
}
}   // namespace f4m_1401955f0

// @f4 0x140195670
namespace f4m_140195670 {
uint64_t FUN_141b41e60(uint64_t);
extern uint64_t (*DAT_142c5bb78)(uint64_t);

extern unsigned char DAT_142c5bbd8[];
extern unsigned char DAT_142c5bb68[];

uint64_t FUN_140195670(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142c5bbd8);
    FUN_141b41e60((arg1 + 16));
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    if (value3 == 0) {
        return reinterpret_cast<uintptr_t>(DAT_142c5bb68);
    }
    return DAT_142c5bb78(arg1);
}
}   // namespace f4m_140195670

// @f4 0x1401956d0
namespace f4m_1401956d0 {
extern "C" {
    void FUN_1401952f0(void* param);
    void FUN_140195230(void* param);
}

void FUN_1401956d0(void* param) {
    FUN_1401952f0((uint8_t*)param + 0x38);
    FUN_140195230((uint8_t*)param + 8);
}
}   // namespace f4m_1401956d0

// @f4 0x1401956f0
namespace f4m_1401956f0 {
struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;     
};

struct RefCountedHandle_1401956f0 {
    RefCountedObject* object;
};

RefCountedHandle_1401956f0* FUN_1401956f0(RefCountedHandle_1401956f0* handle, RefCountedObject* newObject)
{
    RefCountedObject* oldObject = handle->object;
    if (newObject != oldObject) {
        if (newObject != 0) {
            _InterlockedIncrement(&newObject->refCount);
        }
        handle->object = newObject;
        if (oldObject != 0 && _InterlockedDecrement(&oldObject->refCount) == 0) {
            oldObject->unk08();
        }
    }
    return handle;
}
}   // namespace f4m_1401956f0

// @f4 0x140195730
namespace f4m_140195730 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140195730(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140195730

// @f4 0x140195770
namespace f4m_140195770 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140195770(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140195770

// @f4 0x1401957b0
namespace f4m_1401957b0 {
// src: PC_PDB_2019 0x1401957b0
//
// Move-assignment for an entry handle: take the other handle's entry, clear it, and push
// any entry we were holding back onto the release queue. The queue is a 512-bucket ring of
// 24-byte buckets with the live count right after the array, so the bucket is chosen from
// the count.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14000e6f0(void *apBucket, Entry *apEntry);

extern "C" void *DAT_1458cd0a0;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Holder
{
    Entry *m_pEntry;                    // +0x00

    Holder &operator=(Holder &aOther);
};

Holder &Holder::operator=(Holder &aOther)
{
    Entry *entry = aOther.m_pEntry;
    Entry *old   = m_pEntry;

    if (entry != old)
    {
        aOther.m_pEntry = 0;
        m_pEntry = entry;

        if (old)
        {
            EntryDBBase *db = (EntryDBBase *)DAT_1458cd0a0;

            if (FUN_141b6e100(old))
            {
                EntryBucketQueue &queue = db->ReleaseQueue;

                unsigned int a[1];
                a[0] = queue.m_uiCount + 511;

                Bucket *bucket = &queue.m_Buckets[a[0] & 511];
                FUN_14000e6f0(bucket, old);
            }
        }
    }

    return *this;
}
}   // namespace f4m_1401957b0

// @f4 0x140195840
namespace f4m_140195840 {
class NiNode;

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry;

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk00000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

// src: PC_PDB_2019 0x140195840
template <>
BSResource::RHandleType<ModelEntry, ModelDB>& BSResource::RHandleType<ModelEntry, ModelDB>::operator=(ModelEntry* apRhs) {
    ModelEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            ModelDB* pDB = DAT_1458cd0a0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace f4m_140195840

// @f4 0x1401958d0
namespace f4m_1401958d0 {
void FUN_141cc5a20(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1401958d0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a20(auiArg0 + 8, auiArg1, 1);
	return auiArg0;
}
}   // namespace f4m_1401958d0

// @f4 0x140195900
namespace f4m_140195900 {
void FUN_141cc5a20(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_140195900(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a20(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195900

// @f4 0x140195930
namespace f4m_140195930 {
void FUN_141cc5a20(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_140195930(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a20(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195930

// @f4 0x140195960
namespace f4m_140195960 {
void FUN_141cc5a80(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_140195960(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a80(auiArg0 + 8, auiArg1, 1);
	return auiArg0;
}
}   // namespace f4m_140195960

// @f4 0x140195990
namespace f4m_140195990 {
void FUN_141cc5a80(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_140195990(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a80(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_140195990

// @f4 0x1401959c0
namespace f4m_1401959c0 {
void FUN_141cc5a80(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1401959c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a80(auiArg0 + 8, auiArg1, 4);
	return auiArg0;
}
}   // namespace f4m_1401959c0

// @f4 0x140195b40
namespace f4m_140195b40 {
void FUN_140195e20(void*, int, void*);

int FUN_140195b40(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_140195e20(apArg3, 1, apArg3);
    }
    return 1;
}
}   // namespace f4m_140195b40

// @f4 0x140195b6c
namespace f4m_140195b6c {
// src: RTTI, primary base of BGSQueuedGrassModelHandles.
enum IO_TASK_PRIORITY : int;

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY priority, QueuedFile* parent);
    virtual ~QueuedFile();

private:
    // The queued task state is opaque here. Only the extent of the base is known.
    std::aligned_storage<0x58, 8>::type taskState;
};

// src: RTTI, secondary notification interface.
namespace BSResource
{
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: RTTI, secondary destructor adjustment for BGSQueuedGrassModelHandles.
class BGSQueuedGrassModelHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BGSQueuedGrassModelHandles(IO_TASK_PRIORITY priority, QueuedFile* parent);
    virtual ~BGSQueuedGrassModelHandles();
};

BGSQueuedGrassModelHandles::BGSQueuedGrassModelHandles(IO_TASK_PRIORITY priority, QueuedFile* parent)
    : QueuedFile(priority, parent)
{
}
}   // namespace f4m_140195b6c

// @f4 0x140195b80
namespace f4m_140195b80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140195b80(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_140195b80

// @f4 0x140195bd0
namespace f4m_140195bd0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiObject*, NiObject*>: one slot of the hash table.
struct NiObjectNiObjectEntry {
    void* key;
    void* value;
    NiObjectNiObjectEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiObjectNiObjectEntry* FUN_140195bd0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiObjectNiObjectEntry* NiObjectNiObjectEntry::FUN_140195bd0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140195bd0

// @f4 0x140195c20
namespace f4m_140195c20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiObject*, bool>: one slot of the hash table.
struct NiObjectBoolEntry {
    void* key;
    bool value;
    NiObjectBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    NiObjectBoolEntry* FUN_140195c20(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
NiObjectBoolEntry* NiObjectBoolEntry::FUN_140195c20(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140195c20

// @f4 0x140195c70
namespace f4m_140195c70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64GrassTypeEntry* FUN_140195c70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64GrassTypeEntry* Unsigned___int64GrassTypeEntry::FUN_140195c70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140195c70

// @f4 0x140195cc0
namespace f4m_140195cc0 {
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    long referenceCount;
};

struct ObjectPointer
{
    RefCountedObject* object;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ObjectPointer* FUN_140195cc0(ObjectPointer* pointer, uint32_t deleteFlags)
{
    RefCountedObject* object = pointer->object;
    if (object && _InterlockedDecrement(&object->referenceCount) == 0)
        object->DeleteThis();

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, pointer, false);
    }

    return pointer;
}
}   // namespace f4m_140195cc0

// @f4 0x140195d30
namespace f4m_140195d30 {
// src: PC_PDB_2019 0x140195d30
// BGSQueuedGrassModelHandles::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_14007afa0(void* state, bool flag) throw();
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
        FUN_14007afa0(this, true);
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

// // src: PC_PDB_2019 0x140195d30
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
QueuedCollection* FUN_140195d30(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_140195d30

// @f4 0x140195dc0
namespace f4m_140195dc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403c5c00(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140195dc0(void* object, uint32_t flags)
{
    FUN_1403c5c00(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140195dc0

// @f4 0x140195e20
namespace f4m_140195e20 {
// src: PC_PDB_2019 0x140195e20
// GrassType::`scalar deleting destructor'(unsigned int)

class NiNode;
struct BSInstanceTriShape;
namespace BSResource {
struct EntryBase {};
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase*); };
}

struct RHandleTypeView { void* p; };

struct GrassType {
    BSInstanceTriShape* pTriShape;
    RHandleTypeView hCellGrassModel;
};

namespace BSModelDB { struct DBTraits {}; }
namespace BSResource {
template<class D> class EntryDB {};
template<class D, class T> struct EntryDBTraits { struct CArgs {}; };
template<class N, class T> class Entry { public: void* m[2]; };
template<class E> class EntryQueue { public: void* m[3]; void Push(E*); };
}

template<class N> class NiPointer { public: void* p; };

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
typedef BSResource::EntryQueue<ModelEntry> ModelQueue;

struct DBInst {
    char pad[0x88700];
    ModelQueue m_queues[512];
    unsigned int m_counter;
};
extern "C" DBInst* const DAT_1458cd0a0;

extern unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(char* mgr, unsigned int* state);
extern "C" void FUN_141b0f2e0(char* mgr, void* p, bool align);

void* FUN_140195e20(GrassType* self, unsigned int flags)
{
    void* h = self->hCellGrassModel.p;
    if (h)
    {
        DBInst* db = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)h)) {
            struct { unsigned int b : 32; } v;
            v.b = db->m_counter;
            v.b += 0x1ff;
            v.b &= 0x1ff;
            db->m_queues[v.b].Push((ModelEntry*)h);
        }
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140195e20

// @f4 0x140195ed0
namespace f4m_140195ed0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

namespace BSResource
{
    class Location;
}

extern void (*const DAT_142c5bb78)(BSResource::Location* location);

namespace BSResource
{
    class Location
    {
    public:
        virtual ~Location()
        {
            if (mounted)
                DAT_142c5bb78(this);
        }

        bool mounted;
    };
}

BSResource::Location* FUN_140195ed0(BSResource::Location* location, uint32_t flags)
{
    location->BSResource::Location::~Location();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, location, false);
    }
    return location;
}
}   // namespace f4m_140195ed0
