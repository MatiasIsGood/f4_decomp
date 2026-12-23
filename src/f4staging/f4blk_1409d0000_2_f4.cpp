// src/f4staging/f4blk_1409d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x1409d21b0
namespace f4m_1409d21b0 {
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

class BGSBodyPartData;

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo
{
public:
    char pad_0000[0x170];
    int eAVType;   // 0x170
};

// The actor value singleton; only the health entry is read here.  src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    char pad_0000[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

// src: PC_PDB_2019 (BGSBodyPart)
class BGSBodyPart
{
public:
    struct PART_DATA
    {
        ActorValueInfo* pActorValue;   // 0x100
        char pad_0008[0xe];
        unsigned char cHealthPercent;  // 0x116
    };

    char pad_0000[0x100];
    PART_DATA Data;   // 0x100
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 0x00
    TBO_InstanceData* spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    char pad_0000[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    unsigned int uiPad44;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;  // 0x48
    unsigned int uiPad4C;
    void* pUnk50;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                                     // 0x58
    char pad_0068[0x28];
    float fHealthDamage;                                                          // 0x90
    float fUnk94;
    float fUnk98;
    float fLimbDamage;                                                            // 0x9c
    char pad_00a0[0x30];
    int eDamageLimb;                                                              // 0xd0
    char pad_00d4[0xc];
};

// src: PC_PDB_2019 (TESHitEvent)
class TESHitEvent
{
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    HitData kHitData;           // 0x00
    char pad_00e0[0x20];
    bool bUsesHitData;          // 0x100
};

// src: PC_PDB_2019 (Explosion)
class Explosion
{
public:
    struct ExplodedLimb
    {
        int eLimb;          // 0x00
        char pad_0004[0x14];
    };

    const BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* GetAffectedLimbArray(TESObjectREFR* apRef);
};

// Walks the limbs an explosion hit.  src: PC_PDB_2019 (BSTArray iterator)
struct ExplodedLimbIterator
{
    ExplodedLimbIterator(const Explosion::ExplodedLimb* apLimb) : pLimb(apLimb) {}
    ExplodedLimbIterator(const ExplodedLimbIterator& arOther) : pLimb(arOther.pLimb) {}
    const Explosion::ExplodedLimb& operator*() const { return *pLimb; }
    ExplodedLimbIterator& operator++()
    {
        ++pLimb;
        return *this;
    }
    bool operator!=(const ExplodedLimbIterator& arOther) const { return pLimb != arOther.pLimb; }

    const Explosion::ExplodedLimb* pLimb;
};

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* FUN_14055f600(int aeLimb) const;   // GetBodyPart
};

// The actor calls of this handler.  src: PC_PDB_2019 (Actor)
class PowerArmorActor : public Actor
{
public:
    BGSBodyPartData* FUN_140d6fdc0() const;                                                          // GetBodyPartData
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd80() const;                                         // GetUnarmedWeapon
    void FUN_140df7140(int aeModifier, const ActorValueInfo& arInfo, float afDelta, Actor* apCause);   // ModActorValue
};

// src: PC_PDB_2019 (ActorValueOwner, slots 0-3)
class ActorValueReader
{
public:
    virtual ~ActorValueReader();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (IKeywordFormBase, slot 1)
class KeywordFormReader
{
public:
    virtual ~KeywordFormReader();
    virtual bool HasKeyword(const void* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, slot 180)
class ExplosionCastable
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual Explosion* AsExplosion();
};


class HandleManager;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the pointer when the handle is stale. The game compiles this template member out of
    // line in every file that uses it, and this handler depends on its body being visible: the compiler can then see
    // what the call does with arSmartPointer, and that decides which registers hold the two references below and
    // where they are read again. The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};
const void* FUN_1401e2a70();                // the keyword that keeps power armor from taking damage
void* FUN_140099c60(const void* apExtra);   // ExtraDataList::GetPowerArmorRace
// src: PC_PDB_2019 (BGSEntryPoint); the two entry points this handler runs keep their numbers as names
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_4 = 4,
        ENTRY_POINT_115 = 0x73
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};
namespace PowerArmor
{
BGSBodyPart* GetInternalBodyPartForDamage(Actor* apActor, BGSBodyPart* apBodyPart);
}
namespace
{
void DamageExternalLimb(Actor& arActor, const HitData& arHitData, BGSBodyPart& arPart);
}

extern TESObjectWEAP* DAT_1459d6f70;   // the default unarmed weapon

namespace PowerArmor
{
class EventHandler
{
public:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*);
};
}

