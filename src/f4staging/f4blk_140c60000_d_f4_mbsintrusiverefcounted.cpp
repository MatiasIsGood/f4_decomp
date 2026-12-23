// src/f4staging/f4blk_140c60000_d_f4_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

// @f4 0x140c6d4f0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_140c6d4f0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class Actor;
class TESBoundObject;
class EffectItem;
class EffectSetting;
class MagicItem;
class ActiveEffect;
class ActiveEffectList;
class AlchemyItem;
class BGSKeywordForm;
class TaskQueueInterface;
class TESObjectREFR;

namespace MagicSystem {
    enum CastingSource { };
    enum CastingType { };
    enum SpellType { };
}

namespace EffectArchetypes {
    enum ArchetypeID { };
    bool IsFlagSet(ArchetypeID archetype, unsigned int flag);
}

namespace BSContainer {
    enum ForEachResult { FOREACH_STOP = 0, FOREACH_CONTINUE = 1 };
}

class BGSEntryPoint {
public:
    enum ENTRY_POINT { };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer;

template<int Bits, int Shift> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21, 5> {
public:
    unsigned int iBits;
};

template<class HandleType, class ManagerType> class BSPointerHandleManagerInterface;

class HandleManager {
public:
    unsigned char unknown000;
};

template<class T, class H> class BSPointerHandle {
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) { }
    ~BSPointerHandle() { }
    H handle;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

template<> class BSPointerHandleManagerInterface<Actor, HandleManager> {
public:
    static ActorHandle GetHandle(Actor* actor);
};

class BGSKeyword {
public:
    enum KeywordType { };
    bool IsType(KeywordType type) const;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual void vfunc_slot008();
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual BGSKeyword* GetDefaultKeyword() const;
    template<class Functor> void ForEachKeyword(Functor& functor) const;
    unsigned __int64 unknown008;
    BGSKeyword** pKeywords;
    unsigned int uiNumKeywords;
    unsigned int unknown01c;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
};

class EffectSetting {
public:
    unsigned __int64 unknown000;
    unsigned __int64 unknown008;
    unsigned __int64 unknown010;
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    BGSKeywordForm unknown040;
    unsigned int unknown070;
    unsigned int unknown074;
    unsigned __int64 unknown078;
    unsigned __int64 unknown080;
    unsigned __int64 unknown088;
    unsigned __int64 unknown090;
    unsigned __int64 unknown098;
    unsigned __int64 unknown0a0;
    unsigned __int64 unknown0a8;
    unsigned __int64 unknown0b0;
    unsigned __int64 unknown0b8;
    unsigned __int64 unknown0c0;
    unsigned __int64 unknown0c8;
    EffectArchetypes::ArchetypeID unknown0d0;
    unsigned int unknown0d4;
    unsigned __int64 unknown0d8;
    unsigned __int64 unknown0e0;
    unsigned __int64 unknown0e8;
    unsigned int unknown0f0;
    unsigned int unknown0f4;
};

class EffectItem {
public:
    unsigned __int64 unknown000;
    unsigned __int64 unknown008;
    EffectSetting* pEffectSetting;
    // Q14: invented accessors (tested pointer, then field), giving the repeated null test of the setting pointer
    bool Check0f0() const { return pEffectSetting && pEffectSetting->unknown0f0 == 0; }
    bool Check0f4() const { return pEffectSetting && pEffectSetting->unknown0f4 == 0; }
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    float GetFullDuration() const;
    bool Compare(const EffectItem* other) const;
    bool IsHostile();
};

class MagicItem {
public:
    struct Data {
        unsigned int unknown000;
        unsigned char unknown004;
        unsigned char unknown005;
        unsigned short unknown006;
    };
    virtual ~MagicItem();
    virtual void vfunc_slot008();
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual void vfunc_slot038();
    virtual void vfunc_slot040();
    virtual void vfunc_slot048();
    virtual void vfunc_slot050();
    virtual void vfunc_slot058();
    virtual void vfunc_slot060();
    virtual void vfunc_slot068();
    virtual void vfunc_slot070();
    virtual void vfunc_slot078();
    virtual void vfunc_slot080();
    virtual void vfunc_slot088();
    virtual void vfunc_slot090();
    virtual void vfunc_slot098();
    virtual void vfunc_slot0a0();
    virtual void vfunc_slot0a8();
    virtual void vfunc_slot0b0();
    virtual void vfunc_slot0b8();
    virtual void vfunc_slot0c0();
    virtual void vfunc_slot0c8();
    virtual void vfunc_slot0d0();
    virtual void vfunc_slot0d8();
    virtual void vfunc_slot0e0();
    virtual void vfunc_slot0e8();
    virtual void vfunc_slot0f0();
    virtual void vfunc_slot0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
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
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void SetCastingType(MagicSystem::CastingType castingType);
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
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
    virtual const Data* GetData() const;
    virtual Data* GetData();
    virtual unsigned __int64 unknown410();
    bool ShouldAdjustEffects() const;
    EffectItem* GetUsageMonitorEffect();
};

class AlchemyItem : public MagicItem {
};

class TESBoundObject {
public:
    unsigned __int64 unknown000;
    unsigned __int64 unknown008;
    unsigned __int64 unknown010;
    unsigned short unknown018;
    unsigned char unknown01a;
    unsigned char unknown01b;
    unsigned int unknown01c;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    unsigned __int64 unknown040;
    unsigned __int64 unknown048;
    unsigned __int64 unknown050;
    unsigned __int64 unknown058;
    unsigned __int64 unknown060;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    bool WearingObject(TESBoundObject* boundObject, unsigned int* flags) const;
    TESObjectREFRHandle GetHandle();
    unsigned __int64 unknown008;
    unsigned __int64 unknown010;
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    unsigned __int64 unknown040;
    unsigned __int64 unknown048;
    unsigned __int64 unknown050;
    unsigned __int64 unknown058;
    unsigned __int64 unknown060;
    unsigned __int64 unknown068;
    unsigned __int64 unknown070;
    unsigned __int64 unknown078;
    unsigned __int64 unknown080;
    unsigned __int64 unknown088;
    unsigned __int64 unknown090;
    unsigned __int64 unknown098;
    unsigned __int64 unknown0a0;
    unsigned __int64 unknown0a8;
    unsigned __int64 unknown0b0;
    unsigned __int64 unknown0b8;
    unsigned __int64 unknown0c0;
    unsigned __int64 unknown0c8;
    unsigned __int64 unknown0d0;
    unsigned __int64 unknown0d8;
    unsigned __int64 unknown0e0;
    unsigned __int64 unknown0e8;
    unsigned __int64 unknown0f0;
    unsigned __int64 unknown0f8;
    unsigned __int64 unknown100;
    unsigned __int64 unknown108;
};


class MagicTarget {
public:
    struct AddTargetData;
    struct SpellDispelData;
    struct IPostCreationModification {
        virtual ~IPostCreationModification();
        virtual void unknown008(ActiveEffect* effect);
    };
    struct ResultsCollector;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect() const;
    virtual ActiveEffectList* GetActiveEffectList();
    virtual float CheckResistance(const MagicItem* spell, EffectItem* effectItem, TESBoundObject* source) const;
    virtual void EffectAdded(ActiveEffect* effect);
    virtual void EffectRemoved(ActiveEffect* effect);
    virtual void EffectActiveStatusChanged(ActiveEffect* effect);
    virtual bool CheckAbsorb(Actor* actor, MagicItem* spell, const EffectItem* effectItem);
    bool CheckAddEffect(const AddTargetData& data);
    bool IsAddicted(AlchemyItem* item);
    void Dispel(const MagicItem* spell, ActorHandle caster, const TESBoundObject* source, const EffectItem* effectItem, MagicSystem::CastingSource castingSource);
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    unsigned char unknown011;
    unsigned short unknown012;
    unsigned int unknown014;
};

class Actor : public TESObjectREFR, public MagicTarget {
};

namespace ActiveEffectFactory {
    struct CheckTargetArgs {
        MagicTarget* pTarget;
        Actor* pCaster;
        float fMagnitude;
        EffectSetting* pEffectSetting;
        MagicItem* pSpell;
        bool bDualCast;
        unsigned char unknown029;
        unsigned short unknown02a;
        int eFailReason;
        CheckTargetArgs() : pTarget(0), pCaster(0), fMagnitude(1.0f), pEffectSetting(0), pSpell(0), bDualCast(false), eFailReason(0)
        {
        }
        CheckTargetArgs(MagicTarget* target, Actor* caster, float magnitude, EffectSetting* setting, MagicItem* spell)
            : pTarget(target), pCaster(caster), fMagnitude(magnitude), pEffectSetting(setting), pSpell(spell), bDualCast(false), eFailReason(0)
        {
        }
    };
    ActiveEffect* Activate(Actor* caster, MagicSystem::CastingSource castingSource, MagicItem* spell, EffectItem* effectItem, TESBoundObject* source, bool flag);
    void ReportAddTargetFailure(const CheckTargetArgs& args);
}

struct MagicTarget::AddTargetData {
    Actor* pCaster;
    MagicItem* pSpell;
    EffectItem* pEffectItem;
    TESBoundObject* pSource;
    IPostCreationModification* pCallback;
    ResultsCollector* pResultsCollector;
    NiPoint3 ExplosionLocation;
    float fMagnitude;
    MagicSystem::CastingSource eCastingSource;
    bool bAreaTarget;
    bool bDualCast;
    bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude) const;
};

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* caster, MagicTarget* target);
    virtual void vfunc_slot010();
    virtual void vfunc_slot018();
    virtual void vfunc_slot020();
    virtual void vfunc_slot028();
    virtual void vfunc_slot030();
    virtual void vfunc_slot038();
    virtual void vfunc_slot040();
    virtual void vfunc_slot048();
    virtual void vfunc_slot050();
    virtual void vfunc_slot058();
    virtual void vfunc_slot060();
    virtual void vfunc_slot068();
    virtual void vfunc_slot070();
    virtual void vfunc_slot078();
    virtual void vfunc_slot080();
    virtual void vfunc_slot088();
    virtual void vfunc_slot090();
    virtual void vfunc_slot098();
    virtual bool vfunc_slot0a0();
    unsigned int unknown00c;
    unsigned __int64 unknown010;
    unsigned __int64 unknown018;
    unsigned __int64 unknown020;
    unsigned __int64 unknown028;
    unsigned __int64 unknown030;
    unsigned __int64 unknown038;
    unsigned __int64 unknown040;
    const MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    unsigned __int64 unknown068;
    unsigned __int64 unknown070;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    unsigned __int64 unknown088;
    MagicSystem::CastingSource eCastingSource;
    float GetMagnitude() const;
    EffectSetting* QEffectSetting() const;
    void SetExplosionLocation(const NiPoint3& location);
    void Adjust(float magnitude, bool flag);
    bool IsCaster(const Actor* actor) const;
    void Restart();
    bool HasKeyword(const BGSKeyword* keyword) const;
    void Dispel(bool force);
    template<class T> void ResetMagnitude(float magnitude, Actor* caster, T* callback);
};

