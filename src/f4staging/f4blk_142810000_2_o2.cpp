// src/f4staging/f4blk_142810000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1428126c0
namespace f4m_1428126c0 {
// src: PC_PDB_2019 0x1428126c0

class NiCamera;
class BSMultiBoundRoom;
class BSPortalSharedNode;
class BSCompoundFrustum;
class BSPortalGraphEntry;
class BSCullingProcess;
class BSPortal;

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct ThreadGuard {
    int32_t oldValue;
    ThreadGuard() : oldValue(DAT_146a8c9c0) { DAT_146a8c9c0 = 30; }
    ~ThreadGuard() { DAT_146a8c9c0 = oldValue; }
};

extern "C" {
BSCompoundFrustum* FUN_141cbc2b0(void* apObject, const void* apKey);
void FUN_141cbc1f0(void* apObject, void* apKey, BSCompoundFrustum* apFrustum);
BSCompoundFrustum* FUN_141cf0930();
void FUN_141cf12c0(BSCompoundFrustum* apFrustum, const NiCamera* apCamera);
void FUN_141cf1390(BSCompoundFrustum* apFrustum);
void FUN_141cf1ee0(BSCompoundFrustum* apFrustum, const BSCompoundFrustum* apOther);
void FUN_141cf13f0(BSCompoundFrustum* apFrustum);
void FUN_141cf2810(BSCompoundFrustum* apFrustum);
void FUN_141cf28f0(BSCompoundFrustum* apFrustum);
}

class BSCompoundFrustum {
public:
    char base[0xc4];
    int32_t iFreeOp;
    char tail[0x8];
};

class BSPortalGraphEntry {
public:
    char base[0x68];
    BSCompoundFrustum defaultFrustum;
    bool bDefaultFlag;
    char tail[0x7];
};

class BSCullingProcess {
public:
    char base[0x18];
    NiCamera* pkCamera;
    char gap[0x130];
    BSPortalGraphEntry* pPortalGraphEntry;
};

class BSPortal {
public:
    char base[0x130];
    BSMultiBoundRoom* pMultiBoundRoom[2];
    BSPortalSharedNode* spSharedGeometry;
};

class ShadowSceneNode {
public:
    BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);
};

BSCompoundFrustum* ShadowSceneNode::BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal)
{
    ThreadGuard guard;

    BSPortalGraphEntry* entry = apCullingProcess->pPortalGraphEntry;
    NiCamera* camera = apCullingProcess->pkCamera;

    BSCompoundFrustum* shared = FUN_141cbc2b0(entry, apPortal->spSharedGeometry);
    if (shared) {
        FUN_141cf12c0(shared, apCullingProcess->pkCamera);
    } else {
        shared = FUN_141cf0930();
        FUN_141cf12c0(shared, apCullingProcess->pkCamera);
        FUN_141cbc1f0(entry, apPortal->spSharedGeometry, shared);
    }

    BSMultiBoundRoom* room0 = apPortal->pMultiBoundRoom[0];
    BSMultiBoundRoom* room1 = apPortal->pMultiBoundRoom[1];
    BSCompoundFrustum* frustum0 = room0 ? FUN_141cbc2b0(entry, room0) : &entry->defaultFrustum;
    BSCompoundFrustum* frustum1 = room1 ? FUN_141cbc2b0(entry, room1) : &entry->defaultFrustum;

    bool b0 = room0 ? (frustum0 != nullptr) : entry->bDefaultFlag;
    bool b1 = room1 ? (frustum1 != nullptr) : entry->bDefaultFlag;
    bool bValid0 = room0 ? (b0 && frustum0->iFreeOp != 0) : (entry->defaultFrustum.iFreeOp == 0);
    bool bValid1 = room1 ? (b1 && frustum1->iFreeOp != 0) : (entry->defaultFrustum.iFreeOp == 0);

    FUN_141cf12c0(shared, camera);

    if ((!b0 || frustum0->iFreeOp != 0) && (!b1 || frustum1->iFreeOp != 0)) {
        if (bValid0) {
            if (!bValid1) {
                FUN_141cf1ee0(shared, frustum0);
            } else {
                FUN_141cf1390(shared);
                FUN_141cf1ee0(shared, frustum0);
                FUN_141cf1ee0(shared, frustum1);
                FUN_141cf13f0(shared);
            }
        } else if (bValid1) {
            FUN_141cf1ee0(shared, frustum1);
        }
        FUN_141cf2810(shared);
        FUN_141cf28f0(shared);
    }

    return shared;
}
}   // namespace f4m_1428126c0

