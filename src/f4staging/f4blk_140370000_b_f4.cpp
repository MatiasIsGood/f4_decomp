// src/f4staging/f4blk_140370000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14037b140
namespace f4m_14037b140 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESForm;

// Instance data of an object, reference counted at 0x08.  src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t refCount;
};

// An object and its instance data.  src: PC_PDB_2019 (BGSObjectInstance), f4decomp_symbols.json (copy constructor)
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = pInstanceData;
        if (data && !_InterlockedDecrement(reinterpret_cast<long*>(&data->refCount))) {
            delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// A handle to a reference.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
struct Unknown14037b140Handle {
    Unknown14037b140Handle(const Unknown14037b140Handle& aRhs) : iHandle(aRhs.iHandle) {}

    uint32_t iHandle;
};

// A reference found near a point.  src: PC_PDB_2019 FindObjectIterator::ObjectData
struct Unknown14037b140ObjectData {
    Unknown14037b140ObjectData(const Unknown14037b140Handle& ahRef, const BGSObjectInstance& aObject, float afDistanceSquared)
        : hRef(ahRef), Object(aObject), fDistanceSquared(afDistanceSquared)
    {
    }

    Unknown14037b140Handle hRef;
    BGSObjectInstance Object;
    float fDistanceSquared;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14037b140Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14037b140Functor {
    const void* const* vtable;
    Unknown14037b140Allocator* allocator;
};

// A BSScrapArray<FindObjectIterator::ObjectData>.  src: PC_PDB_2019 0x14037b140
class Unknown14037b140Array {
public:
    // Constructs an entry at the end from the three values; returns its index, -1 when the array cannot grow.
    // src: PC_PDB_2019 0x14037b140 (Add)
    uint32_t FUN_14037b140(Unknown14037b140Handle aP0, BGSObjectInstance aP1, float aP2);

    static void Construct(Unknown14037b140ObjectData* apItem, Unknown14037b140Handle aP0, BGSObjectInstance aP1, float aP2)
    {
        new (apItem) Unknown14037b140ObjectData(aP0, aP1, aP2);
    }

    Unknown14037b140Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown14037b140Array::FUN_14037b140(Unknown14037b140Handle aP0, BGSObjectInstance aP1, float aP2)
{
    Unknown14037b140Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown14037b140ObjectData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        Construct(static_cast<Unknown14037b140ObjectData*>(allocator.data) + index, aP0, aP1, aP2);
    }
    return index;
}
}   // namespace f4m_14037b140

// @f4 0x14037b580
namespace f4m_14037b580 {
class CountedObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class ObjectPointer {
public:
    ObjectPointer(const ObjectPointer& other);
    ~ObjectPointer() {
        CountedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    CountedObject* object;
};

struct ObjectRecord;
void FUN_1402f7bf0(void* destination, const ObjectRecord* source);

// A weighted slot holding a counted object.
// A counted object paired with its owner key.
struct ObjectRecord {
    uint64_t key;
    ObjectPointer object;
};

struct WeightedSlot {
    WeightedSlot(uint32_t id, const ObjectRecord& object, float weight) : id(id) {
        FUN_1402f7bf0(&this->object, &object);
        this->weight = weight;
    }

    uint32_t id;
    void* object;
    uint64_t unk10;
    float weight;
};

struct WeightedSlotArray {
    uint64_t unk00;
    WeightedSlot* slots;
};

// Constructs count slots from start onwards, each holding id, object and weight.
void FUN_14037b580(WeightedSlotArray* array, uint32_t start, uint32_t count, const uint32_t* id, ObjectRecord object, float weight) {
    WeightedSlot* slot = array->slots + start;
    if (count) {
        size_t remaining = count;
        do {
            if (slot) {
                new (slot) WeightedSlot(*id, object, weight);
            }
            ++slot;
        } while (--remaining);
    }
}
}   // namespace f4m_14037b580

// @f4 0x14037bb10
namespace f4m_14037bb10 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_14037b710(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14037b810(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_14037bb10(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14037b710(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14037b810(manager, &pair);
        }
    }
}
}   // namespace f4m_14037bb10

// @f4 0x14037bda0
namespace f4m_14037bda0 {
struct HandleVal_14037bda0 {
    uint32_t raw;
    HandleVal_14037bda0() : raw(0) {}
    HandleVal_14037bda0(const HandleVal_14037bda0& o) : raw(o.raw) {}
};

struct ScatterEntry_14037bda0 {
    uint32_t key;
    HandleVal_14037bda0 value;
    ScatterEntry_14037bda0* next;

    ScatterEntry_14037bda0(const uint32_t& newKey, const HandleVal_14037bda0& newValue, ScatterEntry_14037bda0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14037bda0;
extern ScatterEntry_14037bda0* FUN_14037ccb0(ScatterTable_14037bda0* table, ScatterEntry_14037bda0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14037bda0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14037bda0* sentinel;

    bool SetAt(ScatterEntry_14037bda0* entries, uint32_t hash, const uint32_t* key, const HandleVal_14037bda0* value);
};

// src: PC_PDB_2019 0x14037bda0
bool ScatterTable_14037bda0::SetAt(ScatterEntry_14037bda0* entries, uint32_t hash, const uint32_t* key, const HandleVal_14037bda0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14037bda0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14037bda0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14037bda0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14037bda0* freeEntry = FUN_14037ccb0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_14037bda0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14037bda0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14037bda0), entry, sizeof(ScatterEntry_14037bda0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14037bda0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14037bda0
