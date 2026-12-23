// src/f4staging/f4blk_141ce0000_4_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x141ce43b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141ce43b0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiMatrix3 DAT_143848810;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiColorA;

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
};

class NiNode : public NiAVObject {};

class BSNiTriShapeConstructor
{
    NiPointer<NiNode> pUnknown00;  // meaning unknown
    NiPoint3* pUnknown08;  // meaning unknown
    NiColorA* pUnknown10;  // meaning unknown
    uint16_t* pUnknown18;  // meaning unknown
    uint32_t uiUnknown20;  // meaning unknown
    uint32_t uiUnknown24;  // meaning unknown
};

class BSNiLinesConstructor
{
    uint32_t uiUnknown00;  // meaning unknown
    NiPoint3* pUnknown08;  // meaning unknown
    NiColorA* pUnknown10;  // meaning unknown
    uint8_t* pUnknown18;  // meaning unknown
    NiPointer<NiNode> pUnknown20;  // meaning unknown
};

class BSGeometryConstructor
{
    BSNiTriShapeConstructor TriShapeConstructor;
    BSNiLinesConstructor LinesConstructor;
    NiPointer<NiNode> spParentNode;

protected:
    void TransformVertices(BSScrapArray<NiPoint3>& arVertexArray, const NiPoint3& arCenter,
                           const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce43b0
void BSGeometryConstructor::TransformVertices(BSScrapArray<NiPoint3>& arVertexArray, const NiPoint3& arCenter,
                                             const NiMatrix3& arOrientation)
{
    NiNode* pParentNode = spParentNode.m_pObject;
    if (NiPoint3::ZERO == pParentNode->m_kLocal.m_Translate)
    {
        NiPoint3 kTranslate = static_cast<NiPoint3*>(arVertexArray.QBuffer())[0] + arCenter;
        kTranslate.z += 0.0001f;
        pParentNode->m_kLocal.m_Translate = kTranslate;
    }

    if (&arOrientation != &DAT_143848810)
    {
        for (uint32_t i = 0; i < arVertexArray.size; ++i)
        {
            NiPoint3& kVertex = static_cast<NiPoint3*>(arVertexArray.QBuffer())[i];
            const float fZX = kVertex.z * arOrientation.m_pEntry[2].v.x;  // Q14: Schedule scalar products.
            const float fXY = kVertex.x * arOrientation.m_pEntry[0].v.y;  // Q14: Schedule scalar products.
            const float fXZ = kVertex.x * arOrientation.m_pEntry[0].v.z;  // Q14: Schedule scalar products.
            const float fYX = kVertex.y * arOrientation.m_pEntry[1].v.x;  // Q14: Schedule scalar products.
            const float fYY = kVertex.y * arOrientation.m_pEntry[1].v.y;  // Q14: Schedule scalar products.
            const float fResultX = (kVertex.x * arOrientation.m_pEntry[0].v.x + fYX) + fZX;  // Q14: Preserve scalar scheduling.
            const float fResultY = (fXY + fYY) + kVertex.z * arOrientation.m_pEntry[2].v.y;  // Q14: Preserve scalar scheduling.
            const float fResultZ = (kVertex.y * arOrientation.m_pEntry[1].v.z + fXZ) + kVertex.z * arOrientation.m_pEntry[2].v.z;  // Q14: Preserve scalar scheduling.
            kVertex = NiPoint3(fResultX, fResultY, fResultZ);  // Q14: Preserve scalar scheduling.
        }
    }

    const NiPoint3 kCenterOffset = arCenter - pParentNode->m_kLocal.m_Translate;
    for (uint32_t i = 0; i < arVertexArray.size; ++i)
        static_cast<NiPoint3*>(arVertexArray.QBuffer())[i] += kCenterOffset;
}
}   // namespace f4m_141ce43b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
