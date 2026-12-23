// src/f4staging/f4blk_141a10000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a1c170
namespace f4m_141a1c170 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

extern const HksObject DAT_145b0a498;   // the shared nil object

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int FUN_141a36e40(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getArrayValue(int k) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c170
HksObject HashTable::getArrayValue(int k) const
{
    unsigned int index = k - 1;
    if (index < m_arraySize)
        return m_arrayPart[index];
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[FUN_141a36e40(m_mask, k)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(k))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return DAT_145b0a498;
}
}
}
}   // namespace f4m_141a1c170

// @f4 0x141a1c540
namespace f4m_141a1c540 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks integer hash (0x141a36e40)
static unsigned int FUN_141a36e40(unsigned int mask, int key)
{
    return mask & key;
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyIntegerPosition(int kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline float numberOf(HksObject obj)
{
    return obj.v.number;
}

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 0x141a1c540
HashTable::Node* HashTable::findKeyIntegerPosition(int kvalue) const
{
    Node* hashPart = m_hashPart;
    Node* node = &hashPart[FUN_141a36e40(m_mask, kvalue)];
    do
    {
        if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == static_cast<float>(kvalue))
            return node;
        node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
    } while (node);
    return 0;
}
}
}
}   // namespace f4m_141a1c540

// @f4 0x141a1c5c0
namespace f4m_141a1c5c0 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
class UserData;
class Closure;
}

struct HksObject
{
    unsigned int t;
    union Value
    {
        void* ptr;
        hks::InternString* str;
        hks::HashTable* table;
        float number;
        bool boolean;
    } v;
};

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks pointer hash (0x141a36e80)
static unsigned int FUN_141a36e80(unsigned int mask, const void* p)
{
    unsigned __int64 h = reinterpret_cast<unsigned __int64>(p);
    return static_cast<unsigned int>((((h >> 3) ^ h) >> 5 ^ h) & mask);
}


class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Node* findKeyStringPosition(InternString* const kvalue) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline bool isStringKey(HksObject key, InternString* const kvalue)
{
    return (key.t & 0xf) == 4 && key.v.str == kvalue;
}

// src: PC_PDB_2019 0x141a1c5c0
HashTable::Node* HashTable::findKeyStringPosition(InternString* const kvalue) const
{
    if (m_mask + 1 != 0)
    {
        Node* hashPart = m_hashPart;
        Node* node = &hashPart[FUN_141a36e80(m_mask, kvalue)];
        do
        {
            if (isStringKey(node->m_key, kvalue))
                return node;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return 0;
}

}
}
}   // namespace f4m_141a1c5c0

// @f4 0x141a1c640
namespace f4m_141a1c640 {
namespace hkbInternal
{
// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    float number;
    void* ptr;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
  public:
    uint64_t m_flags;
    uint64_t m_next;
};

// src: PC_PDB_2019 hkbInternal::hks::GarbageCollector
class GarbageCollector
{
  public:
    void saveTableValue(const HksObject* apValue);
    void clearTableValue();
    void writeBarrier(const GenericChunkHeader* apChunk, const HksObject* apObject);
    void barrier(const GenericChunkHeader* apChunk, const HksObject* apObject)
    {
        if (m_phase == 1)
            writeBarrier(apChunk, apObject);
    }

    char m_header[0x60];
    int m_phase;
};

// src: PC_PDB_2019 hkbInternal::hks::HksGlobal
struct HksGlobal
{
    char m_header[0x58];
    GarbageCollector m_collector;
};

unsigned int HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject);
}
}

inline int HksTypeOf(hkbInternal::HksObject aObject) { return aObject.t & 0xf; }

// Hashes an integer key.
static unsigned int FUN_141a36e40(unsigned int auiMask, int aiValue)
{
    return auiMask & aiValue;
}

// Hashes a number key by its integer value.
static unsigned int FUN_141a36e50(unsigned int auiMask, float afValue)
{
    return FUN_141a36e40(auiMask, static_cast<int>(afValue));
}

// Hashes a reference key by address.
static unsigned int FUN_141a36e60(unsigned int auiMask, const void* apValue)
{
    return static_cast<unsigned int>(reinterpret_cast<uint64_t>(apValue) >> 3) * 0x9e3779b1 & auiMask;
}

// Hashes a string key by address.
static unsigned int FUN_141a36e80(unsigned int auiMask, const void* apValue)
{
    uint64_t p = reinterpret_cast<uint64_t>(apValue);
    return static_cast<unsigned int>((((p >> 3) ^ p) >> 5 ^ p) & auiMask);
}

