// src/f4staging/f4blk_1401c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1401c51e0
namespace f4m_1401c51e0 {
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (NiTransform: rotate, translate, scale; 0x40 bytes)
class NiTransform
{
public:
    float afData[16];
};

// src: reasoned (NiTransform::IDENTITY)
extern const NiTransform DAT_145c08db0;

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;           // 0x10
    unsigned char unk18[0x58];
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kWorld;            // 0x70
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 BSFlattenedBoneTree::BoneData (0xa0 bytes)
struct BSFlattenedBoneData_1401c51e0
{
    unsigned char unk00[0x40];
    NiTransform kWorld;              // 0x40
    unsigned char unk80[0x8];
    NiAVObject* pNode;               // 0x88
    unsigned char unk90[0x10];
};

class BSFlattenedBoneRef;

class BSFlattenedBoneTree : public NiNode
{
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arBoneRef);

    unsigned char unkb0[0x98];
    BSFlattenedBoneData_1401c51e0* pBones;   // 0x148

    // src: reasoned (the transform twin of GetBoneWorldTranslate 0x140e0d6c0)
    const NiTransform& GetBoneWorldTransform(int aiBone) const
    {
        const BSFlattenedBoneData_1401c51e0& kBone = pBones[aiBone];
        return kBone.pNode ? kBone.pNode->m_kWorld : kBone.kWorld;
    }
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(0), iBone(-1) {}

    // compiles to its kept copy 0x1401750e0
    const NiTransform& GetWorldTransform() const
    {
        const NiTransform* pkWorld = &DAT_145c08db0;
        if (spBaseObj)
        {
            if (iBone >= 0)
                pkWorld = &static_cast<BSFlattenedBoneTree*>(spBaseObj.m_pObject)->GetBoneWorldTransform(iBone);
            else
                pkWorld = &spBaseObj->m_kWorld;
        }
        return *pkWorld;
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

namespace BSSkin
{
    // src: PC_PDB_2019 BSSkin::Instance (bones and their world transforms)
    class Instance : public NiObject
    {
    public:
        void SetBone(unsigned int auiIndex, NiAVObject* apBone)
        {
            kBonesA[auiIndex] = apBone;
            kWorldTransformsA[auiIndex] = apBone ? &apBone->m_kWorld : 0;
        }

        BSTArray<NiAVObject*> kBonesA;                     // 0x10
        BSTArray<const NiTransform*> kWorldTransformsA;    // 0x28
    };
}

namespace BSContainer
{
    // src: reasoned (the engine's ForEach result: an int-sized enum, kContinue = 1)
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The biped's bone-binding lambda (captures the root, the skin instance and the running index by reference).
struct lambda_85d514ab1754718b91a3565984871ead
{
    NiAVObject*& rpRoot;
    BSSkin::Instance*& rpSkin;
    unsigned int& ruiIndex;

    BSContainer::ForEachResult operator()(NiAVObject* const& apBone) const;
};

// src: PC_PDB_2019 0x1401c51e0
BSContainer::ForEachResult lambda_85d514ab1754718b91a3565984871ead::operator()(NiAVObject* const& apBone) const
{
    if (apBone)
    {
        BSFlattenedBoneRef foundBone;
        if (BSFlattenedBoneTree::GetBoneByName(rpRoot, apBone->m_kName, foundBone))
        {
            if (foundBone.iBone < 0)
                rpSkin->SetBone(ruiIndex, foundBone.spBaseObj);
            else
            {
                rpSkin->SetBone(ruiIndex, 0);
                rpSkin->kWorldTransformsA[ruiIndex] = &foundBone.GetWorldTransform();
            }
        }
        else
            rpSkin->SetBone(ruiIndex, rpRoot);
    }
    ++ruiIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_1401c51e0
