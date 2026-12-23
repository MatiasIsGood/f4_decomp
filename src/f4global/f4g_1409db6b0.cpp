// BGSInventoryItem::ForEachStack for the power armor limb damage walk (PowerArmor.obj). // src: PDB 1.10.155
#include "f4_common.h"
#include "Actor.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"

class ActorValueInfo;
class BGSAction;
class BGSBodyPart;
class ExtraDataList;
class HitData;
class TBO_InstanceData;
class TESBoundObject;

// Constants and globals of the power armor damage model. // src: PDB 1.10.155
extern const float DAT_142c48d60;             // 1.0f
extern const float DAT_142c4b198;             // 0.01f
extern const float DAT_142c4b7a8;             // 100.0f
extern const unsigned char DAT_142c5c928[];   // BGSInventoryItem::CheckStackIDFunctor vftable
extern const unsigned char DAT_142d11050[];   // BGSInventoryItem::SetHealthFunctor vftable
extern const char DAT_142d111c8[];            // "UIPowerArmorPartStatusDestroyed"
extern const char DAT_142d111e8[];            // "UIPowerArmorPartStatusRed"
extern float DAT_14372a860;                   // 2.0f: fPowerArmorNPCArmorDamageMultiplier
extern float DAT_14372a878;                   // 1.0f: fPowerArmorPCArmorDamageMultiplier
extern float DAT_1438068d0;                   // 25.0f: fPowerArmorCriticalDamagePercent
extern TESObjectREFR* DAT_1459d6fd0;          // TESObjectREFR::pPlayerRefr
extern unsigned __int64 DAT_1459d75c8;        // ActorEquipManager::pinstanceS

// Item instance data; the reference count sits behind the vftable. // src: PDB 1.10.155
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();   // 0x00
    long refCount;                 // 0x08
};

// A form plus the instance data of one of its object modifications. // src: PDB 1.10.155
class BGSObjectInstance
{
public:
    TESBoundObject* pObject;          // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

// The body part of the limb that took the hit. // src: PDB 1.10.155
class BGSBodyPart
{
public:
    struct PartData
    {
        ActorValueInfo* pActorValue;    // 0x000
        char pad_0008[0xc];
        unsigned short usFlags;         // 0x014
    };

    char pad_0000[0x100];
    PartData Data;                      // 0x100
};

// The default object manager indexes its object array to reach named forms. // src: PDB 1.10.155
class BGSDefaultObjectManager
{
public:
    char pad_0000[0x4d8];
    BGSAction* pStaggerExtraLarge;   // 0x4d8: pObjectArray[151]
};

// One inventory stack of the item. // src: PDB 1.10.155
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor
    {
    public:
        void* vftable;   // 0x00
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) { vftable = (void*)DAT_142c5c928; }
        unsigned int uiTargetIndex;   // 0x08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor(bool abShouldSplitStacks, bool abTransferEquippedToSplitStack)
            : bShouldSplitStacks(abShouldSplitStacks), bTransferEquippedToSplitStack(abTransferEquippedToSplitStack)
        {
        }
        void* vftable;                         // 0x00
        bool bShouldSplitStacks;               // 0x08
        bool bTransferEquippedToSplitStack;    // 0x09
    };

    class SetHealthFunctor : public StackDataWriteFunctor
    {
    public:
        SetHealthFunctor(float afHealth) : StackDataWriteFunctor(true, true)
        {
            vftable = (void*)DAT_142d11050;
            fHealth = afHealth;
        }
        float fHealth;   // 0x10
    };

    class Stack
    {
    public:
        void* vftable;             // 0x00
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        ExtraDataList* pExtra;     // 0x18
        unsigned int uiCount;      // 0x20
        unsigned short usFlags;    // 0x24
    };

    TESBoundObject* pObject;   // 0x00
    Stack* pStackData;         // 0x08
};

// Reference-counting smart pointer. // src: PDB 1.10.155
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = nullptr; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// The captures of the power armor limb damage lambda. // src: PDB 1.10.155
class DamageExternalLimbFunctor
{
public:
    Actor* arHitActor;                 // 0x00
    HitData* arHitData;                // 0x08
    TESBoundObject** parmorObj;        // 0x10
    unsigned int* uistackcount;        // 0x18
    BGSBodyPart* arExternalBodyPart;   // 0x20
};

