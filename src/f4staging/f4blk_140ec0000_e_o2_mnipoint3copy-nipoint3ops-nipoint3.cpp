// src/f4staging/f4blk_140ec0000_e_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140ece740
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ece740 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    kAbort = 0,
    kContinue = 1
};
}

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

class EquippedNodeObject : public NiRefObject
{
public:
    void* pName;
    void* pExtraData;
    void* pControllers;
    void* pParent;
    float mWorldMatrix[12];
    float mWorldTranslate[3];
    float fWorldScale;
    float mLocalMatrix[12];
    NiPoint3 kTranslate;
};

struct EquippedSubData
{
    void* pWeaponModel;
    void* pAttachParent;
    void* pAnimGraph;
    void* pExtraState;
    EquippedNodeObject* pNodeObject;
};

struct EquippedItemData
{
    void* pVtable;
    uint32_t uiRefCount;
    uint32_t uiFlags;
    void* pAmmo;
    void* pOwner;
    void* pSoundHandle;
    EquippedSubData* pSubData;
};

struct EquippedItem
{
    TESForm* pForm;
    void* pInstanceData;
    void* pEquipSlot;
    void* pStackData;
    EquippedItemData* pData;
};

struct ShiftDeltaHolder
{
    const NiPoint3* pDelta;
};

struct ShiftInner
{
    const ShiftDeltaHolder* pHolder;
};

struct ShiftOuter
{
    const ShiftInner* pInner;
};

struct EquippedItemShiftVisitor
{
    const uint8_t* pTargetFormType;
    const ShiftOuter* pShiftOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pForm->cFormType == *pTargetFormType)
        {
            EquippedSubData* pSub = arItem.pData->pSubData;
            if (pSub)
            {
                const ShiftDeltaHolder* pHolder = pShiftOuter->pInner->pHolder;
                NiPointer<EquippedNodeObject> spNode(pSub->pNodeObject);
                if (spNode)
                {
                    spNode->kTranslate = spNode->kTranslate - *pHolder->pDelta;
                }
            }
        }
        return BSContainer::kContinue;
    }
};

class EquippedArrayView : public BSTArray<EquippedItem, BSTArrayHeapAllocator>
{
public:
    class const_iterator
    {
    public:
        const EquippedItem* pCurrent;
        const_iterator(const EquippedItem* p = 0) : pCurrent(p) {}
        const EquippedItem& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& r) const { return pCurrent != r.pCurrent; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data));
    }
    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const EquippedItem*>(data) + size);
    }

    BSContainer::ForEachResult FUN_140ece740(const EquippedItemShiftVisitor& functor) const;
};

// src: PC_PDB_2019 0x140ece740
BSContainer::ForEachResult EquippedArrayView::FUN_140ece740(const EquippedItemShiftVisitor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& rItem : *this)
    {
        eResult = functor(rItem);
        if (eResult == BSContainer::kAbort)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ece740
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