// src: PC_PDB_2019 0x1409d21b0
BSEventNotifyControl PowerArmor::EventHandler::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*)
{
    bool bPreventsDamage = false;
    TESObjectREFR* pTarget = arEvent.GetTarget();
    if (!pTarget || !FUN_140099c60(pTarget->spExtraList.pPtr) || !arEvent.bUsesHitData)
        return BSEventNotifyControl_Continue;

    PowerArmorActor* pActor = pTarget->cFormType == 0x41 ? static_cast<PowerArmorActor*>(pTarget) : nullptr;
    if (pActor)
    {
        NiPointer<TESObjectREFR> spsourceRef;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSource = arEvent.kHitData.hSourceRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSource, spsourceRef);
        Explosion* pExplosion = spsourceRef.m_pObject ? reinterpret_cast<ExplosionCastable*>(spsourceRef.m_pObject)->AsExplosion() : nullptr;

        bPreventsDamage = reinterpret_cast<KeywordFormReader*>(static_cast<IKeywordFormBase*>(pTarget))->HasKeyword(FUN_1401e2a70(), nullptr);

        if (pExplosion)
        {
            BGSBodyPartData* pBodyPartData = pActor->FUN_140d6fdc0();
            const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>* pLimbs = pExplosion->GetAffectedLimbArray(pActor);
            if (pBodyPartData && pLimbs)
            {
                ExplodedLimbIterator kIter(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data));
                ExplodedLimbIterator kEnd(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data) + pLimbs->size);
                for (; kIter != kEnd; ++kIter)
                {
                    BGSBodyPart* pBodyPart = pBodyPartData->FUN_14055f600((*kIter).eLimb);
                    BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPartData->FUN_14055f600((*kIter).eLimb));
                    if (pInternalPart)
                    {
                        ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                        if (pActorValue && pActorValue->eAVType == 5)
                        {
                            float fDamage = arEvent.kHitData.fHealthDamage;
                            if (fDamage > 0.0f)
                            {
                                unsigned char cHealthPercent = pInternalPart->Data.cHealthPercent;
                                ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
                                float fBaseHealth = reinterpret_cast<ActorValueReader*>(static_cast<ActorValueOwner*>(pActor))->GetBaseActorValue(*rActorValues.pHealth);
                                float fconditionPercent = fDamage / (fBaseHealth * (cHealthPercent * 0.01f)) * 100.0f;

                                TESObjectREFR* pCause = arEvent.GetCause();
                                Actor* pSourceActor = nullptr;
                                if (pCause)
                                    pSourceActor = pCause->cFormType == 0x41 ? static_cast<Actor*>(pCause) : nullptr;
                                BGSObjectInstance causeInstance(pCause, nullptr);
                                BGSObjectInstance unarmedInstance(pSourceActor ? static_cast<PowerArmorActor*>(pSourceActor)->FUN_140dffd80() : BGSObjectInstanceT<TESObjectWEAP>(DAT_1459d6f70, nullptr));
                                const BGSObjectInstance* pWeapon = arEvent.kHitData.Weapon.pObject ? &arEvent.kHitData.Weapon : &unarmedInstance;
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &causeInstance, pWeapon, &fconditionPercent);
                                if (pSourceActor)
                                {
                                    BGSObjectInstance targetInstance(pActor, nullptr);
                                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pSourceActor, &targetInstance, pWeapon, &fconditionPercent);
                                }
                                pActor->FUN_140df7140(2, *pActorValue, -fconditionPercent, pSourceActor);
                            }
                        }
                    }
                    else if (!bPreventsDamage)
                    {
                        DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                    }
                }
            }
        }
        else
        {
            int eLimb = arEvent.kHitData.eDamageLimb;
            if (eLimb != 17 && eLimb != -1)
            {
                BGSBodyPartData* pBodyPartData = pActor->FUN_140d6fdc0();
                BGSBodyPart* pBodyPart = pBodyPartData ? pBodyPartData->FUN_14055f600(eLimb) : nullptr;
                BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPart);
                if (pInternalPart)
                {
                    ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                    if (pActorValue && pActorValue->eAVType == 5)
                    {
                        float flimbDamage = arEvent.kHitData.fLimbDamage;
                        const BGSObjectInstance& rHitWeapon = arEvent.kHitData.Weapon;
                        NiPointer<Actor> spaggressor;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor = arEvent.kHitData.hAggressor;
                        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAggressor, spaggressor);
                        Actor* pAggressor = spaggressor.m_pObject;
                        BGSObjectInstance aggressorInstance(pAggressor, nullptr);
                        BGSObjectInstance unarmedInstance(pAggressor ? static_cast<PowerArmorActor*>(pAggressor)->FUN_140dffd80() : BGSObjectInstanceT<TESObjectWEAP>(DAT_1459d6f70, nullptr));
                        const BGSObjectInstance* pWeapon = rHitWeapon.pObject ? &rHitWeapon : &unarmedInstance;
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &aggressorInstance, pWeapon, &flimbDamage);
                        if (Actor* pAggressorRef = spaggressor.m_pObject)
                        {
                            BGSObjectInstance targetInstance(pActor, nullptr);
                            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pAggressorRef, &targetInstance, pWeapon, &flimbDamage);
                        }
                        pActor->FUN_140df7140(2, *pActorValue, -flimbDamage, spaggressor.m_pObject);
                    }
                }
                else if (pBodyPart && !bPreventsDamage)
                {
                    DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                }
            }
        }
        return BSEventNotifyControl_Continue;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1409d21b0
