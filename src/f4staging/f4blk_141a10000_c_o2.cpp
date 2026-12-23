// src/f4staging/f4blk_141a10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a1c000
namespace f4m_141a1c000 {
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
    TLIGHTUSERDATA = 2,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (copy of a value, as Lua's setobj)
// Q14: the source is taken by value: the game copies the key through one 16-byte register (movups load and store).
inline void setobj(HksObject& dst, HksObject src)
{
    dst = src;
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

    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;

    // src: reasoned name (an iterator value with the top bit clear is an array index; set, a node pointer >> 1)
    static bool isArrayIterator(unsigned __int64 pos) { return (pos & 0x8000000000000000ull) == 0; }

    // src: reasoned name (the chain links are kept below the hash part, one per node, in reverse order)
    Node* getNextNode(const Node* n) const
    {
        return *(reinterpret_cast<Node* const*>(m_hashPart) - ((n - m_hashPart) + (m_mask + 1)) - 1);
    }

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 0x141a1c000
void HashTable::hksNext(HksObject& it, HksObject& key, HksObject& val) const
{
    const unsigned __int64 pos = it.v.native;
    // Q14: the iterator kind is kept in a bool and both starting values chosen from it (the game materializes the
    // bool with sete before one branch).
    const bool bArray = isArrayIterator(pos);
    unsigned __int64 index = bArray ? pos & 0x7fffffffffffffffull : m_arraySize;
    Node* node = bArray ? m_lastNode : reinterpret_cast<Node*>(pos << 1);

    val.t = TNIL;
    while (index < m_arraySize || node)
    {
        if (index < m_arraySize)
        {
            if (getBasicType(m_arrayPart[static_cast<unsigned int>(index)]) != TNIL)
            {
                key.v.number = static_cast<float>(index + 1);
                key.t = TNUMBER;
                // Q14: the element is copied through a local (both halves loaded before the stores, as the game).
                const HksObject obj = m_arrayPart[static_cast<unsigned int>(index)];
                val = obj;
            }
            ++index;
        }
        else
        {
            // Q14: the value is copied through a local (both halves loaded before the stores, as the game).
            const HksObject value = node->m_value;
            val = value;
            setobj(key, node->m_key);
            node = getNextNode(node);
        }
        if ((val.t & 0xf) != TNIL)
            break;
    }

    if ((val.t & 0xf) != TNIL)
    {
        // Q14: the tag is set in each branch (the game reads m_arraySize before storing it).
        if (index < m_arraySize)
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = index;
        }
        else
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = (reinterpret_cast<unsigned __int64>(node) >> 1) | 0x8000000000000000ull;
        }
    }
    else
    {
        it.t = TNIL;
    }
}
}
}
}   // namespace f4m_141a1c000

// @f4 0x141a1c240
namespace f4m_141a1c240 {
namespace hkbInternal { namespace hks {
class HashTable { public: static unsigned __int64 getHashPartBytes(unsigned int nodeCount); };
// src: PC_PDB_2019 0x141a1c240
unsigned __int64 HashTable::getHashPartBytes(unsigned int nodeCount) { return static_cast<unsigned __int64>(nodeCount) * 56; }
} }
}   // namespace f4m_141a1c240

