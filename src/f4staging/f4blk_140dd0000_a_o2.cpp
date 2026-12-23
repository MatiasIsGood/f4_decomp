// src/f4staging/f4blk_140dd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140dda020
namespace f4m_140dda020 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 26 of the actor flags: the actor is a teammate of the player)
    bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by ActorRefHolder below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatTarget, the element of CombatGroup::TargetArray)
// src: reasoned layout (0xd0 bytes by the stride of the array, the target's actor handle first)
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;         // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after TargetArray are not used here)
class CombatGroup
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachTargetT(const F& arFunctor, Actor* apIgnoreTarget) const;

    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
};

// The player as a reference.
extern TESObjectREFR* DAT_1459d6fd0;

// src: reasoned name (whether the actor is the player or one of the player's teammates)
// Q14: the test is a bool helper that the closure turns into its answer; written straight into the closure's
// conditional, the compiler folds the bool away and the answer is set without the separate yes/no value.
inline bool IsPlayerOrTeammate(const Actor* apActor)
{
    return apActor == DAT_1459d6fd0 || apActor->IsPlayerTeammate();
}

// src: reasoned name (holds a looked-up actor: the lookup's own pointer, then the owning copy that drops the
// reference when the holder goes out of scope)
// Q14: the lookup's pointer and the owning copy are two members of one holder in memory; with the owning copy kept
// apart from the lookup (an inline lookup returning the pointer, then a scoped owner), the copy lives in a register
// and the stack frame comes out smaller.
class ActorRefHolder
{
public:
    explicit ActorRefHolder(BSPointerHandle<Actor> ahandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahandle, spref);
        pObject = spref.m_pObject;
    }
    ~ActorRefHolder()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator Actor*() const { return pObject; }

    NiPointer<Actor> spref;
    Actor* pObject;
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Actor.cpp: nothing captured)
struct lambda_ffaa28360c355760ed27f166aba0242c
{
    // Stop at the first target that is the player or one of the player's teammates.
    BSContainer::ForEachResult operator()(Actor* apTarget) const
    {
        return IsPlayerOrTeammate(apTarget) ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140dda020
template <>
BSContainer::ForEachResult CombatGroup::ForEachTargetT<const lambda_ffaa28360c355760ed27f166aba0242c>(
    const lambda_ffaa28360c355760ed27f166aba0242c& arFunctor, Actor* apIgnoreTarget) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < TargetArray.GetSize() && eResult == BSContainer::kContinue; ++i) {
        ActorRefHolder sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget != apIgnoreTarget)
            eResult = arFunctor(sptarget);
    }
    return eResult;
}
}   // namespace f4m_140dda020

// @f4 0x140dda100
namespace f4m_140dda100 {
int FUN_140db0fc0(void* owner, void* item);

struct Rec140dda100 {
    char data[80];
};

class Container140dda100 {
public:
    void* unk00;
    void* unk08;
    Rec140dda100* items;  // +0x10: array of 80-byte records
    void* unk18;
    unsigned int count;   // +0x20

    void FUN_140dda100(void** arg);
};

void Container140dda100::FUN_140dda100(void** arg)
{
    int ret = 1;
    for (unsigned int i = 0; i < count; i++) {
        if (ret != 1)
            break;
        ret = FUN_140db0fc0(*arg, &items[i]);
    }
}
}   // namespace f4m_140dda100

