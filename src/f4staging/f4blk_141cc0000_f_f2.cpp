// src/f4staging/f4blk_141cc0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ccf370
namespace f4m_141ccf370 {
class NiRTTI;
class NiNode;
class BSFadeNode;
class BSGeometry;
class NiCamera;

namespace CullingJob
{
struct SubGroup;
}

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (NiBound: center, radius)
class NiBound
{
public:
    float fCenter[3];   // 0x00
    float fRadius;      // 0x0c
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();
    virtual NiNode* IsNode();                // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();
    virtual BSFadeNode* IsFadeNode();        // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();
    virtual BSGeometry* IsGeometry();        // slot 8 (+0x40)

    char cPad008[0xa8];
    NiBound kWorldBound;           // 0xb0
    char cPad0c0[0x48];
    unsigned __int64 uiFlags;      // 0x108

    bool GetFlag14() const { return (uiFlags >> 14) & 1; }
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad110[0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};


class BSFadeNode : public NiNode
{
public:
    void OnVisible(const NiCamera& arCamera, bool abFlag);
    void OnVisibleFadeInOnly();
};

// Tests one bit of an object's flags.  src: reasoned
static inline bool IsFlagSet(unsigned __int64 auiFlags, unsigned int auiBit) { return (auiFlags >> auiBit) & 1; }

struct lambda_e672c220885e0534a75da60652580110;

class BSCullingGroup
{
    friend struct lambda_e672c220885e0534a75da60652580110;

    void AddP1(BSGeometry* apGeometry, const NiBound& arBound, bool abFlag1, bool abFlag2, bool abFlag3, CullingJob::SubGroup* apSubGroup);
    void AddP1FadeNode(BSFadeNode* apFadeNode, CullingJob::SubGroup* apSubGroup);

public:
    char cPad000[0x160];
    NiCamera* pCamera;      // 0x160
    bool bUnk168;           // 0x168
    bool bFullFade;         // 0x169 (reasoned name: chooses OnVisible over OnVisibleFadeInOnly)
};

// The closure of the culling lambda that walks a node's children (captures the culling group and the sub-group by reference).
struct lambda_e672c220885e0534a75da60652580110
{
    template <class T>
    BSContainer::ForEachResult operator()(T* apChild) const;

    BSCullingGroup* pThis;
    CullingJob::SubGroup*& rpSubGroup;
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x141ccf370
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_e672c220885e0534a75da60652580110>(
    const lambda_e672c220885e0534a75da60652580110& aFunctor) const;

template <class T>
inline BSContainer::ForEachResult lambda_e672c220885e0534a75da60652580110::operator()(T* apChild) const
{
    const unsigned __int64 uiFlags = apChild->uiFlags;
    if (!IsFlagSet(uiFlags, 11) && apChild->kWorldBound.fRadius == 0.0f)
        return BSContainer::kContinue;
    if (uiFlags & 1)
        return BSContainer::kContinue;

    if (apChild->IsGeometry())
    {
        pThis->AddP1(reinterpret_cast<BSGeometry*>(apChild), apChild->kWorldBound, false, false, false, rpSubGroup);
        return BSContainer::kContinue;
    }

    NiNode* pNode = apChild->IsNode();
    if (!pNode)
        return BSContainer::kContinue;

    if (pNode->GetFlag14())
    {
        BSFadeNode* pFadeNode = pNode->IsFadeNode();
        if (pFadeNode)
        {
            if (pThis->bFullFade)
                pFadeNode->OnVisible(*pThis->pCamera, false);
            else
                pFadeNode->OnVisibleFadeInOnly();
            pThis->AddP1FadeNode(pFadeNode, rpSubGroup);
            return BSContainer::kContinue;
        }
    }

    CullingJob::SubGroup* pSubGroup = rpSubGroup;
    lambda_e672c220885e0534a75da60652580110 kChildren = { pThis, pSubGroup };
    pNode->ForEachChild(kChildren);
    return BSContainer::kContinue;
}
}   // namespace f4m_141ccf370
