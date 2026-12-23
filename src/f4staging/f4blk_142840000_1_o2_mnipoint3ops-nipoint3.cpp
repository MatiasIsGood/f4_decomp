// src/f4staging/f4blk_142840000_1_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142841790
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142841790 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class __declspec(align(16)) NiMatrix3
{
public:
    __m128 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform() {}
    // Q14: explicit assignment: rotation, then the scale default, then translation and scale as one 16-byte row
    NiTransform& operator=(NiTransform const& r) { m_Rotate = r.m_Rotate; m_fScale = 1.0f; _mm_store_ps(&m_Translate.x, _mm_load_ps(&r.m_Translate.x)); return *this; }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiCamera;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiRenderObjects;
    uint32_t uiFadeNodeDepth;
};

class NiAVObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B(); virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B(); virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B(); virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void UpdateTransformAndBounds(NiUpdateData& aData);
};

class NiNode : public NiAVObject {};

namespace BSVisit
{
    enum BSVisitControl { BSVISIT_CONTINUE };

    template <class T>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, T& arVisitor);
}

namespace BSMultiIndexTriShapeUtils
{
    class DoProcessMultiIndexProjection
    {
    public:
        DoProcessMultiIndexProjection(NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans, NiAVObject* apRoot)
        {
            // Q14: component-wise copy of the direction
            m_WorldDirection.x = arWorldDirection.x; m_WorldDirection.y = arWorldDirection.y; m_WorldDirection.z = arWorldDirection.z;
            m_ObjectWorldTrans = aObjectWorldTrans;
            m_pRoot = apRoot;
        }

        NiPoint3 m_WorldDirection;
        NiTransform m_ObjectWorldTrans;
        NiAVObject* m_pRoot;
    };

    void ProcessMultiIndexProjection(NiNode* apNode, NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans);
}

// src: PC_PDB_2019 0x142841790
void BSMultiIndexTriShapeUtils::ProcessMultiIndexProjection(NiNode* apNode, NiPoint3 const& arWorldDirection, NiTransform const& aObjectWorldTrans)
{
    NiPoint3 kDirection = -arWorldDirection; // Q14: negated before the update call
    NiUpdateData updatedata;
    apNode->UpdateTransformAndBounds(updatedata);
    DoProcessMultiIndexProjection processMultiIndexProjFunctor(kDirection, aObjectWorldTrans, apNode);
    BSVisit::TraverseScenegraphGeometries(apNode, processMultiIndexProjFunctor);
}
}   // namespace f4m_142841790
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
