// src/f4staging/f4blk_140c30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <new>

// @f4 0x140c31040
namespace f4m_140c31040 {
// FUN_140c31040: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c31040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c31040(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c31040 {
    Item_140c31040* FUN_140c31040(size_t a_count);
};

Item_140c31040* Allocator_140c31040::FUN_140c31040(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c31040) < a_count ||
               (block = HeapAllocate_140c31040(a_count * sizeof(Item_140c31040))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c31040*>(block);
}
}   // namespace f4m_140c31040

// @f4 0x140c310b0
namespace f4m_140c310b0 {
// FUN_140c310b0: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c310b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c310b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c310b0 {
    Item_140c310b0* FUN_140c310b0(size_t a_count);
};

Item_140c310b0* Allocator_140c310b0::FUN_140c310b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c310b0) < a_count ||
               (block = HeapAllocate_140c310b0(a_count * sizeof(Item_140c310b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c310b0*>(block);
}
}   // namespace f4m_140c310b0

// @f4 0x140c31120
namespace f4m_140c31120 {
// FUN_140c31120: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140c31120 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140c31120(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140c31120 {
    Item_140c31120* FUN_140c31120(size_t a_count);
};

Item_140c31120* Allocator_140c31120::FUN_140c31120(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140c31120) < a_count ||
               (block = HeapAllocate_140c31120(a_count * sizeof(Item_140c31120))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140c31120*>(block);
}
}   // namespace f4m_140c31120

