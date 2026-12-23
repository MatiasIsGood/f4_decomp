// src/f4staging/f4blk_141b90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b9a670
namespace f4m_141b9a670 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class E>
struct BSTScatterTableHeapAllocator
{
    uintptr_t allocationState;
    E* pTable;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef H hasher;
    typedef A allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    struct AlwaysMatchExtractValueFunctor
    {
        value_type* pOut;
    };
    struct NoOpPreviousValueFunctor
    {
    };

    unsigned int tableState;
    unsigned int capacity;
    unsigned int free;
    unsigned int lastFree;
    entry_type* sentinel;

    template <class F>
    bool ConditionalRemoveAt(entry_type* table, unsigned int hash, const key_type& key, F& functor);
    template <class F>
    bool SetAt(entry_type* table, unsigned int hash, const key_type& key, const value_type& value, F& functor);
};

template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::allocator_type
{
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    __forceinline bool Remove(const key_type& key, value_type& out, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::AlwaysMatchExtractValueFunctor functor;
        functor.pOut = &out;
        return this->ConditionalRemoveAt(this->pTable, hash, key, functor);
    }
    __forceinline void Insert(const key_type& key, const value_type& value, key_type hashInput)
    {
        typename Traits::hasher hashKey;
        const unsigned int hash = hashKey(hashInput);
        typename kernel_type::NoOpPreviousValueFunctor functor;
        while (!kernel_type::SetAt(this->pTable, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> SegEntry;
typedef BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SegEntry>, 8> SegTraits;

struct SegmentHashMap
{
    uintptr_t mapState;
    BSTScatterTableBase<SegTraits> table;
};

class BSGeometrySegmentFlagData
{
public:
    SegmentHashMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName);
};

// src: PC_PDB_2019 0x141b9a670
void BSGeometrySegmentFlagData::SetSegmentBoneName(unsigned int aSegmentID, const BSFixedString& arBoneName)
{
    const unsigned int hashInput = aSegmentID;
    BSFixedString mappedBoneName;
    if (arBoneName == BaseBoneName)
        SegmentDeltas.table.Remove(aSegmentID, mappedBoneName, hashInput);
    else
        SegmentDeltas.table.Insert(aSegmentID, arBoneName, hashInput);
}
}   // namespace f4m_141b9a670

// @f4 0x141b9a770
namespace f4m_141b9a770 {
// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    const char* QString() const;

    const char* pData;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiSeed);
}

// src: PC_PDB_2019 BSTHashMap
template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        uint32_t pad04;
        TValue value;
        Entry* next;
    };

    const Entry* GetEntryAt(unsigned int auiHash) const
    {
        if (!pEntries) {
            return 0;
        }
        return &pEntries[auiHash & (uiCapacity - 1)];
    }

    const Entry* FindEntry(const TKey& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        const Entry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == arKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        const Entry* pFound = FindEntry(arKey);
        bool bFound = (pFound != 0);
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

// src: PC_PDB_2019 BSGeometrySegmentFlagData
class BSGeometrySegmentFlagData
{
public:
    const char* GetSegmentBoneName(unsigned int aSegmentID) const;

private:
    BSTScatterTable<unsigned int, BSFixedString> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a770
const char* BSGeometrySegmentFlagData::GetSegmentBoneName(unsigned int aSegmentID) const
{
    const char* pResult = BaseBoneName.QString();
    BSFixedString mappedBoneName;
    if (SegmentDeltas.GetAt(aSegmentID, mappedBoneName)) {
        pResult = mappedBoneName.QString();
    }
    return pResult;
}
}   // namespace f4m_141b9a770
