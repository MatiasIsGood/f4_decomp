// src/f4staging/f4blk_140020000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14002b010
namespace f4m_14002b010 {
// Object whose vtable is installed here (src: RTTI IAnimationEventDataForEachFunctor).
struct IAnimationEventDataForEachFunctor {
    const void* const* vtable;
};

// vtable of IAnimationEventDataForEachFunctor (src: RTTI .?AVIAnimationEventDataForEachFunctor@@)
extern const void* const DAT_142c4b8e8[];

// src: RTTI (constructor of IAnimationEventDataForEachFunctor with nothing to do but install its vtable)
void ConstructIAnimationEventDataForEachFunctor(IAnimationEventDataForEachFunctor* object)
{
    object->vtable = DAT_142c4b8e8;
}
}   // namespace f4m_14002b010

// @f4 0x14002b030
namespace f4m_14002b030 {
struct Singleton_14002b030
{
    const void* unk00;                      
    const void* unk08;                      
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint32_t unk20;                         
    uint32_t unk24;                         
    uint32_t unk28;                         
    uint32_t unk2c;                         
    void* unk30;                            
    uint64_t unk38;                         
    void* unk40;                            
};

struct Probe_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
};

struct EventManager_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t eventSource;                   
};

struct EventList_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t eventSource;                   
};

extern const void* const DAT_142c4b948[];
extern const void* const DAT_142c4b960[];
extern uint64_t DAT_1436ccfb8;
extern Singleton_14002b030* DAT_1458cec20;
extern EventManager_14002b030* DAT_1458cec18;
extern EventList_14002b030* DAT_1458cec78;
extern uint64_t DAT_1458cec90;
extern EventList_14002b030* DAT_1458cec80;
extern uint64_t DAT_1458ced00;

EventList_14002b030* FUN_14002d510(uint64_t* eventId, uint64_t* eventSource);
EventList_14002b030* FUN_14002d460(uint64_t* eventId, uint64_t* eventSource);
void FUN_14002f310(uint64_t* eventSource, Singleton_14002b030* sink);
void FUN_14002f160(uint64_t* eventSource, const void* sink);

Singleton_14002b030* FUN_14002b030(Singleton_14002b030* singleton)
{
    Probe_14002b030* probe = reinterpret_cast<Probe_14002b030*>(&singleton->unk10);
    DAT_1458cec20 = probe ? reinterpret_cast<Singleton_14002b030*>(probe - 1) : nullptr;

    singleton->unk00 = DAT_142c4b948;
    (&singleton->unk08)[0] = DAT_142c4b960;
    singleton->unk24 = 0;
    singleton->unk28 = 0;
    singleton->unk2c = 0;
    singleton->unk40 = 0;
    singleton->unk30 = &DAT_1436ccfb8;

    EventList_14002b030* list = DAT_1458cec78;
    if (list == nullptr)
    {
        list = FUN_14002d510(&DAT_1458cec90, &DAT_1458cec18->eventSource);
        DAT_1458cec78 = list;
    }
    FUN_14002f310(&list->eventSource, singleton);

    EventList_14002b030* list2 = DAT_1458cec80;
    if (list2 == nullptr)
    {
        list2 = FUN_14002d460(&DAT_1458ced00, &DAT_1458cec18->eventSource);
        DAT_1458cec80 = list2;
    }
    FUN_14002f160(&list2->eventSource, &singleton->unk08);

    return singleton;
}
}   // namespace f4m_14002b030

