// src/f4staging/f4blk_141600000_e_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14160ea00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14160ea00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;
};

namespace BSCRC32 { void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulKey, unsigned int auiStart); }

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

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

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown08;   // meaning unknown
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<const unsigned __int64&>(aKey), 0);   // both key types are one 8-byte value
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    bool GetAt(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(aKey, arValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BoundAnimationData;

// Layout from the offsets this function reads; field names are guesses.
class ClipGeneratorData
{
public:
    BSFixedString animationName;   // 0x00
    unsigned char ucUnknown08[10];   // meaning unknown
    bool bUseClipName;             // 0x12
};

struct LoadedGraphData
{
    BSTHashMap<BSFixedString, const ClipGeneratorData*, BSTDefaultScatterTable> clipGenerators;   // 0x00
};

struct SubgraphClipData
{
    BSFixedString graphName;                                                       // 0x00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> animationNames;   // 0x08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> > boundAnimations;   // 0x38
    bool bUnknown50;   // meaning unknown
    bool bBound;       // 0x51
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
};

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>,
                                   public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    class AnimationClipData
    {
    public:
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arClipNameC,
                            const BSFixedString& arAnimationNameC, AnimationClipData& arAnimClipData) const;

private:
    bool AddBoundAnimationDataHelper(BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arData) const;

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;
    mutable BSReadWriteLock ClipDataSingletonLock;
};

// src: PC_PDB_2019 0x14160ea00
bool AnimationClipDataSingleton::GetClipInformation(const SubgraphIdentifier& arIdentifierC,
    const BSFixedString& arClipNameC, const BSFixedString& arAnimationNameC, AnimationClipData& arAnimClipData) const
{
    SubgraphClipData* pSubgraph = 0;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ClipDataSingletonLock);
        mSubgraphData.GetAt(arIdentifierC, pSubgraph);
    }

    bool bResult = false;
    if (pSubgraph)
    {
        if (!pSubgraph->bBound)
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ClipDataSingletonLock);
            if (!pSubgraph->bBound)
            {
                for (unsigned int i = 0; i < pSubgraph->boundAnimations.size; ++i)
                    AddBoundAnimationDataHelper(pSubgraph->boundAnimations[i]);
                pSubgraph->bBound = true;
            }
        }

        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ClipDataSingletonLock);
        const LoadedGraphData* pGraphData;
        if (mClipGeneratorData.GetAt(pSubgraph->graphName, pGraphData) && pGraphData)
        {
            const ClipGeneratorData* pClipData;
            if (pGraphData->clipGenerators.GetAt(arClipNameC, pClipData) && pClipData)
            {
                BSFixedString nameToQuery;
                if (!pClipData->bUseClipName)
                    pSubgraph->animationNames.GetAt(pClipData->animationName, nameToQuery);
                else
                    nameToQuery = arAnimationNameC;

                if (nameToQuery.QLength())
                {
                    BoundAnimationData* pAnimData;
                    if (mAnimationOffsetData.GetAt(nameToQuery, pAnimData) && pAnimData)
                    {
                        bResult = true;
                        arAnimClipData.pClipData = pClipData;
                        arAnimClipData.pAnimData = pAnimData;
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14160ea00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
