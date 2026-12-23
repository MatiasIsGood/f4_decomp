// src/f4staging/f4blk_140420000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140421760
namespace f4m_140421760 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

class TESForm {};
class TESBoundObject : public TESForm {};
class TBO_InstanceData;
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm*, const TBO_InstanceData*);
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template<class F> BSContainer::ForEachResult ForEachStack(F& arFunctor) const;
};

class TESObjectREFR {
public:
    typedef float (*AdjustItemWeightFn)(TESObjectREFR*, TESBoundObject&,
        const BGSInventoryItem::Stack&, float, bool*);
    enum { AdjustItemWeightSlot = 121 };
    const AdjustItemWeightFn* vtable;
};

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem&);
        virtual float CalcItemWeight(const BGSInventoryItem&) = 0;
        float fWeight;
    };
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
public:
    float CalcItemWeight(const BGSInventoryItem&);
    BSContainer::ForEachResult operator()(const BGSInventoryItem&);
    TESObjectREFR& rRef;
    TESBoundObject* pCurrObj;
    float fItemWeight;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
        float stackWeight = 0.0f;
        if (!stack.spExtra.ptr->HasQuestObjectAlias()) {
            float weight = TESWeightForm::GetFormWeight(pCurrObj,
                stack.spExtra.ptr->GetInstanceData());
            if (weight < 0.0f)
                weight = 0.0f;

            unsigned adjustedCount = 0;
            float adjustedWeight = 0.0f;
            if (pCurrObj && stack.uiCount > 0) {
                bool wholeStack = false;
                TESObjectREFR& ref = rRef;
                adjustedWeight = ref.vtable[TESObjectREFR::AdjustItemWeightSlot](
                    &ref, *pCurrObj, stack, weight, &wholeStack);
                adjustedCount = wholeStack ? stack.uiCount : 1;
            }
            stackWeight = (stack.uiCount - adjustedCount) * weight + adjustedCount * adjustedWeight;
        }
        fItemWeight += stackWeight;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140421760
template<>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<CalcContainerWeight>(
    CalcContainerWeight& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    Stack* stack = spStackData.ptr;
    while (result == BSContainer::Continue) {
        if (!stack)
            break;
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}

}   // namespace f4m_140421760
