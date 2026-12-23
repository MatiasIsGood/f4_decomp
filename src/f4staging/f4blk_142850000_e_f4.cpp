// src/f4staging/f4blk_142850000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x14285e770
namespace f4m_14285e770 {
class NiNode;
class BSFadeNode;
class NiSwitchNode;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name
    long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
};

template<class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        return *this = other.m_pObject;
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; }; // matrix rows
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 center; float radius; };
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A { float m[4][4]; }; // projection matrix
}

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
};

template<class T, class Owner>
struct NiTFlags
{
    T flags;
    bool GetBit(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSFadeNode : public NiNode {};

class BSPointerAllocator
{
public:
    void* Allocate();
};

template<class T>
class NiTPointerAllocator : public BSPointerAllocator
{
public:
    unsigned int count;
};

template<class T>
struct NiTListItem
{
    NiTListItem* next;
    NiTListItem* previous;
    T element;
};

template<class Allocator, class T>
class NiTListBase
{
protected:
    typedef NiTListItem<T> Item;
    Item* head;
    Item* tail;
    Allocator allocator;
};

template<class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T>
{
public:
    void AddTail(const T& element)
    {
        Item* item = static_cast<Item*>(allocator.Allocate());
        item->element = element;
        item->next = 0;
        item->previous = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        tail = item;
        ++allocator.count;
    }
};

template<class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T>
{
    NiTListItem<T>* initialItem; // inferred from the constructor
};

class BSLight : public NiRefObject
{
    float fLODDimmer, fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    float fCenterAndHalfExtents[6]; // center and half extents
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
protected:
    void UpdateGeometryForShadowLight_Recurse(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x14285e770
void BSLight::UpdateGeometryForShadowLight_Recurse(NiAVObject* apObject)
{
    if (apObject->m_uFlags.GetBit(14) && apObject->IsFadeNode()) {
        BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
        lFadeNodeList.AddTail(static_cast<BSFadeNode*>(apObject));
    } else if (apObject->IsNode()) {
        NiNode* node = static_cast<NiNode*>(apObject);
        unsigned int count = node->m_kChildren.m_usSize;
        for (unsigned int i = 0; i < count; ++i) {
            NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
            if (child)
                UpdateGeometryForShadowLight_Recurse(child);
        }
    }
}
}   // namespace f4m_14285e770
