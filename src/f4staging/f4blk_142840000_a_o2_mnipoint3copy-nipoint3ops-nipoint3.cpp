// src/f4staging/f4blk_142840000_a_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"

// @f4 0x14284af60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14284af60 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax);
float Float0To1();
float Float(float aMin, float aMax);
} // namespace BSRandom

static inline float randomSigned() { return BSRandom::Float(-1.0f, 1.0f); }

class NiNode;
class NiAVObject;
template <class T> class NiPointer;

template <> class NiPointer<NiNode> {
  public:
    NiNode *m_pObject;
};

template <class T> class NiTObjectArray {
  public:
    const void *operations;
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiAVObject {
  public:
    unsigned char objectState[0x28];
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char worldState[0x70];
};

class NiNode : public NiAVObject {
  public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class BSParticleShaderCollisionEmitter {
  public:
    virtual bool Generate(bool, NiPoint3 &, NiPoint3 &);
    unsigned char emitterState[0xed8];
    NiTObjectArray<NiPointer<NiNode>> Objects;
};

// src: PC_PDB_2019 0x14284af60
bool BSParticleShaderCollisionEmitter::Generate(bool abWorldSpace, NiPoint3 &arOutPosition,
                                                NiPoint3 &arOutNormal) {
    if (Objects.m_usSize > 0u) {
        NiNode *node;
        do {
            const unsigned draw = BSRandom::UnsignedInt(~0u);
            const auto &list = Objects;
            node = list.m_pBase[draw % list.m_usSize].m_pObject;
        } while (!node);

        if (node->m_kChildren.m_usESize > 0u && node->m_pkParent) {
            const NiNode *parent = node->m_pkParent;
            const float nodeWeight = BSRandom::Float0To1();
            const float parentWeight = 1.0f - nodeWeight;
            const NiPoint3 weightedParent = parent->m_kWorld.m_Translate * parentWeight;
            const NiPoint3 weightedNode = node->m_kWorld.m_Translate * nodeWeight;
            arOutPosition = NiPoint3(weightedNode.x + weightedParent.x, weightedParent.y + weightedNode.y,
                                     weightedNode.z + weightedParent.z);

            arOutNormal = NiPoint3(randomSigned(), 0.0f, randomSigned());
            arOutNormal.Unitize();
            arOutNormal = node->m_kWorld.m_Rotate * arOutNormal;
        } else {
            arOutPosition = node->m_kWorld.m_Translate;
            arOutNormal = NiPoint3(randomSigned(), randomSigned(), randomSigned());
            arOutNormal.Unitize();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14284af60
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
