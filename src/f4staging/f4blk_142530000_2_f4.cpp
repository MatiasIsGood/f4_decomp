// src/f4staging/f4blk_142530000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x142532740
namespace f4m_142532740 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void FUN_1424891c0(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { FUN_1424891c0(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void FUN_142532270(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { FUN_142532270(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;
template<>
// src: PC_PDB_2019 0x142532740
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObstaclePointer* items = static_cast<ObstaclePointer*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObstaclePointer();
}
}   // namespace f4m_142532740

// @f4 0x1425328d0
namespace f4m_1425328d0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);

class BSPathingLocation;
extern void FUN_1424891c0(BSPathingLocation*);
class BSPathingLocation {
    float Location[3];
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    ~BSPathingLocation() { FUN_1424891c0(this); }
};
namespace VelocityObstacle { class ObstaclePolygon; }
template<class T, unsigned N> class BSTSmallArray;
typedef BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> ObstaclePolygons;
extern void FUN_142532270(ObstaclePolygons*);
template<> class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
    __declspec(align(8)) unsigned char storage[688];
public:
    ~BSTSmallArray() { FUN_142532270(this); }
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};
class NavmeshBoundsBuildObstacleOperation : public BSIntrusiveRefCounted {
    ObstaclePolygons Polygons;
    int eResult;
    BSPathingLocation Location;
    float fDistance, fOffset;
public:
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), object, false);
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};
typedef BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount> ObstaclePointer;

extern void FUN_142532740(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x1425328d0
void BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstaclePointer* items = static_cast<ObstaclePointer*>(data);
        if (items) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~ObstaclePointer();
            size = 0;
        }
    } else {
        FUN_142532740(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstaclePointer));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1425328d0

// @f4 0x142532a80
namespace f4m_142532a80 {
class BSPathEventManager;
class BSPathingRequest;

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern BSPathEventManager* DAT_145aa4700;

void FUN_141b0f450(char* apManager, uint32_t* apInitState);
void FUN_141b0f2e0(char* apManager, void* apMemory, bool abAligned);
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

inline void FreeMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apMemory, false);
}

// The list of callback ids waiting on one pathing request.
class CallbackIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~CallbackIDArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    static void operator delete(void* apMemory) { FreeMemory(apMemory); }
};

struct CallbackEntry
{
    const BSPathingRequest* pRequest;
    CallbackIDArray* pCallbackIDs;
    CallbackEntry* pNext;
};

struct CallbackTableBase
{
    uint32_t uiReserved;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    CallbackEntry* pSentinel;
    void* pAllocatorState;
    CallbackEntry* pEntries;
};

void FUN_142533880(CallbackTableBase* apTable);

// Pathing request -> callback id list; owns the lists.
class CallbackMap
{
public:
    ~CallbackMap() { FUN_142533880(&table); }

    uint64_t uiHashState;
    CallbackTableBase table;
};

struct PathEventSource
{
    uint64_t sinkState[11];
};

void FUN_1425337b0(PathEventSource* apSource);

struct PathEventSourceBase : PathEventSource
{
    ~PathEventSourceBase() { FUN_1425337b0(this); }
};

struct PathEventManagerSingleton
{
    ~PathEventManagerSingleton() { DAT_145aa4700 = 0; }

    uint8_t ucSingletonState;
};

class BSPathEventManager : public PathEventManagerSingleton, public PathEventSourceBase
{
public:
    virtual ~BSPathEventManager();

    CallbackMap PathingCallbacks;
    uint32_t uiNextUniqueID;
};

// src: PC_PDB_2019 0x142532a80
BSPathEventManager::~BSPathEventManager()
{
    // Free every callback id list and empty the table before the members go away.
    CallbackTableBase& rTable = PathingCallbacks.table;
    if (rTable.pEntries)
    {
        CallbackEntry* pEntry = rTable.pEntries;
        for (uint32_t uiRemaining = rTable.uiCapacity; uiRemaining != 0; ++pEntry)
        {
            --uiRemaining;
            if (pEntry->pNext)
            {
                delete pEntry->pCallbackIDs;
                pEntry->pNext = 0;
            }
        }
    }
    else
    {
        rTable.uiCapacity = 0;
    }
    rTable.uiFree = rTable.uiCapacity;
    rTable.uiLastFree = rTable.uiCapacity;
}
}   // namespace f4m_142532a80

// @f4 0x142532b80
namespace f4m_142532b80 {
// BSPathEventManager::AddRequest (0x142532b80): gives a pathing request a new callback id and records it among the
// request's ids.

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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    template <class> friend class BSTScatterTableKernel;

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

private:
    void Rehash();

protected:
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                                public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                   BSTScatterTableDefaultHashPolicy<Key>,
                                                                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                                   8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(unsigned int auiReserve);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t push_back(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            ::new (static_cast<T*>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

class BSPathingRequest;

class BSPathEventManager
{
public:
    unsigned int AddRequest(const BSPathingRequest* apRequest);

    char cPad00[0x68];
    BSTHashMap<const BSPathingRequest*, BSTArray<unsigned int>*, BSTDefaultScatterTable> PathingCallbacks;    // 68
    unsigned int uiNextUniqueID;                                                                            // 98
};

// src: PC_PDB_2019 0x142532b80
unsigned int BSPathEventManager::AddRequest(const BSPathingRequest* apRequest)
{
    unsigned int uiID = (unsigned int)-1;
    if (apRequest)
    {
        BSTArray<unsigned int>* pcallbacks = 0;
        PathingCallbacks.GetValue(apRequest, pcallbacks);
        if (!pcallbacks)
        {
            pcallbacks = new BSTArray<unsigned int>(1);
            PathingCallbacks.SetAt(apRequest, pcallbacks);
        }
        uiID = uiNextUniqueID++;
        pcallbacks->push_back(uiID);
    }
    return uiID;
}
}   // namespace f4m_142532b80
