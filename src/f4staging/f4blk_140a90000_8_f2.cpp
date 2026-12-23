// src/f4staging/f4blk_140a90000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a98c50
namespace f4m_140a98c50 {
// src: PC_PDB_2019 0x140a98c50

class TESBoundObject;
class ExtraDataList;
class TESForm;

float FUN_14008b320(ExtraDataList* apExtraData);    // ExtraDataList::GetHealthPerc
bool FUN_1409cb2f0(const TESBoundObject* apObject); // PowerArmor::IsPowerArmorBattery
extern float DAT_14372a848;                         // a full charge, 100.0f

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPointer; }

    T* pPointer;
};

namespace
{
    class HealthiestBatteryCollector;
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        TESBoundObject* pObject;        // 0x00
        TESForm* pOwner;                // 0x08
        Stack* pNext;                   // 0x10
        ExtraDataList* pExtraData;      // 0x18
    };

    TESBoundObject* pObject;            // 0x00
    BSTSmartPointer<Stack> spStackData; // 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor& arFunctor) const;
};

namespace
{
    // Keeps the charged power armor battery with the most charge, and stops the walk
    // once a fully charged one has been found.
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
        {
            const TESBoundObject* pObject = pItem->pObject;
            if (FUN_1409cb2f0(pObject))
            {
                float fHealth = FUN_14008b320(arStack.pExtraData);
                if (fHealth < 0.0f)
                    fHealth = DAT_14372a848;

                if (fHealth > fBestHealth)
                {
                    pBestObject = pItem->pObject;
                    fBestHealth = fHealth;
                    uiBestIndex = uiIndex;
                }
            }

            ++uiIndex;
            return fBestHealth < DAT_14372a848 ? BSContainer::kContinue : BSContainer::kStop;
        }

        const TESBoundObject* pBestObject;  // 0x00
        uint32_t uiBestIndex;               // 0x08
        const BGSInventoryItem* pItem;      // 0x10
        float fBestHealth;                  // 0x18
        uint32_t uiIndex;                   // 0x1c
    };
}

template <class Functor>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack(Functor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;

    const Stack* pStack = spStackData.get();
    do
    {
        if (pStack == NULL)
            break;

        eResult = arFunctor(*pStack);
        pStack = pStack->pNext;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>(HealthiestBatteryCollector& arFunctor) const;
}   // namespace f4m_140a98c50
