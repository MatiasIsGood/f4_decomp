// src/f4staging/f4blk_140890000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"

// @f4 0x14089d230
namespace f4m_14089d230 {
class HandleManager;

enum PROCESS_TYPE { PROCESS_HIGH };

struct EquippedObject {
    char equippedData[0x28];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};

class TESForm {
public:
    virtual ~TESForm();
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
    virtual const EquippedObject* unresolved_vfunc_92() const;
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

class AIProcess {
public:
    bool IsInCombatFurniture() const;
    bool DoesFadeProhibitAction() const;
};

struct LOADED_REF_DATA;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xf0 - 0x30];
    LOADED_REF_DATA *pLoadedData;
    char referenceTail[0x110 - 0xf8];
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    char magicTargetData[0x10];
};

class ActorState {
public:
    virtual ~ActorState();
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
    virtual int unresolved_vfunc_36() const;
    char actorStateData[0x8];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char actorPad0[0x2d0 - 0x138];
    unsigned uFlags;
    char actorPad1[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
    char actorPad2[0x440 - 0x308];
    unsigned uiMoreFlags;
    bool HasFlag(unsigned bit) const { return (uFlags >> bit) & 1; }
    bool HasMoreFlag(unsigned bit) const { return (uiMoreFlags >> bit) & 1; }
    bool IsKnockedOut() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ~ActorRef() {}
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.value) {
            ActorManager::GetSmartPointer(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    char combatEventSource[0x68];
    unsigned hAttacker, hTarget;
    char controllerState[0x178 - 0x70];
    Actor *spCachedAttacker, *spCachedTarget;
    bool bFirstUpdate, bStopCombat, bStoppingCombat, bPaused, bInactive;
    bool CheckShouldUpdate();
    ActorSource Attacker() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

extern bool DAT_1437559f0;
extern PROCESS_TYPE FUN_140db8920(const Actor *self);

// src: PC_PDB_2019 0x14089d230
bool CombatController::CheckShouldUpdate() {
    bool result = true;
    ActorRef spattacker(Attacker());
    Actor *attacker = spattacker.actor;
    Actor *pheld = spattacker.held.ptr;
    if (DAT_1437559f0 && !bStoppingCombat && !bInactive && attacker->HasFlag(1) &&
        (attacker->pLoadedData || FUN_140db8920(attacker)) &&
        (!static_cast<ActorState *>(attacker)->unresolved_vfunc_36() || attacker->pCurrentProcess->IsInCombatFurniture()) &&
        !attacker->IsKnockedOut() && !attacker->HasFlag(31) &&
        !attacker->pCurrentProcess->DoesFadeProhibitAction()) {
        if (attacker->HasMoreFlag(3)) {
            if (attacker->unresolved_vfunc_92() && !attacker->unresolved_vfunc_92()->HasFlag(2))
                result = false;
        }
    } else {
        result = false;
    }
    if (pheld)
        pheld->Release();
    return result;
}
}   // namespace f4m_14089d230

// @f4 0x14089db20
namespace f4m_14089db20 {
class ForwardTarget;

void* FUN_14108cef0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x48.
struct ForwardOwner48 {
    char unk00[0x48];
    ForwardTarget* target;  // 48
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_14089db20(ForwardOwner48* owner)
{
    return FUN_14108cef0(owner->target);
}
}   // namespace f4m_14089db20

// @f4 0x14089db30
namespace f4m_14089db30 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern ActorHandle DAT_1438cce04;

template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    void release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ActorHandle&, NiPointer<T>&);
};

struct AttackerRef
{
    Actor* cached;
    ActorHandle handle;

    __forceinline Actor* get() const
    {
        // Q14: Keep the borrowed result beside the smart pointer across the release.
        struct Lookup
        {
            NiPointer<Actor> actor;
            Actor* result;
        } lookup;
        if (!handle.iBits)
            return cached;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, lookup.actor);
        Actor* actor = lookup.actor.m_pObject;
        lookup.result = actor;
        if (actor)
        {
            lookup.actor.release();
            actor = lookup.result;
        }
        return actor;
    }
};

