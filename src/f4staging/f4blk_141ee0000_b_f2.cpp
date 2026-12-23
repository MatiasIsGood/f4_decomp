// src/f4staging/f4blk_141ee0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eebc10
namespace f4m_141eebc10 {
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

class hkbLayer : public hkbBindable
{
public:
    char m_pad[0x38 - sizeof(hkbBindable)];
    hkReal m_weight;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbLayerGenerator
{
public:
    void setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight);

    char m_pad[0x88];
    hkArray<hkbLayer*> m_layers;
};

// src: PC_PDB_2019 0x141eebc10
void hkbLayerGenerator::setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight)
{
    hkbLayer* layer = m_layers[generatorIndex];
    if (!layer->m_boneWeights.val())
    {
        layer->m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray());
    }
    hkArray<hkReal>& weights = layer->m_boneWeights->m_boneWeights;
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
}   // namespace f4m_141eebc10
