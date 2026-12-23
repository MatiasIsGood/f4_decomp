// src/f4staging/f4blk_141a10000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a1baa0
namespace f4m_141a1baa0 {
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

    HksObject getByString(HksObject key) const;

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

inline unsigned int typeOf(HksObject obj)
{
    return obj.t & 0xf;
}

inline InternString* stringOf(HksObject obj)
{
    return obj.v.str;
}

inline bool sameKey(HksObject a, HksObject b)
{
    return typeOf(a) == typeOf(b) && a.v.ptr == b.v.ptr;
}

// src: PC_PDB_2019 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[FUN_141a36e80(m_mask, stringOf(key))];
        do
        {
            if (sameKey(node->m_key, key))
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return DAT_145b0a498;
}
}
}
}   // namespace f4m_141a1baa0

// @f4 0x141a1bb70
namespace f4m_141a1bb70 {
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

// hkbInternal::hks::HASH_INTEGER (0x141a36e40)
static unsigned int FUN_141a36e40(unsigned int mask, int key)
{
    return mask & key;
}

// hkbInternal::hks::HASH_NUMBER (0x141a36e50)
static unsigned int FUN_141a36e50(unsigned int mask, float number)
{
    return FUN_141a36e40(mask, static_cast<int>(number));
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

    HksObject getByNumber(float number) const;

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

// src: PC_PDB_2019 0x141a1bb70
HksObject HashTable::getByNumber(float number) const
{
    if (m_arrayPart)
    {
        int k = static_cast<int>(number);
        if (static_cast<float>(k) == number)
        {
            unsigned int index = k - 1;
            if (index < m_arraySize)
                return m_arrayPart[index];
        }
    }
    Node* hashPart = m_hashPart;
    if (hashPart)
    {
        Node* node = &hashPart[FUN_141a36e50(m_mask, number)];
        do
        {
            if (typeOf(node->m_key) == 3 && numberOf(node->m_key) == number)
                return node->m_value;
            node = reinterpret_cast<Node**>(hashPart)[-1 - (node - hashPart)];
        } while (node);
    }
    return DAT_145b0a498;
}
}
}
}   // namespace f4m_141a1bb70

// @f4 0x141a1bfa0
namespace f4m_141a1bfa0 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class HashTable;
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
enum
{
    TNIL = 0,
    TNUMBER = 3
};

struct ChunkHeader
{
    unsigned __int64 m_header0;
    unsigned __int64 m_header1;
};

class Metatable;

// hkbInternal::hks array index of a key (0x141a36d30)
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

class HashTable : public ChunkHeader
{
public:
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    HksObject getNext(HksObject* key);

protected:
    HksObject getNextArray(HksObject* key) const;
    HksObject getNextHash(HksObject* key) const;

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

// src: PC_PDB_2019 0x141a1bfa0
HksObject HashTable::getNext(HksObject* key)
{
    if ((key->t & 0xf) == TNIL)
        return getNextArray(key);
    if (m_arraySize)
    {
        int k = FUN_141a36d30(key);
        if (k > 0 && static_cast<unsigned int>(k - 1) < m_arraySize)
            return getNextArray(key);
    }
    return getNextHash(key);
}
}
}
}   // namespace f4m_141a1bfa0
