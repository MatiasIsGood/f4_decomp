// src/f4staging/f4blk_141290000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14129d3f0
namespace f4m_14129d3f0 {
namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

class TESBoundObject;

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class IMenu {
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value menuObj;
};

class LockpickingMenu : public IMenu {
protected:
    void SendLockInfoToMenu();
};

// The lock level names, indexed by the current lock's level.
extern Setting* DAT_1436d2880[];
extern int DAT_143808720;
// The player, and the bobby pin.
extern TESObjectREFR* DAT_145aa4388;
extern TESBoundObject* DAT_1459d6f60;

// Tells the menu the lock's level name and how many bobby pins the player has.  src: PC_PDB_2019 0x14129d3f0
void LockpickingMenu::SendLockInfoToMenu()
{
    Scaleform::GFx::Value params[2];
    params[0].SetString(DAT_1436d2880[DAT_143808720]->uValue.str);
    params[1].SetUInt(DAT_145aa4388->GetInventoryObjectCount(DAT_1459d6f60));
    menuObj.Invoke("SetLockInfo", 0, params, 2);
}
}   // namespace f4m_14129d3f0

// @f4 0x14129d910
namespace f4m_14129d910 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESBoundObject : public TESForm
{
};

class TESObjectWEAP;
struct INSTANCE_FILTER;

struct REFR_LOCK
{
    char pad00[0x8];
    TESBoundObject* key;  // 08
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld) {
            RefManager<T>::Release(pOld);
        }
    }

    T* pObject;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class TESObjectREFR : public TESForm
{
public:
    void AddLockChange();
    bool IsCrimeToActivate();
    REFR_LOCK* GetLock() const;
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> apExtra, uint32_t auiCount, TESObjectREFR* apOldContainer,
                          const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewOwner);
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefaultProcessingOnly, bool abFromScript,
                     bool abLooping);
};

class Actor : public TESObjectREFR
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apSource, TESObjectWEAP* apWeapon);
};

class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton();

    char pad1B[0xDFC - 0x1B];
    uint8_t ucPlayerFlags;  // DFC
};

enum LOCK_LEVEL
{
    LOCK_LEVEL_VERY_EASY = 0
};

namespace GamePlayFormulas
{
float GetLockXPReward(LOCK_LEVEL aeLevel);
}

namespace LocksPicked
{
struct Event
{
};
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BGSPickLockEvent
{
public:
    BGSPickLockEvent(TESObjectREFR* apActor, TESObjectREFR* apTarget, bool abCrime);

    uint32_t uiActorHandle;
    uint32_t uiTargetHandle;
    bool bCrime;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent);

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

extern uint32_t DAT_14374ab8c;

template <class T>
uint32_t BGSStoryEventManager::AddEvent(const T& arEvent)
{
    return AddEvent(DAT_14374ab8c, &arEvent);
}

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY = 0x5A
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
uint32_t UnsignedInt(uint32_t auiMax);
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();

    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
const BSFixedString& QLockpickingMenu();
}

BSTEventSource<LocksPicked::Event>* FUN_14129ed50();
void FUN_14047ffe0(TESObjectREFR* apRef);

extern TESObjectREFR* DAT_145adbeb8;
extern PlayerCharacter* DAT_145aa4388;
extern LOCK_LEVEL DAT_143808720;
extern UIMessageQueue* DAT_1458d0ac8;

inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return DAT_145aa4388;
}

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return DAT_1458d0ac8;
}

class LockpickingMenu
{
protected:
    bool CheckForLockpickingCrime();
    void CleanupMenu();
    void OnLockOpen();

    char pad00[0x1B5];
    bool bCrimeChecked;  // 1B5
};

// src: PC_PDB_2019 0x14129d910
void LockpickingMenu::OnLockOpen()
{
    if (!DAT_145adbeb8) {
        return;
    }
    PlayerCharacter::GetSingleton()->RewardExperience(GamePlayFormulas::GetLockXPReward(DAT_143808720), false, 0, 0);
    DAT_145adbeb8->AddLockChange();
    FUN_14129ed50()->Notify(LocksPicked::Event());
    if (!bCrimeChecked) {
        CheckForLockpickingCrime();
    }
    BGSPickLockEvent kPickLockEvent(PlayerCharacter::GetSingleton(), DAT_145adbeb8, DAT_145adbeb8->IsCrimeToActivate());
    BGSStoryEventManager::QInstance().AddEvent(kPickLockEvent);
    FUN_14047ffe0(DAT_145adbeb8);
    TESBoundObject* pKey = DAT_145adbeb8->GetLock()->key;
    if (pKey) {
        float fChance = 0.0f;
        BGSObjectInstance kInstance(DAT_145adbeb8, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY, PlayerCharacter::GetSingleton(), &kInstance, &fChance);
        if (BSRandom::UnsignedInt(0xFFFFFFFF) % 100 < (uint32_t)fChance) {
            PlayerCharacter::GetSingleton()->AddInventoryItem(pKey, BSTSmartPointer<ExtraDataList>(), 1, 0, 0, 0);
        }
    }
    CleanupMenu();
    if (DAT_145adbeb8->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags |= 8;
    }
    DAT_145adbeb8->ActivateRef(PlayerCharacter::GetSingleton(), 0, 1, false, false, false);
    if (DAT_145adbeb8->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags &= ~8;
    }
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_HIDE);
}
}   // namespace f4m_14129d910