class CombatState
{
public:
    void FUN_14108cda0(class Projectile*);
};

class CombatAimController
{
public:
    uint8_t unknown00[0x30];
    unsigned int field30;
    unsigned int field34;

    static unsigned MakeID(const TESForm* form, unsigned source)
    {
        // Q14: Merge the low 24 form ID bits without masking the incoming source.
        union SourceID
        {
            unsigned bits;
            struct
            {
                unsigned slot : 8;
                unsigned formID : 24;
            } parts;
        } id = {source};
        id.parts.formID |= form->GetFormID();
        return id.bits;
    }

    bool HasFlag(unsigned bit) const { return (field34 >> bit) & 1; }
    bool MissingFlag(unsigned bit) const { return (~(field34 >> bit)) & 1; }
};

// src: PC_PDB_2019 0x14089db30 (Projectile layout)
class MagicItem : public TESForm {};
class TESObjectWEAP : public TESForm {};
template<class T> class BGSObjectInstanceT
{
public:
    T* pForm;
    uint8_t unknown08[8];
};

class Projectile
{
public:
    uint8_t unknown000[0x1c8];
    MagicItem* pSpell;
    unsigned int eCastingSource;
    uint8_t unknown1d4[0x64];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    uint8_t unknown248[8];
    unsigned int EquipIndex;
    uint8_t unknown254[0x1c];
};

class CombatProjectileFiredEvent
{
public:
    CombatProjectileFiredEvent(Actor* actor, Projectile* projectile)
        : pAttacker(actor), pProjectile(projectile) {}

    Actor* pAttacker;
    Projectile* pProjectile;
};

class CombatEventSource
{
protected:
    uint8_t unknown00[0x40];
    template<class T> bool NotifyInternal(const T& event);
};

// src: PC_PDB_2019 0x14089db30 (CombatController layout)
class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    uint8_t unknown050[0x18];
    ActorHandle hAttacker;
    uint8_t unknown06c[0x2c];
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    uint8_t unknown0b0[0xc8];
    NiPointer<Actor> spCachedAttacker;
    uint8_t unknown180[0x10];

    AttackerRef GetAttacker() const
    {
        ActorHandle handle = hAttacker;
        Actor* cached = spCachedAttacker.m_pObject;
        AttackerRef ref;
        ref.cached = cached;
        const ActorHandle& chosen = cached ? DAT_1438cce04 : handle;
        ref.handle.iBits = chosen.iBits;
        return ref;
    }

    CombatAimController* ControllerAt(size_t index) const
    {
        return static_cast<CombatAimController**>(AimControllerArray.data)[index];
    }

    __forceinline unsigned FindController(unsigned id) const
    {
        unsigned found = ~0u;
        // Q14: Signed indexing with the array's unsigned bound.
        for (int i = 0; static_cast<unsigned>(i) < AimControllerArray.size && found == ~0u; ++i)
        {
            CombatAimController* controller = ControllerAt(i);
            if (controller->field30 == id && controller->MissingFlag(1) && controller->HasFlag(0)
                && !controller->HasFlag(14) && !controller->HasFlag(4))
                found = i;
        }
        return found;
    }

    void FiredProjectile(Projectile* apProjectile);
};

// src: PC_PDB_2019 0x14089db30
void CombatController::FiredProjectile(Projectile* apProjectile)
{
    pCombatState->FUN_14108cda0(apProjectile);
    NotifyInternal<const CombatProjectileFiredEvent>(CombatProjectileFiredEvent(GetAttacker().get(), apProjectile));

    unsigned id = ~0u;
    if (apProjectile->WeaponSource.pForm)
        id = CombatAimController::MakeID(apProjectile->WeaponSource.pForm, apProjectile->EquipIndex);
    else if (apProjectile->pSpell)
        id = CombatAimController::MakeID(apProjectile->pSpell, apProjectile->eCastingSource);

    unsigned index = id < ~0u ? FindController(id) : ~0u;
    if (index < AimControllerArray.size)
    {
        // Q14: Query the flag through the array before updating the selected controller.
        CombatAimController* controller = ControllerAt(index);
        if (!ControllerAt(index)->HasFlag(10))
            controller->field34 &= ~0x40u;
    }
}
}   // namespace f4m_14089db30