// src: PC_PDB_2019 hkbInternal::hks::HASH_HKS_OBJECT
unsigned int hkbInternal::hks::HASH_HKS_OBJECT(unsigned int auiMask, const HksObject* apObject)
{
    switch (apObject->t & 0xf)
    {
    case 3:
        return FUN_141a36e50(auiMask, apObject->v.number);
    case 4:
        return FUN_141a36e80(auiMask, apObject->v.ptr);
    default:
        return FUN_141a36e60(auiMask, apObject->v.ptr);
    }
}

// Hashes a key held by value.
static unsigned int FUN_141a36ed0(unsigned int auiMask, hkbInternal::HksObject aObject)
{
    switch (HksTypeOf(aObject))
    {
    case 3:
        return FUN_141a36e50(auiMask, aObject.v.number);
    case 4:
        return FUN_141a36e80(auiMask, aObject.v.ptr);
    default:
        return FUN_141a36e60(auiMask, aObject.v.ptr);
    }
}

namespace hkbInternal
{
namespace hks
{

struct Metatable;

// src: PC_PDB_2019 hkbInternal::hks::HashTable
class HashTable : public GenericChunkHeader
{
  public:
    // src: PC_PDB_2019 hkbInternal::hks::HashTable::Node
    class Node
    {
      public:
        HksObject m_key;
        HksObject m_value;
    };

  protected:
    Node* insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos);
    Node* findFreePlace();
    void doRehash(lua_State* s, const HksObject* key);

    // The collision chain and the insertion-order links are kept in three pointer arrays laid out in front of the hash
    // part, from the nearest: the chain, the previous node and the next node.
    Node* getNextNodeInChain(const Node* apNode) { return *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)); }
    void setNextNodeInChain(const Node* apNode, Node* apNext) { *(reinterpret_cast<Node**>(m_hashPart) - ((apNode - m_hashPart) + 1)) = apNext; }
    Node* getPrevIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1]; }
    void setPrevIterNode(const Node* apNode, Node* apPrev) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask + 1) + (apNode - m_hashPart)))[-1] = apPrev; }
    Node* getNextIterNode(const Node* apNode) { return (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1]; }
    void setNextIterNode(const Node* apNode, Node* apNext) { (reinterpret_cast<Node**>(m_hashPart) - ((m_mask * 2 + 2) + (apNode - m_hashPart)))[-1] = apNext; }

  public:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State
struct lua_State
{
    char m_header[0x10];
    hks::HksGlobal* m_global;
};
}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// The shared nil value.
extern HksObject DAT_145b0a498;

// src: PC_PDB_2019 hkbInternal::hks::HashTable::insertNewKey
HashTable::Node* HashTable::insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& arrayPos)
{
    for (;;)
    {
        // Q14: the hash part is read once for the main position and again for the test below.
        Node* hashPart = m_hashPart;
        Node* mp = hashPart ? &hashPart[HASH_HKS_OBJECT(m_mask, key)] : 0;
        if (!m_hashPart || HksTypeOf(mp->m_key) != 0)
        {
            Node* n = findFreePlace();
            if (!n)
            {
                s->m_global->m_collector.saveTableValue(value);
                doRehash(s, key);
                s->m_global->m_collector.clearTableValue();
                if ((key->t & 0xf) == 3)
                {
                    int k = static_cast<int>(key->v.number);
                    if (static_cast<float>(k) == key->v.number && k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
                    {
                        arrayPos = k - 1;
                        return 0;
                    }
                }
                continue;
            }

            Node* othern = &m_hashPart[FUN_141a36ed0(m_mask, mp->m_key)];
            if (othern != mp)
            {
                while (getNextNodeInChain(othern) != mp)
                    othern = getNextNodeInChain(othern);
                setNextNodeInChain(othern, n);
                *n = *mp;
                setNextNodeInChain(n, getNextNodeInChain(mp));

                Node* pPrev = getPrevIterNode(mp);
                Node* pNext = getNextIterNode(mp);
                setPrevIterNode(n, pPrev);
                setNextIterNode(n, pNext);
                if (pPrev)
                    setNextIterNode(pPrev, n);
                if (pNext)
                    setPrevIterNode(pNext, n);
                if (m_lastNode == mp)
                    m_lastNode = n;
                setPrevIterNode(mp, 0);
                setNextIterNode(mp, 0);

                if (n < mp && HksTypeOf(n->m_value) != 0)
                {
                    HksObject key_object = n->m_key;
                    HksObject val_object = n->m_value;
                    s->m_global->m_collector.barrier(this, &key_object);
                    s->m_global->m_collector.barrier(this, &val_object);
                }
                setNextNodeInChain(mp, 0);
                mp->m_value = DAT_145b0a498;
            }
            else
            {
                setNextNodeInChain(n, getNextNodeInChain(mp));
                setNextNodeInChain(mp, n);
                mp = n;
            }
        }

        // Q14: the key is copied through a local.
        HksObject newKey = *key;
        mp->m_key = newKey;
        if (m_lastNode)
        {
            setPrevIterNode(mp, m_lastNode);
            setNextIterNode(m_lastNode, mp);
        }
        m_lastNode = mp;
        return mp;
    }
}
}   // namespace f4m_141a1c640

