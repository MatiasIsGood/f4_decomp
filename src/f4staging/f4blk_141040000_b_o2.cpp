// src/f4staging/f4blk_141040000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x14104b090
namespace f4m_14104b090 {
struct Matcher_14104b090 {
    char pad0[8];
    uint16_t flags;
    uint16_t required;

    int Check(uint16_t mask);
    uint8_t FUN_14104b090(uint16_t mask);
};

int FUN_14104d8b0(Matcher_14104b090* self, uint16_t mask);

int Matcher_14104b090::Check(uint16_t mask)
{
    uint16_t req = required;
    if (req)
        return (req & mask) == req;
    if (!(flags & mask) && FUN_14104d8b0(this, mask) != 1)
        return 0;
    return 1;
}
uint8_t Matcher_14104b090::FUN_14104b090(uint16_t mask)
{
    return Check(mask);
}
}   // namespace f4m_14104b090

// @f4 0x14104b0f0
namespace f4m_14104b0f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14104b0f0(bool enable);
};

void NiCamera::FUN_14104b0f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b0f0

// @f4 0x14104b120
namespace f4m_14104b120 {
extern "C" void FUN_141b11be0(void* self);

struct Cls_14104b120 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x7f8];
    uint32_t unk808;
};

extern "C" void FUN_14104b120(Cls_14104b120* self, uint8_t flag)
{
    void* p;
    if (self->flags & 0x80000000U) {
        p = &self->data;
    } else {
        p = self->data;
    }
    if (p != nullptr) {
        if (flag != 0) {
            FUN_141b11be0(self);
        }
        self->unk808 = 0;
    }
}
}   // namespace f4m_14104b120

// @f4 0x14104b160
namespace f4m_14104b160 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14104b160(bool enable);
};

void NiCamera::FUN_14104b160(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b160

// @f4 0x14104b190
namespace f4m_14104b190 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14104b190(bool enable);
};

