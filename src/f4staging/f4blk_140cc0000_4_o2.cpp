// src/f4staging/f4blk_140cc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140cc4400
namespace f4m_140cc4400 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_140cc4400 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_140cc4400* next;  // 10
};

// The table: bucket array at 0x28.
struct HashTable_140cc4400 {
	uint8_t unk00[0xc];
	uint32_t count;     // 0c
	uint32_t limit;     // 10
	uint32_t unk14;     // 14
	void* end;          // 18
	uint64_t unk20;
	HashEntry_140cc4400* buckets; // 28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_145a6d680;

void FUN_140cd43b0(uint8_t* owner, void* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void FUN_140cc4400(HashTable_140cc4400* table)
{
	HashEntry_140cc4400* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_140cd43b0(&DAT_145a6d680, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk14 = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk14 = 0;
	}
}
}   // namespace f4m_140cc4400

// @f4 0x140cc4800
namespace f4m_140cc4800 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_14047d030(void* self, void* arg);

struct RefCounted_140cc4800 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140cc4800(void* self, void* arg)
{
    void* result = nullptr;
    FUN_14000ab60(self, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = FUN_14047d030(ptr, arg);
        RefCounted_140cc4800* rc = reinterpret_cast<RefCounted_140cc4800*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_140cc4800

// @f4 0x140cc4880
namespace f4m_140cc4880 {
// Resolves the source object and writes it to the out pointer.
// src: traced callee
extern "C" void FUN_14000ab60(void* arg, void** out);

// Assigns the resolved value to the owner.  src: traced callee
extern "C" void FUN_141ac8720(void* self, void* value);

// Assigns the embedded value at obj+0xd0 to the owner.  src: traced callee
extern "C" void FUN_141ac8680(void* self, void* value);

// The reference-counted interface that the payload begins with.  src: reasoned name
struct RefCounted {
    void** vtable;        // 0x00
    volatile long count;  // 0x08
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload;

// The virtual table of the payload: the slot at 0x460 returns the value.
// src: reasoned name
struct PayloadVtable {
    uint8_t pad00[0x460];
    void* (*getValue)(Payload* self);  // 0x460
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload {
    PayloadVtable* vtable;  // 0x000
    uint8_t pad08[0x18];    // 0x008
    RefCounted refcount;    // 0x020
    uint8_t pad30[0xa0];    // 0x030
    uint8_t embedded;       // 0x0d0
};

// The resolver's object.  src: reasoned name
struct ResolverObject {
    PayloadVtable* vtable;  // 0x00
};

// Looks up the object, hands its value to the owner and releases the lookup
// reference.  src: reasoned name
void FUN_140cc4880(void* self, void* arg)
{
    void* resolved = NULL;
    FUN_14000ab60(arg, &resolved);
    Payload* object = (Payload*)resolved;
    if (object == NULL)
        return;

    void* value = object->vtable->getValue(object);
    if (value != NULL)
        FUN_141ac8720(self, value);
    else
        FUN_141ac8680(self, &object->embedded);

    RefCounted* ref = &object->refcount;
    long old = _InterlockedExchangeAdd(&ref->count, -1);
    if (((old - 1) & 0x3ff) == 0)
        ((void (*)(RefCounted*))ref->vtable[1])(ref);
}
}   // namespace f4m_140cc4880

// @f4 0x140cc4910
namespace f4m_140cc4910 {
void FUN_140cca770(char*, void*);
extern char DAT_143789608[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cc4910(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    FUN_140cca770(DAT_143789608, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    bool value3 = value2 > 0;
    return value3;
}
}   // namespace f4m_140cc4910

// @f4 0x140cc4970
namespace f4m_140cc4970 {
// The predicate that decides whether a candidate object joins the collection.  src: reasoned name
extern "C" bool FUN_140cc3a70(void* object, void* parameter);

// A scrap-array allocator together with the block it lends to a BSTArray: the scrap heap, the block, its
// capacity and the element count held in the trailing BSTArrayBase.  src: reasoned name
class BSScrapArrayAllocator {
public:
    void* heap;            // 0x00
    void* data;            // 0x08
    uint32_t capacity;     // 0x10
    uint32_t pad14;        // 0x14
    BSTArrayBase base;     // 0x18
};

// The context the collector runs against: the predicate's parameter and the collection to fill.  src: reasoned name
struct CollectorContext {
    void* parameter;                     // 0x00
    BSScrapArrayAllocator* collection;   // 0x08
};

// Adds the object to the collection when the predicate selects it, and keeps the visitor running either way.
// src: reasoned name
int CollectMatchingPointer(void* context, void* unused, void* object)
{
    CollectorContext* collector = (CollectorContext*)context;
    if (FUN_140cc3a70(object, collector->parameter))
    {
        BSScrapArrayAllocator* collection = collector->collection;
        uint32_t capacity = collection->capacity;
        uint32_t index = collection->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(collection), capacity, 8);
        if (index != (uint32_t)-1)
        {
            size_t offset = (size_t)index * 8;
            void** slot = (void**)((char*)collection->data + offset);
            if (slot)
                *slot = object;
        }
    }
    return 1;
}
}   // namespace f4m_140cc4970

// @f4 0x140cc4a00
namespace f4m_140cc4a00 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiStart);
}

class TESObjectREFR;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return uiHandle == other.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace {

struct ReceiverData;
struct TransmitterData;

struct TransmitterEntry {
    ObjectRefHandle key;
    uint32_t pad04;
    TransmitterData* value;
    TransmitterEntry* next;
};

struct TransmitterTable {
    uint64_t field00;
    uint32_t field08;
    uint32_t uiSize;
    uint64_t field10;
    TransmitterEntry* pSentinel;
    uint64_t field20;
    TransmitterEntry* pEntries;

    bool GetAt(const ObjectRefHandle& arKey, TransmitterData*& arOut) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiHandle, 0);

        TransmitterEntry* pFound = nullptr;
        if (pEntries) {
            TransmitterEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->next) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            arOut = pFound->value;
        return bFound;
    }
};

struct ActiveReceiverFunctor {
    ActiveReceiverFunctor(TransmitterData*& arTransData, ReceiverData*& arRetval)
        : pTransData(&arTransData), pRetval(&arRetval) {}

    TransmitterData** pTransData;
    ReceiverData** pRetval;
};

struct ReceiverTable {
    void FUN_140cca270(const ActiveReceiverFunctor& arFunctor);
    uint64_t field00;
};

}

extern "C" TransmitterTable DAT_1437895d0;
extern "C" ReceiverTable DAT_143789608;

namespace {

// src: PC_PDB_2019 0x140cc4a00
ReceiverData* GetFirstActiveReceiver(ObjectRefHandle ahTransRef)
{
    ReceiverData* pretval = nullptr;
    TransmitterData* ptransData = nullptr;
    if (DAT_1437895d0.GetAt(ahTransRef, ptransData)) {
        DAT_143789608.FUN_140cca270(ActiveReceiverFunctor(ptransData, pretval));
    }
    return pretval;
}

}
}   // namespace f4m_140cc4a00

// @f4 0x140cc4af0
namespace f4m_140cc4af0 {
uint64_t FUN_140cc3a70(uint64_t, uint64_t);

bool FUN_140cc4af0(uint64_t *argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;
  
  value1 = (char)(FUN_140cc3a70((uint64_t)(argument3),(uint64_t)(*(uint64_t *)*argument1)));
  if (value1 != '\0') {
    *(uint64_t *)argument1[1] = argument3;
  }
  return *(int64_t *)argument1[1] == 0;
}
}   // namespace f4m_140cc4af0

// @f4 0x140cc4b40
namespace f4m_140cc4b40 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BSSoundHandle
{
public:
    unsigned char FUN_141ac81f0() const;   // GetSoundType (its decorated name is not in the symbol map)
    bool Release(bool abImmediate);

