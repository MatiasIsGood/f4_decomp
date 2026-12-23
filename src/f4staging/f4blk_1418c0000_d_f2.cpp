// src/f4staging/f4blk_1418c0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418cd0d0
namespace f4m_1418cd0d0 {
// hkbBlenderGenerator::updateChildrenActiveFlags  // src: PDB 1.10.155
// Recomputes each child's active flag from its generator weight and counts the active ones.

class hkbBlenderGenerator;

struct hkbBlenderGeneratorUtils
{
    static float getGeneratorWeight(const hkbBlenderGenerator& generator, int index);
};

struct hkbChildActiveState
{
    unsigned char active;        // +0
    unsigned char newlyActive;   // +1
};

class hkbBlenderGenerator
{
public:
    bool FUN_1418cd0d0();

private:
    void computeEndInterval();

    unsigned char unk_00[0x98];             // +0x00
    short m_syncChildIndex;                 // +0x98
    unsigned char m_flags;                  // +0x9a
    unsigned char unk_9b[0x0d];             // +0x9b
    int m_numChildren;                      // +0xa8
    unsigned char unk_ac[0x04];             // +0xac
    hkbChildActiveState* m_childStates;     // +0xb0
    unsigned char unk_b8[0x1c];             // +0xb8
    int m_numActiveChildren;                // +0xd4
};

bool hkbBlenderGenerator::FUN_1418cd0d0()
{
    int numChildren = m_numChildren;
    bool changed = false;

    m_numActiveChildren = 0;

    if (m_flags & 0x10)
    {
        computeEndInterval();
    }

    for (int i = 0; i < numChildren; ++i)
    {
        hkbChildActiveState* child = &m_childStates[i];

        if (m_flags & 0x08)
        {
            child->active = 1;
        }
        else if (i == m_syncChildIndex)
        {
            child->active = 1;
            child->newlyActive = 0;
        }
        else
        {
            float weight = hkbBlenderGeneratorUtils::getGeneratorWeight(*this, i);
            bool wasActive = child->active != 0;
            bool active = weight != 0.0f;

            child->active = active;
            bool newlyActive = !wasActive && active;
            child->newlyActive = newlyActive;
            changed = changed || (wasActive != active);
        }

        m_numActiveChildren += child->active != 0 ? 1 : 0;
    }

    return changed;
}
}   // namespace f4m_1418cd0d0

// @f4 0x1418cd1e0
namespace f4m_1418cd1e0 {
class hkbBlenderGeneratorChild {
    char m_bindable[48];
    void *m_generator, *m_boneWeights;
public:
    float m_weight;
};
struct LessThan {
    hkbBlenderGeneratorChild **m_children;
};
extern void FUN_1418cd620(short *pArr, int iSize, LessThan cmpLess);
class hkbBlenderGenerator {
    char m_generator[136];
    float m_referencePoseWeightThreshold, m_blendParameter, m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild, m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild *> m_children;
    struct ChildInternalState;
    hkArray<ChildInternalState> m_childrenInternalStates;
    hkArray<short> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    short m_beginIntervalIndex, m_endIntervalIndex;
    float childWeight(int i) const { return m_children[m_sortedChildren[i]]->m_weight; }
    void computeEndInterval();
};

// src: PC_PDB_2019 0x1418cd1e0
void hkbBlenderGenerator::computeEndInterval() {
    int numChildren = m_children.getSize();
    if (m_sortedChildren.getSize() != numChildren) {
        m_sortedChildren.reserveExactly(numChildren);
        m_sortedChildren.setSize(numChildren);
        for (short i = 0; i < numChildren; ++i) m_sortedChildren[i] = i;
    }
    LessThan less = {m_children.begin()};
    FUN_1418cd620(m_sortedChildren.begin(), numChildren, less);
    short cyclic = m_flags & 32;
    float low, high;
    if (cyclic) { low = m_minCyclicBlendParameter; high = m_maxCyclicBlendParameter; }
    else { low = childWeight(0); high = childWeight(numChildren - 1); }
    float value;
    if (m_blendParameter <= low) value = low;
    else if (m_blendParameter >= high) value = cyclic ? low : high;
    else value = m_blendParameter;
    int end = 0;
    for (; end < numChildren; ++end)
        if (value < childWeight(end)) break;
    if (end == 0 && cyclic) {
        float first = childWeight(0), last = childWeight(numChildren - 1);
        m_endIntervalWeight = 1.0f - (first - value) /
            ((m_maxCyclicBlendParameter - last) + (first - m_minCyclicBlendParameter));
    } else if (end >= numChildren) {
        if (cyclic) {
            float last = childWeight(numChildren - 1), first = childWeight(0);
            m_endIntervalWeight = (value - last) /
                ((first - m_minCyclicBlendParameter) + (m_maxCyclicBlendParameter - last));
            end = 0;
        } else {
            end = static_cast<short>(numChildren - 1);
            m_endIntervalWeight = 1.0f;
        }
    } else {
        float beginWeight = childWeight(end - 1);
        m_endIntervalWeight = (value - beginWeight) / (childWeight(end) - beginWeight);
    }
    m_endIntervalIndex = m_sortedChildren[end];
    m_beginIntervalIndex = m_sortedChildren[end == 0 ? numChildren - 1 : end - 1];
}
}   // namespace f4m_1418cd1e0
