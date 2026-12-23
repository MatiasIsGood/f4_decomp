// src/f4staging/f4blk_140260000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140264050
namespace f4m_140264050 {
struct Local18;

struct Local18
{
	unsigned __int64 u0;
};

extern unsigned char DAT_1436de2a8;
void FUN_1402648e0(unsigned __int64, void*);

void FUN_140264050(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	if (DAT_1436de2a8)
	{
	kLocal18.u0 = auiArg0;
	FUN_1402648e0(auiArg1, &kLocal18);
	}
}
}   // namespace f4m_140264050

// @f4 0x140264090
namespace f4m_140264090 {
// An object whose reference count sits after its vtable.
struct RefCountedObject
{
    void* vtable;
    long referenceCount;
};

// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    RefCountedObject** entries;
    uint32_t capacity;
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayCollector
{
    ScrapArray* results;
};

// Appends the object to the collector's array and takes a reference on it.
uint32_t FUN_140264090(ArrayCollector* collector, RefCountedObject* object)
{
    ScrapArray* array = collector->results;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(RefCountedObject*));
    if (index != UINT32_MAX)
    {
        RefCountedObject** slot = array->entries + index;
        if (slot)
        {
            *slot = object;
            if (object)
            {
                _InterlockedIncrement(&object->referenceCount);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140264090

// @f4 0x140264110
namespace f4m_140264110 {
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rkPointer)
    {
        if (m_pObject != rkPointer.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = rkPointer.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace NVFlex
{
    class DebrisInstanceNode : public NiAVObject
    {
    public:
        char pad010[0x130];
        unsigned __int64 uiKey;   // 0x140
    };

    class DebrisInstanceGroup : public NiAVObject
    {
    public:
        void Remove(DebrisInstanceNode* apInstance) throw();

        unsigned int GetNumInstances() const { return uiNumInstances; }

        char pad010[0x190];
        unsigned int uiNumInstances;   // 0x1a0
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// NVFlex::DebrisInstanceNode::ms_RTTI
extern const NiRTTI DAT_1467230e8;

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode) throw();
};

// TaskQueueInterface singleton instance
extern TaskQueueInterface* DAT_145ac64f0;

struct DebrisGroupEntry
{
    unsigned __int64 uiKey;
    NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
    DebrisGroupEntry* pNext;
};

struct AlwaysMatchFunctor
{
};

class DebrisGroupMap;
struct DebrisGroupEntry;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>
bool FUN_140264300(DebrisGroupMap* apMap, DebrisGroupEntry* apEntries, unsigned int auiCRC, const unsigned __int64& arKey, AlwaysMatchFunctor& arFunctor) throw();

class DebrisGroupMap
{
public:

    __forceinline DebrisGroupEntry* Find(unsigned __int64 auiKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
        DebrisGroupEntry* pFound = 0;
        if (pEntries)
        {
            DebrisGroupEntry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const unsigned __int64& arKey, NiPointer<NVFlex::DebrisInstanceGroup>& arGroup) const
    {
        DebrisGroupEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arGroup = pEntry->spGroup;
        return bFound;
    }

    __forceinline bool Remove(const unsigned __int64& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        AlwaysMatchFunctor kFunctor;
        return FUN_140264300(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    DebrisGroupEntry* pSentinel;   // 0x10
    void* pAllocatorPad;        // 0x18
    DebrisGroupEntry* pEntries;    // 0x20
};

class DebrisInstanceManager
{
public:
    char pad000[0x28];
    DebrisGroupMap kGroups;   // 0x28
};

struct lambda_1ae946bbfd6cd9a0091b8d83c51cf854
{
    DebrisInstanceManager* pThis;

    int operator()(NiAVObject* node) const throw();
};

// src: PC_PDB_2019 0x140264110
int lambda_1ae946bbfd6cd9a0091b8d83c51cf854::operator()(NiAVObject* node) const throw()
{
    if (!node || node->GetRTTI() != &DAT_1467230e8)
        return 0;

    NVFlex::DebrisInstanceNode* pInstance = static_cast<NVFlex::DebrisInstanceNode*>(node);
    pInstance->IncRefCount();
    {
        NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
        if (pThis->kGroups.GetAt(pInstance->uiKey, spGroup))
        {
            spGroup->Remove(pInstance);
            if (spGroup->GetNumInstances() == 0)
            {
                unsigned __int64 uiKey = pInstance->uiKey;
                pThis->kGroups.Remove(uiKey);
                DAT_145ac64f0->QueueNodeDetach(spGroup);
            }
        }
    }
    pInstance->DecRefCount();
    return 2;
}
}   // namespace f4m_140264110

// @f4 0x140264290
namespace f4m_140264290 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140264290(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140264290

// @f4 0x140264300
namespace f4m_140264300 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

    bool ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred);
};

// src: PC_PDB_2019 0x140264300
bool ScatterTable_140739580::ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred) {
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
}   // namespace f4m_140264300

// @f4 0x140264450
namespace f4m_140264450 {
// FUN_140264450: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); NiRefObject and
// NiPointer after CommonLibF4 (NiSmartPointer.h, NiRefObject.h).

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (old != ptr)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        NiPointer<NiRefObject> value;
        Entry* next;
    };

    bool FUN_140264450(Entry* table, uint32_t hash, const uint64_t& key, NiPointer<NiRefObject>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::FUN_140264450(Entry* table, uint32_t hash, const uint64_t& key,
                                 NiPointer<NiRefObject>& value) const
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
}   // namespace f4m_140264450

// @f4 0x1402644f0
namespace f4m_1402644f0 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            held->DecRefCount();
        }
    }

    T* object;
};

namespace NVFlex {
// src: PC_PDB_2019
class DebrisInstanceGroup : public NiRefObject {
};
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x1402644f0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint64_t>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(uint64_t const&, NiPointer<NVFlex::DebrisInstanceGroup> const&), bool freeEntries);
}   // namespace f4m_1402644f0

// @f4 0x1402645c0
namespace f4m_1402645c0 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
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

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* FUN_1402654f0(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = FUN_1402654f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402645c0

// @f4 0x140264790
namespace f4m_140264790 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140265650(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402645c0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140264790(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402645c0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140265650(table);
    }
}
}   // namespace f4m_140264790

// @f4 0x140264820
namespace f4m_140264820 {
struct Node_140264820;
struct Leaf_140264820;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140264820 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140264820* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140264820* AsLeaf();
};

struct Node_140264820 {
    uint8_t unk00[0x128];
    Object_140264820** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140264090(void* visitor, Leaf_140264820* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_140264820(Object_140264820* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140264820* leaf = object->AsLeaf()) {
            result = FUN_140264090(visitor, leaf);
        } else if (Node_140264820* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140264820* child = node->children[i];
                result = FUN_140264820(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140264820

// @f4 0x1402648e0
namespace f4m_1402648e0 {
// FUN_1402648e0: walks a scene graph depth first. Each node is handed to FUN_140264110 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_140264110(Visitor* visitor, NiNode* node);

uint32_t FUN_1402648e0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_140264110(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1402648e0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402648e0

// @f4 0x1402649a0
namespace f4m_1402649a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402649a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402649a0* FUN_1402649a0();
};

extern void FUN_141b10d00(void*);

Cls1402649a0* Cls1402649a0::FUN_1402649a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402649a0

// @f4 0x1402649d0
namespace f4m_1402649d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402649d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402649d0* FUN_1402649d0();
};

extern void FUN_141b10d00(void*);

Cls1402649d0* Cls1402649d0::FUN_1402649d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402649d0

// @f4 0x140264c60
namespace f4m_140264c60 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<BSGeometry>, BSScrapArrayAllocator>
struct NiPointerBSGeometryArray : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140264c60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometryArray::FUN_140264c60()
{
    if (data) {
        NiPointer<BSGeometry>* items = (NiPointer<BSGeometry>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometry>();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140264c60

// @f4 0x140264d30
namespace f4m_140264d30 {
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
void FUN_1402655c0(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140264d30(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_1402655c0(pEntry, &pEntry->value);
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
}   // namespace f4m_140264d30

// @f4 0x140264ef0
namespace f4m_140264ef0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140264ef0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140264ef0

// @f4 0x140264f30
namespace f4m_140264f30 {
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
RefCell42a* FUN_140264f30(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140264f30
