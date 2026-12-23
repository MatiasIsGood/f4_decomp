// src/f4staging/f4blk_141cd0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cd8890
namespace f4m_141cd8890 {
class NiCullingProcess;

class NiFrustumPlanes
{
public:
    uint8_t unk00;
};

class NiObject
{
public:
    virtual ~NiObject();
    uint32_t m_uiRefCount;   // +0x8
};

class NiAVObject : public NiObject
{
public:
    void Cull(NiCullingProcess& kCuller);
    bool GetAppCulled() const { return ((m_uFlags >> 11) & 1) != 0; }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t m_uFlags;       // +0x108
    uint64_t unk110;
    uint64_t unk118;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;              // +0x8
    uint16_t m_usMaxSize;    // +0x10
    uint16_t m_usSize;       // +0x12
    uint16_t m_usESize;      // +0x14
    uint16_t m_usGrowBy;     // +0x16
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // +0x120
    uint64_t unk138;
};

class BSNiNode : public NiNode
{
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    bool m_bUseVirtualAppend;      // +0x8
    void* m_pkVisibleSet;          // +0x10
    const void* m_pkCamera;        // +0x18
    float m_kFrustum[7];           // +0x20
    NiFrustumPlanes m_kPlanes;     // +0x3c
    uint8_t unk3d;
    uint8_t unk3e;
    uint8_t unk3f;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

class BSCullingProcess : public NiCullingProcess
{
public:
    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE
    };

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    BSCPCullingType kCullMode;     // +0x158
};

class BSMultiBoundShape : public NiObject
{
public:
    enum CullResult
    {
        BS_CULL_UNTESTED,
        BS_CULL_VISIBLE,
        BS_CULL_CULLED
    };

    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0();
    virtual void vA8(); virtual void vB0(); virtual void vB8(); virtual void vC0(); virtual void vC8();
    virtual void vD0(); virtual void vD8(); virtual void vE0(); virtual void vE8(); virtual void vF0();
    virtual void vF8(); virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138(); virtual void v140();
    virtual void v148(); virtual void v150(); virtual void v158();
    virtual bool WithinFrustum(NiFrustumPlanes& kPlanes);   // +0x160

    CullResult kCullResult;  // +0x10
};

class BSMultiBound : public NiObject
{
public:
    uint32_t uiBoundFrameCount;     // +0x10
    BSMultiBoundShape* spShape;     // +0x18
};

class AccumTimeSource
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
    virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
    virtual void v78(); virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void vB8(); virtual void vC0();
    virtual void vC8(); virtual void vD0(); virtual void vD8(); virtual void vE0(); virtual void vE8();
    virtual void vF0(); virtual void vF8(); virtual void v100(); virtual void v108(); virtual void v110();
    virtual void v118(); virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158(); virtual void v160();
    virtual void v168(); virtual void v170(); virtual void v178();
    virtual float GetAccumTime();   // +0x180
};

extern AccumTimeSource* DAT_145c08f08;

class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);

    BSMultiBound* spMultiBound;                     // +0x140
    BSCullingProcess::BSCPCullingType CullingMode;  // +0x148
    float fLastAccumTime;                           // +0x14c
};

// src: PC_PDB_2019 0x141cd8890
void BSMultiBoundNode::OnVisible(NiCullingProcess& kCuller)
{
    if (m_kChildren.m_usESize == 0)
        return;

    BSCullingProcess& kBSCuller = static_cast<BSCullingProcess&>(kCuller);
    BSCullingProcess::BSCPCullingType eOldMode = kBSCuller.kCullMode;

    if (!GetAppCulled()
        && eOldMode != BSCullingProcess::BSCP_CULL_ALLPASS
        && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS
        && spMultiBound)
    {
        BSMultiBoundShape* pShape = spMultiBound->spShape;
        int eResult = pShape->kCullResult;
        if (eOldMode == BSCullingProcess::BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE)
        {
            eResult = pShape->WithinFrustum(kCuller.m_kPlanes) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                                : BSMultiBoundShape::BS_CULL_CULLED;
        }
        else
        {
            float fAccumTime = DAT_145c08f08->GetAccumTime();
            if (fAccumTime != fLastAccumTime)
            {
                fLastAccumTime = fAccumTime;
                eResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            }
        }

        switch (eResult)
        {
        case BSMultiBoundShape::BS_CULL_UNTESTED:
            {
                bool bVisible = spMultiBound->spShape->WithinFrustum(kCuller.m_kPlanes);
                spMultiBound->spShape->kCullResult = bVisible ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                              : BSMultiBoundShape::BS_CULL_CULLED;
                if (!bVisible)
                    return;
            }
            break;
        case BSMultiBoundShape::BS_CULL_VISIBLE:
            break;
        default:
            return;
        }
    }

    if (CullingMode == BSCullingProcess::BSCP_CULL_ALLPASS && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS)
        kBSCuller.kCullMode = BSCullingProcess::BSCP_CULL_ALLPASS;

    for (uint32_t i = 0; i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pkChild = m_kChildren.m_pBase[i];
        if (pkChild)
            pkChild->Cull(kCuller);
    }

    kBSCuller.kCullMode = eOldMode;
}
}   // namespace f4m_141cd8890
