// src/f4staging/f4blk_142850000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x14285d8f0
namespace f4m_14285d8f0 {
class NiRTTI;
class BSFadeNode;

template <class T> class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs) {
        if (m_pObject != rhs.m_pObject) {
            if (rhs.m_pObject)
                rhs.m_pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = rhs.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

class BSPointerAllocator {
public:
    void Deallocate(void* p);
    unsigned int m_uiCount;
};

template <class T> class NiTPointerAllocator {};

template <class Allocator, class T> class NiTPointerListBase {
public:
    T Remove(const T& element) {
        for (NiTListItem<T>* pkItem = m_pkHead; pkItem; pkItem = pkItem->m_pkNext) {
            if (pkItem->m_element.m_pObject != element.m_pObject)
                continue;
            if (pkItem->m_pkPrev)
                pkItem->m_pkPrev->m_pkNext = pkItem->m_pkNext;
            else
                m_pkHead = pkItem->m_pkNext;
            if (pkItem->m_pkNext)
                pkItem->m_pkNext->m_pkPrev = pkItem->m_pkPrev;
            else
                m_pkTail = pkItem->m_pkPrev;
            T kResult(pkItem->m_element);
            pkItem->m_element = T();
            m_kAllocator.Deallocate(pkItem);
            return kResult;
        }
        return T();
    }
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
};

template <class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    NiTListItem<T>* pSpareNode;
};

class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiAVObject : public NiObject {
public:
    char pad10[0x108 - 0x10];
    unsigned __int64 m_uFlags;
    bool IsFadeNodeFlag() const { return ((m_uFlags >> 14) & 1) != 0; }
};

class NiNode : public NiAVObject {
public:
    char pad110[0x128 - 0x110];
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class BSLight;

class BSShaderPropertyLightData {
public:
    void RemoveLight(BSLight* apSSLight);
};

class BSFadeNode : public NiNode {
public:
    char pad138[0x140 - 0x138];
    BSShaderPropertyLightData kLightData;
};

class BSLight : public NiRefObject {
public:
    void ParseObjectRemove(NiNode* apNode);

    char pad10[0xc0 - 0x10];
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285d8f0
void BSLight::ParseObjectRemove(NiNode* apNode)
{
    if (!apNode)
        return;
    if (apNode->IsFadeNodeFlag()) {
        BSFadeNode* pFade = apNode->IsFadeNode();
        if (pFade) {
            BSShaderPropertyLightData* pLightData = &pFade->kLightData;
            if (pLightData)
                pLightData->RemoveLight(this);
            BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
            FadeNodeListT<NiPointer<BSFadeNode> >& rList = lFadeNodeList;
            rList.Remove(pFade);
            return;
        }
    }
    for (unsigned int i = 0; i < apNode->m_usSize;) {
        NiAVObject* pChild = apNode->m_pBase[i++];
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode)
                ParseObjectRemove(pNode);
        }
    }
}
}   // namespace f4m_14285d8f0