template<> class BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) { }
    BSTSmartPointer(ActiveEffect* ptr) : pPtr(ptr) { if (pPtr) Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) Release(pPtr); }
    static void Acquire(ActiveEffect* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(ActiveEffect* apPtr) { if (apPtr->DecRef() == 0) delete apPtr; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        ActiveEffect* pNew = arOther.pPtr;
        if (pNew != pPtr) {
            ActiveEffect* pOld = pPtr;
            if (pNew)
                Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                Release(pOld);
        }
        return *this;
    }
    ActiveEffect* operator->() const { return pPtr; }
    operator ActiveEffect*() const { return pPtr; }
    ActiveEffect* pPtr;
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator : public BSTArrayIteratorBase {
        T* p;
        iterator(T* ap) : p(ap) {}
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(size == 0 ? 0 : reinterpret_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : reinterpret_cast<T*>(data) + size); }
    // Q14: the container walk's body, visible in the unit so the functor's address is seen not to escape
    template<class Functor> BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult eResult = functor(*it);
            if (eResult != BSContainer::FOREACH_CONTINUE)
                return eResult;
        }
        return BSContainer::FOREACH_CONTINUE;
    }
};

class ActiveEffectList : public BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> {
public:
    unsigned char unknown018;
};

class TaskQueueInterface {
public:
    void QueueAddActiveEffect(TESObjectREFRHandle handle, ActiveEffect& effect);
    unsigned __int64 unknown000;
    unsigned __int64 unknown008;
    unsigned __int64 unknown010;
};