// @f4 0x141a1caa0
namespace f4m_141a1caa0 {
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
struct HashTable;
struct HksGlobal;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 name (hkbInternal::hks::GarbageCollector); only the phase is laid out
class GarbageCollector
{
public:
    void tableRehashBarrier(HashTable* t);

    unsigned char unknown000[0x60];
    int m_gcPhase;   // +0x60 (reasoned name: 1 while tables are being marked)
};

// src: reasoned layout (the global state holds the collector at +0x58)
struct HksGlobal
{
    unsigned char unknown000[0x58];
    GarbageCollector m_collector;
};
}

// src: PC_PDB_2019 name (hkbInternal::lua_State); only the global pointer is laid out
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;   // +0x10
};

namespace hks
{
// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    bool isUsedForReffing(lua_State* s) const;

protected:
    void doRehash(lua_State* s, const HksObject* key);
    void resize(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    unsigned int computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize);
    inline unsigned int countArrayKeys(unsigned int* const slicedIntCount);
    inline void countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount);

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
// @f4-second-body 0x141a36d30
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

// src: PC_PDB_2019 name hkbInternal::hks::updateIntegerCounts (0x141a36da0); a function of this unit, defined with its
// body (matches the kept copy) so the caller sees its register use; named by address because the checker refuses a
// second non-inline definition under the map name
// Q14: file static: only then does VS2012 use its register footprint at the call in countHashKeys as the game's code
// does (an external definition under the map name leaves 41 rows)
// @f4-second-body 0x141a36da0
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

// src: PC_PDB_2019 name (HashTable::countArrayKeys, kept copy 0x141a4d590): Lua's numusearray
inline unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int arrayKeyCount = 0;
    unsigned int i = 1;
    unsigned int lg = 0;
    for (unsigned int ttlg = 1; lg < 24; ++lg, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; ++i)
        {
            if (getBasicType(m_arrayPart[i - 1]) != TNIL)
                ++lc;
        }
        slicedIntCount[lg] += lc;
        arrayKeyCount += lc;
    }
    return arrayKeyCount;
}

// src: PC_PDB_2019 name (HashTable::countHashKeys, kept copy 0x141a4d630; body as its verified source)
inline void HashTable::countHashKeys(unsigned int* const slicedIntCount, unsigned int& pintKeyCount, unsigned int& pkeyCount)
{
    unsigned int keyCount = 0;
    unsigned int intKeyCount = 0;
    unsigned int i = m_mask + 1;
    // Q14: the node is indexed at each use (as in the verified kept copy)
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

// @f4-second-body 0x141a1cfc0
unsigned int HashTable::computeNewArraySize(unsigned int* const slicedIntCount, unsigned int& arraySize)
{
    unsigned int a = 0;
    unsigned int na = 0;
    unsigned int n = 0;
    unsigned int i;
    unsigned int twotoi;
    for (i = 0, twotoi = 1; twotoi / 2 < arraySize; i++, twotoi *= 2)
    {
        if (slicedIntCount[i] > 0)
        {
            a += slicedIntCount[i];
            if (a > twotoi / 2)
            {
                n = twotoi;
                na = a;
            }
        }
        if (a == arraySize)
            break;
    }
    arraySize = n;
    return na;
}

// src: PC_PDB_2019 0x141a1caa0
void HashTable::doRehash(lua_State* s, const HksObject* key)
{
    if (!isUsedForReffing(s))
    {
        unsigned int slicedIntCount[25];
        memset(slicedIntCount, 0, sizeof(slicedIntCount));
        unsigned int arraySize = countArrayKeys(slicedIntCount);
        unsigned int totalKeys = arraySize;
        unsigned int intKeyCount;
        unsigned int keyCount;
        countHashKeys(slicedIntCount, intKeyCount, keyCount);
        arraySize += intKeyCount;
        totalKeys += keyCount;
        if (FUN_141a36da0(key, reinterpret_cast<int*>(slicedIntCount)))
            ++arraySize;
        ++totalKeys;
        const unsigned int newArraySize = computeNewArraySize(slicedIntCount, arraySize);
        resize(s, arraySize, totalKeys - newArraySize);
    }
    else
    {
        resize(s, m_arraySize, m_mask + 2);
    }
    GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_gcPhase == 1)
        gc.tableRehashBarrier(this);
}
}
}
}   // namespace f4m_141a1caa0
