// src/f4staging/f4blk_1403d0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403d6de0
namespace f4m_1403d6de0 {
struct NiNode;
struct NiAVObject;

// src: PDB 1.10.155 - NiUpdateData carries a flag word at +0x10.
struct NiUpdateData
{
    char pad[0x10];
    unsigned int Flags;
};

// src: PDB 1.10.155 - the animated-reference job data read by the functor.
struct AnimatedRefJobData
{
    char pad[0x14];
    unsigned char bAllowTransformUpdates;
};

// src: PDB 1.10.155 - NiTransform (rotation matrix, translation, scale).
struct NiTransform
{
    float m_Rotate[12];
    float m_Translate[3];
    float m_fScale;
};

// src: PDB 1.10.155 - NiBound.
struct NiBound
{
    float m_Center[3];
    float m_fRadius;
};

// src: PDB 1.10.155 - NiTFlags<unsigned __int64, NiAVObject>.
struct NiTFlags
{
    unsigned __int64 Flags;
};

// src: PDB 1.10.155 - NiAVObject vtable slots used by the update pass.
struct NiAVObject
{
    virtual void V00() {}
    virtual void V01() {}
    virtual void V02() {}
    virtual void V03() {}
    virtual NiNode* IsNode_2() { return nullptr; }
    virtual void V05() {}
    virtual void V06() {}
    virtual void V07() {}
    virtual void V08() {}
    virtual void V09() {}
    virtual void V10() {}
    virtual void V11() {}
    virtual void V12() {}
    virtual void V13() {}
    virtual void V14() {}
    virtual void V15() {}
    virtual void V16() {}
    virtual void IsParticlesGeom() {}
    virtual NiAVObject* IsParticleSystem() { return nullptr; }
    virtual void V19() {}
    virtual void V20() {}
    virtual void V21() {}
    virtual void V22() {}
    virtual void V23() {}
    virtual void V24() {}
    virtual void V25() {}
    virtual void V26() {}
    virtual void V27() {}
    virtual void V28() {}
    virtual void V29() {}
    virtual void V30() {}
    virtual void V31() {}
    virtual void V32() {}
    virtual void V33() {}
    virtual void V34() {}
    virtual void V35() {}
    virtual void V36() {}
    virtual void V37() {}
    virtual void V38() {}
    virtual void V39() {}
    virtual void V40() {}
    virtual void V41() {}
    virtual void V42() {}
    virtual void V43() {}
    virtual void V44() {}
    virtual void V45() {}
    virtual void V46() {}
    virtual void V47() {}
    virtual void V48() {}
    virtual void UpdateSelectedDownwardPass(NiUpdateData& kUpdateData, int i) {}
    virtual void UpdateRigidDownwardPass(NiUpdateData& kUpdateData, int i) {}
    virtual void UpdateWorldBound() {}
    virtual void UpdateWorldData(NiUpdateData& kUpdateData) {}
    virtual void UpdateTransformAndBounds(NiUpdateData& kUpdateData) {}

    char padNET[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    NiTFlags m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PDB 1.10.155 - NiNode derives from NiAVObject and adds no data here.
struct NiNode : NiAVObject {};

// src: PDB 1.10.155 - CELLJobs::TransUpdateFunctor holds two references.
struct TransUpdateFunctor
{
    const AnimatedRefJobData& rData;
    NiUpdateData& rUpdateData;
};

// src: PDB 1.10.155 - NiNode::ForEachChild<CELLJobs::TransUpdateFunctor>
extern "C" void __fastcall FUN_1403cf4e0(NiNode* apNode, const TransUpdateFunctor* apFunctor);

// src: PDB 1.10.155 - BSUtilities::HasMorpherController
extern "C" bool __fastcall FUN_141c944d0(NiAVObject* apObject);

int FUN_1403d6de0(TransUpdateFunctor* this_, NiAVObject* apObject)
{
    bool update = this_->rData.bAllowTransformUpdates != 0 &&
                  (((unsigned char)(apObject->m_uFlags.Flags >> 2)) & 1) != 0;

    NiNode* node = apObject->IsNode_2();

    if (update && apObject->m_kWorld.m_fScale <= 0.0f)
        update = false;

    if (node != nullptr)
    {
        if (update)
            apObject->UpdateWorldData(this_->rUpdateData);
        FUN_1403cf4e0(node, this_);
        if (update)
            node->UpdateWorldBound();
    }
    else
    {
        if ((apObject->IsParticleSystem() != nullptr ||
             (((unsigned char)(this_->rUpdateData.Flags >> 0x11)) & 1) != 0 &&
                 FUN_141c944d0(apObject)) &&
            apObject->m_kWorld.m_fScale > 0.0f)
        {
            unsigned __int64 flags = apObject->m_uFlags.Flags;
            NiUpdateData& rUpdateData = this_->rUpdateData;
            if (((unsigned char)(flags >> 1)) & 1)
            {
                if (((unsigned char)(flags >> 4)) & 1)
                {
                    apObject->UpdateRigidDownwardPass(rUpdateData, 0);
                    apObject->IsParticlesGeom();
                    return 1;
                }
                apObject->UpdateSelectedDownwardPass(rUpdateData, 0);
            }
            apObject->IsParticlesGeom();
            return 1;
        }
        if (update)
            apObject->UpdateTransformAndBounds(this_->rUpdateData);
    }
    return 1;
}
}   // namespace f4m_1403d6de0