// @f4 0x142812a10
namespace f4m_142812a10 {
extern float DAT_146721ba8;
struct Inner_142812a10 {
    char pad00[0x18];
    void* value;  // 18
};
struct Object_142812a10 {
    char pad00[0x140];
    Inner_142812a10* inner;  // 140
    char pad148[4];
    float scale;             // 14C
};
void FUN_142812a50(void* context, void* value);

// Runs FUN_142812a50 on the inner object's value and resets the scale from the global at 0x146721ba8.
void FUN_142812a10(void* context, Object_142812a10* object)
{
    FUN_142812a50(context, object->inner->value);
    object->scale = DAT_146721ba8;
}
}   // namespace f4m_142812a10

// @f4 0x142812a50
namespace f4m_142812a50 {
// src: PC_PDB_2019 0x142812a50

class NiFrustum
{
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

class NiCullingProcess
{
public:
    char pad00[0x3c];
    NiFrustum m_kFrustum;              // 0x3c
    char pad58[0x9c - 0x58];
    unsigned int m_uiActivePlanes;     // 0x9c
};

class BSCullingProcess : public NiCullingProcess
{
public:
    char padA0[0x158 - 0xa0];
    int kCullMode;                     // 0x158
};

class BSOcclusionShape
{
public:
    char pad00[0x50];
    int iType;                         // 0x50
};

template <class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T> class NiTPointerList
{
public:
    void* vtable;
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;

    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& kPos) const
    {
        T& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }
};

class BSPortalGraph
{
public:
    char pad00[0x8];
    NiTPointerList<BSOcclusionShape*> kOccluders; // 0x8 (head at 0x10)
};

class BSMultiBoundShape
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31();
    virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
    virtual bool WithinFrustum(NiFrustum* pkFrustum);    // 0x160

    char pad08[0x10 - 0x8];
    int kCullResult;                   // 0x10

    bool VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder);
};

class ShadowSceneNode
{
public:
    char pad00[0x238];
    BSPortalGraph* pBSPortalGraph;     // 0x238

    void UpdateMultiboundVisibility(BSMultiBoundShape* apMultiboundShape, NiPoint3 const& akViewPoint, BSCullingProcess& akCuller);
};

void ShadowSceneNode::UpdateMultiboundVisibility(BSMultiBoundShape* apMultiboundShape, NiPoint3 const& akViewPoint, BSCullingProcess& akCuller)
{
    int eResult = apMultiboundShape->kCullResult;
    bool bForceVisible = akCuller.kCullMode == 1 || akCuller.kCullMode == 3;
    if (bForceVisible)
    {
        eResult = 1;
    }
    else if (eResult == 0)
    {
        unsigned int uiActivePlanes = akCuller.m_uiActivePlanes;
        bool bVisible = apMultiboundShape->WithinFrustum(&akCuller.m_kFrustum);
        eResult = bVisible ? 1 : 2;
        if (bVisible && pBSPortalGraph)
        {
            eResult = 1;
            NiTListItem<BSOcclusionShape*>* kPos = pBSPortalGraph->kOccluders.GetHeadPos();
            while (kPos)
            {
                BSOcclusionShape* pOccluder = pBSPortalGraph->kOccluders.GetNext(kPos);
                if (pOccluder && pOccluder->iType == 1
                    && !apMultiboundShape->VisibleAgainstActiveOccluders(akViewPoint, akCuller, pOccluder))
                {
                    eResult = 2;
                    break;
                }
            }
        }
        akCuller.m_uiActivePlanes = uiActivePlanes;
    }
    apMultiboundShape->kCullResult = eResult;
}
}   // namespace f4m_142812a50
