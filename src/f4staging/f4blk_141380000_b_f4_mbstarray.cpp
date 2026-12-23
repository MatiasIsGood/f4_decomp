// src/f4staging/f4blk_141380000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14138bfb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14138bfb0 {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState.
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

// The empty string.
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
class BSString
{
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        if (pString)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pString, false);
            pString = 0;
        }
    }
    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// BSStringT<char,-1,DynamicMemoryManagementPol>::SPrintF.
__declspec(noalias) int FUN_14006e490(BSString* apString, const char* apFormat, ...);

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// An array position.
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pCurrent(arOther.pCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray()
    {
    }
};

class TESBoundObject;
class BGSEquipSlot;
class BGSInventoryList;
class TBO_InstanceData;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool IsBoundObject() const;
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    unsigned int GetEquippedSlots(BSScrapArray<const BGSEquipSlot*>& arSlots) const;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;

    char pad008[0xf0];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    void UpdatePlayer3d();
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot, unsigned int auiStackID,
                       bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

// src: PC_PDB_2019 (SendHUDMessage)
namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

extern ActorEquipManager* DAT_1459d75c8;
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
// The "unequipped" message suffix.
extern const char* DAT_14372e570;

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};

} // namespace BSScript

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x14138bfb0
void mem_Actor_UnequipItem(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1, bool arg2, bool arg3)
{
    if (arg1)
    {
        if (apSelf->pInventoryList)
        {
            if (arg1->IsBoundObject())
            {
                const BGSInventoryItem* pItem = apSelf->GetInventoryItem(reinterpret_cast<TESBoundObject*>(arg1));
                if (pItem)
                {
                    BSScrapArray<const BGSEquipSlot*> equipSlotArray;
                    pItem->GetEquippedSlots(equipSlotArray);
                    BSScrapArray<const BGSEquipSlot*>::iterator it = equipSlotArray.begin(), itEnd = equipSlotArray.end();
                    for (BSScrapArray<const BGSEquipSlot*>::iterator* pIt = &it; *pIt != itEnd; ++*pIt)
                    {
                        const BGSEquipSlot* pSlot = **pIt;
                        apSelf->SetEquipStateLocked(reinterpret_cast<TESBoundObject*>(arg1), false);
                        {
                            BGSObjectInstance kInstance(arg1, 0);
                            DAT_1459d75c8->UnequipObject(apSelf, kInstance, 1, pSlot, 0xffffffff, true, arg2, true, false, 0);
                        }
                        if (apSelf == DAT_1459d6fd0 && !arg3)
                        {
                            BSString pstring;
                            FUN_14006e490(&pstring, "%s %s.", TESFullName::GetFullName(arg1), DAT_14372e570);
                            SendHUDMessage::ShowHUDMessage(pstring.c_str(), 0, true, true);
                            DAT_145aa4388->UpdatePlayer3d();
                        }
                    }
                }
            }
            else
            {
                LogFormError(arg1, "has no 3d and cannot be unequipped", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogFormError(apSelf, "does not have any inventory", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot unequip a None item"), auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_14138bfb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
