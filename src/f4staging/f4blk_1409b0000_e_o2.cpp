// src/f4staging/f4blk_1409b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1409be340
namespace f4m_1409be340 {
class NiNode;
class NiTimeController;
class NiExtraDataContainer;

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x, y, z;
};

class NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 kCenter;   // name is a guess
    float fRadius;     // name is a guess
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* pUnknown18;      // meaning unknown
    NiExtraDataContainer* pUnknown20;  // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
};

class NiNode : public NiAVObject
{
};

class BSGeometry : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace
{
// src: PC_PDB_2019 0x1409be340
void GetEyeWorldSpaceTransforms(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                                unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                                const NiMatrix3** apEyeParentWorldMatrices)
{
    for (unsigned int i = 0; i < uiNumNodes; ++i)
    {
        apEyeWorldTranslations[i] = apNodes[i]->m_kWorldBound.kCenter;
        apEyeParentWorldMatrices[i] = &pEyeRotationParents[i]->m_kWorld.m_Rotate;
    }
}
}
}   // namespace f4m_1409be340

// @f4 0x1409beeb0
namespace f4m_1409beeb0 {
// FUN_1409beeb0: 38 bytes.
// src: disasm analysis - array lookup with bitmask
extern "C" uint32_t FUN_141b12cf0(void*);

struct SomeClass {
    float array[16];  // at offset 0
};

float FUN_1409beeb0(SomeClass* this_, uint32_t mask)
{
    uint32_t ebx = mask;
    uint32_t eax = FUN_141b12cf0(this_);
    eax &= ebx;
    return this_->array[eax];
}
}   // namespace f4m_1409beeb0
