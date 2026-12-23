// src/f4staging/f4blk_1401b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401bfe50
namespace f4m_1401bfe50 {
class BSFadeNode;
class NiNode;

struct NiTransform
{
    float m_kRotate[3][4];
    float m_kTranslate[3];
    float m_fScale;
};

struct NiBound
{
    float m_kCenter[3];
    float m_fRadius;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual BSFadeNode* IsFadeNode();

    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
};

class BipedAnim
{
public:
    static bool FadeNodeOrParentCulled(NiAVObject* apObj);
};

// src: PC_PDB_2019 0x1401bfe50
bool BipedAnim::FadeNodeOrParentCulled(NiAVObject* apObj)
{
    bool bCulled = false;
    if (apObj)
    {
        NiNode* pNode = apObj->m_pkParent;
        bool bFoundFadeNode = false;
        while (pNode && !bCulled && !bFoundFadeNode)
        {
            bCulled = (pNode->m_uFlags & 1) != 0;
            if (!bCulled && pNode->IsFadeNode())
            {
                pNode = pNode->m_pkParent;
                bFoundFadeNode = true;
                if (pNode)
                {
                    bCulled = (pNode->m_uFlags & 1) != 0;
                }
            }
            else
            {
                pNode = pNode->m_pkParent;
            }
        }
    }
    return bCulled;
}
}   // namespace f4m_1401bfe50
