// src/f4staging/f4blk_141cc0000_4_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiTransform.h"
#include <string.h>

// @f4 0x141cc4870
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141cc4870 {
// src: PDB functions_linked ?CullGroups@BSMultiStreamInstanceTriShape@@QEBA_NPEBUXMFLOAT4@DirectX@@PEBVNiCamera@@@Z in BSMain/BSMultiStreamInstanceTriShape.obj (params apPlanes, apCamera; local planes)
// src: PDB classes facts (mathisto) for BSMultiStreamInstanceTriShape/InstanceGroup/BSMultiBoundAABB/NiAVObject offsets; verified sibling donor donors/141cc45a0.cpp for BSTArray split layout, NiTransform at camera+0x70 and the direction/point/normal far-plane form; shared NiPoint3/NiTransform headers for the vector operators
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
struct XMFLOAT4 {
    float x;
    float y;
    float z;
    float w;
};
struct __declspec(align(16)) XMFLOAT4A : XMFLOAT4 {
};
}

class NiCamera {
public:
    uint8_t field_00[0x70];
    NiTransform m_kWorld;
};

class BSMultiBoundAABB {
public:
    bool WithinPlanes(const DirectX::XMFLOAT4A* apPlanes) const;

    uint8_t field_00[64];
};

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        uint32_t uiNumTriangles;
        uint32_t uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };

    bool CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const;

    uint8_t field_00[0x170];
    BSTArrayHeapAllocator instanceAllocator;
    BSTArrayBase instanceArray;
    uint8_t field_184[0xc];
    float fMaxFar;
};

bool BSMultiStreamInstanceTriShape::CullGroups(const DirectX::XMFLOAT4* apPlanes, const NiCamera* apCamera) const
{
    DirectX::XMFLOAT4A planes[6];
    memcpy_s(planes, sizeof(planes), apPlanes, sizeof(planes));
    if (fMaxFar != 0.0f) {
        const NiTransform& kWorld = apCamera->m_kWorld;
        NiPoint3 direction;
        direction.x = kWorld.m_Rotate.m_pEntry[0].v.x;
        direction.y = kWorld.m_Rotate.m_pEntry[0].v.y;
        direction.z = kWorld.m_Rotate.m_pEntry[0].v.z;
        NiPoint3 point = direction * fMaxFar;
        point += kWorld.m_Translate;
        NiPoint3 normal = -direction;
        planes[1].x = normal.x;
        planes[1].y = normal.y;
        planes[1].z = normal.z;
        planes[1].w = point * normal;
    }

    uint32_t uiVisibleCount = 0;
    for (uint32_t i = 0; i < instanceArray.size; ++i) {
        InstanceGroup* pGroup = static_cast<InstanceGroup**>(instanceAllocator.data)[i];
        if (pGroup) {
            if (!pGroup->bHidden) {
                bool bVisible = pGroup->Bound.WithinPlanes(planes);
                pGroup->bVisible = bVisible;
                uiVisibleCount += bVisible;
            } else {
                pGroup->bVisible = false;
            }
        }
    }

    return uiVisibleCount != 0;
}
}   // namespace f4m_141cc4870
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
