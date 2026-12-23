// src/f4staging/f4blk_1401a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401a96e0
namespace f4m_1401a96e0 {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESForm {
public:
    uint64_t unk00;
};

class TESBoundObject : public TESForm {
};

class BGSEquipSlot;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* p = pInstanceData;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

class BGSEquipType {
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        void* pVtbl;
        uint32_t uiRefCount;
        Stack* pNextStack;
        ExtraDataList* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class GetEquippedStackFunctor {
    public:
        const Stack* pFoundStack;
        uint16_t usFoundStackID;
        TESBoundObject* pObject;
        const BGSEquipSlot* pEquipSlot;

        BSContainer::ForEachResult operator()(const Stack& arStack) {
            if (arStack.usFlags & 7) {
                uint32_t uiSlotIndex = pEquipSlot
                    ? BGSEquipType::GetEquipSlotIndex(BGSObjectInstance(pObject, arStack.pExtra->GetInstanceData()), pEquipSlot)
                    : 0;
                if (arStack.usFlags & (1u << uiSlotIndex)) {
                    pFoundStack = &arStack;
                } else {
                    ++usFoundStackID;
                }
            } else {
                ++usFoundStackID;
            }
            return pFoundStack ? BSContainer::kAbort : BSContainer::kContinue;
        }
    };

    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;
};

// src: PC_PDB_2019 0x1401a96e0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<BGSInventoryItem::GetEquippedStackFunctor>(BGSInventoryItem::GetEquippedStackFunctor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_1401a96e0
