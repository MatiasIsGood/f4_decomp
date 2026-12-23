// src/f4staging/f4blk_141780000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14178afd0
namespace f4m_14178afd0 {
struct hknpBodyId
{
    uint32_t m_value;
};

struct DirtyBodyBits
{
    uint32_t* m_words;
    int m_wordCount;
    int m_capacityAndFlags;
    int m_bitCount;

    void set(int index)
    {
        uint32_t& word = m_words[index >> 5];
        word |= 1u << (index & 31);
    }
};

extern void FUN_140fa0db0(DirtyBodyBits*, int, int, int);

// src: PC_PDB_2019
class hknpHybridBroadPhase
{
public:
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);

private:
    unsigned char m_broadPhaseState[0x70];
    DirtyBodyBits m_dirtyBodies;
    uint32_t m_minDirtyBody;
    uint32_t m_maxDirtyBody;
};

void hknpHybridBroadPhase::markBodiesDirty(hknpBodyId* ids, int numIds)
{
    for (int64_t index = 0; index < numIds; ++index)
    {
        if (ids[index].m_value >= static_cast<uint32_t>(m_dirtyBodies.m_bitCount))
            FUN_140fa0db0(&m_dirtyBodies, 0, (ids[index].m_value + 32) & ~31u, 0);

        m_dirtyBodies.set(ids[index].m_value);
        m_minDirtyBody = m_minDirtyBody < ids[index].m_value ? m_minDirtyBody : ids[index].m_value;
        m_maxDirtyBody = m_maxDirtyBody > ids[index].m_value ? m_maxDirtyBody : ids[index].m_value;
    }
}
}   // namespace f4m_14178afd0
