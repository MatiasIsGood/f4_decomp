// src/f4staging/f4blk_140eb0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140eb4250
namespace f4m_140eb4250 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : rLock(arLock) { rLock.LockForRead(); }
    ~BSAutoReadLock() { rLock.UnlockRead(); }

    BSReadWriteLock& rLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTDefaultScatterTable;

// src: PC_PDB_2019 (BSTHashMap over a scatter table: the capacity at 0x0c, the end-of-chain entry at 0x18, the entries at 0x28)
template <class Key, class Value, class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;
        Value kValue;
        Entry* pNext;
    };

    // Copies the key's value to arValue; whether the key is in the map.
    bool GetAt(const Key& arKey, Value& arValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The entry of the key, or null.
    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x08];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

class TESFaction;

// src: PC_PDB_2019 (PlayerCharacter: the crime gold by faction at 0x638)
class PlayerCharacter
{
public:
    // A faction's crime gold (names assumed).
    struct CrimeGoldStruct
    {
        CrimeGoldStruct() : iNonViolentCur(0), iViolentCur(0) {}

        // The bounty now: both kinds, each counted only when positive.
        unsigned int GetTotal() const
        {
            unsigned int uiNonViolent = 0;
            if (iNonViolentCur > 0)
                uiNonViolent = iNonViolentCur;
            unsigned int uiViolent = 0;
            if (iViolentCur > 0)
                uiViolent = iViolentCur;
            return uiNonViolent + uiViolent;
        }

        int iNonViolentCur;      // 0x00
        int iViolentCur;         // 0x04
        int iNonViolentInfamy;   // 0x08
        int iViolentInfamy;      // 0x0c
    };

    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;

    char cData008[0x638 - 0x08];
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;   // 0x638
};

extern BSReadWriteLock DAT_145ac7c20;   // the crime gold lock

// The faction's crime gold: the non-violent plus the violent bounty, each counted only when positive.
// src: PC_PDB_2019 0x140eb4250
unsigned int PlayerCharacter::GetCrimeGoldValue(const TESFaction* apFaction) const
{
    unsigned int uiGold = 0;
    if (apFaction)
    {
        BSAutoReadLock kLock(DAT_145ac7c20);
        CrimeGoldStruct kGold;
        CrimeGoldMap.GetAt(apFaction, kGold);
        uiGold = kGold.GetTotal();
    }
    return uiGold;
}
}   // namespace f4m_140eb4250

// @f4 0x140eb44f0
namespace f4m_140eb44f0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : rLock(arLock) { rLock.LockForRead(); }
    ~BSAutoReadLock() { rLock.UnlockRead(); }

    BSReadWriteLock& rLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class TESFaction;

// src: PC_PDB_2019 (Crime::CrimeGoldStruct: the gold owed for each kind of crime; names assumed)
struct CrimeGoldStruct
{
    CrimeGoldStruct() : uiNonViolentCur(0), uiViolentCur(0) {}

    unsigned int uiNonViolentInfamy;   // 0x00
    unsigned int uiViolentInfamy;      // 0x04
    unsigned int uiNonViolentCur;      // 0x08
    unsigned int uiViolentCur;         // 0x0c
};

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, CrimeGoldStruct>: its capacity at 0x0c, the end marker at 0x18, the entries at 0x28)
class CrimeGoldMap
{
public:
    struct Entry
    {
        const TESFaction* pKey;   // 0x00
        CrimeGoldStruct kValue;   // 0x08
        Entry* pNext;             // 0x18
    };

    // Copies the faction's value out; false when the faction has none.
    bool GetAt(const TESFaction* apKey, CrimeGoldStruct& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const Entry* pEntry = Find(apKey, uiHash);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

private:
    const Entry* Find(const TESFaction* apKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x18 - 0x10];
    Entry* pEndMarker;         // 0x18
    char cData20[0x28 - 0x20];
    Entry* pEntries;           // 0x28
};

extern BSReadWriteLock DAT_145ac7c20;   // the lock of the player's crime gold

// src: PC_PDB_2019 (PlayerCharacter: the crime gold by faction at 0x638)
class PlayerCharacter
{
public:
    unsigned int GetTotalAccumulatedCrimeGold(const TESFaction* apFaction) const;

    char cData00[0x638];
    CrimeGoldMap kCrimeGold;   // 0x638
};

// The gold the player owes the faction for both kinds of crime.
// src: PC_PDB_2019 0x140eb44f0
unsigned int PlayerCharacter::GetTotalAccumulatedCrimeGold(const TESFaction* apFaction) const
{
    unsigned int uiTotal = 0;
    if (apFaction)
    {
        BSAutoReadLock kLock(DAT_145ac7c20);
        CrimeGoldStruct kGold;
        kCrimeGold.GetAt(apFaction, kGold);
        uiTotal = kGold.uiNonViolentCur + kGold.uiViolentCur;
    }
    return uiTotal;
}
}   // namespace f4m_140eb44f0

// @f4 0x140eb4bd0
namespace f4m_140eb4bd0 {
// PlayerCharacter::ClearAllCrimeGold (0x140eb4bd0): wipes the player's current bounty with a faction and reports it.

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 00
    unsigned int uiLock;            // 04
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class TESFaction;

// A faction's bounty on the player: the gold owed now, and the infamy that stays.
struct CrimeGoldStruct
{
    CrimeGoldStruct() : uiNonViolentCur(0), uiViolentCur(0), uiNonViolentInfamy(0), uiViolentInfamy(0) {}

    unsigned int uiNonViolentCur;       // 00
    unsigned int uiViolentCur;          // 04
    unsigned int uiNonViolentInfamy;    // 08
    unsigned int uiViolentInfamy;       // 0c
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace Bounty
{
    struct Event
    {
        const TESFaction* pFaction;     // 00
        unsigned int uiNewBounty;       // 08
        unsigned int uiOldBounty;       // 0c
    };
}

BSTEventSource<Bounty::Event>* FUN_140ec26a0();    // the bounty event source

// the lock over the crime gold tables
extern BSReadWriteLock DAT_145ac7c20;

class PlayerCharacter
{
public:
    virtual void ClearAllCrimeGold(TESFaction* apFaction);

    char cPad008[0x630];
    BSTHashMap<const TESFaction*, CrimeGoldStruct> CrimeGoldMap;     // 638
};

// src: PC_PDB_2019 0x140eb4bd0
void PlayerCharacter::ClearAllCrimeGold(TESFaction* apFaction)
{
    unsigned int uiOldBounty;
    {
        CrimeGoldStruct pgoldstruct;
        BSAutoWriteLock kLock(&DAT_145ac7c20);
        CrimeGoldMap.GetValue(apFaction, pgoldstruct);
        uiOldBounty = pgoldstruct.uiViolentCur + pgoldstruct.uiNonViolentCur;
        pgoldstruct.uiNonViolentCur = 0;
        pgoldstruct.uiViolentCur = 0;
        CrimeGoldMap.SetAt(apFaction, pgoldstruct);
    }
    {
        Bounty::Event kEvent = { apFaction, 0, uiOldBounty };
        FUN_140ec26a0()->Notify(kEvent);
    }
}
}   // namespace f4m_140eb4bd0
