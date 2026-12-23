// src/f4staging/f4blk_140df0000_d_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"

// @f4 0x140dfd890
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140dfd890 {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSAction;
class BGSInventoryList;
class BGSEquipSlot;
class BipedAnim;
class BSTSmartPointerIntrusiveRefCountDummy;
class ExtraDataList;
class HandleManager;
class NiPoint3;
class TESBoundObject;
class TESObjectCELL;
class TESObjectWEAP;
class TESAmmo;
class TBO_InstanceData;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (enum names)
enum BIPED_OBJECT
{
};

enum ATTACK_STATE_ENUM
{
};

enum ITEM_REMOVE_REASON
{
};

struct BSContainer
{
    enum ForEachResult
    {
    };
};

// src: PDB 1.10.155 (BGSEquipIndex layout)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;   // 0x0
};

// src: PDB 1.10.155 (NiPointer member)
// src: PDB 1.10.155 (BSUntypedPointerHandle<21,5> layout)
template<int Bits, int AgeBits> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    static const BSUntypedPointerHandle<21, 5> hNull;

    unsigned int iBits;   // 0x0
};

// src: PDB 1.10.155 (BSPointerHandle member)
template<class TObject, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() : THandle()
    {
    }

    BSPointerHandle(const THandle& handle) : THandle(handle)
    {
    }

    BSPointerHandle(const BSPointerHandle& rhs) : THandle(rhs)
    {
    }

    BSPointerHandle& operator=(const BSPointerHandle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (BSPointerHandleManagerInterface member)
template<class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef TObject PointerObject;
    typedef BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > HandleObject;

    static bool GetSmartPointer(const HandleObject& handle, NiPointer<TObject>& smartPointer);
};

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template<class THandle> class BSPointerHandleManager;
template<> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Q14: stand-in body of the out-of-line handle look-up (the template's body as its Actor instantiation reads; it only reads the handle and writes the pointer)
template<class TObject, class TManager>
bool BSPointerHandleManagerInterface<TObject, TManager>::GetSmartPointer(const HandleObject& aHandle, NiPointer<TObject>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
        spSmartPointerOut = static_cast<TObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (BSPointerHandleSmartPointer member)
template<class TPointerManager>
class BSPointerHandleSmartPointer : public NiPointer<typename TPointerManager::PointerObject>
{
public:
    typedef typename TPointerManager::HandleObject HandleObject;

    BSPointerHandleSmartPointer(HandleObject handle)
    {
        TPointerManager::GetSmartPointer(handle, *this);
    }
};

// src: PDB 1.10.155 (BSTSmartPointerIntrusiveRefCount member)
template<class TRefCountedObject>
struct BSTSmartPointerIntrusiveRefCount
{
    static TRefCountedObject* Acquire(TRefCountedObject* object)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        return object;
    }

    static void DecRef(TRefCountedObject* object)
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        {
            object->~TRefCountedObject();
            MemoryManager::Instance().Deallocate(object, false);
        }
    }
};

// src: PDB 1.10.155 (BSTSmartPointer member)
template<class TObject, template<class TRefCountedObject> class TRefCountTrait>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }

    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(TRefCountTrait<TObject>::Acquire(rhs.pPtr))
    {
    }

    ~BSTSmartPointer()
    {
        TRefCountTrait<TObject>::DecRef(pPtr);
    }

    TObject* operator->() const
    {
        return pPtr;
    }

    bool operator!=(const BSTSmartPointer& rhs) const
    {
        return pPtr != rhs.pPtr;
    }

    TObject* pPtr;   // 0x0
};

// src: PDB 1.10.155 (BipedAnim members used here)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    bool SetBipObjectGraphVar(BIPED_OBJECT object, const BSFixedString& name, int value);
    bool SetBipObjectGraphVar(BIPED_OBJECT object, const BSFixedString& name, float value);

private:
    uint8_t unknown008[0x1e50];
};

// src: PDB 1.10.155 (TESBoundObject layout, cut to this function)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];   // 0x20..0x68
};

// src: PDB 1.10.155 (TESObjectWEAP layout, cut to this function)
class TESObjectWEAP : public TESBoundObject
{
public:
    uint8_t unknown068[0x240];   // 0x68..0x2a8
    uint32_t unknown2a8;   // 0x2a8
    uint8_t unknown2ac[0x1c];   // 0x2ac..0x2c8
    uint16_t unknown2c8;   // 0x2c8
    uint8_t unknown2ca[5];   // 0x2ca..0x2cf
    uint8_t unknown2cf;   // 0x2cf
    uint8_t unknown2d0[0x30];   // 0x2d0..0x300
};

