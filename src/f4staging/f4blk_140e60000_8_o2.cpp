// src/f4staging/f4blk_140e60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"

// @f4 0x140e68130
namespace f4m_140e68130 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140e68130(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140e68130

// @f4 0x140e681c0
namespace f4m_140e681c0 {
int FUN_140e668d0(void* self, void* arg0, int arg1, void* arg2);

bool FUN_140e681c0(void* self, void* arg0, void* arg2)
{
    return FUN_140e668d0(self, arg0, 0, arg2) != -1;
}
}   // namespace f4m_140e681c0

// @f4 0x140e68280
namespace f4m_140e68280 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140e68280(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140e68280

// @f4 0x140e68340
namespace f4m_140e68340 {
// src: RTTI
class BGSListForm : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSListForm; returns whether the read worked.
bool FUN_140e68340(Reader* reader, BGSListForm** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSListForm*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140e68340

// @f4 0x140e683f0
namespace f4m_140e683f0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140e65d80(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140e65e70(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140e683f0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140e65d80(list, key, 0, last);
            if (found != 0) {
                FUN_140e65e70(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140e65e70(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140e683f0

// @f4 0x140e68470
namespace f4m_140e68470 {
// src: PC_PDB_2019 0x140e68470

class NiPoint3;

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 0
};

// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? (void*)m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct SubgraphHandle
{
    uint64_t value;
};

class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const* pCell, NiPoint3* pPos);
};

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(Actor const& arActor, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle, bool abFlag);
}

extern void* DAT_1459d6fd0;
extern TES*  DAT_145aa4288;

bool FUN_140e68470(Actor const& arActor,
                   bool (*const& arNeedChangeFunctor)(Actor const&, BSTSmallArray<SubgraphIdentifier, 2> const&),
                   bool (*const& arRequestFunctor)(Actor const&, IO_TASK_PRIORITY const&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&),
                   BSTSmallArray<SubgraphIdentifier, 2>& arCurrentSubGraphID,
                   BSTSmallArray<SubgraphIdentifier, 2>& arLoadingSubGraphID,
                   BSTSmallArray<SubgraphHandle, 2>& arLoadingSubGraphHandle)
{
    if (arNeedChangeFunctor(arActor, arCurrentSubGraphID))
    {
        if (arLoadingSubGraphHandle.size != 0)
        {
            if (!arNeedChangeFunctor(arActor, arLoadingSubGraphID))
                return true;

            BGSAnimationSystemUtils::ReleaseSubGraph(arActor, arLoadingSubGraphHandle, true);

            if (arLoadingSubGraphID.GetData() != 0)
            {
                arLoadingSubGraphID.Deallocate();
                arLoadingSubGraphID.size = 0;
            }
        }

        IO_TASK_PRIORITY epriority;
        if ((void*)&arActor == DAT_1459d6fd0)
            epriority = IO_TASK_PRIORITY_INVALID;
        else
            epriority = DAT_145aa4288->GetCellPriority(arActor.pParentCell, 0);

        return arRequestFunctor(arActor, epriority, arLoadingSubGraphHandle, arLoadingSubGraphID);
    }

    return false;
}
}   // namespace f4m_140e68470

// @f4 0x140e68550
namespace f4m_140e68550 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140e6c910(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140e68550(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140e6c910(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140e68550

// @f4 0x140e686c0
namespace f4m_140e686c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140e6d580(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140e68550(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140e686c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140e68550(table, table->entries, keyHash, key, value, extra)) {
        FUN_140e6d580(table);
    }
}
}   // namespace f4m_140e686c0

// @f4 0x140e68750
namespace f4m_140e68750 {
class ActorKnowledge;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > ActorKnowledgeEntry;

namespace
{
    // Compares a target handle key against a sorted actor knowledge tuple.
    struct FindSortedActorKnowledgeFunctor
    {
        int operator()(const unsigned int& arValue, const ActorKnowledgeEntry& arEntry) const
        {
            return (arValue > arEntry.first) ? 1 : ((arValue < arEntry.first) ? -1 : 0);
        }
    };
}

template <class T, class Functor, class Allocator, class Key>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

// Binary search over a sorted array of actor knowledge entries; returns the matching index or 0xFFFFFFFF.
// src: PC_PDB_2019 0x140e68750
template <>
unsigned int SortedFind<ActorKnowledgeEntry, FindSortedActorKnowledgeFunctor, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const FindSortedActorKnowledgeFunctor& arFunctor)
{
    bool bFound = false;
    unsigned int uiIndex = 0xFFFFFFFF;
    unsigned int uiCount = arArray.QSize();
    if (uiCount == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp > 0)
            {
                iLow = uiMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = uiMid - 1;
            }
            else
            {
                uiIndex = uiMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
        {
            uiIndex = iLow;
        }
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace f4m_140e68750

// @f4 0x140e687e0
namespace f4m_140e687e0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_140e66a00(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_140e6cba0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140e687e0(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_140e66a00(entries, entry);
    if (index != -1)
        FUN_140e6cba0(entries, index, entry);
    return index;
}
}   // namespace f4m_140e687e0

// @f4 0x140e68820
namespace f4m_140e68820 {
// FUN_140e68820: walks a scene graph depth first from an object: an object whose collision object is a
// bhkNPCollisionObject has that collision object marked (bit 0x40 of its word at +0x18) by the visitor, which then
// asks to go on; a node's children (up to its array's free index) are walked in turn until a walk answers 1 (stop),
// and the last answer is returned. Slot names and member offsets after CommonLibF4 (NiObject.h, NiAVObject.h,
// NiNode.h, NiTArray.h, NiCollisionObject.h); private stand-ins until include/ has them.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject;

// src: RTTI (class name); member after CommonLibF4 NiCollisionObject.h
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* sceneObject;   // 10
    uint16_t unknown018;
};

// src: RTTI (class name); member after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObject
{
public:
    uint8_t unknown010[0xf0];
    NiCollisionObject* collisionObject;   // 100
    uint8_t unknown108[0x18];
};

// The children array of a node, after CommonLibF4 NiTArray.h.
struct NiChildArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;   // 08
    uint16_t _capacity;   // 10
    uint16_t _freeIdx;    // 12
    uint16_t _size;       // 14
    uint16_t _growthSize; // 16
};

// src: RTTI (class name); member after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    NiChildArray children;   // 120
};

struct CollisionMarker
{
    // Marks the collision object and asks to go on.
    uint32_t operator()(NiCollisionObject* collision) const
    {
        collision->unknown018 |= 0x40;
        return 0;
    }
};

uint32_t FUN_140e68820(NiAVObject* object, const CollisionMarker& visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->collisionObject;
        if (collision && collision->IsbhkNPCollisionObject())
            result = visitor(collision);
        if (result == 0)
        {
            NiNode* node = object->IsNode();
            if (node)
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    result = FUN_140e68820(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e68820

// @f4 0x140e68900
namespace f4m_140e68900 {
extern unsigned char DAT_142d42548[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void FUN_140790d60(void* object);

Object* FUN_140e68900(Object* object)
{
    FUN_140790d60(object);
    object->unknown000 = DAT_142d42548;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_140e68900

// @f4 0x140e68930
namespace f4m_140e68930 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::AttractData>: a BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>.
class Anonymous_namespace_AttractDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_AttractDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_AttractDataScrapArray* Anonymous_namespace_AttractDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
    return this;
}
}   // namespace f4m_140e68930

// @f4 0x140e689a0
namespace f4m_140e689a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<InteractionUtils::MarkerData>: a BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>.
class InteractionUtils_MarkerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapArray* InteractionUtils_MarkerDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace f4m_140e689a0

// @f4 0x140e68a10
namespace f4m_140e68a10 {
struct InitializedOwner140e68a10 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140e68a10* FUN_140e68a10(InitializedOwner140e68a10* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140e68a10

// @f4 0x140e68a40
namespace f4m_140e68a40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e68a40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e68a40

// @f4 0x140e68a60
namespace f4m_140e68a60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e68a60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e68a60

// @f4 0x140e68a80
namespace f4m_140e68a80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e68a80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e68a80

// @f4 0x140e68aa0
namespace f4m_140e68aa0 {
extern const void* const DAT_142c49db8[];
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    FUN_141b10d50(entries, callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140e68aa0

// @f4 0x140e68b10
namespace f4m_140e68b10 {
void FUN_141b10d00(void*);

void* FUN_140e68b10(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140e68b10

// @f4 0x140e68b40
namespace f4m_140e68b40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
class InteractionUtils_MarkerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapBSTArray* InteractionUtils_MarkerDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace f4m_140e68b40

// @f4 0x140e68bb0
namespace f4m_140e68bb0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140e68bb0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e68bb0

// @f4 0x140e68be0
namespace f4m_140e68be0 {
void FUN_141b10d00(void*);

void* FUN_140e68be0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140e68be0

// @f4 0x140e68db0
namespace f4m_140e68db0 {
void FUN_141b10d00(void*);

void* FUN_140e68db0(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140e68db0

// @f4 0x140e68de0
namespace f4m_140e68de0 {
void FUN_141b10d00(void*);

void* FUN_140e68de0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140e68de0

// @f4 0x140e68f20
namespace f4m_140e68f20 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140e68f20 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
};

extern "C" BSFixedString_140e68f20* FUN_140e68f20(BSFixedString_140e68f20* self, const BSFixedString_140e68f20* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    return self;
}
}   // namespace f4m_140e68f20