    unsigned int uiSoundID;   // 0x00
    bool bAssumeSuccess;      // 0x04
    unsigned char ucState;    // 0x05
};

namespace
{
struct ReceiverData
{
    unsigned char ucData[0x30];  // 0x00
    BSSoundHandle kStaticSound;  // 0x30
};

struct RadioEntry;

// The radio handle table's key carries no data of its own.
struct RadioKey
{
};

// Radio handle table: scatter-table entries hold the key, the value and the chain link (null when the slot is free).
struct HandleTable
{
    struct Entry
    {
        unsigned __int64 uiKey;  // 0x00
        RadioEntry* pValue;      // 0x08
        Entry* pNext;            // 0x10
    };

    unsigned int uiUnk00;      // 0x00
    unsigned int uiUnk04;      // 0x04
    unsigned int uiUnk08;      // 0x08
    unsigned int uiCapacity;   // 0x0C
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    Entry* pSentinel;          // 0x18
    unsigned __int64 uiUnk20;  // 0x20
    Entry* pEntries;           // 0x28
};

// The lambda in StopHandlesForReceiver: stops one handle that belongs to the receiver (compiled out of line).
struct StopReceiverHandle
{
    BSContainer::ForEachResult FUN_140cc4c30(const RadioKey& arKey, RadioEntry* apEntry) const;   // the lambda's operator()

