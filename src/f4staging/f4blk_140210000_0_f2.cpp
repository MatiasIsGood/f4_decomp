// src/f4staging/f4blk_140210000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1402103f0
namespace f4m_1402103f0 {
class Target_1402103f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual float GetValue();
    virtual void v04(); virtual void v05();
    virtual void Subtract(int mode, void* arg, float amount);
    virtual void v07();
    virtual void Add(void* arg, float amount);
};

struct Owner_1402103f0
{
    char pad00[0x58];
    Target_1402103f0 target;        // 0x58
};

struct Context_1402103f0
{
    Owner_1402103f0* owner;         // 0x00
    bool* negate;                   // 0x08
};

int FUN_1402103f0(Context_1402103f0* ctx, void* arg)
{
    float value = ctx->owner->target.GetValue();
    if (value != 0.0f)
    {
        if (*ctx->negate)
            ctx->owner->target.Subtract(2, arg, -value);
        else
            ctx->owner->target.Add(arg, value);
    }
    return 1;
}
}   // namespace f4m_1402103f0

// @f4 0x140210680
namespace f4m_140210680 {
class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER {
    ACTOR_VALUE_MODIFIER_PERMANENT,
    ACTOR_VALUE_MODIFIER_TEMPORARY,
    ACTOR_VALUE_MODIFIER_DAMAGE,
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo& info, float delta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info, float delta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info);
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);
};

// The reference's actor value interface sits at +0x58.
class ObjectReference {
public:
    ActorValueOwner& GetActorValueOwner() { return *reinterpret_cast<ActorValueOwner*>(reinterpret_cast<uint8_t*>(this) + 0x58); }
};

// Per-value visitor: clears damage from values the reference has a base for.
struct ResetDamageVisitor {
    int FUN_140210680(const ActorValueInfo& arInfo) const;

    ObjectReference& ref;
    const bool& clearDamage;
    const bool& restoreDamage;
};

int ResetDamageVisitor::FUN_140210680(const ActorValueInfo& arInfo) const
{
    float base = ref.GetActorValueOwner().GetBaseActorValue(arInfo);
    if (base != 0.0f) {
        float damage = ref.GetActorValueOwner().GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo);
        if (clearDamage && damage == 0.0f) {
            ref.GetActorValueOwner().ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo, -base);
        } else if (restoreDamage && damage < 0.0f) {
            ref.GetActorValueOwner().RestoreActorValue(arInfo, 1.0f - damage);
        }
    }
    return 1;
}
}   // namespace f4m_140210680

// @f4 0x140210840
namespace f4m_140210840 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class ActorValueInfo;
class Actor;

enum ACTOR_VALUE_MODIFIER {
    kAVMod_Permanent = 0,
    kAVMod_Temporary = 1,
    kAVMod_Damage = 2
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeMod, const ActorValueInfo& arInfo, float afValue);
};

class RefBase : public TESForm {
public:
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
};

class TESObjectREFR : public RefBase, public ActorValueOwner {
public:
    Actor* AsActor() {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }

    const Actor* AsActor() const {
        return cFormType == 0x41 ? reinterpret_cast<const Actor*>(this) : 0;
    }
};

class Actor : public TESObjectREFR {
public:
    bool IsImmobile() const;
};

namespace Workshop {
bool IsMannequin(const TESObjectREFR* apRef);
bool CanProduce(TESObjectREFR& arRef);
}

extern ActorValueInfo* DAT_1459dc670;

inline bool CanClampActor(const TESObjectREFR* apRef) {
    const Actor* pActor = apRef ? apRef->AsActor() : 0;
    if (!pActor || !pActor->IsImmobile()) {
        return true;
    }
    return Workshop::IsMannequin(apRef);
}

template <class T>
struct NiPointer {
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }
};

struct WorkshopValueVisitor {
    NiPointer<TESObjectREFR>& rpSource;
    NiPointer<TESObjectREFR>& rpTarget;

