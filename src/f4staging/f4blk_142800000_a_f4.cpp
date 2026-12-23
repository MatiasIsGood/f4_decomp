// src/f4staging/f4blk_142800000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14280a5e0
namespace f4m_14280a5e0 {
// src: PC_PDB_2019 0x14280a5e0
// BSShader/BSPreCulledObjects.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

namespace BSPreCulledObjects
{
    NiAVObject* Get3DForID(unsigned int auiID);
}

// the pre-culled objects' 3D, by ID
extern BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> DAT_1438c78a0;

NiAVObject* BSPreCulledObjects::Get3DForID(unsigned int auiID)
{
    NiPointer<NiAVObject> sp3D;
    DAT_1438c78a0.GetValue(auiID, sp3D);
    return sp3D;
}
}   // namespace f4m_14280a5e0

// @f4 0x14280aab0
namespace f4m_14280aab0 {
// A hash map: 32-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x18
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        Entry* const pFirst = pEntries;
        const unsigned int uiCount = uiCapacity;
        if (pFirst)
        {
            it.pEnd = pFirst + uiCount;
            it.pEntry = pFirst;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BSPreCulledObjects
{
    // A visibility callback: the function and the data it is called with.
    struct VisibilityCallback
    {
        // Calls the function with the data.
        void operator()(bool abVisible) const { pFunction(pData, abVisible); }

        void (*pFunction)(void* apData, bool abVisible);   // 0x00
        void* pData;                                      // 0x08
    };

    void TriggerAllVisibilityCallbacks();
}

extern BSSpinLock DAT_1467222f0;                                                    // guards the callback maps
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> DAT_1438c78d8;   // the first callback map
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> DAT_1438c7908;   // the second callback map

// Calls every registered visibility callback, in both maps, with "visible".
// src: PC_PDB_2019 0x14280aab0
void BSPreCulledObjects::TriggerAllVisibilityCallbacks()
{
    BSAutoLock<BSSpinLock> kLocker(DAT_1467222f0);
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = DAT_1438c78d8.begin(), itEnd = DAT_1438c78d8.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = DAT_1438c7908.begin(), itEnd = DAT_1438c7908.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
}
}   // namespace f4m_14280aab0
