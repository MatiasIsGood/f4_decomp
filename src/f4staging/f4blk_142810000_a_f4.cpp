// src/f4staging/f4blk_142810000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14281ade0
namespace f4m_14281ade0 {
class NiCamera;
class NiNode;
class NiBound;
class BSCuller;
class BSShaderAccumulator;
namespace CullingJob { struct SubGroup; }

struct NiRTTI;
extern NiRTTI DAT_1467362d0;
extern NiRTTI DAT_146723040;

class NiPlane {
public:
    NiPlane();
    NiPlane& operator=(const NiPlane& k) { m_kNormal[0]=k.m_kNormal[0]; m_kNormal[1]=k.m_kNormal[1]; m_kNormal[2]=k.m_kNormal[2]; m_fConstant=k.m_fConstant; return *this; }
    float m_kNormal[3];
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlanes(0x3f) {}
    void Set(const NiCamera& kCam);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlanes;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* IsNode();
    uint8_t pad08[0xa8];
    uint8_t m_kWorldBound[0x58];
    uint64_t m_uFlags;
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    const NiBound& GetWorldBound() const { return *(const NiBound*)m_kWorldBound; }
};

class NiNode : public NiAVObject {
public:
    uint8_t pad110[0x18];
    NiAVObject** m_pChildren;
    uint16_t m_usMax;
    uint16_t m_usSize;
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pChildren[i]; }
};

class NiAccumulator {
public:
    virtual void v00();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
    uint32_t m_uiRefCount;
};

class BSShaderAccumulator : public NiAccumulator {
public:
    const NiCamera* m_pkCamera;
    uint8_t pad18[0x548];
    int eRenderMode;
};

class NiCullingProcess {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void Process(NiCamera* apCamera, NiAVObject* apScene, void* apVisibleSet);
    void SetCustomCullPlanes(const NiFrustumPlanes& akPlanes);
    uint8_t pad08[0xa4];
    NiFrustumPlanes m_kCustomCullPlanes;
    uint8_t pad114[0xb];
    bool m_bCustomCullPlanes;
};

class BSCullingProcess : public NiCullingProcess {
public:
    uint8_t pad120[0x70];
    NiAccumulator* spAccumulator;
};

template <class T, class A, unsigned int N>
class BSTObjectArena {
public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pLast(0), pFree(0), pBegin(0), pCur(0), uiCount(0) {}
    ~BSTObjectArena();
    void* pHead;
    void** ppTail;
    void* pLast;
    void* pFree;
    void* pBegin;
    void* pCur;
    uint32_t uiCount;
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc;
    BSCullingGroup(bool abFadeNodeOnVisible)
        : p0(0), p1(0), p2(0), p3(0), p4(0), b0(false), b2(false) { bFadeNodeOnVisible = abFadeNodeOnVisible; }
    ~BSCullingGroup() { Cleanup(true, true); }
    void StartAdding(const NiCamera* apCamera);
    void SetClipPlanes(const NiFrustumPlanes& akPlanes);
    void Add(NiAVObject* apObj, const NiBound& akBound, unsigned int auiFlags);
    void Process(bool abFirst);
    void AccumulatePasses(BSShaderAccumulator* apAccumulator) const;
    void Cleanup(bool a, bool b);

    uint8_t pad00[0x60];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kSubGroups;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers0;
    void* p0;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers1;
    void* p1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers2;
    void* p2;
    void* p3;
    void* p4;
    bool b0;
    bool bFadeNodeOnVisible;
    bool b2;
};

class BSShaderUtil {
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible);
};

// src: PC_PDB_2019 0x14281ade0
void BSShaderUtil::AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& aCuller, bool abFadeNodeOnVisible)
{
    if (apCamera && apScene) {
        BSCullingProcess* pCuller = &aCuller;
        if (pCuller && pCuller->GetRTTI() == &DAT_1467362d0) {
            aCuller.Process(apCamera, apScene, 0);
        } else {
        BSCullingGroup kculler(abFadeNodeOnVisible);
        kculler.StartAdding(apCamera);
        NiAccumulator* pAcc = aCuller.spAccumulator;
        BSShaderAccumulator* pShaderAcc = 0;
        if (pAcc && pAcc->GetRTTI() == &DAT_146723040)
            pShaderAcc = (BSShaderAccumulator*)pAcc;
        if (pShaderAcc && pShaderAcc->eRenderMode == 0xe) {
            NiFrustumPlanes ktempplanes;
            ktempplanes.Set(*apCamera);
            ktempplanes.m_akCullingPlanes[0] = ktempplanes.m_akCullingPlanes[1];
            aCuller.SetCustomCullPlanes(ktempplanes);
            aCuller.m_bCustomCullPlanes = true;
            kculler.SetClipPlanes(ktempplanes);
        }
        if (aCuller.m_bCustomCullPlanes)
            kculler.SetClipPlanes(aCuller.m_kCustomCullPlanes);
        NiNode* pNode = apScene->IsNode();
        if (pNode) {
            for (unsigned int i = 0; i < pNode->GetArrayCount(); i++) {
                NiAVObject* pChild = pNode->GetAt(i);
                if (pChild && !pChild->GetAppCulled())
                    kculler.Add(pChild, pChild->GetWorldBound(), 0);
            }
        } else {
            kculler.Add(apScene, apScene->GetWorldBound(), 0);
        }
        kculler.Process(false);
        if (pShaderAcc) {
            pShaderAcc->m_pkCamera = apCamera;
            kculler.AccumulatePasses(pShaderAcc);
        }
        kculler.Cleanup(true, true);
        }
    }
}
}   // namespace f4m_14281ade0