// @f4 0x140dda530
namespace f4m_140dda530 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140dda530(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140dda530

// @f4 0x140dda5a0
namespace f4m_140dda5a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140dda5a0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140dda5a0

// @f4 0x140dda610
namespace f4m_140dda610 {
// A chain entry of the bucket map: the key, the value and the next entry.
struct MapNode {
    uint64_t key;      // 0x00
    void* value;       // 0x08
    MapNode* next;     // 0x10
};

// The part of the map the lookup reads: the bucket count and the chain terminator.
struct MapTable {
    char pad00[4];
    uint32_t capacity;  // 0x04
    char pad08[8];
    MapNode* end;       // 0x10
};

// A reference-counted object; the count sits at +8, behind the vtable.
// src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(uint32_t flags) = 0;
    volatile long refCount;  // 0x08
};

// The owning slot the found value is copied into.
struct RefPointer {
    RefCountedObject* object;  // 0x00
};

// Copies a reference into the slot, keeping the reference counts right.  src: reasoned name
static inline void AssignRef(RefPointer* slot, RefCountedObject* object)
{
    RefCountedObject* old = slot->object;
    if (object != old) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        slot->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}

// Looks a key up in the bucket chain and copies the stored reference out.  src: reasoned name
bool FUN_140dda610(MapTable* self, MapNode* buckets, uint32_t hash, const uint64_t* key, RefPointer* out)
{
    MapNode* result = 0;
    if (buckets != NULL) {
        uint64_t index = (uint64_t)(self->capacity - 1) & hash;
        MapNode* node = &buckets[index];
        if (node != 0 && node->next != 0) {
            uint64_t wanted = *key;
            do {
                if (node->key == wanted) {
                    result = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != self->end);
        }
    }

    bool found = result != 0;
    if (found)
        AssignRef(out, (RefCountedObject*)result->value);
    return found;
}
}   // namespace f4m_140dda610

// @f4 0x140dda6b0
namespace f4m_140dda6b0 {
// FUN_140dda6b0: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool FUN_140dda6b0(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_140dda6b0(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140dda6b0

// @f4 0x140dda860
namespace f4m_140dda860 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMovementDataChangedEvent>*, BSTEventSink<BSMovementDataChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMovementDataChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMovementDataChangedEvent* a, const BSTEventSinkBSMovementDataChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& array, BSTEventSinkBSMovementDataChangedEvent*& key, BSTEventSinkBSMovementDataChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSMovementDataChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dda860

// @f4 0x140dda8c0
namespace f4m_140dda8c0 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& array, BSTEventSinkBSMovementDataChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMovementDataChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dda8c0

// @f4 0x140dda920
namespace f4m_140dda920 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSubGraphActivationUpdate>*, BSTEventSink<BSSubGraphActivationUpdate>*>: tells whether two items are the same.
struct BSTEventSinkBSSubGraphActivationUpdateEqualFunctor {
    bool operator()(const BSTEventSinkBSSubGraphActivationUpdate* a, const BSTEventSinkBSSubGraphActivationUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& array, BSTEventSinkBSSubGraphActivationUpdate*& key, BSTEventSinkBSSubGraphActivationUpdateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dda920

// @f4 0x140dda980
namespace f4m_140dda980 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& array, BSTEventSinkBSSubGraphActivationUpdate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dda980

// @f4 0x140dda9e0
namespace f4m_140dda9e0 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorItemEquipped::Event>*, BSTEventSink<ActorItemEquipped::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorItemEquipped_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorItemEquipped_Event* a, const BSTEventSinkActorItemEquipped_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& array, BSTEventSinkActorItemEquipped_Event*& key, BSTEventSinkActorItemEquipped_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorItemEquipped_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140dda9e0

// @f4 0x140ddaa40
namespace f4m_140ddaa40 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& array, BSTEventSinkActorItemEquipped_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorItemEquipped_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddaa40

// @f4 0x140ddaaa0
namespace f4m_140ddaaa0 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorKill::Event>*, BSTEventSink<ActorKill::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorKill_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorKill_Event* a, const BSTEventSinkActorKill_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& array, BSTEventSinkActorKill_Event*& key, BSTEventSinkActorKill_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorKill_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddaaa0

// @f4 0x140ddab00
namespace f4m_140ddab00 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& array, BSTEventSinkActorKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddab00

// @f4 0x140ddab60
namespace f4m_140ddab60 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AssaultCrime::Event>*, BSTEventSink<AssaultCrime::Event>*>: tells whether two items are the same.
struct BSTEventSinkAssaultCrime_EventEqualFunctor {
    bool operator()(const BSTEventSinkAssaultCrime_Event* a, const BSTEventSinkAssaultCrime_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& array, BSTEventSinkAssaultCrime_Event*& key, BSTEventSinkAssaultCrime_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAssaultCrime_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddab60

// @f4 0x140ddabc0
namespace f4m_140ddabc0 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& array, BSTEventSinkAssaultCrime_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAssaultCrime_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddabc0

// @f4 0x140ddac20
namespace f4m_140ddac20 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AttachReference::Event>*, BSTEventSink<AttachReference::Event>*>: tells whether two items are the same.
struct BSTEventSinkAttachReference_EventEqualFunctor {
    bool operator()(const BSTEventSinkAttachReference_Event* a, const BSTEventSinkAttachReference_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& array, BSTEventSinkAttachReference_Event*& key, BSTEventSinkAttachReference_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAttachReference_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddac20

// @f4 0x140ddac80
namespace f4m_140ddac80 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& array, BSTEventSinkAttachReference_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAttachReference_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddac80

// @f4 0x140ddace0
namespace f4m_140ddace0 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DisarmedEvent::Event>*, BSTEventSink<DisarmedEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDisarmedEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDisarmedEvent_Event* a, const BSTEventSinkDisarmedEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& array, BSTEventSinkDisarmedEvent_Event*& key, BSTEventSinkDisarmedEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDisarmedEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddace0

// @f4 0x140ddad40
namespace f4m_140ddad40 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& array, BSTEventSinkDisarmedEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDisarmedEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddad40

// @f4 0x140ddada0
namespace f4m_140ddada0 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FactionRankChange::Event>*, BSTEventSink<FactionRankChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkFactionRankChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkFactionRankChange_Event* a, const BSTEventSinkFactionRankChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& array, BSTEventSinkFactionRankChange_Event*& key, BSTEventSinkFactionRankChange_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFactionRankChange_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddada0

// @f4 0x140ddae00
namespace f4m_140ddae00 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& array, BSTEventSinkFactionRankChange_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFactionRankChange_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddae00

// @f4 0x140ddae60
namespace f4m_140ddae60 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GrandTheftHorse::Event>*, BSTEventSink<GrandTheftHorse::Event>*>: tells whether two items are the same.
struct BSTEventSinkGrandTheftHorse_EventEqualFunctor {
    bool operator()(const BSTEventSinkGrandTheftHorse_Event* a, const BSTEventSinkGrandTheftHorse_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& array, BSTEventSinkGrandTheftHorse_Event*& key, BSTEventSinkGrandTheftHorse_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkGrandTheftHorse_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddae60

// @f4 0x140ddaec0
namespace f4m_140ddaec0 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& array, BSTEventSinkGrandTheftHorse_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGrandTheftHorse_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddaec0

// @f4 0x140ddaf20
namespace f4m_140ddaf20 {
// BSTArray of pointers: heap block at offset 0, element count at 0x10.
struct PointerArray {
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

// src: reasoned from loop semantics - linear search of a pointer array for a value
bool PointerArrayContains(const PointerArray* array, void* const* value)
{
    uint32_t count = array->size;
    uint32_t i = 0;
    int index = -1;
    while (i < count && index == -1) {
        if (static_cast<void* const*>(array->data)[i] == *value) {
            index = static_cast<int>(i);
        }
        ++i;
    }
    return index != -1;
}
}   // namespace f4m_140ddaf20

// @f4 0x140ddaf80
namespace f4m_140ddaf80 {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMurderCrime_EventPtrArray& array, BSTEventSinkMurderCrime_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMurderCrime_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddaf80

// @f4 0x140ddafe0
namespace f4m_140ddafe0 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTEventSink<bhkCharacterMoveFinishEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterMoveFinishEvent* a, const BSTEventSinkBhkCharacterMoveFinishEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& array, BSTEventSinkBhkCharacterMoveFinishEvent*& key, BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ddafe0