extern TaskQueueInterface* DAT_145ac64f0;

class KeywordDispelFunctor {
public:
    KeywordDispelFunctor(ActiveEffect* effect) : spEffect(effect), pKeyword(0) { }
    // Q14: stand-in for the functor's own bodies (same unit), reading what the real ones read
    void operator()(BGSKeyword* apKeyword)
    {
        if (spEffect->pTarget) {
            pKeyword = apKeyword;
            ActiveEffectList* pList = spEffect->pTarget->GetActiveEffectList();
            if (pList) {
                ++pList->unknown018;
                pList->ForEach(*this);
                --pList->unknown018;
            }
        }
    }
    BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect)
    {
        if (arEffect.pPtr != spEffect.pPtr && arEffect->HasKeyword(pKeyword))
            arEffect->Dispel(true);
        return BSContainer::FOREACH_CONTINUE;
    }
    ActiveEffectPtr spEffect;
    BGSKeyword* pKeyword;
};

// Q14: stand-in for the keyword walk (same unit), reading what the real one reads
template<class Functor> inline void BGSKeywordForm::ForEachKeyword(Functor& functor) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i) {
        BGSKeyword* pKeyword = pKeywords[i];
        if (pKeyword && pKeyword->IsType((BGSKeyword::KeywordType)0x12))
            functor(pKeyword);
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault && pDefault->IsType((BGSKeyword::KeywordType)0x12))
        functor(pDefault);
}