// @f4 0x140c31190
namespace f4m_140c31190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c31190(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31190

// @f4 0x140c311d0
namespace f4m_140c311d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c311d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c311d0

// @f4 0x140c31210
namespace f4m_140c31210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c31210(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31210

// @f4 0x140c31250
namespace f4m_140c31250 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c31250(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31250

// @f4 0x140c31290
namespace f4m_140c31290 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c31290(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c31290

// @f4 0x140c312d0
namespace f4m_140c312d0 {
extern "C" uint32_t DAT_143785a04;
extern "C" uint32_t DAT_1436d13e4;
extern "C" void FUN_141b10d00(BSTArrayBase* apBase);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual void vfn0();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <uint32_t* Sentinel>
struct ScatterTableStandin {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t unk20;
    void* pEntries;

    ScatterTableStandin()
        : uiCapacity(0),
          uiFreeCount(0),
          uiLastFree(0),
          pSentinel(Sentinel),
          pEntries(0) {}
};

struct HeapArrayStandin {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArrayStandin() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class PipboyObject : public PipboyValue {
public:
    PipboyObject(PipboyValue* apParent);

    ScatterTableStandin<&DAT_143785a04> MemberMap;
    ScatterTableStandin<&DAT_1436d13e4> AddedMemberIds;
    HeapArrayStandin RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c312d0
PipboyObject::PipboyObject(PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)),
      bNewlyCreated(true) {}
}   // namespace f4m_140c312d0

// @f4 0x140c31350
namespace f4m_140c31350 {
// src: RTTI (PipboyObject : PipboyValue). Destructor: clears its entries (FUN_140c31460), destroys its array
// (+0x78) and its members at +0x50 (FUN_1400ab2d0) and +0x20 (FUN_140c32790), then the PipboyValue part
// (FUN_140c47af0).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

class PipboyValue;
void FUN_140c47af0(PipboyValue* value) throw();   // PipboyValue::~PipboyValue

// src: RTTI (PipboyValue)
class __declspec(novtable) PipboyValue
{
public:
    virtual ~PipboyValue() { FUN_140c47af0(this); }

    char unk08[0x20 - 0x08];
};

struct NameMap140c31350
{
    ~NameMap140c31350() throw() { FUN_140c32790(); }
    void FUN_140c32790() throw();

    char unk00[0x30];
};

struct Member140c31350
{
    ~Member140c31350() throw() { FUN_1400ab2d0(); }
    void FUN_1400ab2d0() throw();

    char unk00[0x28];
};

struct PodArray140c31350
{
    ~PodArray140c31350() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    virtual ~PipboyObject();
    void FUN_140c31460() throw();

    NameMap140c31350 names;     // 20
    Member140c31350 members;    // 50
    PodArray140c31350 order;    // 78
};

PipboyObject::~PipboyObject()
{
    FUN_140c31460();
}
}   // namespace f4m_140c31350

// @f4 0x140c313d0
namespace f4m_140c313d0 {
// PipboyObject::RemoveMember (0x140c313d0): drops a named member, recording its ID as removed.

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyObject : public PipboyValue
{
public:
    void RemoveMember(const BSFixedString& arName);

private:
    void RecordRemovedMember(unsigned int auiId);

public:
    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;    // 18
};

// src: PC_PDB_2019 0x140c313d0
void PipboyObject::RemoveMember(const BSFixedString& arName)
{
    const BSFixedString* const& rpName = &arName;
    const unsigned __int64 ulData = (unsigned __int64)rpName->pData;
    PipboyValue* pmember = 0;
    MemberMap.RemoveAtData(*rpName, ulData, pmember);
    if (pmember)
    {
        RecordRemovedMember(pmember->GetId());
        delete pmember;
    }
}
}   // namespace f4m_140c313d0

// @f4 0x140c31460
namespace f4m_140c31460 {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pString;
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, id and dirty flag, parent)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    void Clear();

private:
    void RecordRemovedMember(unsigned int auiID);

public:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31460
void PipboyObject::Clear()
{
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(); it != MemberMap.end(); ++it)
    {
        PipboyValue* pValue = 0;
        if (it.operator->())
            pValue = it->kValue;
        RecordRemovedMember(pValue->GetId());
        delete pValue;
    }
    MemberMap.Clear();
}
}   // namespace f4m_140c31460

// @f4 0x140c31580
namespace f4m_140c31580 {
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

// src: reasoned names (vtable, parent and id before the dirty flag)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

class PipboyObject : public PipboyValue
{
public:
    virtual void ClearDirtyToGame();

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
};

// src: PC_PDB_2019 0x140c31580
void PipboyObject::ClearDirtyToGame()
{
    bDirtyToGame = false;
    for (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>::const_iterator it = MemberMap.begin(), itEnd = MemberMap.end(); it != itEnd; ++it)
    {
        if (it->kValue->bDirtyToGame)
            it->kValue->ClearDirtyToGame();
    }
}
}   // namespace f4m_140c31580

// @f4 0x140c31770
namespace f4m_140c31770 {
class BSByteBuffer;
class BSBinarySerializer {
public:
  BSByteBuffer *buffer;
};
class BSFixedString {
public:
  const char *text;
};
class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(BSBinarySerializer &, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
extern void FUN_140c47b20(PipboyValue *, BSBinarySerializer &, bool);
extern unsigned FUN_140c47b10(const PipboyValue *);
extern void FUN_141b0a730(BSByteBuffer *, const void *, unsigned __int64);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
extern unsigned FUN_141b42170(const BSFixedString *);
extern const char *FUN_141b41fe0(const BSFixedString *);
extern unsigned __int64 FUN_141b0cae0(BSBinarySerializer *, const char *,
                                      unsigned __int64);
extern void FUN_1400b3790(const unsigned &, const unsigned &);
inline void writeCount(BSBinarySerializer &out, unsigned short n) {
  FUN_141b0a730(out.buffer, &n, sizeof(n));
}
struct Member {
  BSFixedString name;
  PipboyValue *value;
  Member *next;
};
struct Id {
  unsigned key;
  Id *next;
};
template <class Entry> struct Table {
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned count() const { return capacity - freeCount; }
};
struct Visitor {
  bool &full;
  BSBinarySerializer &serializer;
};
extern void FUN_140c321e0(Table<Member> *, Visitor &);
struct RemovedIds : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  unsigned *begin() { return size == 0 ? 0 : static_cast<unsigned *>(data); }
  unsigned *end() {
    return size == 0 ? 0 : static_cast<unsigned *>(data) + size;
  }
};
struct MemberIterator {
  Member *item;
  Member *limit;
  enum Position { First, End };
  MemberIterator(const Table<Member> &table, Position position)
      : item(0), limit(0) {
    if (position == First) {
      if (table.entries) {
        limit = table.entries + table.capacity;
        item = table.entries;
        skip();
      }
    } else {
      item = table.entries ? table.entries + table.capacity : 0;
      limit = item;
    }
  }
  bool occupiedOrEnd() const { return item >= limit || item->next != 0; }
  void skip() {
    while (!occupiedOrEnd())
      ++item;
  }
  Member &operator*() const { return *item; }
  MemberIterator &operator++() {
    do {
      ++item;
    } while (item < limit && !item->next);
    return *this;
  }
  bool operator!=(const MemberIterator &rhs) const { return item != rhs.item; }
};
struct ObjectMembers {
  void *policy;
  Table<Member> table;
  MemberIterator begin() const {
    return MemberIterator(table, MemberIterator::First);
  }
  MemberIterator end() const {
    return MemberIterator(table, MemberIterator::End);
  }
};
struct AddedIds {
  void *policy;
  Table<Id> table;
  bool contains(const unsigned &key) const {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    if (table.entries) {
      Id *entry = table.entries + (crc & (table.capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key)
            return true;
          entry = entry->next;
        } while (entry && entry != table.sentinel);
      }
    }
    return false;
  }
  void clear() {
    Id *entry = table.entries;
    if (entry) {
      for (unsigned i = table.capacity; i--; ++entry) {
        if (entry->next) {
          FUN_1400b3790(entry->key, entry->key);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeIndex = table.freeCount = table.capacity;
  }
};
class PipboyObject : public PipboyValue {
  ObjectMembers MemberMap;
  AddedIds AddedMemberIds;
  RemovedIds RemovedMemberIds;
  bool bNewlyCreated;

public:
  virtual void SerializeChanges(BSBinarySerializer &, bool);
};
// src: PC_PDB_2019 0x140c31770
void PipboyObject::SerializeChanges(BSBinarySerializer &arSerializer,
                                    bool abFullSerialize) {
  {
    Visitor visitor = {abFullSerialize, arSerializer};
    FUN_140c321e0(&MemberMap.table, visitor);
  }
  bool added = AddedMemberIds.table.count() != 0;
  bool removed = RemovedMemberIds.size != 0;
  if (!added && !removed && !abFullSerialize && !bNewlyCreated) {
    dirtyCompanion = false;
    return;
  }
  FUN_140c47b20(this, arSerializer, abFullSerialize);
  unsigned n =
      abFullSerialize ? MemberMap.table.count() : AddedMemberIds.table.count();
  writeCount(arSerializer, static_cast<unsigned short>(n));
  if (added || abFullSerialize) {
    for (auto &entry : MemberMap) {
      unsigned id = FUN_140c47b10(entry.value);
      if (abFullSerialize || AddedMemberIds.contains(id)) {
        FUN_141b0a730(arSerializer.buffer, &id, sizeof(id));
        const BSFixedString &name = entry.name;
        const unsigned length = FUN_141b42170(&name);
        FUN_141b0cae0(&arSerializer, FUN_141b41fe0(&name), length);
      }
    }
  }
  unsigned deleted = abFullSerialize ? 0 : RemovedMemberIds.size;
  writeCount(arSerializer, static_cast<unsigned short>(deleted));
  if (removed && !abFullSerialize)
    for (auto &value : RemovedMemberIds)
      FUN_141b0a730(arSerializer.buffer, &value, sizeof(value));
  AddedMemberIds.clear();
  RemovedMemberIds.clear();
  bNewlyCreated = false;
}
}   // namespace f4m_140c31770

// @f4 0x140c31c50
namespace f4m_140c31c50 {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

protected:
    void SetDirty();

private:
    unsigned uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class Key>
struct BSTSet {
    struct Entry {
        Key id;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;

    Entry* GetBucket(unsigned crc) const
    {
        Entry* buckets = entries;
        return buckets ? buckets + (crc & (capacity - 1)) : nullptr;
    }

    bool Contains(Entry* entry, Key id) const
    {
        if (entry && entry->next) {
            do {
                if (entry->id == id)
                    return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;

public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }
};

class BSFixedString {
    const char* data;
};

template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
    void RecordRemovedMember(unsigned id);

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;
    BSTSet<unsigned> AddedMemberIds;
    BSTArray<unsigned> RemovedMemberIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c31c50
void PipboyObject::RecordRemovedMember(unsigned id)
{
    {
        BSTSet<unsigned>& addedIds = AddedMemberIds;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, id, 0);
        BSTSet<unsigned>::Entry* entry;
        if (addedIds.entries && addedIds.Contains(entry = addedIds.GetBucket(crc), id)) {
            BSCRC32::GenerateCRC(crc, id, 0);
            if (addedIds.entries) {
                entry = addedIds.GetBucket(crc);
                if (entry->next) {
                    decltype(entry) previous = nullptr;
                    do {
                        if (entry->id == id) {
                            auto next = entry->next;
                            if (next == addedIds.sentinel) {
                                if (previous)
                                    previous->next = addedIds.sentinel;
                                entry->next = nullptr;
                                ++addedIds.freeCount;
                                break;
                            }

                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                            ++addedIds.freeCount;
                            break;
                        }
                        previous = entry;
                        entry = entry->next;
                    } while (entry != addedIds.sentinel);
                }
            }
        } else {
            RemovedMemberIds.PushBack(id);
        }
    }

    SetDirty();
}
}   // namespace f4m_140c31c50

// @f4 0x140c31da0
namespace f4m_140c31da0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c31da0(char* arg0, char* arg1, char* arg2)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg2 + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg2);
        (*reinterpret_cast<void (***)(char*)>(arg2))[1](arg2);
    }
    return 1;
}
}   // namespace f4m_140c31da0

// @f4 0x140c31dd0
namespace f4m_140c31dd0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c31dd0(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*)>(arg1))[1](arg1);
    }
    return 1;
}
}   // namespace f4m_140c31dd0