// src: PDB 1.10.155 (TESAmmo layout, cut to this function)
class TESAmmo : public TESBoundObject
{
public:
    uint8_t unknown068[0x100];   // 0x68..0x168
    unsigned int unknown168;   // 0x168
    uint8_t unknown16c[0x44];   // 0x16c..0x1b0
};

// src: PDB 1.10.155 (TBO_InstanceData layout, cut to this function)
class TBO_InstanceData : public NiRefObject
{
public:
    uint8_t unknown010[0x100];   // 0x10..0x110
    uint32_t unknown110;   // 0x110
    uint8_t unknown114[0x1c];   // 0x114..0x130
    uint16_t unknown130;   // 0x130
    uint8_t unknown132[6];   // 0x132..0x138
};

// src: PDB 1.10.155 (BGSObjectInstance layout)
class BGSObjectInstance
{
public:
    struct InstanceDataPointer
    {
        ~InstanceDataPointer()
        {
            TBO_InstanceData* pObject = pPtr;
            if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->m_uiRefCount)) == 0)
                delete pObject;
        }

        TBO_InstanceData* pPtr;   // 0x0
    };

    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* pObject;   // 0x0
    InstanceDataPointer spInstanceData;   // 0x8
};

// src: PDB 1.10.155 (BGSObjectInstanceT layout)
template<class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155 (BSTSmallArrayHeapAllocatorCore layout)
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiAllocSize(0), uiUsingInternalBuffer(1)
    {
    }

    void Deallocate();

    unsigned int uiAllocSize : 31;   // bit 0
    unsigned int uiUsingInternalBuffer : 1;   // bit 31
    uint8_t unknown004[4];
    union
    {
        unsigned int InternalA[2];
        void* pExternal;   // 0x8
    };
};

// src: PDB 1.10.155 (BSTSmallArrayHeapAllocator<16> layout)
template<int ArrayCapacity> class BSTSmallArrayHeapAllocator;
template<> class BSTSmallArrayHeapAllocator<16> : public BSTSmallArrayHeapAllocatorCore
{
public:
    uint8_t unknown010[8];   // 0x10..0x18
};

// src: PDB 1.10.155 (BSTSmallArray member)
template<class TArrayItem, int ArrayCapacity>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<ArrayCapacity>, public BSTArrayBase
{
public:
    BSTSmallArray()
    {
    }

    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->pExternal)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PDB 1.10.155 (BGSInventoryItem members used here)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraData;   // 0x18
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& stack) const;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        FindEquippedStackFunctor()
        {
        }
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor()
        {
            unknown008 = 1;
            unknown009 = 1;
        }

        virtual void operator()(Stack& stack) const;

        uint8_t unknown008;   // 0x8
        uint8_t unknown009;   // 0x9
    };

    class SetHealthFunctor : public StackDataWriteFunctor
    {
    public:
        SetHealthFunctor(float newHealth) : unknown010(newHealth)
        {
        }

        float unknown010;   // 0x10
    };

    class GetEquippedStackFunctor
    {
    public:
        GetEquippedStackFunctor(TESBoundObject* object) : pFoundStack(0), uiStackCount(0), pObject(object), unknown018(0)
        {
        }

        Stack* pFoundStack;   // 0x0
        unsigned short uiStackCount;   // 0x8
        TESBoundObject* pObject;   // 0x10
        void* unknown018;   // 0x18
    };

    template<class TFunctor> BSContainer::ForEachResult ForEachStack(TFunctor& functor) const;

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

// src: PDB 1.10.155 (TESObjectREFR members used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    class RemoveItemData
    {
    public:
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, unsigned int instance, TESObjectREFR* remover, const NiPoint3* location, const NiPoint3* direction)
        {
            pObject = object;
            unknown030 = remover;
            unknown038 = location;
            unknown028 = count;
            unknown02c = reason;
            unknown040 = direction;
            if (instance != 0xffffffffu)
            {
                BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&items);
                uint32_t index = items.AddUninitialized(functor, items.uiAllocSize, sizeof(unsigned int));
                if (index != 0xffffffffu)
                {
                    unsigned int* buffer = items.uiUsingInternalBuffer ? items.InternalA : reinterpret_cast<unsigned int*>(items.pExternal);
                    unsigned int* pItem = &buffer[index];
                    if (pItem)
                        *pItem = instance;
                }
            }
        }

        BSTSmallArray<unsigned int, 16> items;   // 0x0
        TESBoundObject* pObject;   // 0x20
        int unknown028;   // 0x28
        ITEM_REMOVE_REASON unknown02c;   // 0x2c
        TESObjectREFR* unknown030;   // 0x30
        const NiPoint3* unknown038;   // 0x38
        const NiPoint3* unknown040;   // 0x40
    };

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool useCurrent) const;

    unsigned int GetInventoryObjectCount(const TESBoundObject* object) const;
    const class BGSInventoryItem* GetInventoryItem(const TESBoundObject* object) const;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* object, class BGSInventoryItem::StackDataCompareFunctor& compareFunc, class BGSInventoryItem::StackDataWriteFunctor& writeFunc, bool (*compare)(TESBoundObject*, TESBoundObject*), bool write);

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;

