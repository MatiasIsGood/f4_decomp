// src/f4staging/f4blk_140630000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140632180
namespace f4m_140632180 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpEventHandlerInput;
struct hknpEvent;
class hknpWorld;

class hkSignal
{
public:
    hkBool unsubscribeInternal(void* object, const void* function, int functionSize);

private:
    hkUlong m_taggedSlots;
};

template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal
{
public:
    void unsubscribe(void (*function)(Arg1, Arg2))
    {
        unsubscribeInternal(nullptr, &function, sizeof(function));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

struct hknpEventType
{
    enum Enum { BODY_ACTIVATION = 0xb };
};

struct hknpWorldSignals
{
    hkUint8 m_worldSignals[0x28];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyAdded;
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyRemoved;
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType);
    hknpWorldSignals& accessSignals() { return m_signals; }

private:
    hkUint8 m_worldState[0x4b0 - sizeof(hkReferencedObject)];
    hknpWorldSignals m_signals;
};

class hknpBSWorld : public hknpWorld {};

class bhkWorld
{
public:
    hknpBSWorld* GetWorldNP() const { return spWorldNP; }

private:
    uint8_t worldState[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool DAT_146a8d539;
extern "C" void FUN_141d6d890(hknpBSWorld* world);
extern "C" void FUN_141d6d8b0(hknpBSWorld* world);
extern "C" void FUN_141d6d8f0(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!DAT_146a8d539) {
            if (m_world) {
                FUN_141d6d890(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                FUN_141d6d8f0(m_world);
            } else {
                FUN_141d6d8b0(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

namespace FOIslandActivationListener
{
void onBodyActivationEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
void onBodyAddedSignal(hknpWorld* world, hknpBodyId bodyId);
void onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId);

// src: PC_PDB_2019 0x140632180
void RemoveFromWorld(bhkWorld* world)
{
    if (world) {
        hknpBSWorld* worldNP = world->GetWorldNP();
        if (worldNP) {
            const bhkWorldLock lock(worldNP);
            worldNP->getEventSignal(hknpEventType::BODY_ACTIVATION).unsubscribe(onBodyActivationEvent);
            worldNP->accessSignals().m_bodyAdded.unsubscribe(onBodyAddedSignal);
            worldNP->accessSignals().m_bodyRemoved.unsubscribe(onBodyRemovedSignal);
        }
    }
}
} // namespace FOIslandActivationListener
}   // namespace f4m_140632180

// @f4 0x140632320
namespace f4m_140632320 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpBody
{
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, IS_ACTIVE = 8 };

    hkUint32 getFlags() const { return m_flags; }
    hkUint32 getCollisionFilterInfo() const { return m_collisionFilterInfo; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hkUint8 m_remainingState[0x90 - 0x48];
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

private:
    hkUint8 m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingState[0xa8];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

private:
    hknpBodyManager m_bodyManager;
    hkUint8 m_stateBeforeThreadSafetyCheck[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpMotionPropertiesId
{
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};

class NiAVObject;
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    void SetMotionType(hknpMotionPropertiesId::Preset preset) const;
    NiAVObject* GetTarget() const { return target; }

private:
    hkUint8 collisionObjectState[0x10];
    NiAVObject* target;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class ExtraDataList;
class Actor;
class TESForm
{
public:
    virtual ~TESForm();
    enum FormType { kActorCharacter = 0x41 };
    unsigned char GetFormType() const { return formType; }

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formState[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    const ExtraDataList* GetExtraDataList() const { return extraDataList; }
    Actor* AsActor();

private:
    uint8_t referenceState[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    ExtraDataList* extraDataList;
};

class Actor : public TESObjectREFR {};

inline Actor* TESObjectREFR::AsActor()
{
    return GetFormType() == kActorCharacter ? static_cast<Actor*>(this) : nullptr;
}

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}
    explicit NiPointer(T* value) : pointer(value)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& reference) const;
};

namespace FOIslandActivationListener
{
void ReferenceActivated(TESObjectREFR& reference, bool active);

// src: PC_PDB_2019 0x140632320
void onBodyAddedSignal(hknpWorld* apWorld, hknpBodyId aBodyId)
{
    const hknpBody& body = apWorld->getBody(aBodyId);
    bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(body);
    TESObjectREFR* reference = collisionObject ? TESObjectREFR::FindReferenceFor3D(collisionObject->GetTarget()) : nullptr;
    if (body.getFlags() & hknpBody::IS_ACTIVE) {
        if (!(body.getFlags() & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))) {
            if (reference) {
                NiPointer<TESObjectREFR> spattach;
                reference->GetExtraDataList()->GetAttachRef(spattach);
                if (spattach.get()) {
                    reference = spattach.get();
                }
                ReferenceActivated(*reference, true);
            }
        } else {
            const hkUint32 layerMask = 0x7f;
            const hkUint32 largeDebrisLayer = 0x14;
            if ((body.getCollisionFilterInfo() & layerMask) == largeDebrisLayer) {
                bhkNPCollisionObject* trackedObject = bhkNPCollisionObject::Getbhk(body);
                if (trackedObject && trackedObject->GetTarget()) {
                    const NiPointer<TESObjectREFR> trackedReference(TESObjectREFR::FindReferenceFor3D(trackedObject->GetTarget()));
                    if (trackedReference.get() && !trackedReference->AsActor()) {
                        trackedObject->SetMotionType(hknpMotionPropertiesId::KEYFRAMED);
                    }
                }
            }
        }
    }
}
} // namespace FOIslandActivationListener
}   // namespace f4m_140632320

// @f4 0x140632450
namespace f4m_140632450 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpBody
{
public:
    hkUint32 isActive() const { return m_flags & IS_ACTIVE; }

private:
    enum Flags { IS_ACTIVE = 8 };
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint8 m_remainingState[0x90 - 0x44];
};

class hknpBodyManager
{
public:
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

private:
    hkUint8 m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    hkUint8 m_remainingState[0xa8];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(const hknpBodyId& id) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

private:
    hknpBodyManager m_bodyManager;
    hkUint8 m_stateBeforeThreadSafetyCheck[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class NiAVObject;
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
    NiAVObject* GetTarget() const { return target; }

private:
    hkUint8 collisionObjectState[0x10];
    NiAVObject* target;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

class ExtraDataList;
class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    BSHandleRefObject& GetHandleRefObject() { return handleRefObject; }
    const ExtraDataList* GetExtraDataList() const { return extraDataList; }

private:
    hkUint8 formState[0x20];
    BSHandleRefObject handleRefObject;
    hkUint8 referenceState[0x100 - 0x20 - sizeof(BSHandleRefObject)];
    ExtraDataList* extraDataList;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer()
    {
        if (pointer) {
            pointer->GetHandleRefObject().DecRefCount();
        }
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList
{
public:
    void GetAttachRef(NiPointer<TESObjectREFR>& reference) const;
};

namespace FOIslandActivationListener
{
void ReferenceDeactivated(TESObjectREFR* reference, const hknpBody& body);

// src: PC_PDB_2019 0x140632450
void onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId)
{
    const hknpBody& body = world->getBody(bodyId);
    if (body.isActive()) {
        bhkNPCollisionObject* collisionObject = bhkNPCollisionObject::Getbhk(body);
        TESObjectREFR* reference = collisionObject ? TESObjectREFR::FindReferenceFor3D(collisionObject->GetTarget()) : nullptr;
        NiPointer<TESObjectREFR> attachRef;
        if (reference) {
            reference->GetExtraDataList()->GetAttachRef(attachRef);
            if (attachRef.get()) {
                reference = attachRef.get();
            }
        }
        ReferenceDeactivated(reference, body);
    }
}
} // namespace FOIslandActivationListener
}   // namespace f4m_140632450
