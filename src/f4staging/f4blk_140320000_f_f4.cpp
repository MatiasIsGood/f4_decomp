// src/f4staging/f4blk_140320000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x14032fd40
namespace f4m_14032fd40 {
// Source: disassembly of 0x14032fd40; PC_PDB_2019 function facts (SetAt parameter names) and class layouts of
// BSTScatterTableKernel (uiSize 4, uiFree 8, uiLastFree 0xc, pTerminator 0x10), BSTScatterTableEntry,
// BSTScatterTableDefaultKVStorage; shared NiPoint3.h; decorated names of every callee.

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::BSFixedString (copy)
    ~BSFixedString();   // src: PC_PDB_2019 BSFixedString::~BSFixedString (map 0x141b41e60); the key's real destructor, it shapes the no-free-entry branch
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }   // src: reasoned (interned handles compare by pointer, disasm +0x80)
    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 struct BSTScatterTableDefaultKVStorage (Key, Value)
template<class K, class V> struct BSTScatterTableDefaultKVStorage {
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue) : Key(aKey) {   // src: reasoned (key copy then value copy, disasm +0x43)
        CopyValue(Value, aValue);
    }
    static void CopyValue(V& arDest, const V& arSource) {   // src: reasoned (member-wise value copy, disasm +0x53); Q14: copy through its own reference, as the game's NiPoint3 copy does
        arDest.x = arSource.x;
        arDest.y = arSource.y;
        arDest.z = arSource.z;
    }
    K Key;
    V Value;
};

// src: PC_PDB_2019 struct BSTScatterTableEntry (pNext after the storage)
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) : S<K, V>(aKey, aValue), pNext(apNext) {}   // src: reasoned (storage then link, disasm +0x43)
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 struct BSTScatterTableDefaultHashPolicy<BSFixedString>
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& arKey) const {   // src: reasoned (CRC32 of the handle, disasm +0xac)
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 struct BSTScatterTableHeapAllocator
template<class E> struct BSTScatterTableHeapAllocator {
};

// src: PC_PDB_2019 struct BSTScatterTableTraits
template<class K, class V, template<class, class> class S, class H, class A, int N> struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef H hasher;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

// src: PC_PDB_2019 class BSTScatterTableKernel (24 bytes)
template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::hasher {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}   // src: reasoned (no-op handler, nothing emitted)
    };

    entry_type* GetNewEntry(entry_type* apTable);   // src: PDB function facts (BSTScatterTableKernel::GetNewEntry; exe call target at +0x9b)
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& aKey, const mapped_type& aValue) {   // src: reasoned (key copy, value copy, link, disasm +0x3f)
        new (apEntry) entry_type(aKey, aValue, apNext);
    }

    template<class F> bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

// src: PC_PDB_2019 0x14032fd40
template<class Traits> template<class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, const mapped_type& aValue, F& arPreviousValueHandler)
{
    bool bResult = false;   // Q14: one result flag with a loop that stops on it, as the matched twin SetAt does
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (!pEntry->pNext) {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            bResult = true;
        } else {
            entry_type* pIter = pEntry;
            do {
                if (pIter->Key == aKey) {
                    arPreviousValueHandler(pIter->Value);
                    pIter->Value = aValue;
                    bResult = true;
                } else {
                    pIter = pIter->pNext;
                }
            } while (!bResult && pIter != pTerminator);   // Q14: loop tests the result flag
            if (!bResult) {
                entry_type* pFree = GetNewEntry(apTable);
                if (pFree) {
                    entry_type* pHome = &apTable[Traits::hasher::operator()(pEntry->Key) & (uiSize - 1)];
                    if (pEntry == pHome) {
                        ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                        pEntry->pNext = pFree;
                    } else {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
                        pHome->pNext = pFree;
                        ConstructEntry(pEntry, pTerminator, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPoint3, BSTScatterTableDefaultKVStorage> >, 8> > FixedStringPointKernel;   // src: reasoned (typedef only)
template bool FixedStringPointKernel::SetAt<FixedStringPointKernel::NoOpPreviousValueFunctor>(FixedStringPointKernel::entry_type*, unsigned int, const BSFixedString&, const NiPoint3&, FixedStringPointKernel::NoOpPreviousValueFunctor&);
}   // namespace f4m_14032fd40
