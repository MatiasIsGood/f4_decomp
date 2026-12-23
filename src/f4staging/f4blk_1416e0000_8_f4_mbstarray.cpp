// src/f4staging/f4blk_1416e0000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1416e8920
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416e8920 {
#define BSTARRAY_SPECIAL_MEMBERS


struct AnimationDataSetupEvent {};
struct AnimationDataCleanupEvent {};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            for (uint32_t i = this->size; i; --i, ++pItems)
                pItems->~T();
            this->Allocator::Deallocate();
            this->size = 0;
        }
    }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
};

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& arEvent) = 0;
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

// Stand-in for BSTGlobalEvent::EventSource<T> (name is a guess): the source itself sits 0x10 bytes in.
template <class T>
struct GlobalEventSource
{
    uint64_t uiUnknown00;      // meaning unknown (kill-event sink base)
    uint64_t uiUnknown08;      // meaning unknown
    BSTEventSource<T> source;
};

extern GlobalEventSource<AnimationDataSetupEvent>* DAT_1458cec78;     // BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::pinstanceS
extern GlobalEventSource<AnimationDataCleanupEvent>* DAT_1458cec80;   // BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::pinstanceS
extern void* DAT_145b03168;                                           // AnimationFileLookupSingletonHelper pinstanceS

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::hash_policy
{
    typedef typename Traits::entry_type Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    // name and signature are guesses: empties every slot, handing each pair to the functor first
    void Clear(void (*apFunctor)(const Key&, const Value&))
    {
        Entry* pEntry = pTable;
        if (pEntry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    apFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~Entry();
                }
            }
        }
        else
            this->uiSize = 0;
        this->uiLastFree = this->uiFree = this->uiSize;
    }
protected:
    ~BSTScatterTableBase();
};

template <class Key, class Value>
struct DefaultScatterTableTraits
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> Type;
};

// The map's own traits come first; the hierarchy above the scatter table is a guess that gives the real offsets.
template <class Key, class Value> struct BSTHashMapTraits : DefaultScatterTableTraits<Key, Value>::Type {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>,
                   public BSTScatterTableBase<typename DefaultScatterTableTraits<Key, Value>::Type>
{
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    ~BSTSingletonSDM() { DAT_145b03168 = 0; }
};

typedef const BSTArray<BSFixedString>* FileListPtr;

namespace
{
    template <class Key>
    void DeleteFileList(const Key&, const FileListPtr& apFileList)   // name is a guess
    {
        delete apFileList;
    }

    class AnimationFileLookupSingletonHelper : public BSTSingletonSDM<AnimationFileLookupSingletonHelper>,
                                               public BSTEventSink<AnimationDataSetupEvent>,
                                               public BSTEventSink<AnimationDataCleanupEvent>
    {
    public:
        virtual ~AnimationFileLookupSingletonHelper();
        virtual void ProcessEvent(const AnimationDataSetupEvent&);
        virtual void ProcessEvent(const AnimationDataCleanupEvent&);

        BSTHashMap<BSFixedString, FileListPtr> kFilesByName;          // name is a guess
        BSTHashMap<SubgraphIdentifier, FileListPtr> kFilesBySubgraph; // name is a guess
    };

    // src: PC_PDB_2019 0x1416e8920
    AnimationFileLookupSingletonHelper::~AnimationFileLookupSingletonHelper()
    {
        if (DAT_1458cec78)
            DAT_1458cec78->source.UnregisterSink(static_cast<BSTEventSink<AnimationDataSetupEvent>*>(this));
        if (DAT_1458cec80)
            DAT_1458cec80->source.UnregisterSink(static_cast<BSTEventSink<AnimationDataCleanupEvent>*>(this));

        kFilesByName.Clear(DeleteFileList<BSFixedString>);
        kFilesBySubgraph.Clear(DeleteFileList<SubgraphIdentifier>);
    }
}
}   // namespace f4m_1416e8920
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
