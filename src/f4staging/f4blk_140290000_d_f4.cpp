// src/f4staging/f4blk_140290000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x14029df10
namespace f4m_14029df10 {
// Private stand-ins for the Gamebryo types this functor touches (Q5: the shared headers do not define them).

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString
{
public:
    BSFixedString(const char* apText) throw();

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
    bool operator!=(const BSFixedString& arOther) const
    {
        return pData != arOther.pData;
    }

    const void* pData;
};

// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    }

    // src: CommonLibF4 NiRefObject.h
    void DecRefCount()
    {
        uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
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

    T* m_pObject;
};

class NiTransform;

class NiAVObject : public NiRefObject
{
public:
    BSFixedString kName;    // 0x10
};

class BSFlattenedBoneRef;

// src: PC_PDB_2019 B 0x142e14e38
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        unsigned char ucUnknown00[0x90];
        BSFixedString kName;    // 0x90
        unsigned char ucUnknown98[8];
    };

    // src: PC_PDB_2019 0x141ba13a0: the transform is passed as a const pointer by value.
    static bool GetBoneByTransform(const NiAVObject* apObject, const NiTransform* const apTrans, BSFlattenedBoneRef& arRef);

    unsigned char ucUnknown18[0x148 - 0x18];
    FlattenedBone* pBoneA;    // 0x148
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern "C" void DAT_142b57d10();

// src: PC_PDB_2019 0x143848bf0: a bone found in a flattened tree, or nothing with the -1 index.
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(NiAVObject* apObject, int aiBone) : spBaseObj(apObject), iBone(aiBone)
    {
    }

    // src: PC_PDB_2019 0x1402a1640: the indexed bone's name when there is one, else the base object's name, else the
    // process-wide empty string, which is constructed on the first call.
    const BSFixedString& GetName() const
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
        if (!spBaseObj.m_pObject)
            return DAT_1458d4170;
        if (iBone >= 0)
            return ((BSFlattenedBoneTree*)spBaseObj.m_pObject)->pBoneA[iBone].kName;
        return spBaseObj.m_pObject->kName;
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// The visitor a BSTArray<NiTransform const*, BSTArrayHeapAllocator>::ForEach runs over a dismemberment's transforms
// (src: PC_PDB_2019 0x14029e760): it looks the bone that owns the transform up, and stops at the first one named like
// the captured name, counting the transforms of every other bone.
struct BSBoneByTransformFinder
{
    const NiAVObject** ppObject;
    const BSFixedString* pName;
    int* piNotFound;

    BSContainer::ForEachResult operator()(const NiTransform* const& arTrans) const;
};

// src: PC_PDB_2019 0x14029df10
BSContainer::ForEachResult BSBoneByTransformFinder::operator()(const NiTransform* const& arTrans) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    BSFlattenedBoneRef kRef(0, -1);
    BSFlattenedBoneTree::GetBoneByTransform(*ppObject, arTrans, kRef);
    if (!kRef.spBaseObj.m_pObject || kRef.GetName() != *pName)
    {
        eResult = BSContainer::kContinue;
        ++*piNotFound;
    }
    return eResult;
}
}   // namespace f4m_14029df10
