// src/f4staging/f4blk_140730000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1407390d0
namespace f4m_1407390d0 {
// src: PC_PDB_2019, pointer hashing overload
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}

class NiAVObject;
class ProcessLists;

// src: PC_PDB_2019, temporary effect hierarchy
class BSTempEffect : public NiRefObject
{
};

class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearEffectForWeapon(NiAVObject* apWeapon3D);
};

// src: reasoned names for the weapon blood table specialization
struct WeaponBloodEntry
{
    NiAVObject* weapon;
    BSTempEffectWeaponBlood* effect;
    WeaponBloodEntry* next;
};

struct AlwaysMatchFunctor
{
};

struct WeaponBloodTable
{
    unsigned int entryCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFreeIndex;
    WeaponBloodEntry* endOfChain;
    void* allocator;
    WeaponBloodEntry* entries;

    static unsigned int HashKey(NiAVObject* const& weapon)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(weapon), 0);
        return hash;
    }

    bool RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey);

    WeaponBloodEntry* FindEntry(NiAVObject* weapon) const
    {
        const unsigned int hash = HashKey(weapon);
        WeaponBloodEntry* found = nullptr;
        if (entries) {
            WeaponBloodEntry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->weapon == weapon) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool GetAt(NiAVObject* const& weapon, BSTempEffectWeaponBlood*& effect,
        NiAVObject*& removalKey) const
    {
        WeaponBloodEntry* entry = FindEntry(weapon);
        bool found = entry != nullptr;
        if (found) {
            if (entry->effect) {
                effect = entry->effect;
                entry->effect->IncRefCount();
                removalKey = weapon; // Q14: Keep the weapon lookup and removal keys in step after acquisition.
            }
        }
        return found;
    }
};

extern WeaponBloodTable DAT_143743c90;
extern ProcessLists* DAT_1458cee98;
bool FUN_140739580(WeaponBloodTable* table, WeaponBloodEntry* entries, unsigned int hash,
    NiAVObject* const& weapon, AlwaysMatchFunctor& match);
void FUN_140f0d940(ProcessLists* lists, BSTempEffect* effect);

inline bool WeaponBloodTable::RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey)
{
    AlwaysMatchFunctor match;
    return FUN_140739580(this, entries, HashKey(hashKey), weapon, match);
}

// src: PC_PDB_2019 0x1407390d0
void BSTempEffectWeaponBlood::ClearEffectForWeapon(NiAVObject* apWeapon3D)
{
    BSTempEffectWeaponBlood* effect = nullptr;
    NiAVObject* removalKey = apWeapon3D;
    if (DAT_143743c90.GetAt(apWeapon3D, effect, removalKey)) {
        DAT_143743c90.RemoveAt(apWeapon3D, removalKey);
        FUN_140f0d940(DAT_1458cee98, effect);
        if (effect)
            effect->DecRefCount();
    }
}
}   // namespace f4m_1407390d0

// @f4 0x1407391d0
namespace f4m_1407391d0 {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject;

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    typedef T element_type;
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTempEffect, reduced)
class BSTempEffect : public NiRefObject
{
};

// src: PC_PDB_2019 (BSTempEffectWeaponBlood, reduced)
class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearAllEffects();
};

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>, key/value form)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>, reduced)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    void ForEach(Functor& aFunctor) const { ForEachImpl(aFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const;

public:
    char unk00[0x4];           // 00
    unsigned int uiSize;       // 04 capacity, a power of two
    unsigned int uiFree;       // 08
    unsigned int uiLastFree;   // 0c
    entry_type* pTerminator;   // 10
    char unk18[8];             // 18
    entry_type* pTable;        // 20
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const mapped_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (this->pTable)
        {
            entry_type* pEntry = this->pTable;
            unsigned int uiCount = this->uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    typename mapped_type::element_type* pValue = pEntry->value.m_pObject;
                    pEntry->pNext = 0;
                    if (pValue)
                        pValue->DecRefCount();
                }
                ++pEntry;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<NiAVObject*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*,
                                                                                                     NiPointer<BSTempEffectWeaponBlood>,
                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                    8> >
    WeaponBloodMap;

// the weapon blood effects by weapon geometry
extern WeaponBloodMap DAT_143743c90;

// per-effect callback run on every entry before the map is emptied (unbound)
BSContainer::ForEachResult FUN_140739520(NiAVObject* apWeapon, BSTempEffectWeaponBlood* apEffect);

// src: PC_PDB_2019 0x1407391d0
void BSTempEffectWeaponBlood::ClearAllEffects()
{
    DAT_143743c90.ForEach(FUN_140739520);
    DAT_143743c90.Clear();
}
}   // namespace f4m_1407391d0

// @f4 0x1407393a0
namespace f4m_1407393a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cfde18[];
void FUN_14072e5f0(void*);
void FUN_14281cc10(void*, int);

void FUN_1407393a0(Object* apArg1)
{
    apArg1->m0 = DAT_142cfde18;
    FUN_14281cc10(apArg1->m30, 0);
    if (apArg1->m30 != 0)
    {
        Object2* value2 = apArg1->m30;
        apArg1->m30 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object2* value4 = apArg1->m30;
        long count1 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count1 == 0)
        {
            value4->vf1();
        }
    }
    FUN_14072e5f0(apArg1);
}
}   // namespace f4m_1407393a0

// @f4 0x140739510
namespace f4m_140739510 {
// src: RTTI .?AVBSTempEffectWeaponBlood@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectWeaponBlood {
public:
    virtual uint32_t FUN_140739510();  // vtable slot 47
};

