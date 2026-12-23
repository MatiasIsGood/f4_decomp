// src/f4staging/f4blk_140020000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14002b110
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14002b110 {
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

template <class T> class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    ~BSTSingletonSDM();
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> >
    {
    public:
        BSTEventSource<T> source;
    };
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
struct ImportantEventData;

extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;     // EventSource<AnimationDataSetupEvent>::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;   // EventSource<AnimationDataCleanupEvent>::pinstanceS

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

void FUN_14002d9e0(void* pTable);   // BSTScatterTableBase<...BehaviorGraphSpecificData*...>::~BSTScatterTableBase (PC_PDB_2019)

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    ~BSTScatterTableBase() { FUN_14002d9e0(this); }
    // Q14: __forceinline, so the table's own this pointer stays live as in the game's inlined member
    // (it clears the table and deletes the pointed-to values; only used for pointer-valued tables)
    __forceinline void ClearAndDeleteValues()
    {
        Entry* pEntry = this->pTable;
        if (pEntry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    delete pEntry->value;
                    pEntry->pNext = 0;
                    pEntry->~BSTScatterTableEntry();
                }
            }
        }
        else
            this->uiSize = 0;
        this->uiLastFree = this->uiFree = this->uiSize;
    }

    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

namespace
{
    // Field names are guesses.
    struct BehaviorGraphSpecificData
    {
        BSTArray<ImportantEventData> ImportantEvents;
        BSFixedString GraphName;

        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    };

    class BehaviorGraphSpecificDataLookupSingleton :
        public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton>,
        public BSTEventSink<AnimationDataSetupEvent>,
        public BSTEventSink<AnimationDataCleanupEvent>
    {
    public:
        virtual ~BehaviorGraphSpecificDataLookupSingleton();
        virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent, BSTEventSource<AnimationDataSetupEvent>* apSource);
        virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEvent, BSTEventSource<AnimationDataCleanupEvent>* apSource);

        BSTHashMap<BSFixedString, BehaviorGraphSpecificData*> DataMap;   // name is a guess
    };
}

extern BehaviorGraphSpecificDataLookupSingleton* DAT_1458cec20;   // BehaviorGraphSpecificDataLookupSingleton::pinstanceS

template <>
inline BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton>::~BSTSingletonSDM()
{
    DAT_1458cec20 = 0;
}

// src: PC_PDB_2019 0x14002b110
BehaviorGraphSpecificDataLookupSingleton::~BehaviorGraphSpecificDataLookupSingleton()
{
    if (DAT_1458cec78)
        DAT_1458cec78->source.UnregisterSink(this);
    if (DAT_1458cec80)
        DAT_1458cec80->source.UnregisterSink(this);

    DataMap.ClearAndDeleteValues();
}
}   // namespace f4m_14002b110
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