// @f4 0x141a1c250
namespace f4m_141a1c250 {
// src: PC_PDB_2019 0x141a1c250
// A table prepared for reffing carries a marker in its first array slot: a
// light-userdata value pointing at the static marker object. A table with an
// empty array part, or with anything else in slot zero, is not a reffing table.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    bool isUsedForReffing(lua_State* s) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject const DAT_14383c120;

bool hkbInternal::hks::HashTable::isUsedForReffing(lua_State* s) const
{
    (void)s;
    if (m_arraySize == 0)
        return false;
    HksObject const marker = m_arrayPart[0];
    return marker.v.p == &DAT_14383c120 && (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}
}   // namespace f4m_141a1c250

// @f4 0x141a1c290
namespace f4m_141a1c290 {
struct Obj_141a1c290
{
    void FUN_141a1c290();
};

void Obj_141a1c290::FUN_141a1c290()
{
}
}   // namespace f4m_141a1c290

// @f4 0x141a1c2a0
namespace f4m_141a1c2a0 {
// src: PC_PDB_2019 0x141a1c2a0
// Marks a hash table as a reffing table and lays a reference chain over its
// array part: slot zero gets the marker value, and every slot after it points
// at the index that follows, with the last slot ending the chain.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TINT = 2,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
    long long i;
    unsigned int u;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

} // namespace hkbInternal

extern hkbInternal::HksObject const DAT_14383c120;

namespace hkbInternal {

// The two halves of the reffing marker: a light-userdata value that points at
// the static marker object.
inline bool isMarkerValue(HksObject marker)
{
    return marker.v.p == &DAT_14383c120;
}

inline int refIndex(HksObject marker)
{
    return (int)marker.v.i;
}

inline bool isMarkerType(HksObject marker)
{
    return (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    void setArraySize(lua_State* s, unsigned int newSize);
    int prepareForReffing(lua_State* s);
};

} // namespace hks
} // namespace hkbInternal

int hkbInternal::hks::HashTable::prepareForReffing(lua_State* s)
{
    setArraySize(s, 4);

    if (isMarkerValue(m_arrayPart[0]) || isMarkerType(m_arrayPart[0]))
        return refIndex(m_arrayPart[1]);

    HksObject o;
    o.t = HKS_TLIGHTUSERDATA;
    o.v.p = (void*)&DAT_14383c120;
    m_arrayPart[0] = o;

    unsigned int firstRef = HKS_TINT;
    o.t = HKS_TINT;
    o.v.i = firstRef;
    m_arrayPart[1] = o;

    for (unsigned int i = firstRef; i < m_arraySize - 1; ++i)
    {
        o.t = HKS_TINT;
        o.v.i = i + 1;
        m_arrayPart[i] = o;
    }

    o.t = HKS_TINT;
    o.v.i = 0;
    m_arrayPart[m_arraySize - 1] = o;

    return (int)firstRef;
}
}   // namespace f4m_141a1c2a0

// @f4 0x141a1c3b0
namespace f4m_141a1c3b0 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        inline int typeOf(HksObject o) { return o.t & 0xf; }

        class HashTable
        {
        public:
            struct Node
            {
                HksObject m_key;
                HksObject m_value;
            };

            Node* findFreePlace();

            void* m_next;
            size_t m_flags;
            void* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;
        };

        // Walks the free pointer down to the next node with a nil key; null when the hash part is full.
        // src: PC_PDB_2019 0x141a1c3b0
        HashTable::Node* HashTable::findFreePlace()
        {
            while (m_freeNode > m_hashPart)
            {
                m_freeNode--;
                if (typeOf(m_freeNode->m_key) == TNIL)
                {
                    return m_freeNode;
                }
            }
            return 0;
        }
    }
}
}   // namespace f4m_141a1c3b0

// @f4 0x141a1cfc0
namespace f4m_141a1cfc0 {
uint32_t FUN_141a1cfc0(uint32_t unused, const uint32_t* weights, uint32_t* count)
{
    uint32_t total = *count;
    uint32_t sum = 0;
    uint32_t bestSum = 0;
    uint32_t bestIndex = 0;
    uint32_t index = 0;
    uint32_t threshold = 1;

    if (total != 0)
    {
        do
        {
            uint32_t weight = weights[index];
            if (weight != 0)
            {
                sum += weight;
                if (sum > (threshold >> 1))
                {
                    bestIndex = threshold;
                    bestSum = sum;
                }
            }
            if (sum == total)
                break;
            threshold *= 2;
            ++index;
        } while ((threshold >> 1) < total);
    }

    *count = bestIndex;
    return bestSum;
}
}   // namespace f4m_141a1cfc0
