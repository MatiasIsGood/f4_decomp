// src/f4staging/f4blk_141bc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141bce090
namespace f4m_141bce090 {
class NiObject : public NiRefObject
{
};

class NiExtraData;
class NiTimeController;
class NiNode;
class NiSkinData;
class NiSkinPartition;
class NiTransform;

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

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
};

class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PC_PDB_2019 (anonymous namespace) FindFlattenedBoneReferenceFromWorldPointer
struct FindFlattenedBoneReferenceFromWorldPointer
{
    const NiTransform* pkWorldTrans;
    NiAVObject* pkSkipNode;
    BSFlattenedBoneRef* pkOutBoneRef;
};

// BSVisit::TraverseScenegraphAVObjects<(anonymous namespace)::FindFlattenedBoneReferenceFromWorldPointer>
int FUN_141bceb20(NiAVObject* apObject, FindFlattenedBoneReferenceFromWorldPointer& arVisitor);

class NiSkinInstance : public NiObject
{
public:
    bool GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const;

    NiPointer<NiSkinData> m_spSkinData;
    NiPointer<NiSkinPartition> m_spSkinPartition;
    NiAVObject* m_pkRootParent;
    NiAVObject** m_ppkBones;
    const NiTransform** m_ppkBoneWorldTransforms;
};

// src: PC_PDB_2019 0x141bce090
bool NiSkinInstance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bFound = false;
    NiAVObject* pkBone = m_ppkBones[auiBone];
    if (pkBone) {
        NiPointer<NiAVObject> spBone = pkBone;
        bFound = true;
        arOutBoneRef.spBaseObj = spBone;
        arOutBoneRef.iBone = -1;
    } else {
        const NiTransform* pkWorldTrans = m_ppkBoneWorldTransforms[auiBone];
        if (pkWorldTrans) {
            NiAVObject* pkPrev = 0;
            NiAVObject* pkCur = m_pkRootParent;
            while (pkCur && !bFound) {
                FindFlattenedBoneReferenceFromWorldPointer visitor = { pkWorldTrans, pkPrev, &arOutBoneRef };
                if (FUN_141bceb20(pkCur, visitor) == 1) {
                    bFound = true;
                } else {
                    pkPrev = pkCur;
                    pkCur = pkCur->m_pkParent;
                }
            }
        }
        if (!bFound) {
            arOutBoneRef.spBaseObj = 0;
            arOutBoneRef.iBone = -1;
        }
    }
    return bFound;
}
}   // namespace f4m_141bce090
