// src/f4staging/f4blk_140c40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c4c080
namespace f4m_140c4c080 {
struct Target;
void FUN_140c4bee0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c4c080(Target** slot)
{
    FUN_140c4bee0(*slot);
    return 1;
}
}   // namespace f4m_140c4c080

// @f4 0x140c4c0a0
namespace f4m_140c4c0a0 {
struct AddStationFunctor;
class PipboyRadioData
{
    friend struct AddStationFunctor;

private:
    void AddStation(float afFrequency);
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



// The lambda passed to ForEach (captures this): add a station for every frequency.
struct AddStationFunctor
{
    BSContainer::ForEachResult operator()(const float& afFrequency) const
    {
        pThis->AddStation(afFrequency);
        return BSContainer::kContinue;
    }
    PipboyRadioData* pThis;
};

typedef BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<AddStationFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x140c4c0a0
void FUN_140c4c0a0(const TargetSet* apSet, const AddStationFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_140c4c0a0

// @f4 0x140c4c140
namespace f4m_140c4c140 {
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

// src: RTTI
class PipboyRadioData {
public:
    // PipboyRadioData::AddStation  // src: modding community (Buffout 4 PDB)
    void FUN_140c4bee0(float frequency);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FrequencySet {
public:
    struct Entry {
        float key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTable  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140c4c140(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_321bd5c940c24e2e4d863a71598746b7_>: adds a station for each frequency (the lambda's type has no name in C++).
struct SetWork321bd5c9 {
    BSContainer::ForEachResult operator()(const float& key)
    {
        data->FUN_140c4bee0(key);
        return BSContainer::kContinue;
    }

    PipboyRadioData*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FrequencySet::FUN_140c4c140<SetWork321bd5c9>(SetWork321bd5c9& functor)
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
}   // namespace f4m_140c4c140

// @f4 0x140c4c1e0
namespace f4m_140c4c1e0 {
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
void FUN_140c4c1e0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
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
}   // namespace f4m_140c4c1e0

// @f4 0x140c4c3b0
namespace f4m_140c4c3b0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c4c720(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c4c3b0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c4c720(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c4c3b0

// @f4 0x140c4c520
namespace f4m_140c4c520 {
void FUN_140c4bee0(char*, float, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c4c520(char* arg0, char* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    float value2 = *reinterpret_cast<float*>(arg1);
    char* value3 = *reinterpret_cast<char**>(value1);
    FUN_140c4bee0(value3, value2, arg2, arg3);
    return 1;
}
}   // namespace f4m_140c4c520

// @f4 0x140c4c560
namespace f4m_140c4c560 {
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

void* FUN_140c4c560(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c4c560

// @f4 0x140c4c5b0
namespace f4m_140c4c5b0 {
struct OwnedObject;

struct Object_140c4c5b0
{
    void* vtable;                     
    uint8_t unk08[0x58];              
    CRITICAL_SECTION criticalSection; 
    uint8_t unk88[0x10];              
    void* eventVtable;                
    void* radioVtable;                
};

extern "C" uint8_t DAT_142d2a3c8[];
extern "C" uint8_t DAT_142d2a3b0[];
extern "C" uint8_t DAT_142d2a038[];
extern "C" void (*DAT_142c17318)(void*);

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_140c05420(void* section);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

Object_140c4c5b0* FUN_140c4c5b0(Object_140c4c5b0* object, unsigned int deleteFlags)
{
    object->radioVtable = DAT_142d2a3c8;
    object->eventVtable = DAT_142d2a3b0;
    object->vtable = DAT_142d2a038;
    DAT_142c17318(&object->criticalSection);
    FUN_140c05420(&object->unk08);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((uint64_t*)reinterpret_cast<uint8_t*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0((uint64_t*)reinterpret_cast<uint8_t*>(&DAT_1438cc980), (OwnedObject*)object, false);
    }
    return object;
}
}   // namespace f4m_140c4c5b0

// @f4 0x140c4c680
namespace f4m_140c4c680 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c4c680(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c4c680

// @f4 0x140c4c720
namespace f4m_140c4c720 {
// Does nothing (an empty override or callback).
void FUN_140c4c720()
{
}
}   // namespace f4m_140c4c720

// @f4 0x140c4c730
namespace f4m_140c4c730 {
// src: reasoned name: pointer identity operation.
void *PointerIdentity(void *value) { return value; }
}   // namespace f4m_140c4c730

// @f4 0x140c4c740
namespace f4m_140c4c740 {
// Returns the object itself so callers can use the instance as the result.
void *FUN_140c4c740(void *object)
{
    return object;
}
}   // namespace f4m_140c4c740

// @f4 0x140c4c750
namespace f4m_140c4c750 {
extern char DAT_1437861d4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c4c750() const;
};

const void* BGSProcedureRangeExecState::FUN_140c4c750() const
{
    return &DAT_1437861d4;
}
}   // namespace f4m_140c4c750

// @f4 0x140c4c760
namespace f4m_140c4c760 {
// Returns the object itself so callers can use the instance as the result.
void *FUN_140c4c760(void *object)
{
    return object;
}
}   // namespace f4m_140c4c760

// @f4 0x140c4c770
namespace f4m_140c4c770 {
// Returns the object it was given; no other state is read.
void* FUN_140c4c770(void* object)
{
    return object;
}
}   // namespace f4m_140c4c770

// @f4 0x140c4c780
namespace f4m_140c4c780 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c4c780(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c4c780

// @f4 0x140c4c7a0
namespace f4m_140c4c7a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c4c7a0(void **item);
};

bool HolderStub::FUN_140c4c7a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c4c7a0

// @f4 0x140c4c7e0
namespace f4m_140c4c7e0 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* FUN_140c4c7e0(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140c4c7e0

// @f4 0x140c4c7f0
namespace f4m_140c4c7f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4c7f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4c7f0

// @f4 0x140c4c840
namespace f4m_140c4c840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4c840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4c840

// @f4 0x140c4c890
namespace f4m_140c4c890 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140c8a820(ConstructedObject* object);

extern const char DAT_142d2cd88;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140c4c890(ConstructedObject* object)
{
    FUN_140c8a820(object);
    object->vtable = &DAT_142d2cd88;
    return object;
}
}   // namespace f4m_140c4c890

// @f4 0x140c4c8c0
namespace f4m_140c4c8c0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2cd88[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c8a820(void* mem, void* a, void* b, void* c);
}

struct _140c4c8c0_Tls {
    uint32_t prev;
    _140c4c8c0_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c4c8c0_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c4c8c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c4c8c0(void* a, void* b, void* c) {
    _140c4c8c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c4c8c0_Obj* obj = (_140c4c8c0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        FUN_140c8a820(obj, a, b, c);
        obj->vtbl = DAT_142d2cd88;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c4c8c0

// @f4 0x140c4c980
namespace f4m_140c4c980 {
class AbsorbEffect;
class ActiveEffect;
class ValueModifierEffect;
class AbsorbEffect {
protected:
    virtual void ModifyOnStart();
};
class ActiveEffect {
public:
    float GetMagnitude() const;
};
class ValueModifierEffect {
    friend class AbsorbEffect;
protected:
    virtual void ModifyOnStart();
};

bool FUN_140023870(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140c4c980
void AbsorbEffect::ModifyOnStart()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v3;
    struct { int64_t v; } w_v4;
    float v5;
    uint32_t home_8;
    int64_t home_10;

    ((ValueModifierEffect *)((uint8_t *)self))->ValueModifierEffect::ModifyOnStart();
    home_8 = *(uint32_t *)(self + 0x38);
    home_10 = 0;
    FUN_140023870((uint8_t *)&home_8, (uint8_t *)&home_10);
    v3 = *(int64_t *)self;
    v5 = ((ActiveEffect *)((uint8_t *)self))->GetMagnitude();
    w_v4.v = home_10;
    (*(void (**)(uint8_t *, int64_t, float, uint64_t))(v3 + 0x108))(self,home_10,-v5,0);
    if (w_v4.v != 0) {
        DecRefCount((uint8_t *)(w_v4.v + 0x20));
    }
    return;
}
}   // namespace f4m_140c4c980

// @f4 0x140c4cad0
namespace f4m_140c4cad0 {
extern const uint32_t DAT_142c49190[4];

void FUN_140c8af50(void* self, void* a, void* b, float c);

void FUN_140c4cad0(void* self, void* a, void* b, float c)
{
    FUN_140c8af50(self, a, b, c);
    FUN_140c8af50(self, b, a, -c);
}
}   // namespace f4m_140c4cad0

// @f4 0x140c4cb40
namespace f4m_140c4cb40 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4cb40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cb40

// @f4 0x140c4cbc0
namespace f4m_140c4cbc0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4cbc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cbc0

// @f4 0x140c4cc40
namespace f4m_140c4cc40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4cc40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4cc40

// @f4 0x140c4ccd0
namespace f4m_140c4ccd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4ccd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4ccd0

// @f4 0x140c4cd20
namespace f4m_140c4cd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4cd20(ManagedObject* const& object)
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
}   // namespace f4m_140c4cd20

// @f4 0x140c4cda0
namespace f4m_140c4cda0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c4cda0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c4cda0

// @f4 0x140c4cdc0
namespace f4m_140c4cdc0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c4cdc0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c4cdc0

// @f4 0x140c4cdf0
namespace f4m_140c4cdf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4cdf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4cdf0

// @f4 0x140c4ce40
namespace f4m_140c4ce40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4ce40(ManagedObject* const& object)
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
}   // namespace f4m_140c4ce40

// @f4 0x140c4cf00
namespace f4m_140c4cf00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AbsorbEffect;

void FUN_140c4e550(AbsorbEffect* object);  // AbsorbEffect's destructor

// src: RTTI (slot 0 of AbsorbEffect's vtable, .?AVAbsorbEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AbsorbEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c4cf00

// @f4 0x140c4cf60
namespace f4m_140c4cf60 {
class AbsorbEffect;

// src: RTTI (slot 16 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c4cf60(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf60

// @f4 0x140c4cf70
namespace f4m_140c4cf70 {
class AbsorbEffect;

// src: RTTI (slot 18 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c4cf70(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf70

// @f4 0x140c4cf80
namespace f4m_140c4cf80 {
class AbsorbEffect;

// src: RTTI (slot 3 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c4cf80(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cf80

// @f4 0x140c4cf90
namespace f4m_140c4cf90 {
// FUN_140c4cf90: returns the 32-bit handle at +0x38 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140c4cf90 {
    Handle_140c4cf90(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140c4cf90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t handle;  // 38

    Handle_140c4cf90 FUN_140c4cf90();
};

Handle_140c4cf90 Object_140c4cf90::FUN_140c4cf90()
{
    return Handle_140c4cf90(handle);
}
}   // namespace f4m_140c4cf90

// @f4 0x140c4cfa0
namespace f4m_140c4cfa0 {
class AbsorbEffect;

// src: RTTI (slot 10 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c4cfa0(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cfa0

// @f4 0x140c4cfb0
namespace f4m_140c4cfb0 {
class AbsorbEffect;

// src: RTTI (slot 17 of AbsorbEffect's vtable, shared with 42 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c4cfb0(AbsorbEffect* object)
{
}
}   // namespace f4m_140c4cfb0

// @f4 0x140c4cfc0
namespace f4m_140c4cfc0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c4cfc0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c4cfc0

// @f4 0x140c4cfe0
namespace f4m_140c4cfe0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c4cfe0(void **item);
};

bool HolderStub::FUN_140c4cfe0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c4cfe0