// @f4 0x14089dcd0
namespace f4m_14089dcd0 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class Actor
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject refObj;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle DAT_1438cce04;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(arHandle)
    {}

    operator T*() const
    {
        struct Holder
        {
            NiPointer<T> spObject;
            T* pObject;
        } h;
        if (hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, h.spObject);
            T* p = h.spObject.m_pObject;
            h.pObject = p;
            if (p)
            {
                p->refObj.DecRefCount();
                p = h.pObject;
            }
            return p;
        }
        return pObject;
    }
};

class CombatMeleeAttackEvent
{
public:
    CombatMeleeAttackEvent(Actor* apAttacker, Actor* apTarget)
        : pAttacker(apAttacker)
        , pTarget(apTarget)
    {}

    Actor* pAttacker;
    Actor* pTarget;
};

class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);

    Block64 blk00;
};

class CombatState;
void FUN_14108cdd0(CombatState* apState);

class CombatController : public CombatEventSource
{
public:
    void PerformedMeleeAttack(Actor* apTarget);

    unsigned long long unk40;
    CombatState* pCombatState;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    ActorHandle hAttacker;
    unsigned int unk6c;
    Block64 blk70;
    Block64 blkb0;
    Block64 blkf0;
    Block64 blk130;
    unsigned long long unk170;
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        ActorHandle h = GetAttackerHandle(); return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, spCachedAttacker.m_pObject ? DAT_1438cce04 : h);
    }
};

// src: PC_PDB_2019 0x14089dcd0
void CombatController::PerformedMeleeAttack(Actor* apTarget)
{
    FUN_14108cdd0(pCombatState);
    const CombatMeleeAttackEvent event(GetAttacker(), apTarget);
    NotifyInternal<const CombatMeleeAttackEvent>(event);
}
}   // namespace f4m_14089dcd0

// @f4 0x14089dd90
namespace f4m_14089dd90 {
class ForwardTarget;

void* FUN_14108cdf0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x48.
struct ForwardOwner48 {
    char unk00[0x48];
    ForwardTarget* target;  // 48
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_14089dd90(ForwardOwner48* owner)
{
    return FUN_14108cdf0(owner->target);
}
}   // namespace f4m_14089dd90

// @f4 0x14089dda0
namespace f4m_14089dda0 {
class ForwardedTarget;

// src: reasoned name. An object forwarding to the target it holds at +0x48.
struct ForwardingOwner48 {
    char unk00[0x48];
    ForwardedTarget* target;  // 48
};

void FUN_14108ce70(ForwardedTarget* target, void* a, void* b, void* c, bool flag);  // the target's handler

// src: reasoned name (a forwarder). Hands all arguments to the held target's handler.
void FUN_14089dda0(ForwardingOwner48* owner, void* a, void* b, void* c, bool flag)
{
    FUN_14108ce70(owner->target, a, b, c, flag);
}
}   // namespace f4m_14089dda0

// @f4 0x14089ddc0
namespace f4m_14089ddc0 {
class RefreshedChild;
class LinkedPart;

// src: reasoned name. A child object refreshed in turn.
class RefreshedChild {
public:
    void FUN_140ff0a80();
};

// src: reasoned name. The part at +0x48 that is reset first.
class LinkedPart {
public:
    void FUN_14108cf70();
};

// src: reasoned name. A state block whose float at +0x1ac is cleared to -1.
struct StateBlock {
    char unk000[0x1ac];
    float value;  // 1ac
};

// A BSTArray of child pointers.
struct ChildArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An owner with a linked part at +0x48, a state block at +0x50 and children at +0x98.
class RefreshOwner {
public:
    void FUN_1408a2910();  // finishes the refresh
    void FUN_14089ddc0();

