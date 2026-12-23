// src/f4staging/f4blk_142850000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x14285b6b0
namespace f4m_14285b6b0 {
// src: PC_PDB_2019 (NiPointer<T>)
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
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(T* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

typedef void* NiTListIterator;

// src: PC_PDB_2019 (NiTListItem<T>)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;   // 0x0
    NiTListItem* m_pkPrev;   // 0x8
    T m_element;   // 0x10
};

// src: PC_PDB_2019 (BSPointerAllocator::Allocate, 0x141bb7450); the count leads the object
class BSPointerAllocator
{
public:
    void* Allocate();

    unsigned int m_uiCount;   // 0x0
    unsigned int pad_0004;
    void* pFreeList;   // 0x8 (name inferred)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

// src: PC_PDB_2019 (NiTListBase<TheAllocator, T>)
template <class TheAllocator, class T>
class NiTListBase
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListIterator& arPos) const
    {
        const T& element = static_cast<NiTListItem<T>*>(arPos)->m_element;
        arPos = static_cast<NiTListItem<T>*>(arPos)->m_pkNext;
        return element;
    }
    void MoveToBefore(NiTListIterator kPos, NiTListIterator kBefore);
    NiTListIterator AddHead(const T& element)
    {
        NiTListItem<T>* pkNode = static_cast<NiTListItem<T>*>(m_kAllocator.Allocate());
        pkNode->m_element = element;
        pkNode->m_pkPrev = 0;
        pkNode->m_pkNext = m_pkHead;
        if (m_pkHead)
            m_pkHead->m_pkPrev = pkNode;
        else
            m_pkTail = pkNode;
        m_kAllocator.m_uiCount++;
        m_pkHead = pkNode;
        return pkNode;
    }

    NiTListItem<T>* m_pkHead;   // 0x0
    NiTListItem<T>* m_pkTail;   // 0x8
    TheAllocator m_kAllocator;   // 0x10
};

// src: PC_PDB_2019 (FadeNodeListT<NiPointer<BSFadeNode> >)
template <class T>
class FadeNodeListT : public NiTListBase<NiTPointerAllocator<unsigned __int64>, T>
{
};

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x0
    float m_fRadius;   // 0xc
};

class BSLight;

// src: PC_PDB_2019 (BSShaderPropertyLightData::AttachLight, 0x1428b9960)
class BSShaderPropertyLightData
{
public:
    void AttachLight(BSLight* apLight, NiBound* apBound);

    unsigned char pad_0000[0x28];
};

// The scene node base (0x140 bytes); only its world bound is used here (name inferred).
class NiNode : public NiRefObject
{
public:
    unsigned char pad_0010[0xa0];
    NiBound kWorldBound;   // 0xb0
    unsigned char pad_00c0[0x80];
};

// src: PC_PDB_2019 (BSFadeNode layout; only the light data is used here)
class BSFadeNode : public NiNode
{
public:
    BSShaderPropertyLightData kLightData;   // 0x140
};

// src: PC_PDB_2019 (BSLight layout; only the members used here)
class BSLight : public NiRefObject
{
public:
    void AddFadeNode(BSFadeNode* apFadeNode);

    unsigned char pad_0010[0xb0];
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;   // 0xc0
    BSSpinLock FadeNodeListLock;   // 0xe0
    void* kGeomListFence;   // 0xe8
};

// src: PC_PDB_2019 0x14285b6b0
void BSLight::AddFadeNode(BSFadeNode* apFadeNode)
{
    BSShaderPropertyLightData* pLightData = &apFadeNode->kLightData;
    if (pLightData)
    {
        BSAutoLock<BSSpinLock> kLock(FadeNodeListLock);
        NiTListIterator kPos = kGeomListFence ? kGeomListFence : lFadeNodeList.GetHeadPos();
        while (kPos)
        {
            NiTListIterator kCurrent = kPos;
            if (lFadeNodeList.GetNext(kPos) == apFadeNode)
            {
                if (kGeomListFence)
                    lFadeNodeList.MoveToBefore(kCurrent, kGeomListFence);
                pLightData->AttachLight(this, &apFadeNode->kWorldBound);
                return;
            }
        }
        pLightData->AttachLight(this, &apFadeNode->kWorldBound);
        lFadeNodeList.AddHead(apFadeNode);
    }
}
}   // namespace f4m_14285b6b0

// @f4 0x14285b9c0
namespace f4m_14285b9c0 {
class NiRefObject {
public:
    virtual ~NiRefObject();

    uint32_t GetRefCount() const { return uiRefCount; }

    uint32_t uiRefCount;  // +0x08
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSLight;

class BSShaderPropertyLightData {
public:
    void RemoveLight(BSLight* apLight);
};

class BSFadeNode : public NiRefObject {
public:
    BSShaderPropertyLightData* GetLightData() { return &kLightData; }

    uint8_t auiData10[0x130];
    BSShaderPropertyLightData kLightData;  // +0x140
};

extern void (*DAT_146721a68)(BSFadeNode* apFadeNode);  // called for a fade node the light held the last reference to

template <class T>
class NiTPointerAllocator {};

template <class T>
struct NiTListItem {
    NiTListItem* pNext;
    NiTListItem* pPrev;
    T kElement;
};

typedef void* NiTListIterator;

template <class Allocator, class T>
class NiTPointerListBase {
public:
    NiTListIterator GetHeadPos() const { return pHead; }
    const T& GetNext(NiTListIterator& arPos) const
    {
        const T& rElement = static_cast<NiTListItem<T>*>(arPos)->kElement;
        arPos = static_cast<NiTListItem<T>*>(arPos)->pNext;
        return rElement;
    }

    void RemoveAll();

    NiTListItem<T>* pHead;
    NiTListItem<T>* pTail;
    uint64_t uiData10;
    uint64_t uiData18;
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T> {};

class BSLight : public NiRefObject {
public:
    void RemoveAllObjects();

    uint8_t auiData10[0xa8];
    NiPointer<NiRefObject> spLight;  // +0xB8
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;  // +0xC0
    BSSpinLock FadeNodeListLock;  // +0xE0
};

// src: PC_PDB_2019 0x14285b9c0
void BSLight::RemoveAllObjects()
{
    BSAutoLock<BSSpinLock> kAutoLock(FadeNodeListLock);
    NiTListIterator kPos = lFadeNodeList.GetHeadPos();
    while (kPos) {
        BSFadeNode* pFadeNode = lFadeNodeList.GetNext(kPos);
        if (pFadeNode) {
            BSShaderPropertyLightData* pLightData = pFadeNode->GetLightData();
            if (pLightData)
                pLightData->RemoveLight(this);
            if (pFadeNode->GetRefCount() == 1 && DAT_146721a68)
                DAT_146721a68(pFadeNode);
        }
    }
    lFadeNodeList.RemoveAll();
}
}   // namespace f4m_14285b9c0