// @f4 0x14002b290
namespace f4m_14002b290 {
extern "C" {
uint64_t FUN_1414aeba0(void* self);
const uint32_t* FUN_141b6f0e0(void* storage, const char* path);
void FUN_14002c110(void* registry, uint32_t pathId, void* context);
extern const char DAT_142c4b970[];
extern uint8_t* DAT_1438ccfd0;
}

// src: Meshes/AnimTextData/AnimEventInfo/
int RegisterAnimEventInfo(void* self)
{
    struct {
        uint64_t pathStorage[2];
        uint64_t value;
        void* owner;
    } request;

    const uint64_t value = FUN_1414aeba0(self);
    request.owner = self;
    request.value = value;
    const uint32_t* path = FUN_141b6f0e0(request.pathStorage, DAT_142c4b970);
    FUN_14002c110(DAT_1438ccfd0 + 0x100, path[2], &request.value);
    return 0;
}
}   // namespace f4m_14002b290

// @f4 0x14002b2f0
namespace f4m_14002b2f0 {
// src: PC_PDB_2019 0x14002b2f0

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

struct AnimationDataCleanupEvent {};

template <class T>
class BSTEventSource;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct ImportantEventData {};

extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* alloc);
extern "C" void FUN_14002e8e0(void* arr, uint32_t start, uint32_t count);

extern "C" char DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* mgr, uint32_t* fence);
public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }
};

struct BehaviorSpecificData {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;
    BSFixedString name;
};

struct ScatterEntry {
    BSFixedString key;
    BehaviorSpecificData* value;
    ScatterEntry* next;
};

namespace {

class BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& ev, BSTEventSource<AnimationDataCleanupEvent>* source);

    uint8_t pad08[0x14];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint8_t pad28[0x10];
    ScatterEntry* pEntries;
};

BSEventNotifyControl BehaviorGraphSpecificDataLookupSingleton::ProcessEvent(
    const AnimationDataCleanupEvent& __formal,
    BSTEventSource<AnimationDataCleanupEvent>* source)
{
    if (pEntries) {
        uint32_t count = uiSize;
        if (count) {
            ScatterEntry* entry = pEntries;
            do {
                --count;
                if (entry->next) {
                    BehaviorSpecificData* val = entry->value;
                    if (val) {
                        val->name.~BSFixedString();
                        if (val->alloc.data) {
                            FUN_14002e8e0(&val->alloc, 0, val->base.size);
                            val->alloc.Deallocate();
                            val->base.size = 0;
                        }
                        FUN_141b10fc0(&val->base);
                        FUN_141b11250(&val->alloc);
                        MemoryManager::GetSingleton()->Deallocate(val, false);
                    }
                    entry->next = nullptr;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (count);
        }
    } else {
        uiSize = 0;
    }

    uint32_t cap = uiSize;
    uiFreeCount = cap;
    uiFreeOffset = cap;
    return kContinue;
}

} // namespace
}   // namespace f4m_14002b2f0

// @f4 0x14002b3f0
namespace f4m_14002b3f0 {
// Pooled string handle: FUN_14002ae50 compares two handles, FUN_141b41ed0 assigns one.
struct FixedString {
    const void* data;

    bool FUN_14002ae50(const FixedString& other) const;
    FixedString& FUN_141b41ed0(const FixedString& other);
};

void FUN_141b10830(uint32_t& crc, const void* key, uint32_t seed);

// Small array of strings that keeps one element inline; bit 31 of the capacity word marks inline storage.
struct StringSmallArray {
    uint32_t capacity;
    uint32_t unk04;
    union {
        FixedString* heap;
        FixedString local[1];
    };
    uint32_t size;
    uint32_t unk14;

    const FixedString* GetData() const { return (capacity & 0x80000000) ? local : heap; }
};

// A name and the strings stored under it.
struct NamedStrings {
    FixedString name;
    StringSmallArray values;
    uint64_t unk20;
};

struct NamedStringsArray {
    NamedStrings* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

// Scatter-table slot: key, value and the next slot of the chain.
struct Entry {
    FixedString key;
    NamedStringsArray* value;
    Entry* next;
};

// The engine's hash table keyed by string handles.
struct StringScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    Entry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }

