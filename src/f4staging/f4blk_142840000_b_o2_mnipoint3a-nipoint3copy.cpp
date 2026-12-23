// src/f4staging/f4blk_142840000_b_o2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"

// @f4 0x14284b220
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14284b220 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiAVObject {
public:
    unsigned char objectState[0x70];
    NiTransform m_kWorld;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSRandom {
    float Float0To1();
    float Float(float aMin, float aMax);
}

class BSParticleShaderRayEmitter {
public:
    unsigned char emitterState[0xed8];
    NiPointer<NiAVObject> spObject;
    float fRayLength;

    virtual bool Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal);
};

// src: PC_PDB_2019 0x14284b220
bool BSParticleShaderRayEmitter::Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal) {
    NiAVObject* pObject = spObject.m_pObject;
    if (pObject) {
        float fy = BSRandom::Float0To1() * fRayLength;
        arOutPosition.x = 0.0f;
        arOutPosition.y = fy;
        arOutPosition.z = 0.0f;
        float fz = BSRandom::Float(-1.0f, 1.0f);
        float fx = BSRandom::Float(-1.0f, 1.0f);
        arOutNormal.x = fx;
        arOutNormal.y = 0.0f;
        arOutNormal.z = fz;
        arOutNormal.Unitize();
        if (abWorldSpace) {
            const NiTransform& world = pObject->m_kWorld;
            __declspec(align(16)) NiPoint3A translate(world.m_Translate);
            const float y = arOutPosition.y;
            __declspec(align(16)) NiPoint3A rotated;
            rotated.x = world.m_Rotate.m_pEntry[0].v.x * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.x * y
                      + world.m_Rotate.m_pEntry[2].v.x * arOutPosition.z;
            rotated.y = world.m_Rotate.m_pEntry[0].v.y * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.y * y
                      + world.m_Rotate.m_pEntry[2].v.y * arOutPosition.z;
            rotated.z = world.m_Rotate.m_pEntry[0].v.z * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.z * y
                      + world.m_Rotate.m_pEntry[2].v.z * arOutPosition.z;
            translate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(world.m_fScale), rotated));
            arOutPosition = translate;
            arOutNormal = world.m_Rotate * arOutNormal;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14284b220
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
