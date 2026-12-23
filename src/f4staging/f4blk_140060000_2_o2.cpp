// src/f4staging/f4blk_140060000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140062f70
namespace f4m_140062f70 {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*,
                                                                                                     const TESObjectCELL*,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    CellSetKernel;

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 (TESWorldSpace::CellDims): cell-coordinate bounds
    struct CellDims
    {
        short sMinX;  // 00
        short sMinY;  // 02
        short sMaxX;  // 04
        short sMaxY;  // 06
    };
};

extern CellSetKernel DAT_1436ceb38;                // the high-resolution cell set
extern TESWorldSpace::CellDims DAT_1458cf1a0;      // CellDims

// src: PC_PDB_2019 0x140062f70 (Shared/Havok/HeightFieldCaster.cpp, an anonymous-namespace function there):
// empties the high-resolution cell set and resets the bounds to an empty (inverted) box.
void InitHiResData()
{
    DAT_1436ceb38.Clear();
    DAT_1458cf1a0.sMinX = 0x7fff;
    DAT_1458cf1a0.sMinY = 0x7fff;
    DAT_1458cf1a0.sMaxX = -0x8000;
    DAT_1458cf1a0.sMaxY = -0x8000;
}
}   // namespace f4m_140062f70
