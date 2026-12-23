// src/f4staging/f4blk_1404d0000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x1404d6eb0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404d6eb0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Reference-counted instance data of a form object.  src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

// src: PC_PDB_2019
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019
class EquippedItemData : public NiRefObject
{
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = pObject_;
        if (pObject)
            pObject->DecRefCount();
    }

    T* pObject_;
};

// One entry of an actor's equipped-item array.  src: PC_PDB_2019
struct EquippedItem
{
    void* pObject;                                       // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 0x08
    void* pEquipSlot;                                    // 0x10
    unsigned int uiEquipIndex;                           // 0x18
    NiPointer<EquippedItemData> spData;                   // 0x20
};

// BSTArray<T, Allocator>: the allocator block, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            if (size != 0)
            {
                uint64_t count = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--count);
            }
            this->Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear();
    }
};

// The condition data the function reads.  src: PC_PDB_2019
struct ConditionCheckParams
{
    void* pActionRef;         // 0x00
    void* pTargetRef;         // 0x08
    const void* pScopeQuest;  // 0x10
    const void* pScopeEvent;  // 0x18
    void* pScopeActor;        // 0x20
    const void* pRunningPackageData;  // 0x28
    void* pObjectTemplateItem;        // 0x30
    const void* pExtraForms[5];       // 0x38
    unsigned int uiExtraFormCount;    // 0x60
    bool bOutDispFailure;             // 0x64
};

class AIProcess;  // src: PC_PDB_2019

// The functor AIProcess::ForEachEquippedItem calls for every equipped item.
// src: reasoned (the closure holds the array the items are collected into)
struct EquippedItemVisitor
{
    BSTArray<EquippedItem, BSScrapArrayAllocator>* apItems;
};

// AIProcess::ForEachEquippedItem<...>: visits every equipped item of the process.  src: PC_PDB_2019
extern void FUN_1404dc670(AIProcess* apProcess, unsigned char aeFormType, EquippedItemVisitor* apVisitor);

// ConsoleLog::PrintLine.  src: PC_PDB_2019
extern void FUN_141262e90(void* apLog, const char* apFormat, ...);

extern void* DAT_1458e0ae0;         // ConsoleLog singleton  // src: PC_PDB_2019
extern const char DAT_142c96858[];  // "Is Weapon Out >> %0.2f"  // src: STRING "Is Weapon Out >> %0.2f"
extern __declspec(thread) char DAT_146a8c830;  // console output switch  // src: reasoned

// The reference the function checks, with the fields it reads.
// Offsets from the shared headers: TESObjectREFR 0x110, Actor 0x490.  src: PC_PDB_2019
struct ActorFields
{
    char pad00[0x1a];
    unsigned char cFormType;     // 0x1a
    char pad1b[0x134 - 0x1b];
    unsigned int uiStateFlags;   // 0x134 (ActorState's flags dword)
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;  // 0x300
    char pad308[0x3e8 - 0x308];
    void* pSelectedSpell0;       // 0x3e8
    void* pSelectedSpell1;       // 0x3f0
};

// src: PC_PDB_2019
class Script
{
public:
    static bool GetIsWeaponOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// Script::GetIsWeaponOutConditionFunction  // src: PC_PDB_2019 0x1404d6eb0
bool Script::GetIsWeaponOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef == nullptr)
        goto LABEL_25;

    {
        ActorFields* pRef = static_cast<ActorFields*>(arData.pActionRef);
        ActorFields* pActor = pRef->cFormType == 0x41 ? pRef : nullptr;
        if (pActor == nullptr || pActor->pCurrentProcess == nullptr || (((int)(pActor->uiStateFlags >> 1)) & 7) < 3)
        {
        LABEL_25:
            afReturnValue = 0.0f;
        }
        else
        {
            BSTArray<EquippedItem, BSScrapArrayAllocator> weaponArray;
            EquippedItemVisitor visitor = { &weaponArray };
            FUN_1404dc670(pActor->pCurrentProcess, 0x2B, &visitor);
            if (weaponArray.size != 0)
                afReturnValue = 2.0f;
            else if (pActor->pSelectedSpell1 != nullptr || pActor->pSelectedSpell0 != nullptr)
                afReturnValue = 0.0f;
            else
                afReturnValue = 1.0f;
        }
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c96858, (double)afReturnValue);

    return true;
}
}   // namespace f4m_1404d6eb0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
