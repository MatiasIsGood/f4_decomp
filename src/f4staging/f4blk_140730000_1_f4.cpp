// src/f4staging/f4blk_140730000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140731fc0
namespace f4m_140731fc0 {
// src: PC_PDB_2019 0x140731fc0

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint64_t DAT_145b5b6d8;

class NiUpdateData
{
public:
    NiUpdateData(float afTime = 0.0f) : fTime(afTime), pCamera(0), uiFlags(0), uiUpdateMode(0) {}

    float fTime;
    void* pCamera;
    uint64_t uiFlags;
    uint32_t uiUpdateMode;
};

class NiNode;

class NiObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);

    char pad10[0x28 - 0x10];
    NiNode* m_pParent;
    NiNode* GetParent() const { return m_pParent; }
    char pad30[0x108 - 0x30];
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void V59(); virtual void V60();
    virtual void DetachChild(NiAVObject* apChild);
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class BSGeometry : public NiAVObject
{
};

class BSTriShape : public BSGeometry
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTempEffect : public NiObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40();
    virtual void Attach();
    virtual void V42(); virtual void V43();
    virtual NiAVObject* Get3D();

    char pad10[0x30 - 0x10];
};

class BGSDecalNode : public NiNode
{
public:
    void AddDecal(BSTempEffect* apDecal);
};

class ProcessLists
{
public:
    void FUN_140f0d920(BSTempEffect* apEffect);
};

extern ProcessLists* DAT_1458cee98;

class SkinnedDecalCSData;

class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    virtual void Attach();

    SkinnedDecalCSData* pCSData;
    void* hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short* pOldIndex;
    NiPointer<NiNode> spParent;
    NiPointer<NiNode> spDecalParent;
    char pad68[0xbc - 0x68];
    int iNumVerts;
    unsigned int iBodyParts;
    float fDecalRotation;
    unsigned char SubTex;
    bool bDecalLoaded;
    bool bFading;
};

struct MemoryContextScope
{
    MemoryContextScope(int32_t aiContext) : iPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }
    int32_t iPrevious;
};

void BSTempEffectGeometryDecal::Attach()
{
    if (!spParent)
        return;

    MemoryContextScope context(0x21);

    if (spParent->GetRefCount() == 1 || !spParent->m_pParent || !iNumVerts
        || (spDecalParent && !spDecalParent->m_pParent))
    {
        if (spDecalParent && spDecalParent->GetRefCount() == 2 && spDecalParent->m_pParent)
        {
            spDecalParent->m_pParent->DetachChild(spDecalParent);
            BSFadeNode* pFade = BSFadeNode::FindParentFadeNode(spDecalParent->GetParent());
            NiPointer<BSFadeNode> spFadeNode(pFade);
            if (pFade)
                pFade->uiFlags &= ~0x40000000ull;
        }
        spDecalParent = 0;
        spGeometry = 0;
        spParent = 0;
    }
    else if (spDecalParent)
    {
        BGSDecalNode* pDecalNode = static_cast<BGSDecalNode*>(spDecalParent->m_pParent);
        NiAVObject* p3D = Get3D();
        spDecalParent->AttachChild(p3D, true);
        pDecalNode->AddDecal(this);
        NiUpdateData UpdateData;
        pDecalNode->Update(UpdateData);
        if (!bDecalLoaded)
            DAT_1458cee98->FUN_140f0d920(this);
        spParent = 0;
    }
    else
    {
        spParent->AttachChild(spDecalGeometry, true);
        NiUpdateData kData(DAT_145b5b6d8 * 0.001f);
        spDecalGeometry->Update(kData);
        spParent = 0;
    }
}
}   // namespace f4m_140731fc0
