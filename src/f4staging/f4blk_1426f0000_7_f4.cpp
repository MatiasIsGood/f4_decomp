// src/f4staging/f4blk_1426f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1426f7b60
namespace f4m_1426f7b60 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BSFixedString
{
public:
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

extern BSFixedString DAT_14671e610;   // sUngroupedPropertyGroupNameC

// A private BSTArray: the shared header has the base types only.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    template <class U, class OtherAllocator>
    bool AppendTo(BSTArray<U, OtherAllocator>& arDest) const;

    Allocator kAllocator;
};

// Intrusive reference policy: the object holds its own count.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(&apObject->iRefCount);
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::GetSingleton().Deallocate(apObject, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {

class PropertyGroupInfo
{
public:
    ~PropertyGroupInfo();

    long iRefCount;
    unsigned int uiUnknown04;                    // meaning unknown
    BSFixedString sUnknown08;                    // meaning unknown
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

struct PropertyGroupData
{
    unsigned long long uiUnknown00;              // meaning unknown
    BSFixedString sObjectName;
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

typedef BSTSmartPointer<PropertyGroupInfo> PropertyGroupInfoPtr;

class ObjectTypeInfo
{
private:
    static void FindOrCreatePropertyGroupForMerge(BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>& akGroups,
                                                  const BSFixedString& asObjectName,
                                                  const BSFixedString& asGroupName,
                                                  PropertyGroupInfoPtr& arResult);

public:
    // src: PC_PDB_2019 0x1426f7b60
    // The PDB names this a lambda in BSScriptObjectTypeInfo.cpp; written here as a named functor with its captures.
    struct MergePropertyGroupLambda
    {
        BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>* pGroups;
        PropertyGroupInfoPtr* pExistingGroup;
        int iMode;

        int operator()(PropertyGroupData* const& akNewData) const;
    };
};


int ObjectTypeInfo::MergePropertyGroupLambda::operator()(PropertyGroupData* const& akNewData) const
{
    if (akNewData)
    {
        PropertyGroupInfoPtr spFound;
        FindOrCreatePropertyGroupForMerge(*pGroups, akNewData->sObjectName, akNewData->sGroupName, spFound);
        akNewData->kPropertyNames.AppendTo(spFound.pPtr->kPropertyNames);

        if (iMode == 0)
        {
            if (akNewData->sGroupName.QLength())
                spFound.pPtr->sGroupName = akNewData->sGroupName;
            spFound.pPtr->uiFlags = akNewData->uiFlags;
        }

        if (akNewData->sObjectName.pData == DAT_14671e610.pData)
            *pExistingGroup = spFound;
    }
    return true;
}

}
}   // namespace f4m_1426f7b60
