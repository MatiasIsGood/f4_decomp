// src/f4staging/f4blk_140c80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140c842d0
namespace f4m_140c842d0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class BGSAction : public TESForm {};
class HitData;
enum STAGGER_MAGNITUDE : int;

class Actor : public TESObjectREFR
{
public:
    void Stagger(STAGGER_MAGNITUDE, BGSAction*, const HitData*);
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager (layout as read by GetSmartPointer 0x140023870)

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class CombatFormulas
{
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner*, ActorValueOwner*, int);
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm
{
public:
    // ClearAllData clears the 394 default form pointers as one array.
    TESForm* objects[394];

    enum { kActionStaggerStart = 63 }; // Default object AAS1, "Action Stagger Start".

    // Accessor name inferred.
    template <class T>
    T* GetObject(unsigned int index) const
    {
        return static_cast<T*>(objects[index]);
    }
};

class ActiveEffect;
class MagicItem;
class EffectItem;
class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();
    ActiveEffect* effect;
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    float fUnknown18; // meaning unknown
    BSPointerHandle<TESObjectREFR> targetHandle; // Name inferred from SaveGame.
    uint32_t uiUnknown20; // meaning unknown
    uint16_t uiUnknown24; // meaning unknown
};

// Field names besides casterHandle and target follow the Skyrim ActiveEffect layout: guesses.
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    uint32_t refCount;
    ActiveEffectReferenceEffectController controller;
    BSPointerHandle<Actor> casterHandle;
    void* uiUnknown40; // meaning unknown
    MagicItem* spell;
    EffectItem* effect;
    MagicTarget* target;
    float GetMagnitude() const;
};

class StaggerEffect : public ActiveEffect
{
protected:
    virtual void Start();
};

// src: PC_PDB_2019 0x140c842d0
void StaggerEffect::Start()
{
    Actor* targetActor = target->GetTargetAsActor();
    if (targetActor)
    {
        BSPointerHandle<Actor> handle = casterHandle;
        NiPointer<Actor> spcaster;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spcaster);
        targetActor->Stagger(
            CombatFormulas::CalcStagger(spcaster, targetActor, static_cast<int>(GetMagnitude())),
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetObject<BGSAction>(
                BGSDefaultObjectManager::kActionStaggerStart),
            0);
    }
}
}   // namespace f4m_140c842d0

// @f4 0x140c84f70
namespace f4m_140c84f70 {
class Actor;
class ActorValueInfo;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

struct ReferenceInterfaces {
    virtual ~ReferenceInterfaces();
    uint8_t entries[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public ReferenceInterfaces, public ActorValueOwner {};

class Actor : public TESObjectREFR {
public:
    void RestoreFullHealthAndConditions();
    void SetEssentialDown(bool down);

    bool IsPlayerTeammate() const { return playerTeammate; }
    bool IsEssential() const { return essential; }

    bool BlocksEssentialRecovery()
    {
        typedef bool (*RecoveryPredicate)(Actor*);
        struct ActorVirtuals {
            void* precedingSlots[0x7f0 / sizeof(void*)];
            RecoveryPredicate blocksEssentialRecovery;
        };
        const ActorVirtuals* virtuals = *reinterpret_cast<const ActorVirtuals* const*>(this);
        return virtuals->blocksEssentialRecovery(this);
    }

    uint8_t referenceData[0xd0];
    uint32_t lifeStateFlags;
    uint8_t actorData[0x19c];
    unsigned int precedingTeammateFlags : 26;
    unsigned int playerTeammate : 1;
    unsigned int followingTeammateFlags : 5;
    uint8_t essentialStateData[0x168];
    unsigned int precedingEssentialFlags : 5;
    unsigned int essential : 1;
    unsigned int followingEssentialFlags : 26;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint8_t precedingValues[0xd8];
    ActorValueInfo* health;
};

class ActiveEffect {
public:
    void Dispel(bool force);

protected:
    virtual void Start();

    uint8_t precedingCaster[0x30];
    BSPointerHandle<Actor> caster;
    uint8_t precedingMagnitude[0x44];
    float magnitude;
    uint8_t effectData[0x14];
};

class ValueModifierEffect : public ActiveEffect {
protected:
    Actor* GetTarget();
    virtual void Start();

    ActorValueInfo* actorValue;
    uint8_t modifierData[0x10];
};

class DualValueModifierEffect : public ValueModifierEffect {
protected:
    float secondaryWeight;
};

class StimpakEffect : public DualValueModifierEffect {
protected:
    virtual void Start();

    bool EssentialTeammate;
};

extern "C" const float DAT_14372df40;

// src: PC_PDB_2019 0x140c84f70
void StimpakEffect::Start()
{
    const BSPointerHandle<Actor> casterHandle = caster;
    NiPointer<Actor> spCaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(casterHandle, spCaster);

    Actor* target = GetTarget();
    if (target && target->IsPlayerTeammate() && (target->lifeStateFlags & 0x1e0000) == 0xe0000 &&
        target->IsEssential() && !target->BlocksEssentialRecovery()) {
        EssentialTeammate = true;
        target->RestoreFullHealthAndConditions();
        target->SetEssentialDown(false);
        Dispel(false);
    } else {
        ActorValue& values = ActorValue::QInstance();
        const float weight = DAT_14372df40;
        const float oldMagnitude = magnitude;
        ActorValueInfo* health = values.health;
        actorValue = health;
        secondaryWeight = weight;
        magnitude = target->GetPermanentActorValue(*health) * oldMagnitude * 0.01f;
        ValueModifierEffect::Start();
    }
}
}   // namespace f4m_140c84f70
