// src/f4staging/f4blk_141ba0000_0_f4_mnirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141ba08c0
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_141ba08c0 {
#define NIREFOBJECT_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiObject;
class NiCloningProcess;

// src: PDB 1.10.155 (namespace, the function)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiValue, unsigned int auiSize);
}

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, the constructors, the destructor, the member at 0x0)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template: the member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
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
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

class NiTimeController;

// src: PDB 1.10.155 (class, the destructor, the virtual slot at 0x10, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    void* pExtra;
};

// src: PDB 1.10.155 (class, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0x120 - 0x28];
};

// src: PDB 1.10.155 (class, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];

    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloning);
};

// src: PDB 1.10.155 (class, members at their offsets, the constructor, the size, 0x40)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    unsigned char unknown000[0x3c];
    float m_fScale;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct CloneMapEntry
{
    NiObject* pKey;
    NiObject* pValue;
    CloneMapEntry* pNext;
};

// src: PDB 1.10.155 (class, members at their offsets, the method)
class CloneMapType
{
public:
    bool GetAt(NiObject* aKey, NiObject*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        CloneMapEntry* pFound = 0;
        if (pTable)
        {
            CloneMapEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        CloneMapEntry* pEntry = pFound;        if (!pEntry)
            return false;
        arValue = pEntry->pValue;
        return true;
    }
    unsigned char unknown000[0xc];
    unsigned int uiSize;
    unsigned char unknown010[8];
    CloneMapEntry* pTerminator;
    unsigned char unknown020[8];
    CloneMapEntry* pTable;
};

// src: PDB 1.10.155 (class, the member at 0x0, the size, 0x78)
class NiCloningProcess
{
public:
    CloneMapType m_kCloneMap;
    unsigned char unknown030[0x78 - 0x30];
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
};

template <class TTraits>
class BSTHashMapBase
{
public:
    template <class TOtherTraits>
    void CopyTo(BSTHashMapBase<TOtherTraits>& arOther) const;

    unsigned char unknown000[0x30];
};

template <class TKey, class TValue, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable> >
{
};

// src: PDB 1.10.155 (class, members at their offsets, the methods, the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155 (struct, members at their offsets, the assignment, the size, 0xa0)
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0xa0 - 0x99];

        FlattenedBone& operator=(const FlattenedBone& arBone);
    };

    void CopyMembers(BSFlattenedBoneTree* apDest, NiCloningProcess& arCloning);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int> > BoneMap;
};

// src: PC_PDB_2019 0x141ba08c0
void BSFlattenedBoneTree::CopyMembers(BSFlattenedBoneTree* apDest, NiCloningProcess& arCloning)
{
    if (!apDest)
        return;

    NiNode::CopyMembers(apDest, arCloning);
    apDest->iBoneCount = iBoneCount;
    const unsigned __int64 uiSize = apDest->iBoneCount * sizeof(FlattenedBone);
    struct { FlattenedBone* p; } w;
    w.p = static_cast<FlattenedBone*>(MemoryManager::Instance().Allocate(uiSize, 0x10, true));
    struct { FlattenedBone* p; } c;
    c.p = w.p;
    struct { int n; } nn;
    nn.n = apDest->iBoneCount;
    do {
        c.p = new (c.p) FlattenedBone();
        ++c.p;
    } while (--nn.n);
    apDest->pBoneA = w.p;

    BoneMap.CopyTo(apDest->BoneMap);

    for (int i = 0; i < iBoneCount; ++i)
    {
        apDest->pBoneA[i] = pBoneA[i];
        if (apDest->pBoneA[i].spGBNode)
        {
            NiObject* pClonedObject = 0;
            arCloning.m_kCloneMap.GetAt((NiObject*)apDest->pBoneA[i].spGBNode.getPtr(), pClonedObject);
            apDest->pBoneA[i].spGBNode = (NiNode*)pClonedObject;
        }
    }
}
}   // namespace f4m_141ba08c0
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
