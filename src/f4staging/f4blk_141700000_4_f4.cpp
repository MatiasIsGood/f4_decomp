// src/f4staging/f4blk_141700000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141704610
namespace f4m_141704610 {
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (!count)
            DeleteThis();
        return count;
    }
    long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        T* incoming = other.m_pObject;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSFlattenedBoneRef;

// An NiNode in the game; only what this function needs.
class BSFlattenedBoneTree : public NiAVObject
{
public:
    static bool GetBoneByName(NiAVObject*, const BSFixedString&, BSFlattenedBoneRef&);
};

// Field names inferred: the getters read the tree at +00 and use a negative index for the tree itself.
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}
    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141704610
void CreateBoneMapping(const BSFixedString& arProjectName, const hkaSkeleton& arHavokSkeleton,
    NiAVObject& arGamebryoSkeleton, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arBoneMappingA)
{
    unsigned int count = arHavokSkeleton.m_bones.getSize();
    arBoneMappingA.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        BSFlattenedBoneRef boneRef;
        BSFlattenedBoneTree::GetBoneByName(&arGamebryoSkeleton, BSFixedString(arHavokSkeleton.m_bones[i].m_name.cString()), boneRef);
        arBoneMappingA[i] = boneRef;
    }
}
}
}   // namespace f4m_141704610