namespace {
    struct HasSameUsageEffect {
        // Q14: stand-in for the functor's own body (same unit), reading what the real one reads
        HasSameUsageEffect(EffectItem* apEntry) : entry(apEntry), found() { }
        BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect)
        {
            if (arEffect && arEffect->pEffect == entry) {
                found = arEffect;
                return BSContainer::FOREACH_STOP;
            }
            return BSContainer::FOREACH_CONTINUE;
        }
        EffectItem* entry;
        ActiveEffectPtr found;
    };
    struct ResetElapsedTimeMatchingEffects {
        const MagicTarget::AddTargetData* pData;
        float fMagnitude;
        bool bFound;
        BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect);
    };

    // Q14: stand-in for the functor's own body (same unit), reading what the real one reads
    inline BSContainer::ForEachResult ResetElapsedTimeMatchingEffects::operator()(const ActiveEffectPtr& arEffect)
    {
        if (arEffect && ((arEffect->uiFlags >> 18) & 1) == 0 && arEffect->pSpell == pData->pSpell) {
            if (!arEffect->vfunc_slot0a0() || (pData->eCastingSource == arEffect->eCastingSource && pData->pSource == arEffect->pSource)) {
                if (!pData->pCaster || arEffect->IsCaster(pData->pCaster)) {
                    if (!pData->pEffectItem->Compare(arEffect->pEffect)) {
                        arEffect->Restart();
                        bFound = true;
                        if ((arEffect->QEffectSetting()->unknown070 >> 5) & 1)
                            arEffect->ResetMagnitude(fMagnitude, pData->pCaster, pData->pCallback);
                    }
                }
            }
        }
        return BSContainer::FOREACH_CONTINUE;
    }

    float CalcEffectiveMagnitude(EffectItem* effectItem);
}