    // Looks key up; on success stores its value.
    bool Find(const FixedString& key, NamedStringsArray*& value) const {
        uint32_t crc;
        FUN_141b10830(crc, key.data, 0);
        Entry* found = 0;
        Entry* entry = GetEntry(crc);
        if (entry && entry->next) {
            do {
                if (entry->key.data == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        bool ok = found != 0;
        if (ok) value = found->value;
        return ok;
    }
};

struct StringTableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    StringScatterTable table;

    bool FUN_14002b3f0(const FixedString& key, const FixedString& name, FixedString& out);
};

// Finds the list stored under key, then the entry called name in it, and copies that entry's first string to out.
bool StringTableOwner::FUN_14002b3f0(const FixedString& key, const FixedString& name, FixedString& out) {
    NamedStringsArray* list;
    if (!table.Find(key, list) || !list) return false;
    uint32_t count = list->size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        NamedStrings* items = list->data;
        if (items[i].name.FUN_14002ae50(name)) index = i;
    }
    if (index != 0xFFFFFFFF) {
        NamedStrings& named = list->data[index];
        if (named.values.size != 0) {
            out.FUN_141b41ed0(*named.values.GetData());
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14002b3f0

// @f4 0x14002b530
namespace f4m_14002b530 {
// src: PC_PDB_2019 0x14002b530

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 0, kStop = 1 };
}

struct ImportantEventData;

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

template <class V>
struct FixedStringTable
{
    struct Entry
    {
        BSFixedString Key;
        V Value;
        Entry* pNext;
    };

    __forceinline const Entry* Find(const BSFixedString& arName) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        const Entry* pFound = 0;
        if (!pEntries) {
            return pFound;
        }
        {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedString& arName, V& arValue) const
    {
        const Entry* pEntry = Find(arName);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;   // +0x04
    char pad08[0x8];
    Entry* pSentinel;          // +0x10
    char pad18[0x8];
    Entry* pEntries;           // +0x20
};

template <class V>
struct FixedStringMap
{
    void* pPad00;
    FixedStringTable<V> kTable;   // +0x08
};

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        typedef BSTArray<ImportantEventData, BSTArrayHeapAllocator> EventDataArray;

        bool ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor);

        char pad00[0x18];
        FixedStringMap<EventDataArray*> ImportantEventMap;   // +0x18
    };
}

bool BehaviorGraphSpecificDataLookupSingleton::ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor)
{
    EventDataArray* pArray;
    if (ImportantEventMap.kTable.GetAt(arRootBehaviorName, pArray) && pArray) {
        pArray->ForEach(arFunctor);
        return true;
    }
    return false;
}
}   // namespace f4m_14002b530

// @f4 0x14002b5f0
namespace f4m_14002b5f0 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    const char* QString() const;
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arRHS);
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPool::Entry* pData;
};

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BehaviorSpecificData
{
    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    BSFixedString kRemappedBehaviorName;
};

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                key_type kTarget = arKey;
                do
                {
                    if (pEntry->kKey == kTarget)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->kValue;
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

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage> >, 8> > BehaviorMap;

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arBehaviorName);

        void* pUnk00;
        void* pUnk08;
        void* pUnk10;
        void* pUnk18;
        BehaviorMap kBehaviorMap;
    };

    // src: PC_PDB_2019 0x14002b5f0
    bool BehaviorGraphSpecificDataLookupSingleton::GetRemappedBehaviorName(BSFixedString& arBehaviorName)
    {
        if (BSSubBehaviorUtils::DoesBehaviorWrap(arBehaviorName.QString()))
        {
            BehaviorSpecificData* pData;
            if (kBehaviorMap.GetAt(arBehaviorName, pData) && pData && pData->kRemappedBehaviorName.QLength() > 0)
            {
                arBehaviorName = pData->kRemappedBehaviorName;
                return true;
            }
        }
        return false;
    }
}
}   // namespace f4m_14002b5f0

