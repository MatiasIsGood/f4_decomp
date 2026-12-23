// src/f4staging/f4blk_141040000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141048080
namespace f4m_141048080 {
extern "C" {
    void FUN_141b10740(void* outHash, const void* keyPtr, uint32_t len, uint32_t seed);
    bool FUN_141049040(void* tbl, void* entries, uint32_t hash, const void* keyPtr, const uint32_t* valPtr, void* outCreated);
    void FUN_14104c630(void* tbl);
}

struct ObjKey_141048080 {
    uint64_t a;
    uint64_t b;
};

struct Entry_141048080 {
    ObjKey_141048080 key;
    uint32_t val;
    uint32_t pad14;
    Entry_141048080* next;
};

struct Table_141048080 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141048080* entries;

    void InsertOrGrow(const ObjKey_141048080& k, const uint32_t& v) {
        uint32_t h;
        bool created;
        FUN_141b10740(&h, &k, sizeof(ObjKey_141048080), 0);
        uint32_t hh = h;
        if (!FUN_141049040(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_14104c630(this);
            } while (!FUN_141049040(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_141048080 {
    uint64_t pad0;
    Table_141048080 tbl;
};

struct DstWrap_141048080 {
    Outer_141048080* inner;
};

struct SrcTable_141048080 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141048080* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141048080
    void ForEachImpl_141048080(DstWrap_141048080* dst);
};

void SrcTable_141048080::ForEachImpl_141048080(DstWrap_141048080* dst) {
    Entry_141048080* cur = NULL;
    Entry_141048080* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_141048080* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_141048080

// @f4 0x1410481b0
namespace f4m_1410481b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09a20(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09aa0(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_140d0a110(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            FUN_140d0a110(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// The save buffer of one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// An object with its instance data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
class BGSObjectInstance {
public:
    // BGSObjectInstance::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_1402f80c0(BGSSaveFormBuffer* buffer);

    void* object;
    void* instanceData;
};

// A hash table: object instances to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        BGSObjectInstance key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e5e79c0612f9fdb6483665cf8b1c3795_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1410481b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e5e79c0612f9fdb6483665cf8b1c3795_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(BGSObjectInstance& key, uint32_t& count)
    {
        key.FUN_1402f80c0(buffer);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveFormBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::FUN_1410481b0<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1410481b0

// @f4 0x1410482a0
namespace f4m_1410482a0 {
struct RegistryEntry;
struct Registry;
struct FallbackRegistry;
struct ThreadRegistry;
struct RegistryOwner;

struct RegistryLock {
    uint64_t state;
};

void FUN_141b10930(RegistryLock*);
void FUN_141b10bf0(RegistryLock*);
void FUN_141047a90(Registry*, RegistryEntry*);
FallbackRegistry* FUN_1404011f0(RegistryOwner*);
ThreadRegistry* FUN_1401a5f80();

struct RegistryRequest {
    ThreadRegistry* context;
    RegistryEntry* entry;
};

void FUN_141047fd0(FallbackRegistry*, const RegistryRequest*);

struct LockHolder {
    RegistryLock* held;

    void Enter(RegistryLock* lock)
    {
        held = lock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (held) {
            FUN_141b10bf0(held);
        }
    }
};

struct RegistryOwner {
    struct LocalRegistry {
        Registry* Entries()
        {
            return reinterpret_cast<Registry*>(reinterpret_cast<char*>(this) + 0x58);
        }

        RegistryLock* Lock()
        {
            return reinterpret_cast<RegistryLock*>(reinterpret_cast<char*>(this) + 0x78);
        }
    };

    LocalRegistry* GetLocalRegistry()
    {
        return *reinterpret_cast<LocalRegistry**>(reinterpret_cast<char*>(this) + 0xf8);
    }

    void FUN_1410482a0(RegistryEntry* entry, bool localOnly);
};

void RegistryOwner::FUN_1410482a0(RegistryEntry* entry, bool localOnly)
{
    LocalRegistry* local = GetLocalRegistry();
    if (local) {
        LockHolder holder;
        holder.Enter(local->Lock());
        FUN_141047a90(local->Entries(), entry);
        holder.Leave();
    } else if (!localOnly) {
        FallbackRegistry* fallback = FUN_1404011f0(this);
        if (fallback) {
            const RegistryRequest request = { FUN_1401a5f80(), entry };
            FUN_141047fd0(fallback, &request);
        }
    }
}
}   // namespace f4m_1410482a0

// @f4 0x1410483c0
namespace f4m_1410483c0 {
// src: PC_PDB_2019 0x1410483c0
// CombatInventory::ForEachItem<<lambda_559f23a03c6176983d45b17483ca12e3> >
// Walks the seven inventory arrays; for every item it builds a BGSObjectInstance
// copy, compares it against the functor's target and stores the hit (or null) in
// the functor's result. Iteration stops as soon as the result is non-null.

// src: RTTI (TBO_InstanceData)
struct InstanceData_1410483c0 {
    virtual void Release(int flags) = 0;
    uint32_t refCount;
};

// src: modding community (BGSObjectInstance)
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& other) throw();
    void* object;
    InstanceData_1410483c0* instanceData;
};

// src: reasoned (CombatInventoryItem: the instance sits at +0x10)
struct CombatItem_1410483c0 {
    uint8_t pad[0x10];
    BGSObjectInstance instance;
};

// src: PC_PDB_2019 (BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>)
struct ItemArray_1410483c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0;
    uint32_t size;
    uint32_t pad1;
};

// src: reasoned (the lambda's captured state)
struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatItem_1410483c0** result;
    BGSObjectInstance* target;
};

// src: PC_PDB_2019 (CombatInventory)
class CombatInventory {
public:
    void* controller;
    ItemArray_1410483c0 arrays[7];

    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3& arFunctor) const;
};

int CombatInventory::ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3& arFunctor) const
{
    int result = 1;
    for (uint32_t index = 0; index < 7 && result == 1; ++index)
    {
        const ItemArray_1410483c0& array = arrays[index];
        CombatItem_1410483c0** begin;
        if (!array.size)
            begin = 0;
        else
            begin = static_cast<CombatItem_1410483c0**>(array.data);
        CombatItem_1410483c0** end;
        if (!array.size)
            end = 0;
        else
            end = static_cast<CombatItem_1410483c0**>(array.data) + array.size;
        for (CombatItem_1410483c0** it = begin; it != end; ++it)
        {
            CombatItem_1410483c0* item = *it;
            BGSObjectInstance temp(item->instance);
            int matched = arFunctor.target->object == temp.object && arFunctor.target->instanceData == temp.instanceData;
            *arFunctor.result = (unsigned char)matched ? item : 0;
            InstanceData_1410483c0* data = temp.instanceData;
            if (data != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&data->refCount)) == 0)
                data->Release(1);
            result = *arFunctor.result == 0;
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_1410483c0

// @f4 0x1410484e0
namespace f4m_1410484e0 {
// Visits a node and its children: a node without children (or marked as a leaf) is handed to the visitor
// directly; otherwise every child is visited in turn until one of them returns something other than 1.

class Unknown1410484e0Visitor;
struct Unknown1410484e0Node;

// The node's child list: an array of node pointers.
struct Unknown1410484e0ChildArray
{
    Unknown1410484e0Node** begin()
    {
        if (!base.size) {
            return 0;
        }
        return static_cast<Unknown1410484e0Node**>(allocator.data);
    }

    Unknown1410484e0Node** end()
    {
        Unknown1410484e0Node** result = 0;
        if (base.size) {
            result = static_cast<Unknown1410484e0Node**>(allocator.data) + base.size;
        }
        return result;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Unknown1410484e0Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1410484e0ChildArray children;
    uint8_t flags;
};

int FUN_141045a90(Unknown1410484e0Visitor* visitor, Unknown1410484e0Node* node);

int FUN_1410484e0(Unknown1410484e0Node* node, void* context, Unknown1410484e0Visitor* visitor)
{
    if (node->children.base.size == 0 || (node->flags & 1) != 0) {
        return FUN_141045a90(visitor, node);
    }

    int result = 1;
    Unknown1410484e0Node** it = node->children.begin();
    Unknown1410484e0Node** end = node->children.end();
    for (; it != end; ++it) {
        result = FUN_1410484e0(*it, context, visitor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410484e0

// @f4 0x141048580
namespace f4m_141048580 {
namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	typedef T* iterator;
	uint32_t GetSize() const { return size; }
	bool empty() const { return size == 0; }
	T* begin() const
	{
		T* p = 0;
		if (size)
			p = (T*)data;
		return p;
	}
	T* end() const
	{
		T* p = 0;
		if (size)
			p = (T*)data + size;
		return p;
	}
};

class BGSEquipSlot;

struct SlotFunctor {
	unsigned int FUN_141045a90(const BGSEquipSlot* apSlot) const;
};

struct ParentFunctor {
};

class BGSEquipSlot : public TESForm {
public:
	BSTArray<BGSEquipSlot*> ParentSlotA;
	unsigned int uiFlags;
	void* pConditionActorValue;

	BSContainer::ForEachResult FUN_1410484e0(const ParentFunctor& arParent, const SlotFunctor& arFunctor) const;
	BSContainer::ForEachResult FUN_141048580(const SlotFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x141048580 (named by its address stand-in; real name BGSEquipSlot::ForEachSlot<lambda>)
BSContainer::ForEachResult BGSEquipSlot::FUN_141048580(const SlotFunctor& arFunctor) const
{
	ParentFunctor parent = {};
	if (!ParentSlotA.empty() && !(uiFlags & 1)) {
		BSContainer::ForEachResult eResult = BSContainer::kContinue;
		BGSEquipSlot* const* it = ParentSlotA.begin();
		BGSEquipSlot* const* itEnd = ParentSlotA.end();
		for (; it != itEnd; ++it) {
			eResult = (*it)->FUN_1410484e0(parent, arFunctor);
			if (eResult != BSContainer::kContinue)
				break;
		}
		return eResult;
	}
	return (BSContainer::ForEachResult)arFunctor.FUN_141045a90(this);
}
}   // namespace f4m_141048580

// @f4 0x1410487f0
namespace f4m_1410487f0 {
struct Target_1410487f0 {
    void* pad;
    void* key;                  // 0x08
};

struct Object_1410487f0;

struct Item_1410487f0;
struct Item_1410487f0 {
    uint8_t pad0[0x10];
    Item_1410487f0* next;       // 0x10
    Object_1410487f0* object;   // 0x18
    int32_t count;              // 0x20
    uint16_t bit0 : 1;
    uint16_t bit1 : 1;
    uint16_t bit2 : 1;
    uint16_t bit3 : 1;

    bool IsBit3() const { return bit3; }
};

struct Owner_1410487f0 {
    uint8_t pad[0x118];
    uint8_t list[8];            // 0x118
};

extern float DAT_142c48d68;

void* FUN_14008a430(Object_1410487f0* object);
float FUN_14008b3b0(Object_1410487f0* object);
void FUN_1401c80e0(void* list, Target_1410487f0* target);

struct Visitor_1410487f0 {
    Target_1410487f0* target;   // 0x00
    float* threshold;           // 0x08
    int32_t* total;             // 0x10
    Owner_1410487f0* owner;     // 0x18

    int Visit(Item_1410487f0* item)
    {
        void* key = target->key;
        if (FUN_14008a430(item->object) == key) {
            float value;
            if (!(0.0f >= *threshold)) {
                value = FUN_14008b3b0(item->object);
                if (!(value > 0.0f))
                    goto add;
            } else {
                value = DAT_142c48d68;
            }
            if (value >= *threshold) {
add:
                *total += item->count;
            }
            if (item->IsBit3())
                FUN_1401c80e0(owner->list, target);
        }
        return 1;
    }
};

struct List_1410487f0 {
    void* pad;
    Item_1410487f0* head;       // 0x08

    int FUN_1410487f0(Visitor_1410487f0* v);
};

int List_1410487f0::FUN_1410487f0(Visitor_1410487f0* v)
{
    int result = 1;
    Item_1410487f0* item = head;
    do {
        if (!item)
            break;
        result = v->Visit(item);
        item = item->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1410487f0

// @f4 0x141048c00
namespace f4m_141048c00 {
// A 16-byte key.
struct PairKey {
    uint64_t first;
    uint64_t second;

    bool operator==(const PairKey& other) const { return first == other.first && second == other.second; }
};

struct PairEntry {
    PairKey key;
    PairEntry* next;
};

struct PairMap {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairEntry* sentinel;
};

struct PairValue;
void FUN_1402f7c20(PairValue* value, PairEntry* entry);

// Looks key up in the hash map's entries and copies the found value out.  src: modding community (BSTHashMap::find)
bool FUN_141048c00(PairMap* map, PairEntry* entries, uint32_t hash, const PairKey* key, PairValue* value) {
    PairEntry* found = 0;
    if (entries) {
        PairEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (*key == entry->key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        FUN_1402f7c20(value, found);
    }
    return result;
}
}   // namespace f4m_141048c00

// @f4 0x141048c80
namespace f4m_141048c80 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_141048c80(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141048c80

// @f4 0x141048ce0
namespace f4m_141048ce0 {
struct Item;

// BSTArray<Item*>.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_141048ce0(Item* const& item) const;
};

// Returns whether the array holds the item.
bool ItemArray::FUN_141048ce0(Item* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<Item**>(data)[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_141048ce0

// @f4 0x141048d40
namespace f4m_141048d40 {
int FUN_1410475b0(void* self, void* arg0, int arg1, void* arg2);

bool FUN_141048d40(void* self, void* arg0, void* arg2)
{
    return FUN_1410475b0(self, arg0, 0, arg2) != -1;
}
}   // namespace f4m_141048d40

// @f4 0x141048d60
namespace f4m_141048d60 {
bool FUN_141048d60(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 16ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 0x0) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_141048d60

// @f4 0x141048dc0
namespace f4m_141048dc0 {
// The game's process-wide heap, and the state word of its guard.  src: reasoned name
// (the same pair every operator delete path in this unit uses).
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* owner, int32_t* lockState);
void FUN_141b0f2e0(void* manager, void* block, bool unaligned);

extern "C" long _InterlockedDecrement(long volatile* value);

// An engine object with a reference count behind its vtable; the first virtual
// slot destroys it.  src: reasoned name (the increment/decrement sites agree)
class RefCounted {
public:
    virtual void Destroy(int dispose);   // +0x00
    volatile long refCount;              // +0x08

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

// One slot of the table's backing store: a key, the reference-counted object the
// slot reports to, and a payload pointer.  src: reasoned name
struct TableEntry {
    uint64_t key;          // +0x00
    RefCounted* owner;     // +0x08
    void* payload;         // +0x10
};

// A hash table that keeps its slots in one heap block.  src: reasoned name
// (bucket count at +0x04, slots at +0x20, as the neighbouring lookups read them)
class EntryTable {
public:
    uint32_t unk00;    // +0x00
    uint32_t count;    // +0x04
    uint32_t unk08;    // +0x08
    uint32_t unk0C;    // +0x0C
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t unk18;    // +0x18
    uint32_t unk1C;    // +0x1C
    TableEntry* entries;   // +0x20

    void FUN_141048dc0(void (*visitor)(TableEntry*, uint64_t*), bool freeStorage);
};

// Visits every occupied slot, drops its reference, and optionally frees the
// backing store.
void EntryTable::FUN_141048dc0(void (*visitor)(TableEntry*, uint64_t*), bool freeStorage)
{
    TableEntry* entry = this->entries;
    if (entry) {
        uint32_t remaining = this->count;
        while (remaining--) {
            if (entry->payload) {
                visitor(entry, &entry->key);
                entry->payload = 0;
                if (entry->owner) {
                    entry->owner->Release();
                }
            }
            ++entry;
        }
        if (freeStorage) {
            TableEntry* block = this->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, block, false);
            this->count = 0;
            this->entries = 0;
        }
    } else {
        this->count = 0;
    }
    this->unk08 = this->count;
    this->unk0C = this->count;
}
}   // namespace f4m_141048dc0

// @f4 0x141048ea0
namespace f4m_141048ea0 {
// addr: 0x141048ea0
// src: public symbol name, PC_PDB_2019 0x141048ea0

struct RefCounted_141048ea0
{
    virtual void Release(int flags) = 0;

    long refCount;                  
    uint64_t unk10;                 
};

struct MapEntry_141048ea0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    RefCounted_141048ea0* ref;      
    uint64_t unk10;                 
    uint64_t unk18;                 
};

struct HashMap_141048ea0
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    uint64_t unk18;                 
    MapEntry_141048ea0* buckets;    
};

typedef void (*EntryCallback_141048ea0)(MapEntry_141048ea0* entry, uint64_t* value);

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern int DAT_1438cce00;
    void FUN_141b0f450(void* global, int* flag);
    void FUN_141b0f2e0(void* global, void* block, bool mode);
}

void FUN_141048ea0(HashMap_141048ea0* map, EntryCallback_141048ea0 callback, bool freeBuckets)
{
    MapEntry_141048ea0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk18 != 0) {
                    callback(entry, &entry->unk10);
                    RefCounted_141048ea0* ref = entry->ref;
                    entry->unk18 = 0;
                    if (ref != 0) {
                        if (_InterlockedDecrement(&ref->refCount) == 0)
                            ref->Release(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141048ea0

// @f4 0x141048f80
namespace f4m_141048f80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b010(void* apThis);

void FUN_141048f80(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b010(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141048f80

// @f4 0x141048fc0
namespace f4m_141048fc0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_141046b80(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141046c50(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141048fc0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_141046b80(list, key, 0, last);
            if (found != 0) {
                FUN_141046c50(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141046c50(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141048fc0