void NiCamera::FUN_14104b190(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b190

// @f4 0x14104b1c0
namespace f4m_14104b1c0 {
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
class CombatInventoryItem : public NiRefObject {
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

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerCombatInventoryItemArray::Clear(bool freeMemory)
{
    if (data) {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14104b1c0

// @f4 0x14104b240
namespace f4m_14104b240 {
struct RefBase_14104b240 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_14104b240 {
    RefBase_14104b240* obj;
};
struct Elem16_14104b240 {
    RefBase_14104b240* obj;
    uint64_t unk08;
};

struct ScrapArr_14104b240 {
    Elem16_14104b240* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_14104b240(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_14104b240::FUN_14104b240(bool freeMem) {
    Elem16_14104b240* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_14104b240

// @f4 0x14104b2e0
namespace f4m_14104b2e0 {
class RefObj_14104b2e0
{
public:
    virtual void* DeleteThis(uint32_t flags) throw();
    volatile long refCount;   // 0x08
};

struct Entry_14104b2e0
{
    void* key;               // 0x00
    RefObj_14104b2e0* ref;   // 0x08
    char value[8];           // 0x10
    void* used;              // 0x18
};

void FUN_14104c310(Entry_14104b2e0* entry, void* value) throw();

class Table_14104b2e0
{
public:
    void FUN_14104b2e0();

    char pad0[0xc];
    uint32_t count;           // 0x0c
    uint32_t count2;          // 0x10
    uint32_t count3;          // 0x14
    char pad18[0x10];
    Entry_14104b2e0* entries; // 0x28
};

void Table_14104b2e0::FUN_14104b2e0()
{
    Entry_14104b2e0* it = entries;
    if (it) {
        uint32_t n = count;
        while (n) {
            --n;
            if (it->used) {
                FUN_14104c310(it, it->value);
                it->used = 0;
                RefObj_14104b2e0* r = it->ref;
                if (r && _InterlockedDecrement(&r->refCount) == 0)
                    r->DeleteThis(1);
            }
            ++it;
        }
    } else {
        count = 0;
    }
    count2 = count;
    count3 = count;
}
}   // namespace f4m_14104b2e0

// @f4 0x14104b3e0
namespace f4m_14104b3e0 {
struct ValueRecord_14104b3e0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;
    uint32_t unk14;
    void* payload;
};

void FUN_1402f7bf0(ValueRecord_14104b3e0* record, void* key);

void FUN_14104b3e0(ValueRecord_14104b3e0* record, void* payload, void* key, uint32_t* value)
{
    if (record == 0)
        return;
    FUN_1402f7bf0(record, key);
    record->value = *value;
    record->payload = payload;
}
}   // namespace f4m_14104b3e0

// @f4 0x14104b420
namespace f4m_14104b420 {
// The constructor run on the object.  src: traced callee
extern "C" void FUN_1402f7bf0(void* self, const void* pName);

// The object holding the constructed member and a pointer.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    void* m_pField10;   // +0x10
};

// Initialises the object when it is present.  src: reasoned name
void FUN_14104b420(Object* self, void* pField10, const void* pName)
{
    if (self == NULL)
        return;

    FUN_1402f7bf0(self, pName);
    self->m_pField10 = pField10;
}
}   // namespace f4m_14104b420

// @f4 0x14104b450
namespace f4m_14104b450 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14104b450();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14104b450()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_14104b450

// @f4 0x14104b460
namespace f4m_14104b460 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14104b460(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14104b460

// @f4 0x14104b4a0
namespace f4m_14104b4a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14104b4a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14104b4a0

// @f4 0x14104b4f0
namespace f4m_14104b4f0 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& other) const
    {
        return object == other.object && instanceData == other.instanceData;
    }

private:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& result, const void* __restrict data, unsigned int size, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(Key), 0);
        return hash;
    }
};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
protected:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    static unsigned int HashKey(const Key& key) { return Traits::HashPolicy::Hash(key); }

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* result = 0;
        if (table) {
            const Entry* entry = table + ((size - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (key == entry->key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

public:
    template <class PreviousValueFunctor>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;

public:
    bool GetAt(const Key& key, Value& value) const
    {
        const unsigned int hash = this->HashKey(key);
        const Entry* entry = this->FindEntry(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    void SetAt(const Key& key, const Value& value)
    {
        const unsigned int hash = this->HashKey(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        while (!Kernel::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();

    typename Traits::AllocatorType allocator;
    Entry* entries;
};

class CombatInventoryItemDataMap {
public:
    void DecrementCount(const BGSObjectInstance& item);

private:
    typedef BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,
                                 BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    void* inventoryOwner;
    BSTScatterTableBase<Traits> counts;
};

// src: PC_PDB_2019 0x14104b4f0
void CombatInventoryItemDataMap::DecrementCount(const BGSObjectInstance& item)
{
    unsigned int count;
    if (counts.GetAt(item, count))
        counts.SetAt(item, count - 1);
}
}   // namespace f4m_14104b4f0

// @f4 0x14104b6a0
namespace f4m_14104b6a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_14104b6a0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14104b6a0

// @f4 0x14104b6f0
namespace f4m_14104b6f0 {
// FUN_14104b6f0: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void FUN_14104b6f0(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::FUN_14104b6f0(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace f4m_14104b6f0

// @f4 0x14104b7f0
namespace f4m_14104b7f0 {
struct PairKey {
    uint64_t first;   
    uint64_t second;  
};

struct PairEntry {
    uint64_t first;     
    uint64_t second;    
    PairEntry* next;    
};

struct PairTable {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    PairEntry* end;       
};

PairEntry* FUN_14104b7f0(PairTable* table, PairEntry* buckets, uint32_t hash, PairKey* key)
{
    PairEntry* found = 0;
    if (buckets != 0) {
        PairEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (key->first == entry->first) {
                    if (key->second == entry->second) {
                        found = entry;
                        break;
                    }
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_14104b7f0

// @f4 0x14104b860
namespace f4m_14104b860 {
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Key_FUN_14104b860
{
    void* first;
    void* second;
};

struct Entry_FUN_14104b860
{
    Key_FUN_14104b860 key;
    unsigned int value;
    unsigned int padValue;
    Entry_FUN_14104b860* next;
};

struct Table_FUN_14104b860
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry_FUN_14104b860* sentinel;
    unsigned int pad18[2];
    Entry_FUN_14104b860* entries;
};

bool FUN_14104b860(Table_FUN_14104b860* table, const Key_FUN_14104b860* key, unsigned int* out)
{
    unsigned int hash;
    FUN_141b10740(&hash, key, sizeof(*key), 0);
    Entry_FUN_14104b860* found = 0;
    if (table->entries) {
        Entry_FUN_14104b860* e = table->entries + (size_t(hash) & (table->capacity - 1));
        if (e && e->next) {
            do {
                if (key->first == e->key.first && key->second == e->key.second) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_14104b860

// @f4 0x14104b900
namespace f4m_14104b900 {
// Hash map lookup helper used by the event dispatching code below.
void FUN_141048c00(void* map, void* buckets, uint32_t hash, const void* key, void* arg);
// Table driven CRC32-style hash; writes the result through out.
void FUN_141b10740(uint32_t* out, const void* data, int length, uint32_t seed);

struct EventSource
{
    uint8_t  pad00[0x04];   // 0x00
    uint32_t numBuckets;    // 0x04
    uint8_t  pad08[0x18];   // 0x08
    void*    buckets;       // 0x20
};

// Looks up the listener registered for the given 16 byte event key and
// forwards the payload to it.
void FUN_14104b900(EventSource* self, const void* key, void* arg)
{
    uint32_t hash;
    FUN_141b10740(&hash, key, 0x10, 0);
    FUN_141048c00(self, self->buckets, hash, key, arg);
}
}   // namespace f4m_14104b900

// @f4 0x14104b960
namespace f4m_14104b960 {
struct LookupKey
{
    uint64_t first;
    uint64_t second;

    bool Equals(const LookupKey& other) const
    {
        return first == other.first && second == other.second;
    }
};

struct LookupEntry
{
    LookupKey key;
    uint32_t index;
    const LookupEntry* next;
};

void FUN_141b10740(uint32_t* hash, const void* bytes, uint32_t length, uint32_t seed);

struct IndexTable
{
    void* allocator;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const LookupEntry* end;
    void* storage;
    LookupEntry* entries;

    const LookupEntry* Find(const LookupKey& key, uint32_t hash) const
    {
        const LookupEntry* result = 0;
        if (entries)
        {
            const LookupEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (key.Equals(entry->key))
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool TryGetIndex(const LookupKey& key, uint32_t hash, uint32_t& index) const
    {
        const LookupEntry* entry = Find(key, hash);
        bool found = entry != 0;
        if (found)
            index = entry->index;
        return found;
    }

    uint32_t FUN_14104b960(const LookupKey& key) const;
};

uint32_t IndexTable::FUN_14104b960(const LookupKey& key) const
{
    uint32_t index = 0;
    uint32_t hash;
    FUN_141b10740(&hash, &key, sizeof(key), 0);
    return TryGetIndex(key, hash, index) ? index : UINT32_MAX;
}
}   // namespace f4m_14104b960

// @f4 0x14104ba30
namespace f4m_14104ba30 {
// src: PC_PDB_2019 0x14104ba30

class TESForm;
class TBO_InstanceData;

struct RefCountedBase {
    void** vtbl;                // 0x00
    volatile long refCount;     // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class P> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*, int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
};

class BGSObjectInstance {
public:
    TESForm* pObject;                                                   // 0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 0x08
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
    BGSObjectInstance& operator=(BGSObjectInstance const&) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& out, void const* __restrict data, unsigned int size, unsigned int seed) throw();
}

struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableHeapAllocator {};
template<class T, class H, class A> struct BSTSetTraits {};

struct ScatterEntry {
    BGSObjectInstance key;      // 0x00 (16 bytes)
    ScatterEntry* next;         // 0x10
};                              // 0x18 total

template<class Traits> class BSTSetBase {
    char pad00[0xc];            // 0x00 .. 0x0b
    unsigned int count;         // 0x0c
    char pad10[8];              // 0x10 .. 0x17
    void* terminator;           // 0x18
    char pad20[8];              // 0x20 .. 0x27
    ScatterEntry* entries;      // 0x28
public:
    bool GetIsElement(BGSObjectInstance const& arElem) const throw();
};

typedef BSTSetBase<BSTSetTraits<BGSObjectInstance, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SetType;

bool SetType::GetIsElement(BGSObjectInstance const& arElem) const throw()
{
    BGSObjectInstance scratch(0, 0);
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, &arElem, sizeof(BGSObjectInstance), 0);

    ScatterEntry* found = 0;
    ScatterEntry* data = entries;
    if (data) {
        unsigned int idx = (count - 1) & hash;
        ScatterEntry* entry = data + idx;
        if (entry && entry->next) {
            do {
                if (arElem.pObject == entry->key.pObject &&
                    arElem.spInstanceData.ptr == entry->key.spInstanceData.ptr) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != terminator);
        }
    }

    bool result = found != 0;
    if (result)
        scratch = found->key;
    return result;
}
}   // namespace f4m_14104ba30

// @f4 0x14104bbe0
namespace f4m_14104bbe0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_14104bbe0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_14104bbe0

// @f4 0x14104bc30
namespace f4m_14104bc30 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14104bc30(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14104bc30(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14104bc30

// @f4 0x14104bd00
namespace f4m_14104bd00 {
void FUN_141b10740(uint32_t* result, void* argument, uint32_t a, uint32_t b);

uint32_t FUN_14104bd00(void* self, void* argument)
{
    uint32_t result;
    FUN_141b10740(&result, argument, 0x10, 0);
    return result;
}
}   // namespace f4m_14104bd00

// @f4 0x14104bdc0
namespace f4m_14104bdc0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14104bdc0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14104bdc0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14104bdc0::FUN_14104bdc0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14104bdc0

// @f4 0x14104be00
namespace f4m_14104be00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_14104be00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14104be00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_14104be00

// @f4 0x14104be80
namespace f4m_14104be80 {
// Storage for an array whose first N bytes of elements live inside the object that owns the
// array.  src: RTTI - the functor built here is BSTArrayAllocatorFunctor<class
// BSTSmallArrayHeapAllocator<2048> >, whose vtable and type descriptor are in the executable.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    // Marks the array as still running on its inline block; the low bits of capacity hold the
    // number of elements' worth of bytes that fit, in either mode.
    static const uint32_t kInlineStorage = 0x80000000;

    uint32_t capacity;
    union {
        void* allocated;
        unsigned char inlineStorage[N];
    } storage;
};

// A dynamic array that starts out stored inline (BSTSmallArray).
template <class T, unsigned int N>
class BSTSmallArray {
public:
    BSTSmallArrayHeapAllocator<N> allocator;
    BSTArrayBase base;
};

// One element of the array this function fills: an identifier and a pointer-sized payload.
struct ArrayEntry {
    uint32_t id;
    void* handle;
};

// Grows the array so that index is inside it, moving the elements to the heap when the inline
// block is too small.  Reports whether the array can hold the index afterwards.
extern bool FUN_141b10e10(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, void* items,
                          uint32_t capacity, uint32_t index, uint32_t itemSize);

// Copies source into the array at index, making room for it first.  FUN_14104be80 is kept as the
// name (Q9): the only cross-references to this address are its .pdata entry and one call site, so
// there is no vtable, string or type-information evidence to name it from.
bool FUN_14104be80(BSTSmallArray<ArrayEntry, 2048>* array, uint32_t index, const ArrayEntry* source)
{
    uint32_t capacity = array->allocator.capacity;
    capacity &= ~BSTSmallArrayHeapAllocator<2048>::kInlineStorage;

    void* items = (array->allocator.capacity & BSTSmallArrayHeapAllocator<2048>::kInlineStorage) != 0
        ? static_cast<void*>(array->allocator.storage.inlineStorage)
        : array->allocator.storage.allocated;

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048> > functor(&array->allocator);

    bool stored = FUN_141b10e10(&array->base, functor, items, capacity, index, sizeof(ArrayEntry));

    if (stored) {
        // The elements may have moved while the array was made room for this one.
        void* storage = (array->allocator.capacity & BSTSmallArrayHeapAllocator<2048>::kInlineStorage) != 0
            ? static_cast<void*>(array->allocator.storage.inlineStorage)
            : array->allocator.storage.allocated;

        ArrayEntry* entry = static_cast<ArrayEntry*>(storage) + index;
        if (entry != 0) {
            entry->id = source->id;
            entry->handle = source->handle;
        }
    }

    return stored;
}
}   // namespace f4m_14104be80

// @f4 0x14104bf30
namespace f4m_14104bf30 {
class CombatInventoryItem;  // src: PDB 1.10.155

// BSTTuple<float, CombatInventoryItem *>  // src: PDB 1.10.155
struct CombatItemTuple
{
    float First;
    CombatInventoryItem* Second;
};

// BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct CombatItemTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool FUN_141b10e10(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool FUN_14104bf30(CombatItemTupleArray* pArray, uint32_t uiIndex, const CombatItemTuple* pValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &pArray->allocator;
    bool result = FUN_141b10e10(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 0x10u);
    if (result)
    {
        CombatItemTuple* pDest = &((CombatItemTuple*)pArray->allocator.data)[uiIndex];
        if (pDest != nullptr)
        {
            pDest->First = pValue->First;
            pDest->Second = pValue->Second;
        }
    }
    return result;
}
}   // namespace f4m_14104bf30

// @f4 0x14104bfb0
namespace f4m_14104bfb0 {
struct RefCountedObject
{
    const void* const* vtable;
    long refCount;
};

struct RefPointer
{
    RefCountedObject* object;

    RefPointer(const RefPointer& other) : object(other.object)
    {
        Attach(other.object);
    }

    void Attach(RefCountedObject* incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
};

struct RefPointerArrayBase : BSTArrayBase
{
    bool FUN_141b10e10(IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

struct RefPointerArray : BSTArrayHeapAllocator, RefPointerArrayBase
{
    bool FUN_14104bfb0(uint32_t index, const RefPointer& item);
};

bool RefPointerArray::FUN_14104bfb0(uint32_t index, const RefPointer& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool inserted = FUN_141b10e10(functor, data, capacity, index, sizeof(RefPointer));
    if (inserted)
        new (static_cast<RefPointer*>(data) + index) RefPointer(item);
    return inserted;
}
}   // namespace f4m_14104bfb0