// src: PC_PDB_2019 0x140c6d4f0
bool MagicTarget::CheckAddEffect(const AddTargetData& arData)
{
    bool bResult = false;
    float fMagnitude;
    if (arData.pSpell->ShouldAdjustEffects())
        fMagnitude = CheckResistance(arData.pSpell, arData.pEffectItem, arData.pSource);
    else
        fMagnitude = 1.0f;

    ActiveEffectFactory::CheckTargetArgs args;
    args.pTarget = this;
    args.pCaster = arData.pCaster;
    EffectSetting* pSetting = arData.pEffectItem ? arData.pEffectItem->pEffectSetting : 0;
    args.pEffectSetting = pSetting;
    args.pSpell = arData.pSpell;
    args.fMagnitude = arData.fMagnitude;
    args.bDualCast = arData.bDualCast;

    if (!arData.CheckAddEffect(args, fMagnitude))
        goto fail;

    EffectItem* pUsageEffect = arData.pSpell->GetUsageMonitorEffect();
    if (arData.pEffectItem == pUsageEffect) {
        if (arData.pSpell->GetSpellType() == (MagicSystem::SpellType)7 && IsAddicted(static_cast<AlchemyItem*>(arData.pSpell)))
            goto fail;
        HasSameUsageEffect visitor(pUsageEffect);
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ++pList->unknown018;
            pList->ForEach(visitor);
            --pList->unknown018;
            if (visitor.found) {
                visitor.found->fMagnitude = visitor.found->GetMagnitude() + CalcEffectiveMagnitude(arData.pEffectItem);
                visitor.found->fElapsedSeconds = 0.0f;
                bResult = true;
                goto done;
            }
        }
    }

    float fnewduration = 0.0f;
    MagicSystem::SpellType eSpellType = arData.pSpell->GetSpellType();
    if ((eSpellType == (MagicSystem::SpellType)10 || eSpellType == (MagicSystem::SpellType)7) && MagicTargetIsActor()) {
        Actor* pActor = static_cast<Actor*>(this);
        if (pActor && arData.pEffectItem) {
            fnewduration = arData.pEffectItem->GetFullDuration();
            BGSEntryPoint::ENTRY_POINT eEntryPoint = eSpellType != (MagicSystem::SpellType)10 ? (BGSEntryPoint::ENTRY_POINT)13 : (BGSEntryPoint::ENTRY_POINT)12;
            if (eEntryPoint == (BGSEntryPoint::ENTRY_POINT)12 || !arData.pEffectItem->IsHostile())
                BGSEntryPoint::HandleEntryPoint(eEntryPoint, pActor, &fnewduration);
        }
    }

    bool bDispel = arData.pEffectItem ? !EffectArchetypes::IsFlagSet(arData.pEffectItem->pEffectSetting->unknown0d0, 0x10) : false;

    bool bWorn;
    if (arData.pSource && arData.pEffectItem && eSpellType == (MagicSystem::SpellType)6 && arData.pEffectItem->Check0f0() && arData.pEffectItem->Check0f4() && (arData.pSource->unknown01a == 0x2d || GetTargetStatsObject()->WearingObject(arData.pSource, 0)))
        bWorn = true;
    else
        bWorn = false;

    if (!bWorn && (arData.pSpell->GetCastingType() == (MagicSystem::CastingType)2 || (arData.pSpell->GetSpellType() == (MagicSystem::SpellType)6 && (arData.pSpell->GetData()->unknown004 & 4)))) {
        ResetElapsedTimeMatchingEffects visitor;
        visitor.pData = &arData;
        visitor.fMagnitude = fMagnitude;
        visitor.bFound = false;
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ++pList->unknown018;
            pList->ForEach(visitor);
            --pList->unknown018;
        }
        if (visitor.bFound) {
            bResult = true;
            goto done;
        }
    } else if (bDispel) {
        Dispel(arData.pSpell, BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(arData.pCaster), arData.pSource, arData.pEffectItem, (MagicSystem::CastingSource)4);
    }

    if (!CanAddActiveEffect())
        goto fail;

    MagicTarget* pTarget = this;
    if (arData.pEffectItem && EffectArchetypes::IsFlagSet(arData.pEffectItem->pEffectSetting->unknown0d0, 0x200)) {
        if (arData.pCaster)
            pTarget = static_cast<MagicTarget*>(arData.pCaster);
    }

    ActiveEffect* pEffect = ActiveEffectFactory::Activate(arData.pCaster, arData.eCastingSource, arData.pSpell, arData.pEffectItem, arData.pSource, bWorn);
    if (!pEffect)
        goto fail;
    {
    ActiveEffectPtr spEffect = pEffect;
    pEffect->SetExplosionLocation(arData.ExplosionLocation);
    if (arData.pCallback)
        arData.pCallback->unknown008(pEffect);
    pEffect->pTarget = pTarget;
    pEffect->Adjust(fMagnitude, false);
    pEffect->AdjustForPerks(arData.pCaster, this);

    EffectSetting* pEffectSetting = pEffect->QEffectSetting();
    bool bFlag = ((pEffectSetting->unknown070 >> 8) & 1) != 0;
    if (bFlag) {
        KeywordDispelFunctor dispelEffects(pEffect);
        pEffect->QEffectSetting()->unknown040.ForEachKeyword(dispelEffects);
    }

    TESObjectREFR* pRef = 0;
    if (MagicTargetIsActor())
        pRef = static_cast<Actor*>(this);
    if (!pRef)
        pRef = GetTargetStatsObject();
    if (pRef) {
        TaskQueueInterface* pQueue = DAT_145ac64f0;
        pQueue->QueueAddActiveEffect(pRef->GetHandle(), *pEffect);
    }
    bResult = true;
    goto done;
    }
fail:
    ActiveEffectFactory::ReportAddTargetFailure(args);
done:
    return bResult;
}
}   // namespace f4m_140c6d4f0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
