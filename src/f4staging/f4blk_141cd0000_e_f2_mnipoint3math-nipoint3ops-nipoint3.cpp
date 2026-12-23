// src/f4staging/f4blk_141cd0000_e_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "MemoryManager.h"

// @f4 0x141cdef00
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cdef00 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    float r;
    float g;
    float b;
    float a;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject) {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject)
                pkObject->IncRefCount();
            m_pObject = pkObject;
            if (pkOld)
                pkOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class BSTriShape;

class NiProperty : public NiRefObject {
public:
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void SetupGeometry(BSTriShape* apGeometry);
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSTriShape : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    NiPointer<NiProperty> m_spShaderProperty;
};

class BSShaderResourceManager {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual BSTriShape* CreateTriShape(uint32_t auiNumTriangles, uint32_t auiNumVertices,
                                       const NiPoint3* apVertices, const NiPoint2* apUVs,
                                       const NiColorA* apColors, uint16_t* apIndices);
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual NiProperty* CreateEffectShaderProperty(bool abFlag1, bool abFlag2);
};

extern BSShaderResourceManager* DAT_145c08f08;
extern const uint16_t DAT_142e32780[36];

class BSTestObjects {
public:
    static NiAVObject* CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                 float afForwardDepth, float afBackwardDepth,
                                 float afUpwardHeight, float afDownwardHeight,
                                 const NiColorA* apLeftColor, const NiColorA* apRightColor);
};

// src: PC_PDB_2019 0x141cdef00
NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arLeftCorner, const NiPoint3& arRightCorner,
                                     float afForwardDepth, float afBackwardDepth,
                                     float afUpwardHeight, float afDownwardHeight,
                                     const NiColorA* apLeftColor, const NiColorA* apRightColor)
{
    NiPoint3 kForward = (arLeftCorner - arRightCorner).Cross(NiPoint3(0.0f, 0.0f, 1.0f));
    kForward.z = 0.0f;
    // Q14: addition order for length computation in unitization
    float fLength = sqrtf(kForward.y * kForward.y + kForward.x * kForward.x);
    if (fLength > 1e-06f) {
        float fRecip = 1.0f / fLength;
        kForward *= fRecip;
    } else {
        kForward = NiPoint3(0.0f, 0.0f, 0.0f);
    }

    NiPoint3 kForwardOffset = kForward * afForwardDepth;
    NiPoint3 kBackwardOffset = -afBackwardDepth * kForward;
    NiPoint3 kUpOffset(0.0f, 0.0f, afUpwardHeight);
    NiPoint3 kDownOffset(0.0f, 0.0f, -afDownwardHeight);

    NiPoint3 vertices[8];
    vertices[0] = arRightCorner + kBackwardOffset + kUpOffset;
    vertices[1] = arRightCorner + kForwardOffset + kUpOffset;
    vertices[2] = arRightCorner + kBackwardOffset + kDownOffset;
    vertices[3] = arRightCorner + kForwardOffset + kDownOffset;
    vertices[4] = arLeftCorner + kBackwardOffset + kUpOffset;
    vertices[5] = arLeftCorner + kForwardOffset + kUpOffset;
    vertices[6] = arLeftCorner + kBackwardOffset + kDownOffset;
    vertices[7] = arLeftCorner + kForwardOffset + kDownOffset;

    NiColorA colors[8];
    if (apLeftColor || apRightColor) {
        if (!apLeftColor || !apRightColor) {
            if (!apLeftColor)
                apLeftColor = apRightColor;
            else
                apRightColor = apLeftColor;
        }

        colors[0] = *apRightColor;
        colors[1] = *apRightColor;
        colors[2] = *apRightColor;
        colors[3] = *apRightColor;
        colors[4] = *apLeftColor;
        colors[5] = *apLeftColor;
        colors[6] = *apLeftColor;
        colors[7] = *apLeftColor;
    }

    uint16_t* pusIndices = static_cast<uint16_t*>(MemoryManager::Instance().Allocate(sizeof(DAT_142e32780), 0, false));
    memcpy(pusIndices, DAT_142e32780, sizeof(DAT_142e32780));

    BSTriShape* pkShape = DAT_145c08f08->CreateTriShape(
        12, 8, vertices, 0, (apLeftColor || apRightColor) ? colors : 0, pusIndices);
    NiProperty* pkProp = DAT_145c08f08->CreateEffectShaderProperty(false, false);
    if (pkProp)
        pkProp->SetupGeometry(pkShape);
    pkShape->m_spShaderProperty = pkProp;
    return pkShape;
}
}   // namespace f4m_141cdef00
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