// Returns the constant 1 for this class.
uint32_t BSTempEffectWeaponBlood::FUN_140739510()
{
    return 1;
}
}   // namespace f4m_140739510

// @f4 0x140739520
namespace f4m_140739520 {
extern void* DAT_1458cee98;
void FUN_140f0d940(void*);

int FUN_140739520()
{
    FUN_140f0d940(DAT_1458cee98);
    return 1;
}
}   // namespace f4m_140739520

// @f4 0x140739540
namespace f4m_140739540 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140739540: hash a 64-bit value with the supplied seed.
uint32_t FUN_140739540(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140739540

// @f4 0x140739560
namespace f4m_140739560 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140739560(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140739560

// @f4 0x140739580
namespace f4m_140739580 {
struct RefObj_140739580 {
    virtual ~RefObj_140739580();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140739580 {
    RefObj_140739580* ptr;

    __forceinline ~NiPtr_140739580() {
        RefObj_140739580* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140739580 {
    uint64_t key;
    NiPtr_140739580 value;
    ScatterEntry_140739580* next;

    __forceinline ~ScatterEntry_140739580() {
        next = 0;
    }
};

struct AlwaysMatch_140739580 {};

struct ScatterTable_140739580 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140739580* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred);
};

// src: PC_PDB_2019 0x140739580
bool ScatterTable_140739580::ConditionalRemoveAt(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140739580* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140739580* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140739580* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140739580();
                    } else {
                        cur->~ScatterEntry_140739580();
                        memcpy_s(cur, sizeof(ScatterEntry_140739580), next, sizeof(ScatterEntry_140739580));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140739580

// @f4 0x1407396b0
namespace f4m_1407396b0 {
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

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI
class NiAVObject;

// A blood effect of a weapon.  src: RTTI
class BSTempEffectWeaponBlood;

// A hash table: objects to blood effects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BloodTable {
public:
    struct Entry {
        NiAVObject* key;
        NiPointer<BSTempEffectWeaponBlood> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1407396b0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BloodTable::FUN_1407396b0<BSContainer::ForEachResult(NiAVObject*, BSTempEffectWeaponBlood*)>(BSContainer::ForEachResult (&functor)(NiAVObject*, BSTempEffectWeaponBlood*))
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
}   // namespace f4m_1407396b0

// @f4 0x140739750
namespace f4m_140739750 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140739750
{
    NiRefObject* object;

    RefPtr_140739750& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140739750& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140739750& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140739750

// @f4 0x1407397f0
namespace f4m_1407397f0 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1407397f0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1407397f0
{
public:
	virtual ~RefObject_1407397f0();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1407397f0
{
	RefObject_1407397f0* m_object;

	~RefPointer_1407397f0()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1407397f0
{
	void* m_key;                        // 00
	RefPointer_1407397f0 m_value;       // 08
	HashMapEntry_1407397f0* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1407397f0
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1407397f0* m_entries;  // 20

	void FUN_1407397f0(void (*a_visit)(HashMapEntry_1407397f0*, RefPointer_1407397f0*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1407397f0::FUN_1407397f0(void (*a_visit)(HashMapEntry_1407397f0*, RefPointer_1407397f0*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1407397f0* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1407397f0* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1407397f0* entries = m_entries;
			GetMemoryManager_1407397f0().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1407397f0

// @f4 0x1407398c0
namespace f4m_1407398c0 {
struct NiRefObj_1407398c0 {
    virtual ~NiRefObj_1407398c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1407398c0 {
    NiRefObj_1407398c0* ptr;

    __forceinline NiPtr_1407398c0& operator=(const NiPtr_1407398c0& other) {
        NiRefObj_1407398c0* old = ptr;
        NiRefObj_1407398c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1407398c0(const NiPtr_1407398c0& other) : ptr(other.ptr) {
        NiRefObj_1407398c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1407398c0 {
    uint64_t key;
    NiPtr_1407398c0 value;
    ScatterEntry_1407398c0* next;

    ScatterEntry_1407398c0(const uint64_t& newKey, const NiPtr_1407398c0& newValue, ScatterEntry_1407398c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1407398c0;
extern ScatterEntry_1407398c0* FUN_14073a2d0(ScatterTable_1407398c0* table, ScatterEntry_1407398c0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1407398c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407398c0* sentinel;

    bool SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value);
};

// src: PC_PDB_2019 0x1407398c0
bool ScatterTable_1407398c0::SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407398c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407398c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407398c0* freeEntry = FUN_14073a2d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1407398c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1407398c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407398c0), entry, sizeof(ScatterEntry_1407398c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407398c0

// @f4 0x140739a90
namespace f4m_140739a90 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1407398c0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_14073a440(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140739a90(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1407398c0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_14073a440(table);
    }
}
}   // namespace f4m_140739a90

// @f4 0x140739d00
namespace f4m_140739d00 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_14073a3e0(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140739d00(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_14073a3e0(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140739d00

// @f4 0x140739e70
namespace f4m_140739e70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140739e70(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140739e70

// @f4 0x140739eb0
namespace f4m_140739eb0 {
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
RefCell42a* FUN_140739eb0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140739eb0

// @f4 0x140739f50
namespace f4m_140739f50 {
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

void* FUN_140739f50(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140739f50

// @f4 0x140739fc0
namespace f4m_140739fc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407393a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140739fc0(void* apArg1, int apArg2)
{
    FUN_1407393a0(apArg1, apArg2);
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
}   // namespace f4m_140739fc0