// IsDead is Actor virtual slot 0x600/8. // src: reasoned
struct ActorVtbl
{
    char pad_0000[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

bool FUN_14000ac90(const void* apHandle, NiPointer<TESObjectREFR>& arOut);   // BSPointerHandleManagerInterface::GetSmartPointer
void FUN_1404382a0(ActorValueInfo* apActorValue, bool abCrippled, NiPointer<TESObjectREFR> ahActor, bool abSubsegment);

// Looks up the reference a handle names; a failed lookup leaves it empty.
inline NiPointer<TESObjectREFR> GetHandleRef(const void* apHandle)
{
    NiPointer<TESObjectREFR> spRef;
    if (FUN_14000ac90(apHandle, spRef))
        return spRef;
    return spRef;
}

extern "C"
{
    BGSDefaultObjectManager* FUN_14006b2a0(void);                                 // BGSDefaultObjectManager::QInstance
    void* FUN_14008a430(ExtraDataList* apExtra);                                  // ExtraDataList::GetInstanceData
    bool FUN_14008b240(ExtraDataList* apExtra);                                   // ExtraDataList::IsBroken
    float FUN_14008b2b0(ExtraDataList* apExtra, TESBoundObject* apObject);        // ExtraDataList::GetHealth
    unsigned int FUN_14015acb0(const TESBoundObject* apObject, const void* apData); // TESHealthForm::GetFormHealth
    void FUN_1402f7b50(BGSObjectInstance* apInstance, TESBoundObject* apObject, TBO_InstanceData* apData);
    void FUN_1403fb430(Actor* apActor, TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor* apCompare,
                       BGSInventoryItem::StackDataWriteFunctor* apWrite, bool (*apFilter)(TESBoundObject*, TESBoundObject*), bool abSplit);
    void* FUN_140411410(TESObjectREFR* apRefr, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apResult);
    float FUN_1409d06a0(Actor* apActor, HitData* apHitData, TESBoundObject* apArmor, const void* apData);
    bool FUN_1409d04f0(TESBoundObject* apObject, TESBoundObject* apOther);        // CompareObjects
    bool FUN_140d89c60(Actor* apActor);                                           // Actor::CanMove
    void FUN_140da6a40(Actor* apActor, int aeStagger, BGSAction* apAction, HitData* apHitData);   // Actor::Stagger
    void FUN_140db9ce0(Actor* apActor, BGSBodyPart* apBodyPart);                  // Actor::OnCrippleLimb
    void FUN_140e1c0b0(unsigned __int64 auiManager, Actor* apActor, BGSObjectInstance* apInstance, unsigned int auiSlot,
                       void* apA5, unsigned int auiStackID, bool abA7, bool abA8, bool abA9, bool abA10, void* apA11);
    void FUN_1412be320(const char* apSoundName);                                  // UIUtils::PlayMenuSound
}

unsigned int FUN_1409db6b0(BGSInventoryItem* apItem, const DamageExternalLimbFunctor* arFunctor)
{
    const float fOne = DAT_142c48d60;                // 1.0f
    const float fFractionOfPercent = DAT_142c4b198;  // 0.01f
    const float fPercent = DAT_142c4b7a8;            // 100.0f
    BGSInventoryItem::Stack* pStack = apItem->pStackData;
    BGSObjectInstance arObject;
    unsigned int uiResult = 1;

    do
    {
        if (pStack == nullptr)
            break;

        uiResult = 1;
        if ((pStack->usFlags & 7) != 0)
        {
            float fDamage = FUN_1409d06a0(arFunctor->arHitActor, arFunctor->arHitData, *arFunctor->parmorObj,
                                          FUN_14008a430(pStack->pExtra));
            float fMultiplier;
            if (arFunctor->arHitActor == (Actor*)DAT_1459d6fd0)
                fMultiplier = DAT_14372a878;
            else
                fMultiplier = DAT_14372a860;
            fDamage = fDamage * fMultiplier;

            unsigned int uiMaxHealth = FUN_14015acb0(*arFunctor->parmorObj, FUN_14008a430(pStack->pExtra));
            float fHealth = FUN_14008b2b0(pStack->pExtra, *arFunctor->parmorObj);
            if (!(fHealth >= fDamage))
                fDamage = fHealth;

            float fHealthPercent = fOne / (float)uiMaxHealth;
            float fNewHealth = (float)(unsigned int)(fHealth - fDamage) * fHealthPercent;

            BGSInventoryItem::CheckStackIDFunctor arCompareFunc(*arFunctor->uistackcount);
            BGSInventoryItem::SetHealthFunctor arWriteFunc(fNewHealth);

            FUN_1403fb430(arFunctor->arHitActor, *arFunctor->parmorObj, &arCompareFunc, &arWriteFunc,
                          FUN_1409d04f0, true);

            if (FUN_14008b240(pStack->pExtra))
            {
                FUN_1402f7b50(&arObject, *arFunctor->parmorObj, nullptr);
                FUN_140e1c0b0(DAT_1459d75c8, arFunctor->arHitActor, &arObject, 1u, nullptr,
                              *arFunctor->uistackcount, false, true, false, false, nullptr);
                TBO_InstanceData* pInstanceData = arObject.pInstanceData;
                if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
                {
                    delete pInstanceData;
                }

                if (!(*reinterpret_cast<ActorVtbl**>(arFunctor->arHitActor))->IsDead(arFunctor->arHitActor, false))
                {
                    if (FUN_140d89c60(arFunctor->arHitActor))
                    {
                        BGSDefaultObjectManager* pDefaults = FUN_14006b2a0();
                        FUN_140da6a40(arFunctor->arHitActor, 4, pDefaults->pStaggerExtraLarge, arFunctor->arHitData);
                    }

                    if ((arFunctor->arExternalBodyPart->Data.usFlags & 0x20) != 0)
                        FUN_140db9ce0(arFunctor->arHitActor, arFunctor->arExternalBodyPart);

                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
                    void* apHandle = FUN_140411410(arFunctor->arHitActor, &handle);
                    const NiPointer<TESObjectREFR>& rspActor = GetHandleRef(apHandle);
                    FUN_1404382a0(arFunctor->arExternalBodyPart->Data.pActorValue, true, rspActor, false);
                }

                if (arFunctor->arHitActor == (Actor*)DAT_1459d6fd0)
                    FUN_1412be320(DAT_142d111c8);
            }
            else if (arFunctor->arHitActor == (Actor*)DAT_1459d6fd0
                     && fHealthPercent * fHealth > DAT_1438068d0 * fFractionOfPercent
                     && fNewHealth < DAT_1438068d0 * fFractionOfPercent)
            {
                FUN_1412be320(DAT_142d111e8);
            }

            if (arFunctor->arExternalBodyPart->Data.pActorValue != nullptr)
                arFunctor->arHitActor->SetActorValue(*arFunctor->arExternalBodyPart->Data.pActorValue,
                                                     fNewHealth * fPercent);
            uiResult = 0;
        }
        else
        {
            ++*arFunctor->uistackcount;
        }

        pStack = pStack->pNextStack;
    } while (uiResult == 1);

    return uiResult;
}