public:

    uint8_t unknown030[0x88];   // 0x30..0xb8
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    uint8_t pad010c[4];
};

// src: PDB 1.10.155 (Actor members used here)
class Actor : public TESObjectREFR
{
public:
    using TESObjectREFR::GetBiped;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex, unsigned int shotCount);

    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex equipIndex) const;
    bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex equipIndex) const;
    bool PerformAction(BGSAction* action, TESObjectREFR* target);

    uint8_t unknown110[0x1f0];   // 0x110..0x300
    class AIProcess* pCurrentProcess;   // 0x300
    uint8_t unknown308[0x188];   // 0x308..0x490
};

// src: PDB 1.10.155 (AIProcess members used here)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e753a0() const;   // AIProcess::GetOccupiedFurniture
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, unsigned int count);
};

// src: PDB 1.10.155 (TESFurniture member used here)
class TESFurniture
{
public:
    static bool CanUseForCombat(const TESObjectREFR& furniture);
};

// src: PDB 1.10.155 (ExtraDataList member used here)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    float GetHealthPerc() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (BGSEntryPoint member used here)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

// src: PDB 1.10.155 (BGSDefaultObjectManager member used here)
class BGSDefaultObjectManager
{
public:
    uint8_t unknown000[0x388];
    BGSAction* unknown388;   // 0x388
};

// src: PDB 1.10.155 (BGSInventoryList member used here)
class BGSInventoryList
{
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* object1, TESBoundObject* object2);
};

namespace ActorSounds
{
    void RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex);
}

namespace PowerArmor
{
    bool IsPowerArmorBattery(const TESBoundObject* object);
}

namespace FusionCoreConsumed
{
    void NotifyOfFusionCoreConsumed();
}

// src: PC_PDB_2019 0x140e08900
void StopActorAttack(Actor* actor, BGSEquipIndex equipIndex, ATTACK_STATE_ENUM attackState);

extern unsigned char DAT_14371e278;
extern BSFixedString DAT_1458d5338;

// Q14: the lambda passed to ForEachAttackState, written out as its closure (it captures the actor).
struct lambda_193bef10fb170070f3c9e94fa8f835ae
{
    lambda_193bef10fb170070f3c9e94fa8f835ae(Actor* actor) : capturedActor(actor)
    {
    }

    Actor* capturedActor;   // 0x0
};

int FUN_140e0a9f0(Actor* actor, lambda_193bef10fb170070f3c9e94fa8f835ae* functor);   // Actor::ForEachAttackState with a lambda capture

// Q14: stand-in flag accessor of the weapon's instance data (the instance's own data, else the weapon form's)
inline bool GetWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& weapon, unsigned int bitNumber)
{
    return weapon.spInstanceData.pPtr ? ((weapon.spInstanceData.pPtr->unknown110 >> bitNumber) & 1) != 0 : ((static_cast<TESObjectWEAP*>(weapon.pObject)->unknown2a8 >> bitNumber) & 1) != 0;
}

