// src/f4staging/f4blk_141cc0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ccdac0
namespace f4m_141ccdac0 {
// src: PC_PDB_2019 0x141ccdac0
// void BSCullingGroup::ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup)

extern bool DAT_1438c4e44; // fade nodes with zero current fade skip the P1 list

class NiNode;
class BSFadeNode;
class NiCamera;
class BSCullingGroup;

namespace CullingJob
{
struct SubGroup;
}

struct NiAVObjectFlags
{
    uint64_t m_uFlags;

    bool GetBit(uint32_t uiBit) const { return static_cast<bool>((m_uFlags >> uiBit) & 1); }
    bool GetAppCulled() const { return GetBit(0); }
    bool GetAlwaysDraw() const { return GetBit(11); }
    bool GetFadeContainer() const { return GetBit(14); }
    bool GetIgnoreFade() const { return GetBit(15); }
};

class NiAVObject
{
public:
    template <class T> T Call(size_t offset)
    {
        typedef T (*Virtual)(NiAVObject*);
        return (*reinterpret_cast<Virtual**>(this))[offset / sizeof(Virtual)](this);
    }
    NiNode* IsNode() { return Call<NiNode*>(0x20); }
    BSFadeNode* IsFadeNode() { return Call<BSFadeNode*>(0x30); }
    void* IsGeometry() { return Call<void*>(0x40); }

    uint8_t objectData[0xbc];
    float fCurrentAlpha; // +0xbc
    uint8_t transformData[0x108 - 0xc0];
    union
    {
        uint64_t uiFlags; // +0x108
        NiAVObjectFlags kFlags;
    };
    uint8_t boundData[0x118 - 0x110];
    float fBoundRadius; // +0x118
    uint8_t fadeData[0x1a0 - 0x11c];
    float fCurrentFade; // +0x1a0

};

class NiNode : public NiAVObject
{
public:
    struct AddChildrenToP1
    {
        BSCullingGroup* pGroup;
        CullingJob::SubGroup** ppSubGroup;
    };

    void FUN_141ccf370(AddChildrenToP1& arFunctor); // ForEachChild
};

class BSFadeNode : public NiNode
{
public:
    void FUN_1427d1000(const NiCamera& arCamera, bool abFadeIn); // OnVisible
    void FUN_1427d1310();                                         // OnVisibleFadeInOnly
};

struct GeometryFlags
{
    bool bVisible;
    bool bPartiallyVisible;
    uint8_t flagData[3];
};

class BSCuller
{
public:
    uint8_t planeData[0x2060];
    NiAVObject* pObject[512];
    GeometryFlags pFlags[512];
    void* pCompoundFrustum;
    uint32_t uiSize;
};

class BSCullingGroup
{
public:
    void ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup);
    void FUN_141cd0920(BSFadeNode* apNode, CullingJob::SubGroup* apSubGroup); // AddP1FadeNode

    uint8_t cullerData[0x160];
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
};

void BSCullingGroup::ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup)
{
    const uint32_t count = arNodeCuller.uiSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* object = arNodeCuller.pObject[i];
        const bool visible = arNodeCuller.pFlags[i].bPartiallyVisible | arNodeCuller.pFlags[i].bVisible;
        if (bCallFadeNodeOnVisible)
        {
            if (visible)
            {
                object->uiFlags |= 0x40000000000ull;
            }
            else
            {
                object->uiFlags &= ~0x40000000000ull;
                continue;
            }
        }
        if (!visible || object->IsGeometry())
            continue;
        NiNode* node = object->IsNode();
        if (!node)
            continue;
        BSFadeNode* fadeNode = node->kFlags.GetFadeContainer() ? node->IsFadeNode() : 0;
        if (fadeNode)
        {
            if (bCallFadeNodeOnVisible)
                fadeNode->FUN_1427d1000(*pCamera, true);
            else
                fadeNode->FUN_1427d1310();
            const uint64_t fadeFlags = fadeNode->uiFlags;
            const bool hasFade =
                (static_cast<uint8_t>(fadeFlags >> 15) & 1) || !DAT_1438c4e44 || fadeNode->fCurrentFade > 0.0f;
            if (((static_cast<uint8_t>(fadeFlags >> 11) & 1) || fadeNode->fCurrentAlpha != 0.0f) &&
                !(static_cast<uint8_t>(fadeFlags) & 1) && hasFade &&
                fadeNode->fBoundRadius > 0.0f)
                FUN_141cd0920(fadeNode, apSubGroup);
        }
        else
        {
            const uint64_t nodeFlags = node->uiFlags;
            if ((!(static_cast<uint8_t>(nodeFlags >> 11) & 1) && node->fCurrentAlpha == 0.0f) ||
                (static_cast<uint8_t>(nodeFlags) & 1))
                continue;
            CullingJob::SubGroup* subGroup = apSubGroup;
            NiNode::AddChildrenToP1 addChildren = { this, &subGroup };
            node->FUN_141ccf370(addChildren);
        }
    }
}
}   // namespace f4m_141ccdac0