    char unk00[0x48];
    LinkedPart* part;   // 48
    StateBlock* state;   // 50
    char unk58[0x98 - 0x58];
    ChildArray children;  // 98
};

// Resets the part and the state value, refreshes every child, then finishes.
void RefreshOwner::FUN_14089ddc0()
{
    part->FUN_14108cf70();
    state->value = -1.0f;
    RefreshedChild** it = children.size == 0 ? 0 : static_cast<RefreshedChild**>(children.data);
    RefreshedChild** end = children.size == 0 ? 0 : static_cast<RefreshedChild**>(children.data) + children.size;
    for (; it != end; ++it) {
        (*it)->FUN_140ff0a80();
    }
    FUN_1408a2910();
}
}   // namespace f4m_14089ddc0

// @f4 0x14089de40
namespace f4m_14089de40 {
// src: PC_PDB_2019 0x14089de40

class CombatGroup;
class CombatManager;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw() {}
    virtual void DeleteThis() throw() {}

    volatile long m_uiRefCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    virtual void vf000() = 0; virtual void vf001() = 0; virtual void vf002() = 0; virtual void vf003() = 0;
    virtual void vf004() = 0; virtual void vf005() = 0; virtual void vf006() = 0; virtual void vf007() = 0;
    virtual void vf008() = 0; virtual void vf009() = 0; virtual void vf010() = 0; virtual void vf011() = 0;
    virtual void vf012() = 0; virtual void vf013() = 0; virtual void vf014() = 0; virtual void vf015() = 0;
    virtual void vf016() = 0; virtual void vf017() = 0; virtual void vf018() = 0; virtual void vf019() = 0;
    virtual void vf020() = 0; virtual void vf021() = 0; virtual void vf022() = 0; virtual void vf023() = 0;
    virtual void vf024() = 0; virtual void vf025() = 0; virtual void vf026() = 0; virtual void vf027() = 0;
    virtual void vf028() = 0; virtual void vf029() = 0; virtual void vf030() = 0; virtual void vf031() = 0;
    virtual void vf032() = 0; virtual void vf033() = 0; virtual void vf034() = 0; virtual void vf035() = 0;
    virtual void vf036() = 0; virtual void vf037() = 0; virtual void vf038() = 0; virtual void vf039() = 0;
    virtual void vf040() = 0; virtual void vf041() = 0; virtual void vf042() = 0; virtual void vf043() = 0;
    virtual void vf044() = 0; virtual void vf045() = 0; virtual void vf046() = 0; virtual void vf047() = 0;
    virtual void vf048() = 0; virtual void vf049() = 0; virtual void vf050() = 0; virtual void vf051() = 0;
    virtual void vf052() = 0; virtual void vf053() = 0; virtual void vf054() = 0; virtual void vf055() = 0;
    virtual void vf056() = 0; virtual void vf057() = 0; virtual void vf058() = 0; virtual void vf059() = 0;
    virtual void vf060() = 0; virtual void vf061() = 0; virtual void vf062() = 0; virtual void vf063() = 0;
    virtual void vf064() = 0; virtual void vf065() = 0; virtual void vf066() = 0; virtual void vf067() = 0;
    virtual void vf068() = 0; virtual void vf069() = 0; virtual void vf070() = 0; virtual void vf071() = 0;
    virtual void vf072() = 0; virtual void vf073() = 0; virtual void vf074() = 0; virtual void vf075() = 0;
    virtual void vf076() = 0; virtual void vf077() = 0; virtual void vf078() = 0; virtual void vf079() = 0;
    virtual void vf080() = 0; virtual void vf081() = 0; virtual void vf082() = 0; virtual void vf083() = 0;
    virtual void vf084() = 0; virtual void vf085() = 0; virtual void vf086() = 0; virtual void vf087() = 0;
    virtual void vf088() = 0; virtual void vf089() = 0; virtual void vf090() = 0; virtual void vf091() = 0;
    virtual void vf092() = 0; virtual void vf093() = 0; virtual void vf094() = 0; virtual void vf095() = 0;
    virtual void vf096() = 0; virtual void vf097() = 0; virtual void vf098() = 0; virtual void vf099() = 0;
    virtual void vf100() = 0; virtual void vf101() = 0; virtual void vf102() = 0; virtual void vf103() = 0;
    virtual void vf104() = 0; virtual void vf105() = 0; virtual void vf106() = 0; virtual void vf107() = 0;
    virtual void vf108() = 0; virtual void vf109() = 0; virtual void vf110() = 0; virtual void vf111() = 0;
    virtual void vf112() = 0; virtual void vf113() = 0; virtual void vf114() = 0; virtual void vf115() = 0;
    virtual void vf116() = 0; virtual void vf117() = 0; virtual void vf118() = 0; virtual void vf119() = 0;
    virtual void vf120() = 0; virtual void vf121() = 0; virtual void vf122() = 0; virtual void vf123() = 0;
    virtual void vf124() = 0; virtual void vf125() = 0; virtual void vf126() = 0; virtual void vf127() = 0;
    virtual void vf128() = 0; virtual void vf129() = 0; virtual void vf130() = 0; virtual void vf131() = 0;
    virtual void vf132() = 0; virtual void vf133() = 0; virtual void vf134() = 0; virtual void vf135() = 0;
    virtual void vf136() = 0; virtual void vf137() = 0; virtual void vf138() = 0; virtual void vf139() = 0;
    virtual void vf140() = 0; virtual void vf141() = 0; virtual void vf142() = 0; virtual void vf143() = 0;
    virtual void vf144() = 0; virtual void vf145() = 0; virtual void vf146() = 0; virtual void vf147() = 0;
    virtual void vf148() = 0; virtual void vf149() = 0; virtual void vf150() = 0; virtual void vf151() = 0;
    virtual void vf152() = 0; virtual void vf153() = 0; virtual void vf154() = 0; virtual void vf155() = 0;
    virtual void vf156() = 0; virtual void vf157() = 0; virtual void vf158() = 0; virtual void vf159() = 0;
    virtual void vf160() = 0; virtual void vf161() = 0; virtual void vf162() = 0; virtual void vf163() = 0;
    virtual void vf164() = 0; virtual void vf165() = 0; virtual void vf166() = 0; virtual void vf167() = 0;
    virtual void vf168() = 0; virtual void vf169() = 0; virtual void vf170() = 0; virtual void vf171() = 0;
    virtual void vf172() = 0; virtual void vf173() = 0; virtual void vf174() = 0; virtual void vf175() = 0;
    virtual void vf176() = 0; virtual void vf177() = 0; virtual void vf178() = 0; virtual void vf179() = 0;
    virtual void vf180() = 0; virtual void vf181() = 0; virtual void vf182() = 0; virtual void vf183() = 0;
    virtual void vf184() = 0; virtual void vf185() = 0; virtual void vf186() = 0; virtual void vf187() = 0;
    virtual void vf188() = 0; virtual void vf189() = 0; virtual void vf190() = 0; virtual void vf191() = 0;
    virtual void vf192() = 0; virtual void vf193() = 0; virtual void vf194() = 0; virtual void vf195() = 0;
    virtual void vf196() = 0; virtual void vf197() = 0; virtual void vf198() = 0; virtual void vf199() = 0;
    virtual void vf200() = 0; virtual void vf201() = 0; virtual void vf202() = 0; virtual void vf203() = 0;
    virtual void vf204() = 0; virtual void vf205() = 0; virtual void vf206() = 0; virtual void vf207() = 0;
    virtual void vf208() = 0; virtual void vf209() = 0; virtual void vf210() = 0; virtual void vf211() = 0;
    virtual void vf212() = 0; virtual void vf213() = 0; virtual void vf214() = 0; virtual void vf215() = 0;
    virtual void vf216() = 0; virtual void vf217() = 0; virtual void vf218() = 0; virtual void vf219() = 0;
    virtual void vf220() = 0; virtual void vf221() = 0; virtual void vf222() = 0; virtual void vf223() = 0;
    virtual void vf224() = 0; virtual void vf225() = 0; virtual void vf226() = 0; virtual void vf227() = 0;
    virtual void vf228() = 0; virtual void vf229() = 0; virtual void vf230() = 0; virtual void vf231() = 0;
    virtual void vf232() = 0; virtual void vf233() = 0; virtual void vf234() = 0; virtual void vf235() = 0;
    virtual void vf236() = 0; virtual void vf237() = 0; virtual void vf238() = 0; virtual void vf239() = 0;
    virtual void vf240() = 0; virtual void vf241() = 0;
    virtual CombatGroup* GetCombatGroup() throw() = 0;

