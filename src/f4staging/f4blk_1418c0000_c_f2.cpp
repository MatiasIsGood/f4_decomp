// src/f4staging/f4blk_1418c0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418cce60
namespace f4m_1418cce60 {
class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    __forceinline hkbBindable() : m_areBindablesCached(false), m_hasEnableChanged(false) {}
    virtual void collectBindables(void* collector);
    virtual hkBool32 copyVariablesToMembers(void* setup, void* graph, bool reverse);
    virtual void copyVariableToEnable(void* setup, void* graph);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbBoneWeightArray : public hkbBindable
{
public:
    __forceinline hkbBoneWeightArray() {}
    hkArray<hkReal> m_boneWeights;
};

class hkbGenerator;

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
    hkbGenerator* m_generator;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbBlenderGenerator
{
public:
    void setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight);

    char m_generatorState[0x88];
    float m_referencePoseWeightThreshold, m_blendParameter, m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild, m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

// src: PC_PDB_2019 0x1418cce60
void hkbBlenderGenerator::setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight)
{
    hkbBlenderGeneratorChild* child = m_children[generatorIndex];
    if (!child->m_boneWeights.val())
    {
        child->m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray());
    }
    hkArray<hkReal>& weights = child->m_boneWeights->m_boneWeights;
    if (weights.getSize() <= boneIndex)
    {
        weights.setSize(boneIndex + 1, 1.0f);
    }
    weights[boneIndex] = hkMath::min2(1.0f, hkMath::max2(0.0f, boneWeight));

    int last = weights.getSize() - 1;
    while (last >= 0 && weights[last] == 1.0f)
    {
        --last;
    }
    weights.setSize(last + 1);
}
}   // namespace f4m_1418cce60
