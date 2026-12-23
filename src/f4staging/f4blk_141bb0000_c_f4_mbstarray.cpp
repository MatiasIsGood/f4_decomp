// src/f4staging/f4blk_141bb0000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141bbc820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141bbc820 {
#define BSTARRAY_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// src: Gamebryo 2.6 source (NiObjectGroup.h)
class NiObjectGroup
{
public:
    unsigned int GetSize() const { return m_uiSize; }
    void SetSize(unsigned int uiSize) { m_uiSize = uiSize; }

    unsigned int m_uiSize;
};

// src: PC_PDB_2019 (NiObject virtual functions in vftable order)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI();
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize();
    virtual NiObjectGroup* GetGroup();
    virtual void SetGroup(NiObjectGroup* pkGroup);
};

// src: Gamebryo 2.6 source (NiSmartPointer.h)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: Gamebryo 2.6 source (NiTLargeArray.h)
template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    unsigned int GetSize() const { return m_uiSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator layout: 31-bit size with a local-buffer flag, then the buffer)
template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return local ? static_cast<void*>(&heap) : heap; }
    const void* QBuffer() const { return local ? static_cast<const void*>(&heap) : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union
    {
        void* heap;
        char buffer[BUFFER_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() { return static_cast<T*>(this->QBuffer()); }
    const T* GetData() const { return static_cast<const T*>(this->QBuffer()); }
    void clear()
    {
        if (GetData())
            static_cast<BSTArrayBase*>(this)->size = 0;   // Q14: stored through the base pointer; a plain size = 0 lets the compiler reuse the earlier allocator-word load
    }
    void SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, newCapacity, sizeof(T));
    }
    void push_back(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        new (&GetData()[index]) T(item);
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&GetData()[index]) T(item);
        return index;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

class NiStream
{
public:
    virtual ~NiStream();
    unsigned int GetIDFromGroup(NiObjectGroup* pkGroup) const
    {
        for (unsigned int i = 0; i < m_kGroups.size; i++)
        {
            if (pkGroup == m_kGroups.GetData()[i])
                return i;
        }
        return 0;
    }
    void UpdateObjectGroups();

    unsigned char m_BSStreamHeader[0x1c8];                    // 0x008
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;               // 0x1d0
    unsigned char pad_0200[0x118];                            // 0x200
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;     // 0x318
};

// src: PC_PDB_2019 0x141bbc820
// src: Gamebryo 2.6 source (NiStream::UpdateObjectGroups)
void NiStream::UpdateObjectGroups()
{
    // make array of object groups, and sum buffer size requirements for
    // each object in the group; the first entry is the null group
    m_kGroups.clear();
    m_kGroups.SetAllocSize(1);
    m_kGroups.push_back(0);
    unsigned int i;
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kObjects.GetAt(i);
        if (pkObject == NULL)
            continue;

        NiObjectGroup* pkGroup = pkObject->GetGroup();
        if (pkGroup && !GetIDFromGroup(pkGroup))
        {
            m_kGroups.Add(pkGroup);
            pkGroup->SetSize(0);
        }
    }

    // sum up allocation requirements for each object belonging to a group
    for (i = 0; i < m_kObjects.GetSize(); i++)
    {
        NiObject* pkObject = m_kObjects.GetAt(i);
        if (pkObject == NULL)
            continue;

        NiObjectGroup* pkGroup = pkObject->GetGroup();
        if (pkGroup)
        {
            pkGroup->SetSize(pkObject->GetBlockAllocationSize() +
                pkGroup->GetSize());
        }
    }
}
}   // namespace f4m_141bbc820
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