// @f4 0x140c31e30
namespace f4m_140c31e30 {
struct FlagHolder
{
    uint8_t value;
};

struct SourceObject
{
    FlagHolder* unknown000;
    void* unknown008;
};

struct TargetInterface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(void* value, uint8_t flag) = 0;

    uint8_t unknown008_data[0x05];
    uint8_t unknown00d;
};

int FUN_140c31e30(SourceObject* object, void* owner, TargetInterface* target)
{
    uint8_t flag = object->unknown000->value;
    if (flag != 0 || target->unknown00d != 0)
    {
        target->unknown018(object->unknown008, flag);
    }
    return 1;
}
}   // namespace f4m_140c31e30

// @f4 0x140c31e90
namespace f4m_140c31e90 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BSFixedString
{
public:
    unsigned int QLength() const;
    const char* QString() const;

    void* data;
};

class BSByteBuffer
{
public:
    void Write(const void* source, unsigned __int64 size);
};

class BSBinarySerializer
{
public:
    unsigned __int64 Serialize(const char* text, unsigned __int64 length);

    BSByteBuffer* buffer;  // 00
};

class PipboyValue
{
public:
    unsigned int GetId() const;
};

struct MemberIdEntry
{
    unsigned int key;       // 00
    MemberIdEntry* next;    // 08
};

