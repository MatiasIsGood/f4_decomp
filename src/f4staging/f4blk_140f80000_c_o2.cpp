// src/f4staging/f4blk_140f80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140f8c080
namespace f4m_140f8c080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140f8be00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140f8c080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140f8be00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140f8c080

// @f4 0x140f8c1d0
namespace f4m_140f8c1d0 {
// Hash table with 256 entries of inline storage; each entry is key, value, next.
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct FixedScatterTable_140f8c1d0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140f72470(FixedScatterTable_140f8c1d0* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void FUN_140f8bfc0(FixedScatterTable_140f8c1d0* table);

// Inserts key/value, growing the table until the insert succeeds.
void FUN_140f8c1d0(FixedScatterTable_140f8c1d0* table, void** key, void* value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140f72470(table, table->entries, keyHash, key, value, &result))
    {
        FUN_140f8bfc0(table);
    }
}
}   // namespace f4m_140f8c1d0

// @f4 0x140f8c2a0
namespace f4m_140f8c2a0 {
extern "C" void FUN_140e22eb0(void* self, uint32_t size, uint8_t flag);

extern "C" void FUN_140f8c2a0(void* self, uint8_t flag)
{
    uint8_t saved = flag;
    FUN_140e22eb0(self, 4, flag);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, uint8_t);
    Func fn = reinterpret_cast<Func>(vtable[0x130 / 8]);
    fn(self, saved);
}
}   // namespace f4m_140f8c2a0

// @f4 0x140f8c370
namespace f4m_140f8c370 {
extern void* DAT_145ac72f8;

void* FUN_140f8c370(void* object)
{
    DAT_145ac72f8 = object;
    return object;
}
}   // namespace f4m_140f8c370

// @f4 0x140f8c390
namespace f4m_140f8c390 {
extern void* DAT_145ac72f8;

void FUN_140f8c390()
{
    DAT_145ac72f8 = 0;
}
}   // namespace f4m_140f8c390

// @f4 0x140f8c3b0
namespace f4m_140f8c3b0 {
// The thing being consulted: every owner carries one inline at +0x48, and a question put to it
// is answered by whichever handler that entry installs at +0x08 of its own table.
class Entry
{
public:
    virtual bool unknown0();
    virtual bool matches(const void* subject);
};

// Whose entry does the asking.
class Owner
{
public:
    char unknown00[0x48];
    Entry entry;
};

// What the caller is working through: the owner to ask, and the thing to ask it about, held
// inline from +0x28.
class Request
{
public:
    char unknown00[0x8];
    Owner* owner;
    char unknown10[0x18];
    uint64_t subject;
};

// FUN_140f8c3b0  // src: unknown
//
// A request that names no owner has no answer to give. The caller's own identity, which arrives
// ahead of the request, does not enter into the answer.
bool FUN_140f8c3b0(void* context, Request* request)
{
    Owner* owner = request->owner;

    if (owner != 0) {
        return owner->entry.matches(&request->subject);
    }

    return false;
}
}   // namespace f4m_140f8c3b0

// @f4 0x140f8c3e0
namespace f4m_140f8c3e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140f8c3e0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f8c3e0

// @f4 0x140f8c3f0
namespace f4m_140f8c3f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f8c3f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f8c3f0

