// src/f4staging/f4blk_141a10000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a1d310
namespace f4m_141a1d310 {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector;
};

struct HashTable : ChunkHeader
{
    struct Node;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
private:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a1d310
void HashTable::tableInsert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 3)
    {
        int index = (int)key->v.n;
        if ((float)index == key->v.n && index > 0 && (unsigned int)--index < m_arraySize)
        {
            m_arrayPart[(unsigned int)index] = *value;
            { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
            return;
        }
    }
    insert(s, key, value);
    { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
}

}
}
}   // namespace f4m_141a1d310