    BSContainer::ForEachResult FUN_140210840(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 0x140210840
BSContainer::ForEachResult WorkshopValueVisitor::FUN_140210840(const ActorValueInfo& arInfo) const {
    float fValue = rpSource->GetBaseActorValue(arInfo);
    if (rpSource->AsActor() && CanClampActor(rpSource)) {
        if (&arInfo == DAT_1459dc670 && fValue > 1.0f) {
            fValue = 1.0f;
        }
    }
    if (fValue != 0.0f) {
        rpTarget->ModBaseActorValue(arInfo, fValue);
        if (!Workshop::CanProduce(*rpSource)) {
            rpTarget->ModActorValue(kAVMod_Damage, arInfo, -fValue);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140210840

// @f4 0x140210c50
namespace f4m_140210c50 {
// addr: 0x140210c50
// src: PC_PDB_2019 0x140210c50
// src: public symbol name, PC_PDB_2019 0x140210c50

struct BGSKeyword_140210c50;
struct ActorValueInfo_140210c50;
struct PowerGrid_140210c50;
struct WorkshopExtraData_140210c50;

extern BGSKeyword_140210c50* DAT_1458df800;
extern ActorValueInfo_140210c50* DAT_1458df838;

struct ActorValue_140210c50
{
    char pad[0x350];
    ActorValueInfo_140210c50* pPowerRequired;
};

ActorValue_140210c50& FUN_14006b1f0() throw();

struct IKeywordFormBase_140210c50
{
    virtual void V00() throw();
    virtual bool HasKeyword(const BGSKeyword_140210c50* keyword, const void* data) const throw();
};

struct ActorValueOwner_140210c50
{
    virtual void V00() throw();
    virtual float GetActorValue(const ActorValueInfo_140210c50& info) const throw();
    virtual void V02() throw();
    virtual float GetBaseActorValue(const ActorValueInfo_140210c50& info) const throw();
};

struct BSHandleRefObject_140210c50
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESForm_140210c50
{
    virtual void V00() throw();
    char pad08[0x18];
};

struct EventSinks_140210c50
{
    virtual void V00() throw();
    char pad38[0x18];
};

struct TESObjectREFR_140210c50 : TESForm_140210c50, BSHandleRefObject_140210c50, EventSinks_140210c50, IKeywordFormBase_140210c50, ActorValueOwner_140210c50
{
};

struct NiPointer_140210c50
{
    TESObjectREFR_140210c50* m_pObject;
    NiPointer_140210c50(TESObjectREFR_140210c50* p) throw() : m_pObject(p) {}
    ~NiPointer_140210c50() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_140210c50* o = m_pObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    TESObjectREFR_140210c50* operator->() const throw() { return m_pObject; }
    operator TESObjectREFR_140210c50*() const throw() { return m_pObject; }
};

bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_140210c50*& out) throw();
PowerGrid_140210c50* FUN_1401f7950(WorkshopExtraData_140210c50* pExtraData, TESObjectREFR_140210c50& ref) throw();

struct WorkshopLambda_140210c50
{
    bool* pResult;
    WorkshopExtraData_140210c50** ppExtraData;
    int FUN_140210c50(const uint32_t& arhItem) const throw();
};

int WorkshopLambda_140210c50::FUN_140210c50(const uint32_t& arhItem) const throw()
{
    TESObjectREFR_140210c50* pRef = 0;
    FUN_14000ac90(&arhItem, pRef);
    NiPointer_140210c50 spitem(pRef);
    if (spitem)
    {
        if (spitem->HasKeyword(DAT_1458df800, 0)
            || (DAT_1458df838 && spitem->GetActorValue(*DAT_1458df838) != 0.0f))
        {
            ActorValueOwner_140210c50* owner = spitem.m_pObject;
            const ActorValueInfo_140210c50& info = *FUN_14006b1f0().pPowerRequired;
            if (owner->GetBaseActorValue(info) > 0.0f)
            {
                bool hasGrid = FUN_1401f7950(*ppExtraData, *spitem) != 0;
                *pResult &= hasGrid;
            }
        }
    }
    return *pResult ? 1 : 0;
}
}   // namespace f4m_140210c50