    uint8_t pad08[0x18];
    BSHandleRefObject kRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->kRefCount.DecRefCount();
        }
    }
    T* m_pObject;
};

struct ActorHandle {
    uint32_t uiHandle;
};

struct RawActorPtr {
    Actor* m_pObject;
};

struct AttackerPair {
    RawActorPtr kTemp;
    Actor* pActor;
};

struct CachedHandlePair {
    Actor* pCached;
    ActorHandle hHandle;
};

extern "C" {
extern Actor* DAT_145aa4388;
extern ActorHandle DAT_1438cce04;
extern CombatManager* DAT_1459d9dc8;
bool FUN_140023870(const ActorHandle& arHandle, RawActorPtr& arPtr);
CombatGroup* FUN_141086ff0(CombatManager* apMgr, Actor* apAttacker);
bool FUN_141025d50(CombatGroup* apGroup, Actor* apTarget);
}

class CombatController {
public:
    void AddTarget(Actor* apTarget);

    uint8_t pad00[0x40];
    CombatGroup* pCombatGroup;
    uint8_t pad48[0x20];
    ActorHandle hAttacker;
    uint8_t pad6C[0x10C];
    NiPointer<Actor> spCachedAttacker;
};

// src: PC_PDB_2019 0x14089de40
void CombatController::AddTarget(Actor* apTarget) {
    if (!apTarget) {
        return;
    }

    Actor* pPlayer = DAT_145aa4388;
    if (apTarget == pPlayer) {
        if (pCombatGroup == pPlayer->GetCombatGroup()) {
            Actor* pCached = spCachedAttacker.m_pObject;
            ActorHandle hLocal = hAttacker;
            const ActorHandle& rHandle = pCached ? DAT_1438cce04 : hLocal;
            CachedHandlePair kIn;
            kIn.pCached = pCached;
            kIn.hHandle = rHandle;
            AttackerPair kOut;
            Actor* pOwned = nullptr;
            kOut.kTemp.m_pObject = nullptr;
            Actor* pAttacker = kIn.pCached;
            if (rHandle.uiHandle != 0) {
                FUN_140023870(kIn.hHandle, kOut.kTemp);
                pOwned = kOut.kTemp.m_pObject;
                pAttacker = pOwned;
            }
            kOut.pActor = pAttacker;
            pCombatGroup = FUN_141086ff0(DAT_1459d9dc8, kOut.pActor);
            if (pOwned) {
                pOwned->kRefCount.DecRefCount();
            }
        }
    }

    FUN_141025d50(pCombatGroup, apTarget);
}
}   // namespace f4m_14089de40

// @f4 0x14089df30
namespace f4m_14089df30 {
struct Part;
void FUN_141025f10(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

    void FUN_14089df30();
};

// Hands the part on when there is one.
void Owner::FUN_14089df30()
{
    if (part)
        FUN_141025f10(part);
}
}   // namespace f4m_14089df30

// @f4 0x14089df50
namespace f4m_14089df50 {
struct Part;
bool FUN_141025f90(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

    bool FUN_14089df50();
};

// Hands the part on when there is one.
bool Owner::FUN_14089df50()
{
    if (part)
        return FUN_141025f90(part);
    return false;
}
}   // namespace f4m_14089df50
