// src/f4staging/f4blk_141a10000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a1b960
namespace f4m_141a1b960 {

namespace hkbInternal {
union HksValue { float number; uint64_t bits; };
struct HksObject { unsigned int t; HksValue v; };
struct lua_State;
namespace hks {
class GenericChunkHeader { public: uint64_t m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader* m_next; };
struct ChunkList { ChunkHeader m_head; };
struct MemoryManager {
    void* m_allocator;
    void* m_allocatorUd;
    int m_chunkColor;
    uint64_t m_used;
    uint64_t m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    lua_State* m_state;
};
struct HksGcWeights {
    int m_removeString, m_finalizeUserdataNoMM, m_finalizeUserdataGcMM;
    int m_cleanCoroutine, m_removeWeak, m_markObject, m_traverseString;
    int m_traverseUserdata, m_traverseCoroutine, m_traverseWeakTable;
    int m_freeChunk, m_sweepTraverse;
};
class GarbageCollector {
public:
    int m_target, m_stepsLeft, m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
    void* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
};
struct HksGlobal { MemoryManager m_memory; GarbageCollector m_collector; };
class HashTable : public ChunkHeader {
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version, m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};
}
struct lua_State : hks::ChunkHeader { hks::HksGlobal* m_global; };

// src: PC_PDB_2019 0x141a1b960
void hks::HashTable::insertNumber(lua_State* s, float key, const HksObject* value)
{
    int index = (int)key;
    if ((float)index == key && index > 0) {
        --index;
        if ((unsigned int)index < m_arraySize) {
            m_arrayPart[(unsigned int)index] = *value;
            hks::GarbageCollector& collector = s->m_global->m_collector;
            if (collector.m_phase == 1)
                collector.writeBarrier(this, value);
            return;
        }
    }
    HksObject keyObj;
    keyObj.t = 3;
    keyObj.v.number = key;
    insert(s, &keyObj, value);
    hks::GarbageCollector& collector = s->m_global->m_collector;
    if (collector.m_phase == 1)
        collector.writeBarrier(this, value);
}
}
}   // namespace f4m_141a1b960