struct MemberIdSet
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t free;            // 08
    uint32_t good;            // 0C
    MemberIdEntry* sentinel;  // 10
    void* allocator;          // 18
    MemberIdEntry* entries;   // 20
};

struct PipboyObjectData
{
    uint8_t unk00[0x50];
    MemberIdSet memberIds;  // 50
};

struct SerializeMembersClosure
{
    const bool* full;                  // 00
    const PipboyObjectData* object;    // 08
    BSBinarySerializer* serializer;    // 10

    BSContainer::ForEachResult FUN_140c31e90(const BSFixedString& arKey, PipboyValue* apMember) const;
};

// Writes the member id and name when every member is sent or the id is in the object set.
BSContainer::ForEachResult SerializeMembersClosure::FUN_140c31e90(const BSFixedString& arKey, PipboyValue* apMember) const
{
    unsigned int uimemberId = apMember->GetId();
    bool send = *full;
    if (!send)
    {
        const PipboyObjectData* data = object;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, uimemberId, 0);
        if (data->memberIds.entries)
        {
            MemberIdEntry* entry = &data->memberIds.entries[crc & (data->memberIds.capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == uimemberId)
                    {
                        send = true;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != data->memberIds.sentinel);
            }
        }
    }
    if (send)
    {
        serializer->buffer->Write(&uimemberId, sizeof(uimemberId));
        serializer->Serialize(arKey.QString(), arKey.QLength());
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c31e90

// @f4 0x140c31f70
namespace f4m_140c31f70 {
struct Owner;
struct Item;
void FUN_141b0a730(Owner* owner, Item* item, uint32_t kind);

// Hands each item to the captured owner as kind 4; always continues.
int FUN_140c31f70(Owner*** capture, Item* item)
{
    FUN_141b0a730(**capture, item, 4);
    return 1;
}
}   // namespace f4m_140c31f70

// @f4 0x140c31f90
namespace f4m_140c31f90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry140c31f90
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry140c31f90* next;
};

struct ScatterTable140c31f90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c31f90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_140c31f90(ScatterTable140c31f90* table, ScatterTableEntry140c31f90* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c31f90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c31f90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c31f90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c31f90
