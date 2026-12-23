// src/f4staging/f4blk_141270000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141273080
namespace f4m_141273080 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141273080(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141273080

// @f4 0x141273150
namespace f4m_141273150 {
extern "C" int FUN_1412725e0(void* functorFunc, void* element);

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct PipboyObjectArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    char* begin() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data;
        return p;
    }

    char* end() const
    {
        char* p = nullptr;
        if (base.size != 0)
            p = (char*)allocator.data + 8 * (uint64_t)base.size;
        return p;
    }
};

// src: PDB 1.10.155  BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda>
int FUN_141273150(PipboyObjectArray* self, void* functor)
{
    char* pBuffer = self->begin();
    char* end = self->end();
    if (pBuffer != end)
    {
        int result;
        do
        {
            result = FUN_1412725e0(*(void**)functor, *(void**)pBuffer);
            if (result != 1)
                break;
            pBuffer += 8;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_141273150

// @f4 0x1412731c0
namespace f4m_1412731c0 {
class BGSConstructibleObject : public TESForm
{
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// The lambda passed to ForEach (captures the buffer by reference): save every recipe's form ID.
struct SaveRecipeFunctor
{
    BSContainer::ForEachResult operator()(const BGSConstructibleObject* const& arpRecipe) const
    {
        rpSaveGameBuffer->SaveFormID(arpRecipe, 0);
        return BSContainer::kContinue;
    }
    BGSSaveGameBuffer*& rpSaveGameBuffer;
};

typedef BSTSetBase<BSTSetTraits<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<SaveRecipeFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1412731c0
void FUN_1412731c0(const TargetSet* apSet, const SaveRecipeFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1412731c0

// @f4 0x141273270
namespace f4m_141273270 {
struct IntArray_141273270
{
    int32_t* data;                  
    uint64_t unk08;                 
    uint32_t count;                 

    int32_t* begin() const
    {
        if (!count)
            return 0;
        return data;
    }

    int32_t* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }
};

struct FlagArray_141273270
{
    uint8_t unk00[0x1b0];           
    uint32_t capacityAndStorage;    
    union
    {
        int32_t* heapSlots;         
        int32_t inlineSlots[2];     
    };                              

    int32_t* slots()
    {
        if (capacityAndStorage & 0x80000000)
            return inlineSlots;
        return heapSlots;
    }
};

struct Context_141273270
{
    void* unk00;                         
    FlagArray_141273270* flags;          
    uint8_t* mode;                       
};

extern void* DAT_1458d4980;

int8_t FUN_1401a3990(void* global, void* object, int32_t value);
void FUN_1401a3e50(void* global, void* object, int32_t value, uint8_t mode);

int FUN_141273270(IntArray_141273270* self, Context_141273270* context)
{
    int32_t* it = self->begin();
    int32_t* end = self->end();
    for (; it != end; ++it)
    {
        int32_t value = *it;
        int8_t code = FUN_1401a3990(DAT_1458d4980, context->unk00, value);
        if ((uint32_t)code <= 0xb)
        {
            context->flags->slots()[(uint32_t)code] = -1;
        }
        FUN_1401a3e50(DAT_1458d4980, context->unk00, value, *context->mode);
    }
    return 1;
}
}   // namespace f4m_141273270

// @f4 0x141273330
namespace f4m_141273330 {
// The callback tested for each element; returns 1 when the element passes.
int FUN_141272250(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_141273330(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = FUN_141272250(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141273330

// @f4 0x1412733a0
namespace f4m_1412733a0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1412724c0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1412733a0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1412724c0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1412733a0

// @f4 0x141273410
namespace f4m_141273410 {
void FUN_141b10930(BSSpinLock* lock); // lock
void FUN_141b10bf0(BSSpinLock* lock); // unlock

// Holds a spin lock until released.
struct Locker_141273410
{
    Locker_141273410(BSSpinLock* lock) : lock(lock) { FUN_141b10930(lock); }
    void Release()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }

    BSSpinLock* lock;
};

struct Item_141273410;

struct List_141273410
{
    void FUN_1412733a0(Item_141273410* item);
};

struct Owner_141273410
{
    void FUN_141273410(Item_141273410* item);

    uint8_t        unk00[0x58];
    List_141273410 items; // 0x58
    uint8_t        unk59[0x1F];
    BSSpinLock     lock;  // 0x78
};

// Adds the item to the list under the lock.
void Owner_141273410::FUN_141273410(Item_141273410* item)
{
    Locker_141273410 locker(&lock);
    items.FUN_1412733a0(item);
    locker.Release();
}
}   // namespace f4m_141273410

// @f4 0x141273460
namespace f4m_141273460 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_1412724c0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_1412724c0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_141273460(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_141273460

// @f4 0x1412734f0
namespace f4m_1412734f0 {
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

// An object with bounds.  src: RTTI
class TESBoundObject : public TESForm {
};

// A hash table: objects to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        TESBoundObject* key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_23b11a203f5671713ffa829e00cdeabf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412734f0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_23b11a203f5671713ffa829e00cdeabf_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(TESBoundObject*& key, uint32_t& count)
    {
        buffer->FUN_140d09aa0(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::FUN_1412734f0<SaveCounts>(SaveCounts& functor)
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
}   // namespace f4m_1412734f0

// @f4 0x1412735e0
namespace f4m_1412735e0 {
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

// A form.  src: RTTI
class TESForm;

// A recipe for crafting.  src: RTTI
class BGSConstructibleObject;

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09aa0(TESForm* form, uint32_t flags);
};

// src: RTTI
class TESForm {
};

// src: RTTI
class BGSConstructibleObject : public TESForm {
};

// A hash table: a set of recipes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RecipeSet {
public:
    struct Entry {
        BGSConstructibleObject* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSConstructibleObject*,BSTScatterTableDefaultHashPoli  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412735e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1cbf6be0ad5d3b69e3d41b09cd7271c9_: saves the form id of each recipe (its type has no name in C++).
struct SaveRecipes {
    void operator()(BGSConstructibleObject* recipe) const
    {
        buffer->FUN_140d09aa0(recipe, 0);
    }

    BGSSaveGameBuffer*& buffer;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSConstructibleObject* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void RecipeSet::FUN_1412735e0<SetForEachConstShimFunctor<SaveRecipes>>(SetForEachConstShimFunctor<SaveRecipes>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412735e0

// @f4 0x141273710
namespace f4m_141273710 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_141272250(Item* item);
};

class ItemArray
{
public:
    void FUN_141273710(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::FUN_141273710(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FUN_141272250(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141273710

// @f4 0x141273780
namespace f4m_141273780 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1412725e0(Item* item);
};

class ItemArray
{
public:
    void FUN_141273780(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::FUN_141273780(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FUN_1412725e0(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_141273780

// @f4 0x1412737f0
namespace f4m_1412737f0 {
extern "C" int FUN_141272320(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_1412737f0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_141272320(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_1412737f0

// @f4 0x141273860
namespace f4m_141273860 {
struct ListedForm
{
};

struct ListedFormNode
{
    char pad00[0x10];
    ListedFormNode* next;
    ListedForm* form;
};

struct ListedFormIndexSearch
{
    int* targetType;
    void* owner;
    uint16_t* index;
    bool* found;
};

struct ListedFormList
{
    void* vtbl;
    ListedFormNode* head;

    int VisitForType(ListedFormIndexSearch* search);
};

extern void* DAT_1458d4980;
int8_t FUN_14008a700(ListedForm* form);
void FUN_1401a3e50(void* manager, void* owner, uint16_t index, uint8_t mode);

// src: reasoned name (walks the list until a form of the requested type is found)
int ListedFormList::VisitForType(ListedFormIndexSearch* search)
{
    int result = 1;
    ListedFormNode* node = head;
    while (result == 1 && node) {
        ListedForm* form = node->form;
        if (FUN_14008a700(form) == *search->targetType) {
            FUN_1401a3e50(DAT_1458d4980, search->owner, *search->index, 0xfe);
            *search->found = true;
        }
        ++*search->index;
        node = node->next;
        result = *search->found == false;
    }
    return result;
}
}   // namespace f4m_141273860

// @f4 0x1412738e0
namespace f4m_1412738e0 {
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
bool FUN_1412738e0(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_1412738e0

// @f4 0x1412739b0
namespace f4m_1412739b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1412739b0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412739b0

// @f4 0x141273a70
namespace f4m_141273a70 {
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

void FUN_141273a70(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141273a70

// @f4 0x141273b30
namespace f4m_141273b30 {
// src: RTTI
class BGSComponent : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSComponent; returns whether the read worked.
bool FUN_141273b30(Reader* reader, BGSComponent** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSComponent*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_141273b30

// @f4 0x141273b90
namespace f4m_141273b90 {
// src: RTTI
class BGSConstructibleObject : public TESForm
{
};

struct Reader_141273b90
{
    bool FUN_140d06bc0(uint32_t* formID); // reads a form ID
};

TESForm* FUN_140152c90(uint32_t formID); // looks a form up by ID

// Reads a form ID and resolves it to a constructible object; returns whether the read succeeded.
bool FUN_141273b90(Reader_141273b90* reader, BGSConstructibleObject** object)
{
    uint32_t formID = 0;
    bool result = reader->FUN_140d06bc0(&formID);
    *object = dynamic_cast<BGSConstructibleObject*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_141273b90

// @f4 0x141273bf0
namespace f4m_141273bf0 {
struct ScatterEntry_1403e6220 {
    uint64_t key;
    ScatterEntry_1403e6220* next;

    ScatterEntry_1403e6220(const uint64_t& newKey, ScatterEntry_1403e6220* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1403e6220;
extern ScatterEntry_1403e6220* FUN_1412751a0(ScatterTable_1403e6220* table, ScatterEntry_1403e6220* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1403e6220 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1403e6220* sentinel;

    bool FUN_141273bf0(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1403e6220
bool ScatterTable_1403e6220::FUN_141273bf0(ScatterEntry_1403e6220* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1403e6220* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1403e6220(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1403e6220* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1403e6220* freeEntry = FUN_1412751a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1403e6220* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1403e6220(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1403e6220), entry, sizeof(ScatterEntry_1403e6220));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1403e6220(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141273bf0

// @f4 0x141273d20
namespace f4m_141273d20 {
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

extern HashEntry* FUN_1412751f0(HashTable* table, HashEntry* entries);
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
bool FUN_141273d20(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_1412751f0(table, entries);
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
}   // namespace f4m_141273d20

// @f4 0x141273e90
namespace f4m_141273e90 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141275e70(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141273bf0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141273e90(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141273bf0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141275e70(table);
    }
}
}   // namespace f4m_141273e90

// @f4 0x141273f20
namespace f4m_141273f20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141275f80(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141273d20(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141273f20(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141273d20(table, table->entries, keyHash, key, value, extra)) {
        FUN_141275f80(table);
    }
}
}   // namespace f4m_141273f20

// @f4 0x141273fb0
namespace f4m_141273fb0 {
void FUN_141b10d00(char*);
uint8_t FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142c5bf48[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141273fb0(char* arg0, uint32_t arg1, uint32_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x38));
    uint32_t value2 = arg1 > arg2 ? arg1 : arg2;
    out1.f0 = DAT_142c5bf48;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    out1.f8 = arg0;
    uint8_t result3 = FUN_141b10d50((arg0 + 0x38), &out1, value2, 4);
    if (result3 != 0) {
        if (arg2 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = arg2;
        }
    }
    return arg0;
}
}   // namespace f4m_141273fb0