    ReceiverData* pRcvrData;
};
}

extern HandleTable DAT_1437895d0;

namespace
{
// src: PC_PDB_2019 0x140cc4b40
// Q14: the skip over free slots at the start computes its condition into a bool, which keeps the game's unrotated loop.
void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo)
{
    HandleTable::Entry* pEntries = DAT_1437895d0.pEntries;
    unsigned int uiCapacity = DAT_1437895d0.uiCapacity;
    StopReceiverHandle kFunctor = { &arRcvrData };

    HandleTable::Entry* pIter = 0;
    HandleTable::Entry* pLast = 0;
    if (pEntries)
    {
        pIter = pEntries;
        pLast = pEntries + uiCapacity;
        while (true)
        {
            bool bSkip = pIter < pLast && !pIter->pNext;
            if (!bSkip)
                break;
            ++pIter;
        }
    }

    HandleTable::Entry* pEnd = 0;
    if (pEntries)
        pEnd = pEntries + uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    while (pIter != pEnd && eResult == BSContainer::FER_CONTINUE)
    {
        RadioKey kKey;
        eResult = kFunctor.FUN_140cc4c30(kKey, pIter->pValue);
        do
            ++pIter;
        while (pIter < pLast && !pIter->pNext);
    }

    if (abStaticToo && arRcvrData.kStaticSound.FUN_141ac81f0())
        arRcvrData.kStaticSound.Release(false);
}
}

// Keeps the unit's copy alive for the check.
void (*const DAT_StopHandlesForReceiver)(ReceiverData&, bool) = StopHandlesForReceiver;
}   // namespace f4m_140cc4b40

// @f4 0x140cc4e40
namespace f4m_140cc4e40 {
struct SoundData_140cc4e40
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint32_t channelID;  
};

struct Closure_140cc4e40
{
    SoundData_140cc4e40* data;  
};

struct SoundChannel_140cc4e40
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    void* source;    
};

struct ChannelObject_140cc4e40
{
    uint64_t unk00;                 
    SoundChannel_140cc4e40 channel; 
};

struct SoundHandle_140cc4e40
{
    uint32_t soundID;  
    uint8_t status;
    uint8_t status_hi;   
    uint16_t unk06;    
};

void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);
bool FUN_140cc9000(SoundChannel_140cc4e40* channel, void* source, uint32_t crc, uint32_t* channelID, SoundHandle_140cc4e40** handles);
bool FUN_141ac81f0(SoundHandle_140cc4e40* handle);
bool FUN_141ac88c0(SoundHandle_140cc4e40* handle, bool flag);

// src: PC_PDB_2019 0x140cc4e40
int FUN_140cc4e40(Closure_140cc4e40* closure, void*, ChannelObject_140cc4e40* channelObject)
{
    SoundData_140cc4e40* data = closure->data;
    SoundHandle_140cc4e40 handles[2];
    handles[0].soundID = 0xffffffff;
    handles[0].status = 0x0; handles[0].status_hi = 0x0;
    handles[1].soundID = 0xffffffff;
    handles[1].status = 0x0; handles[1].status_hi = 0x0;

    uint32_t crc;
    SoundChannel_140cc4e40* channel = &channelObject->channel;
    FUN_141b107a0(crc, data->channelID, 0);

    SoundHandle_140cc4e40* handleList = &handles[0];
    if (FUN_140cc9000(channel, channel->source, crc, &data->channelID, &handleList))
    {
        if (FUN_141ac81f0(&handles[1]))
            FUN_141ac88c0(&handles[1], false);
        if (FUN_141ac81f0(&handles[0]))
            FUN_141ac88c0(&handles[0], false);
    }
    return 1;
}
}   // namespace f4m_140cc4e40

// @f4 0x140cc4f00
namespace f4m_140cc4f00 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x0000
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

namespace A0xa30a2e76 {
struct ReceiverData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
};
}

extern "C" void FUN_140cca9d0(void* table, void* functor);

namespace {

// src: PC_PDB_2019 0x140cc4f00
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData)
{
    bool bsynced = false;
    struct Functor {
        A0xa30a2e76::ReceiverData& rcvr;
        bool& synced;
        Functor(A0xa30a2e76::ReceiverData& r, bool& s) : rcvr(r), synced(s) {}
    } functor(arNewRcvrData, bsynced);
    FUN_140cca9d0(&arTransData.map.table, &functor);

    ReceiverSlot* slot;
    if (arNewRcvrData.map.GetAt(arTransData.key, slot))
        slot->synced = true;
    return bsynced;
}

}
}   // namespace f4m_140cc4f00

// @f4 0x140cc4fd0
namespace f4m_140cc4fd0 {
// Two values carried by the visitor.
struct VisitorPair {
    void* first;
    void* second;
};

struct VisitedEntry {
    void* key;
    char children[8];
};

// The pair plus the entry being visited, handed to the child walk.
struct VisitorFrame {
    VisitorPair pair;
    VisitedEntry** entry;
};

void FUN_140cc9d60(void* children, VisitorFrame* frame);

// src: reasoned name (forwards the visitor's pair and the current entry to the walk over the entry's children; always continues)
int VisitEntryChildren(const VisitorPair* pair, void* unused, VisitedEntry* entry)
{
    VisitorFrame frame;
    frame.pair.first = pair->first;
    frame.pair.second = pair->second;
    frame.entry = &entry;
    FUN_140cc9d60(entry->children, &frame);
    return 1;
}
}   // namespace f4m_140cc4fd0