// @f4 0x140f8c470
namespace f4m_140f8c470 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f8c470(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8c470

// @f4 0x140f8c500
namespace f4m_140f8c500 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f8c500 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f8c500 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f8c500* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f8c500* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f8c500(void* context, Entry140f8c500** item)
{
    EntryManager140f8c500* manager = DAT_1438ccfd0;
    Entry140f8c500* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f8c500

// @f4 0x140f8c550
namespace f4m_140f8c550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f8c550(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f8c550

// @f4 0x140f8c5d0
namespace f4m_140f8c5d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f8c5d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f8c5d0

// @f4 0x140f8c5f0
namespace f4m_140f8c5f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f8c5f0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f8c5f0

// @f4 0x140f8c6f0
namespace f4m_140f8c6f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f8c6f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8c6f0

// @f4 0x140f8c740
namespace f4m_140f8c740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f8c740(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f8c740

// @f4 0x140f8c790
namespace f4m_140f8c790 {
// src: PC_PDB_2019 0x140f8c790 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESObjectANIO;

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();
    virtual ~SimpleAnimationGraphManagerHolder();
    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAVObject
{
    NiPointer_NiAVObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct NiPointer_QueuedAnimationObject
{
    NiPointer_QueuedAnimationObject() : unk00(0) {}

    uint64_t unk00;   // 00
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    AnimationObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_6a1a hRef;   // 1C BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    TESObjectANIO* pTESAnimObject;   // 20
    NiPointer_NiAVObject spLoaded3D;   // 28 NiPointer<NiAVObject>
    NiPointer_QueuedAnimationObject spQueuedAnimObj;   // 30 NiPointer<QueuedAnimationObject>
    unsigned __int64 BackupCheckOnRelease;   // 38
    bool bAttachVisible;   // 40
    bool bLoadOnFinishLoadSave;   // 41
};

AnimationObject::AnimationObject()
    : SimpleAnimationGraphManagerHolder(), hRef(), pTESAnimObject(0), spLoaded3D(), spQueuedAnimObj(), BackupCheckOnRelease(0), bAttachVisible(false), bLoadOnFinishLoadSave(false)
{
}
}   // namespace f4m_140f8c790

// @f4 0x140f8c7e0
namespace f4m_140f8c7e0 {
extern const void* DAT_142d51278[];

struct AnimationGraph
{
    const void* const* vtable;  // 00
    long refCount;              // 08
};

struct AnimationGraphPointer
{
    AnimationGraph* object;

    void Attach(AnimationGraph* graph)
    {
        if (graph)
            _InterlockedIncrement(&graph->refCount);
        object = graph;
    }
    void CopyFrom(const AnimationGraphPointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

struct AnimationSource
{
    uint8_t unk00[0x30];
    long refCount;  // 30
};

struct AnimationSourcePointer
{
    AnimationSource* object;

    void Attach(AnimationSource* source)
    {
        if (source)
            _InterlockedIncrement(&source->refCount);
        object = source;
    }
    void CopyFrom(const AnimationSourcePointer& other)
    {
        object = other.object;
        Attach(other.object);
    }
};

struct AnimationObject
{
    const void* const* vtable;  // 00
    void* unk08;                // 08
    void* unk10;                // 10
    uint32_t refCount;          // 18
    uint32_t unk1C;             // 1C
    void* unk20;                // 20
    AnimationGraphPointer graph;    // 28
    AnimationSourcePointer source;  // 30
    void* unk38;                // 38
    bool unk40;                 // 40
    bool unk41;                 // 41

    AnimationObject* FUN_140f8c7e0(const AnimationObject& other);
};

void FUN_1408216e0(AnimationObject* holder);

// Copies another animation object; the reference count starts again at zero.
AnimationObject* AnimationObject::FUN_140f8c7e0(const AnimationObject& other)
{
    FUN_1408216e0(this);
    refCount = 0;
    vtable = DAT_142d51278;
    unk1C = other.unk1C;
    unk20 = other.unk20;
    graph.CopyFrom(other.graph);
    source.CopyFrom(other.source);
    unk38 = other.unk38;
    unk40 = other.unk40;
    unk41 = false;
    return this;
}
}   // namespace f4m_140f8c7e0

// @f4 0x140f8c870
namespace f4m_140f8c870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    unsigned short m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};


extern unsigned char DAT_142d51278[];
void FUN_1408216e0(void*, void*, void*, void*);

void* FUN_140f8c870(Object* apArg1, Object2* apArg2, void* apArg3, Object3* apArg4)
{
    FUN_1408216e0(apArg1, apArg2, apArg3, apArg4);
    apArg1->m18 = 0;
    (&apArg1->m0)[0] = DAT_142d51278;
    (&apArg1->m1c)[0] = apArg2->m0;
    apArg1->m20 = apArg3;
    apArg1->m28 = 0;
    apArg1->m30 = apArg4->m0;
    void* value3 = apArg4->m0;
    if (apArg4->m0 != 0)
    {
        void* value2 = apArg4->m0;
        _InterlockedIncrement((long*)&apArg4->m0->m30);
        value3 = value2;
    }
    apArg1->m30 = value3;
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace f4m_140f8c870

// @f4 0x140f8ca60
namespace f4m_140f8ca60 {
// src: PC_PDB_2019 0x140f8ca60 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_140f8ca60(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint32_t*)(self + 0x1c) = *(uint32_t*)(a1 + 0x1c);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x20);
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)(a1 + 0x28);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x28) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x30);
    t4 = *(uint64_t*)(a1 + 0x30);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x30));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x30) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x30));
            if ((r5 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3)))(t3, 1);
            }
        }
    }
    *(uint8_t*)(self + 0x40) = (uint8_t)*(uint8_t*)(a1 + 0x40);
    return self;
}
}   // namespace f4m_140f8ca60

// @f4 0x140f8cc10
namespace f4m_140f8cc10 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class AnimationObjects;
// The one AnimationObjects.  src: reasoned (.data)
extern AnimationObjects* DAT_1459d75c0;

// The objects actors hold in their animations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, &DAT_1459d75c0> {
public:
    AnimationObjects();

    uint64_t unknown00;
    BSTArray objects;
    void* current;
    uint32_t lowestIndex;
    uint32_t unknown2c;
};

// src: modding community (Buffout 4 PDB)
AnimationObjects::AnimationObjects() : current(0), lowestIndex(0x7fffffff), unknown2c(0)
{
}
}   // namespace f4m_140f8cc10

// @f4 0x140f8cc60
namespace f4m_140f8cc60 {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1459d75c0;
unsigned int FUN_141b22460(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_140f8f330(void*);

void FUN_140f8cc60(Object* apThis)
{
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned int r0 = FUN_141b22460(v0);
	if (!(unsigned int)r0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	}
	FUN_140f8f330(&apThis->k8);
	DAT_1459d75c0 = 0;
}
}   // namespace f4m_140f8cc60
