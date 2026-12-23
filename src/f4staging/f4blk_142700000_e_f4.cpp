// src/f4staging/f4blk_142700000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>

// @f4 0x14270e450
namespace f4m_14270e450 {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*), operator=)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int DAT_1458d4178;   // the first-use flags of the empty string below
extern BSFixedString DAT_1458d4170;  // "empty"; src: PC_PDB_2019 data names
extern const char DAT_142c4bb83[];   // ""
void __cdecl FUN_142b57d10();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };
}

// src: PC_PDB_2019 (BSStorage); slot 4 reads raw bytes (name assumed)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual BSStorageDefs::ErrorCode Read(unsigned long long auiNumBytes, void* apBuffer) const;
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            // src: PC_PDB_2019 (ReadableStringTable::StringEntry)
            class StringEntry
            {
            public:
                const char* pOriginalData;      // 0x00
                BSFixedString ConvertedString;   // 0x08
            };

            // src: PC_PDB_2019 (ReadableStringTable::StringTableScrapPage)
            class StringTableScrapPage
            {
            public:
                bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString);

                char Buffer[0x1000];
                char* pCurr;      // 0x1000
                const char* pEnd; // 0x1008
            };
        };

        // Reads a string of the given length into the page; the entry points at it (or at nothing when the read fails).
        // src: PC_PDB_2019 0x14270e450
        bool ReadableStringTable::StringTableScrapPage::ReadStringIntoBuffer(const BSStorage& aInput, unsigned int aLength, StringEntry& arNewString)
        {
            const bool bRead = aInput.Read(aLength, pCurr) == BSStorageDefs::kSuccess;
            if (bRead)
            {
                pCurr[aLength] = 0;
                arNewString.pOriginalData = pCurr;
                arNewString.ConvertedString = QEmptyString();
                pCurr += aLength + 1;
            }
            else
            {
                arNewString.pOriginalData = 0;
                arNewString.ConvertedString = QEmptyString();
            }
            return bRead;
        }
    }
}
}   // namespace f4m_14270e450

// @f4 0x14270e710
namespace f4m_14270e710 {
// BSScript::Internal::WritableStringTable::AddToStringTable (0x14270e710): gives a string an index in the table the
// first time it is written.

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
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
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
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// A string placed in the arena; built through the engine's BSFixedString copy constructor.
class ArenaString : public BSFixedString
{
public:
    explicit ArenaString(const BSFixedString& arString) { FUN_141b41d70(arString); }

    void FUN_141b41d70(const BSFixedString& arString);    // BSFixedString::BSFixedString(const BSFixedString&)
};

struct BSTObjectArenaScrapAlloc
{
};

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable;
    }
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
private:
    friend class BSScript::Internal::WritableStringTable;

    void* Reserve();

public:
    char cPad00[0x38];
    unsigned int uiSize;    // 38
};

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString);

        private:
            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& GetStringTable();
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;            // 00
            void* spStrReferenceMap;        // 08
            const void* pStringIndex;       // 10
        };
    }
}

// src: PC_PDB_2019 0x14270e710
void BSScript::Internal::WritableStringTable::AddToStringTable(const BSFixedString& aString)
{
    const BSFixedString* const& rpString = &aString;
    BSTScrapHashMap<BSFixedString, unsigned int>& kMap = GetReferenceMap();
    if (!kMap.QContainsKey(*rpString))
    {
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& kTable = GetStringTable();
        unsigned int stringIndex = kTable.uiSize;
        new (kTable.Reserve()) ArenaString(*rpString);
        kMap.SetAt(*rpString, stringIndex);
    }
}
}   // namespace f4m_14270e710