// @f4 0x14002ba10
namespace f4m_14002ba10 {
struct IDPair
{
    uint32_t file; // +0
    uint32_t ext;  // +4
};

struct StreamRef
{
    void* ptr;     // +0
};

struct GraphData
{
    uint8_t alloc[0x10];  // +0
    uint8_t base[0x8];    // +0x10
    uint8_t wrapped[0x8]; // +0x18
};

struct ResultHolder
{
    uint8_t* volatile ptr; // +0
};

struct RefObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    uint8_t pad[4];        // +8
    volatile long flags;   // +0xc
};

struct Lambda
{
    IDPair* id;    // +0
    void* table;   // +8

    int FUN_14002ba10(IDPair* fileID, StreamRef* stream) const;
};

extern "C"
{
    extern int DAT_1438cce00;
    extern unsigned char DAT_1438cc980[];

    bool FUN_14002b6c0(void*, void*, void*);
    bool FUN_14002cbe0(void*, void*, uint32_t, void*, void*, void*);
    void FUN_14002e8e0(void*, uint32_t, uint32_t);
    void FUN_14002f670(void*);
    void FUN_141b93840(void*, void*, uint8_t, uint8_t);
    void FUN_141b0f450(void*, void*);
    void* FUN_141b0efd0(void*, int, int, int);
    void FUN_141b10830(void*, void*, uint32_t);
    void FUN_141b10d00(void*);
    void FUN_141b10fc0(void*);
    void FUN_141b10fd0(void*);
    void FUN_141b111f0(void*);
    void FUN_141b11250(void*);
    void FUN_141b41ca0(void*);
    void FUN_141b41e40(void*, void*);
    void FUN_141b41e60(void*);
    void FUN_141b93a00(void*);
}

int Lambda::FUN_14002ba10(IDPair* fileID, StreamRef* stream) const
{
    uint64_t key1 = ((uint64_t)fileID->ext << 0x20) | fileID->file;
    IDPair* idp = id;
    uint64_t key2 = ((uint64_t)idp->ext << 0x20) | idp->file;
    if (key1 == key2)
    {
        return 1;
    }
    bool readAll = true;

    uint8_t behaviorName[0x8];
    uint8_t SetStream[0x30];
    GraphData graphData;

    FUN_141b93840(SetStream, stream, readAll, readAll);
    FUN_141b10fd0(graphData.alloc);
    FUN_141b10d00(graphData.base);
    FUN_141b41ca0(graphData.wrapped);
    FUN_141b41ca0(behaviorName);
    if (FUN_14002b6c0(SetStream, behaviorName, graphData.alloc))
    {
        uint8_t temp;
        uint32_t crc;
        ResultHolder holder;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        uint8_t* p = (uint8_t*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, 0);
        if (p != 0)
        {
            FUN_141b10fd0(p);
            FUN_141b10d00(p + 0x10);
            FUN_141b41e40(p + 0x18, graphData.wrapped);
            uint32_t a = *(uint32_t*)(p + 0x10);
            uint32_t b = *(uint32_t*)graphData.base;
            ((uint32_t*)graphData.base)[0] = a;
            ((uint32_t*)(p + 0x10))[0] = b;
            uint32_t c = *(uint32_t*)(p + 8);
            uint32_t d = *(uint32_t*)(graphData.alloc + 8);
            ((uint32_t*)(graphData.alloc + 8))[0] = c;
            holder.ptr = p;
            ((uint32_t*)(p + 8))[0] = d;
            void* e = *(void**)p;
            void* f = *(void**)graphData.alloc;
            ((void**)graphData.alloc)[0] = e;
            ((void**)p)[0] = f;
        }
        else
        {
            holder.ptr = 0;
        }
        uint8_t* tbl = (uint8_t*)table + 0x20;
        FUN_141b10830(&crc, *(void**)behaviorName, 0);
        uint32_t crcVal = crc;
        while (!FUN_14002cbe0(tbl, *(void**)(tbl + 0x20), crcVal, behaviorName, (void*)&holder.ptr, &temp))
        {
            FUN_14002f670(tbl);
        }
    }
    RefObj* ref = *(RefObj**)stream;
    long oldFlags;
    do
    {
        oldFlags = ref->flags;
    }
    while (_InterlockedCompareExchange(&ref->flags, oldFlags & 0xfffffff1, oldFlags) != oldFlags);
    ref->vf2();
    FUN_141b41e60(behaviorName);
    FUN_141b41e60(graphData.wrapped);
    if (*(void**)graphData.alloc != 0)
    {
        FUN_14002e8e0(graphData.alloc, 0, *(uint32_t*)graphData.base);
        FUN_141b111f0(graphData.alloc);
        *(uint32_t*)graphData.base = 0;
    }
    FUN_141b10fc0(graphData.base);
    FUN_141b11250(graphData.alloc);
    FUN_141b93a00(SetStream);
    return 1;
}
}   // namespace f4m_14002ba10