// src: PC_PDB_2019 0x140dfd890
unsigned int Actor::UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount)
{
    unsigned int uiAmmoCount = 0;
    if (arWeapon.pObject)
    {
    TESBoundObject* pAmmo = static_cast<TESBoundObject*>(arWeapon.pObject);
    if ((unsigned char)(static_cast<TESObjectWEAP*>(pAmmo)->unknown2cf - 10) > 1)
        pAmmo = GetCurrentAmmo(aEquipIndex);
    if (pAmmo)
    {

    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> FurnitureManager;
    BSPointerHandleSmartPointer<FurnitureManager> spfurniture(pCurrentProcess ? pCurrentProcess->FUN_140e753a0() : BSUntypedPointerHandle<21, 5>::hNull);

    bool bCantUseFurniture = (arWeapon.spInstanceData.pPtr ? arWeapon.spInstanceData.pPtr->unknown130 : static_cast<TESObjectWEAP*>(arWeapon.pObject)->unknown2c8) != 0 && (!spfurniture || DAT_14371e278 != 0 || !TESFurniture::CanUseForCombat(*spfurniture));

    bool bShouldUseAmmo = ShouldUseAmmo(arWeapon);

    uiAmmoCount = GetInventoryObjectCount(pAmmo);
    unsigned int uiCurrentCount = GetCurrentAmmoCount(aEquipIndex);
    unsigned int uiSelectedCount = bCantUseFurniture ? uiCurrentCount : uiAmmoCount;

    bool bFlag3 = GetWeaponFlag(arWeapon, 3);
    if (bFlag3)
    {
        uiAmmoCount = 0;
    }
    else if (bCantUseFurniture || bShouldUseAmmo)
    {
        uiAmmoCount = (int)uiSelectedCount - (int)auiShotCount;
        if ((int)uiAmmoCount < 0)
            uiAmmoCount = 0;
    }

    if (pAmmo != arWeapon.pObject)
        pCurrentProcess->SetCurrentAmmoCount(aEquipIndex, uiCurrentCount < uiAmmoCount ? uiCurrentCount : uiAmmoCount);

    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBipedFalse = GetBiped(false);
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBipedTrue = GetBiped(true);

    if (spBipedFalse.pPtr)
        spBipedFalse->SetBipObjectGraphVar(static_cast<BIPED_OBJECT>(0x29), DAT_1458d5338, (int)uiAmmoCount);
    if (spBipedTrue.pPtr && spBipedTrue != spBipedFalse)
        spBipedTrue->SetBipObjectGraphVar(static_cast<BIPED_OBJECT>(0x29), DAT_1458d5338, (int)uiAmmoCount);

    if (bFlag3)
        ActorSounds::RefreshWeaponIdleSound(*this, arWeapon, aEquipIndex);

    if (uiAmmoCount == 0)
    {
        BGSEquipIndex equipIndex = aEquipIndex;   // Q14: the equip index read once for the test and both calls
        if (equipIndex.uiIndex != 0xffffffffu)
        {
            StopActorAttack(this, equipIndex, GetAttackState(equipIndex));
        }
        else
        {
            lambda_193bef10fb170070f3c9e94fa8f835ae lambda(this);
            FUN_140e0a9f0(this, &lambda);
        }    }
    else
    {
        bool bPerformAction = GetWeaponFlag(arWeapon, 22);   // Q14: the action flag bit kept as a value
        if (bPerformAction)
            PerformAction(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().unknown388, 0);
    }

    unsigned int uiUsedCount = uiSelectedCount - uiAmmoCount;
    if (bShouldUseAmmo && (int)uiUsedCount > 0)
    {
        float fAmmoHealth = pAmmo->cFormType == 0x2c ? (float)static_cast<TESAmmo*>(pAmmo)->unknown168 : 0.0f;   // kFormType
        if (fAmmoHealth > 0.0f)
        {
            const BGSInventoryItem* pInventoryItem = GetInventoryItem(pAmmo);
            if (pInventoryItem)
            {
                BGSInventoryItem::GetEquippedStackFunctor equippedStackFunc(pAmmo);
                pInventoryItem->ForEachStack(equippedStackFunc);
                BGSInventoryItem::Stack* pEquippedStack = equippedStackFunc.pFoundStack;
                if (pEquippedStack)
                {
                    float fammoHealthMult = 1.0f;
                    BGSObjectInstance ammoInstance(pAmmo, 0);
                    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x7d), this, &ammoInstance, &fammoHealthMult);
                    float fHealth = pEquippedStack->spExtraData->GetHealthPerc();
                    if (fHealth < 0.0f)
                        fHealth = 1.0f;
                    float fHealthPerAmmo = 1.0f / (fammoHealthMult * fAmmoHealth);
                    float fNewHealth = fHealth - (float)(uiCurrentCount - uiAmmoCount) * fHealthPerAmmo;
                    if (fNewHealth > fHealthPerAmmo)
                    {
                        BGSInventoryItem::FindEquippedStackFunctor equippedFunc;
                        BGSInventoryItem::SetHealthFunctor setHealthFunc(fNewHealth);
                        FindAndWriteStackDataForInventoryItem(pAmmo, equippedFunc, setHealthFunc, &BGSInventoryList::StandardObjectCompareCallbackFn, false);
                    }
                    else
                    {
                        TESObjectREFR::RemoveItemData data(pAmmo, 1, static_cast<ITEM_REMOVE_REASON>(0), equippedStackFunc.uiStackCount, 0, 0, 0);
                        RemoveItem(data);
                        if (this == pPlayerRefr && PowerArmor::IsPowerArmorBattery(pAmmo))
                            FusionCoreConsumed::NotifyOfFusionCoreConsumed();
                    }
                }
            }
        }
        else
        {
            TESObjectREFR::RemoveItemData data(pAmmo, (int)uiUsedCount, static_cast<ITEM_REMOVE_REASON>(0), 0xffffffffu, 0, 0, 0);
            RemoveItem(data);
        }
    }
    }
    }

    return uiAmmoCount;
}
}   // namespace f4m_140dfd890
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
