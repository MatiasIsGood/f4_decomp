// src/f4staging/f4blk_141a40000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a4d630
namespace f4m_141a4d630 {
// src: reasoned name (hks log2 table: ceil(log2(x + 1)) of one byte)
extern const unsigned char DAT_142df50b0[256];

namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

protected:
    void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

public:
    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: reasoned name (hks toIntIndex 0x141a36d30: the array index a number key stands for, else -1; matches the kept copy)
static int FUN_141a36d30(const HksObject* key)
{
    if ((key->t & 0xf) == TNUMBER)
    {
        int k = static_cast<int>(key->v.number);
        if (static_cast<float>(k) == key->v.number)
            return k;
    }
    return -1;
}

// src: reasoned name (ceil(log2(x)) through the byte table, as Lua's ceillog2)
inline unsigned int ceilLog2(unsigned int x)
{
    x--;
    int l = 0;
    while (x >= 256)
    {
        l += 8;
        x >>= 8;
    }
    return l + DAT_142df50b0[x];
}

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0, ?updateIntegerCounts@hks@hkbInternal@@YA_NPEBUHksObject@2@PEAH@Z);
// a function of this unit, defined with its body (matches the kept copy) so the caller sees its register use;
// named by address because the checker refuses a second non-inline definition under the map name
static bool FUN_141a36da0(const HksObject* key, int* slicedIntCount)
{
    int k = FUN_141a36d30(key);
    if (k > 0 && k <= 0x1000000)
    {
        slicedIntCount[ceilLog2(k)]++;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141a4d630
void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (a Node* local takes rcx for the node and keeps slicedIntCount in rdx)
    while (i--)
    {
        if (getBasicType(m_hashPart[i].m_value) != TNIL)
        {
            if (getBasicType(m_hashPart[i].m_key) == TNUMBER)
            {
                HksObject object = m_hashPart[i].m_key;
                // the PDB declares the counts unsigned here and int in updateIntegerCounts
                if (FUN_141a36da0(&object, reinterpret_cast<int*>(slicedIntCount)))
                    ++intKeyCount;
            }
            ++keyCount;
        }
    }
    pintKeyCount = intKeyCount;
    pkeyCount = keyCount;
}
}
}
}   // namespace f4m_141a4d630