// @f4 0x14002bc60
namespace f4m_14002bc60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14002bc60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002bc60

// @f4 0x14002bcf0
namespace f4m_14002bcf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14002bcf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14002bcf0

// @f4 0x14002bd40
namespace f4m_14002bd40 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool FUN_14002bd40(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_14002bd40

// @f4 0x14002bda0
namespace f4m_14002bda0 {
struct Item_bda0 { char data[0x28]; };
struct Outer_bda0 {
    Item_bda0* data;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

extern "C" void* FUN_141b41fe0(void*);
extern "C" void FUN_141b41d40(void*, void*);
extern "C" void FUN_141b10d00(void*);

uint32_t FUN_14002bda0(Outer_bda0* self, void* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x28);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        Item_bda0* slot = &self->data[idx];
        if (slot) {
            void* p = FUN_141b41fe0(src);
            FUN_141b41d40(slot, p);
            *(uint32_t*)((char*)slot + 8) = 0x80000000;
            FUN_141b10d00((char*)slot + 0x18);
            *(uint8_t*)((char*)slot + 0x20) = 0;
        }
    }
    return idx;
}
}   // namespace f4m_14002bda0

// @f4 0x14002be40
namespace f4m_14002be40 {
template<int N> class BSTSmallArrayHeapAllocator {};

struct Outer_be40 {
    uint32_t flags;
    char pad[0xc];
    BSTArrayBase array;
};

extern "C" void FUN_141b41d40(void*, void*);

uint32_t FUN_14002be40(Outer_be40* self, void* src)
{
    uint32_t count = self->flags & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 8);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        uint64_t* data = (self->flags & 0x80000000u)
            ? (uint64_t*)((char*)self + 8)
            : *(uint64_t**)((char*)self + 8);
        uint64_t* slot = &data[idx];
        if (slot)
            FUN_141b41d40(slot, src);
    }
    return idx;
}
}   // namespace f4m_14002be40

// @f4 0x14002bfc0
namespace f4m_14002bfc0 {
const char* FUN_141b41fe0(const void* str) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

enum { SMALL_ARRAY_INLINE = 0x80000000 };

struct Entry_14002bfc0
{
    BSFixedString name;             // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    char storage[8];                // 0x10
    BSTArrayBase base;              // 0x18
    uint32_t pad1c;
    uint8_t flag;                   // 0x20
    char pad21[7];

    Entry_14002bfc0(const char* text) throw() : name(text), capacity(SMALL_ARRAY_INLINE)
    {
        FUN_141b10d00(&base);
        flag = 0;
    }
};

struct EntryArray_14002bfc0
{
    Entry_14002bfc0* data;

    void FUN_14002bfc0(uint32_t index, uint32_t count, const void* name);
};

void EntryArray_14002bfc0::FUN_14002bfc0(uint32_t index, uint32_t count, const void* name)
{
    Entry_14002bfc0* entry = &data[index];
    for (uint32_t i = 0; i < count; ++i, ++entry)
        new (entry) Entry_14002bfc0(FUN_141b41fe0(name));
}
}   // namespace f4m_14002bfc0
