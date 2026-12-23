// src/f4staging/f4blk_141bb0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x141bb3440
namespace f4m_141bb3440 {
// src: RTTI
class NiObject : public NiRefObject {};
class NiTimeController;
class NiExtraDataContainer;
class NiTransform;
class NiNode;

// src: modding community, intrusive reference ownership (operator= reads the old pointer before the IncRef)
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& rkPtr) { return operator=(rkPtr.m_pObject); }
    T* m_pObject;
};

// src: modding community, scene object fields
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

// src: RTTI, scene graph parent at +0x28
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
};

// src: RTTI
class NiNode : public NiAVObject {};

// src: PC_PDB_2019 BSFlattenedBoneRef (spBaseObj +0x0, iBone +0x8); constructor reasoned
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(NiAVObject* apObj, int aiBone) : spBaseObj(apObj), iBone(aiBone) {}
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: modding community, typed view of the array allocator
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSSkin
{
    class BoneData;
    // src: PC_PDB_2019 BSSkin::Instance (BoneA +0x10, BoneTransA +0x28, spBoneData +0x40, pRootParent +0x48)
    class Instance : public NiObject
    {
    public:
        bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const;
    private:
        BSTArray<const NiAVObject*> BoneA;
        BSTArray<const NiTransform*> BoneTransA;
        NiPointer<BoneData> spBoneData;
        const NiAVObject* pRootParent;
    };
}

// src: reasoned name, the closure of the visit lambda (captures pfromChild, pworldTransform, arOutBoneRef, bfound by reference)
struct lambda_19fcde819fd88690d42e58b084057a4c
{
    const NiAVObject*& pfromChild;
    const NiTransform*& pworldTransform;
    BSFlattenedBoneRef& arOutBoneRef;
    bool& bfound;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_19fcde819fd88690d42e58b084057a4c>
void FUN_141bb4730(const NiAVObject* root, lambda_19fcde819fd88690d42e58b084057a4c& f);

// src: PC_PDB_2019 0x141bb3440
bool BSSkin::Instance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bfound = false;
    // Q14: the bone read once into a local (repeating BoneA[auiBone] reallocates the registers)
    const NiAVObject* pbone = BoneA[auiBone];
    if (pbone) {
        arOutBoneRef = BSFlattenedBoneRef(const_cast<NiAVObject*>(pbone), -1);
        return true;
    } else if (BoneTransA[auiBone]) {
        // Q14: tested first, then read into the captured local (declaring it before the test moves its store)
        const NiTransform* pworldTransform = BoneTransA[auiBone];
        const NiAVObject* pfromChild = 0;
        for (const NiAVObject* pparent = pRootParent; pparent; pparent = pparent->m_pkParent) {
            lambda_19fcde819fd88690d42e58b084057a4c visitor = {pfromChild, pworldTransform, arOutBoneRef, bfound};
            FUN_141bb4730(pparent, visitor);
            if (bfound)
                return bfound;
            pfromChild = pparent;
        }
    }
    arOutBoneRef = BSFlattenedBoneRef(0, -1);
    return bfound;
}
}   // namespace f4m_141bb3440
