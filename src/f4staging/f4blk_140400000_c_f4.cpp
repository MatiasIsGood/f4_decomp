// src/f4staging/f4blk_140400000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14040c270
namespace f4m_14040c270 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESWorldSpace;

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : worldSpace; }

    char pad1B[0x40 - 0x1B];
    uint16_t cellFlags;  // 40
    char pad42[0xC8 - 0x42];
    TESWorldSpace* worldSpace;  // C8
};

class TESWorldSpace : public TESForm
{
};

class ExtraDataList
{
public:
    TESObjectCELL* GetPersistentCell() const;
};

class TeleportPath
{
public:
    void Clear();
};

class TESObjectREFR : public TESForm
{
public:
    TESForm* GetParentSpace() const
    {
        if (parentCell) {
            TESWorldSpace* pWorldSpace = parentCell->GetWorldSpace();
            return pWorldSpace ? static_cast<TESForm*>(pWorldSpace) : static_cast<TESForm*>(parentCell);
        }
        TESObjectCELL* pCell = extraList->GetPersistentCell();
        return pCell ? pCell->GetWorldSpace() : 0;
    }

    bool BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apPath, bool abAllowLockedDoors, bool abStraightLine);

    char pad1B[0xB8 - 0x1B];
    TESObjectCELL* parentCell;  // B8
    char padC0[0x100 - 0xC0];
    ExtraDataList* extraList;  // 100
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char pad00[0x30];
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const uint32_t* apActorHandle, bool abLock);
    virtual ~PathingLockData();

    char pad08[0x48];
};

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION
{
    DOOR_LOCK_ALLOW = 1,
    DOOR_LOCK_AVOID = 2
};
}

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    bool BuildLowStraightLinePath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath);
    bool BuildLowPath(BSPathingLocation& arStart, BSPathingLocation& arEnd, TeleportPath* apPath, BSPathingLockData* apLockData,
                      BSPathing::DOOR_LOCK_DISPOSITION aeDoors, bool abFlag);
};

namespace TESObjectREFR_Util
{
bool ExistInSameSpace(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB, bool abFlag);
}

extern Pathing* DAT_1458cd038;
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PC_PDB_2019 0x14040c270
bool TESObjectREFR::BuildPathToTarget(TESObjectREFR* apTarget, TeleportPath* apPath, bool abAllowLockedDoors, bool abStraightLine)
{
    if (!apTarget || !apTarget->GetParentSpace() || !apPath) {
        return false;
    }
    Actor* pActor = formType == 0x41 ? static_cast<Actor*>(this) : 0;
    BSPathingLocation kStart(pActor ? DAT_1458cd038->MakePathingLocation(pActor) : DAT_1458cd038->MakePathingLocation(this));
    BSPathingLocation kEnd(DAT_1458cd038->MakePathingLocation(apTarget));
    uint32_t uiActorHandle = (pActor ? pActor->GetActorHandle() : DAT_1438cce04).uiHandle;
    PathingLockData kLockData(&uiActorHandle, true);
    apPath->Clear();
    bool bResult;
    if (abStraightLine && TESObjectREFR_Util::ExistInSameSpace(this, apTarget, true)) {
        bResult = DAT_1458cd038->BuildLowStraightLinePath(kStart, kEnd, apPath);
    } else {
        bResult = DAT_1458cd038->BuildLowPath(kStart, kEnd, apPath, &kLockData,
                                              abAllowLockedDoors ? BSPathing::DOOR_LOCK_ALLOW : BSPathing::DOOR_LOCK_AVOID, true);
    }
    if (!bResult) {
        apPath->Clear();
    }
    return bResult;
}
}   // namespace f4m_14040c270

// @f4 0x14040c750
#pragma push_macro("FORM_SLOT")
#pragma push_macro("FORM_SLOTS")
namespace f4m_14040c750 {
class Actor;
class BGSKeyword;
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;
class TBO_InstanceData;
struct REF_ACTIVATE_DATA;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instance) const;
};

class TESForm;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* form);
};

enum class FormType : unsigned {
    Armor = 0x1D,
    Book = 0x1E,
    Container = 0x1F,
    Door = 0x20,
    Ingredient = 0x21,
    Light = 0x22,
    Misc = 0x23,
    Static = 0x24,
    StaticCollection = 0x25,
    MoveableStatic = 0x26,
    Weapon = 0x2B,
    Ammo = 0x2C,
    Key = 0x2F,
    AlchemyItem = 0x30,
    IdleMarker = 0x31,
    Note = 0x32,
    Projectile = 0x33,
    Actor = 0x41
};

// These declarations reserve the intervening entries of the form vtable.
#define FORM_SLOT(n) virtual void UnrecoveredSlot##n();
#define FORM_SLOTS(p) FORM_SLOT(p##0) FORM_SLOT(p##1) FORM_SLOT(p##2) FORM_SLOT(p##3) FORM_SLOT(p##4) FORM_SLOT(p##5) FORM_SLOT(p##6) FORM_SLOT(p##7)

class TESForm {
public:
    FORM_SLOTS(0)
    FORM_SLOTS(1)
    FORM_SLOTS(2)
    FORM_SLOTS(3)
    FORM_SLOTS(4)
    FORM_SLOT(50) FORM_SLOT(51) FORM_SLOT(52) FORM_SLOT(53) FORM_SLOT(54) FORM_SLOT(55)
    virtual bool IsBoundObject() const;
    FORM_SLOT(57) FORM_SLOT(60) FORM_SLOT(61)
    virtual const TESObjectREFR* AsReference() const;
    FORM_SLOT(63) FORM_SLOT(64) FORM_SLOT(65) FORM_SLOT(66) FORM_SLOT(67)
    FORM_SLOT(70) FORM_SLOT(71) FORM_SLOT(72) FORM_SLOT(73) FORM_SLOT(74) FORM_SLOT(75) FORM_SLOT(76)
    virtual bool ActivateDefault(TESObjectREFR* target, TESObjectREFR* activator);
    virtual bool Activate(TESObjectREFR* target, TESObjectREFR* activator, TESBoundObject* object, int count);

    enum RecordFlags {
        kInaccessible = 0x100
    };
    enum { kMarkerFlagBit = 23 };

    uint8_t formData[8];
    uint32_t recordFlags;
    uint32_t formID;
    unsigned formVersion : 16;
    FormType formType : 8;
    unsigned formState : 8;
    uint8_t formDataTail[4];
};

class TESBoundObject : public TESForm {};

class TESObjectDOOR : public TESBoundObject {
public:
    enum DoorFlags { kAutomatic = 2 };

    uint8_t doorData[0x110];
    uint8_t doorFlags;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0)
            DeleteThis();
    }
    bool HasReferences() const { return (refCount & kRefCountMask) != 0; }

private:
    enum { kRefCountMask = 0x3FF };
};

template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
protected:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(unsigned value) : value(value) {}

    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(unsigned value) : Handle(value) {}

    const unsigned* GetValueAddress() const { return &this->value; }
    bool HasValue() const { return this->value != 0; }
    unsigned GetValue() const { return this->value; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* reference);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class DoorTeleportData {
public:
    TESObjectREFR* destination;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    FORM_SLOT(81) FORM_SLOT(82) FORM_SLOT(83) FORM_SLOT(84) FORM_SLOT(85) FORM_SLOT(86) FORM_SLOT(87)
    FORM_SLOTS(9)
    FORM_SLOTS(a)
    FORM_SLOTS(b)
    FORM_SLOTS(c)
    FORM_SLOTS(d)
    FORM_SLOTS(e)
    FORM_SLOT(f0) FORM_SLOT(f1) FORM_SLOT(f2) FORM_SLOT(f3) FORM_SLOT(f4) FORM_SLOT(f5)
    virtual bool IsChild() const;

    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool suppressEvent,
                     bool skipChecks, bool tryAlternate);
    DoorTeleportData* GetTeleport() const;
    bool IsActivationBlocked() const;
    bool IsFurniture() const;
    void InitChildActivates(TESObjectREFR* activator);

    uint8_t referenceData[0xB0];
    TESBoundObject* baseObject;
    uint8_t placementData[0x18];
    ExtraDataList* extraData;
};

#undef FORM_SLOTS
#undef FORM_SLOT

enum EXTRA_FLAGS_ENUM { kSuppressActivate = 8 };
enum OBJECT_ACTION { kUseDefault = 1, kActivationAction = 2 };

class ExtraDataList {
public:
    ObjectRefHandle GetAshPileRef();
    ObjectRefHandle GetOpenCloseActivateRef();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* activator);
    bool IsActivateParentOnly() const;
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
    bool GetAction(OBJECT_ACTION action) const;
    void SetActionAndRef(OBJECT_ACTION action, TESObjectREFR* activator);
    void NotifyGuardsAboutActivation(TESObjectREFR* target, TESObjectREFR* activator, bool activated);
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

enum COMMAND_TYPE { kPickUpObject = 6 };

class AIProcess {
public:
    enum FADE_STATE { kSuppressActivationEvents = 4 };
    FADE_STATE GetFadeState() const;
    COMMAND_TYPE QCommandType();
    ObjectRefHandle FUN_140e753a0();
};

namespace EffectArchetypes {
enum ArchetypeID { kAnyArchetype = -1 };
}

class Actor : public TESObjectREFR {
public:
    bool CanChildUseObject(TESObjectREFR* target) const;
    void ActivatedReference(TESObjectREFR* target, TESBoundObject* object, int count, bool fromAction);
    void DispelAlteredStates(EffectArchetypes::ArchetypeID archetype);

    uint8_t actorData[0x1F8];
    AIProcess* process;
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* target) const;
    bool ObjectCloseEnoughToPickUp(const TESObjectREFR* target) const;
    void SetCurrentCommandTarget(TESObjectREFR* target);
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR* target);
    void SayCommand();
    void CheckForQuestTargetUpdate(TESObjectREFR* activator);

    enum CommandState { kSelectTarget = 3 };

    uint8_t playerData[0x820];
    CommandState commandState;
};

class PlayerCamera {
    friend class TESObjectREFR;

    bool QCameraEquals(unsigned state) const;
};

template <class T>
class NiPointer {
public:
    enum AdoptReference { kAdoptReference };
    NiPointer(T* object, AdoptReference) : object(object) {}

    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }
    T* Get() const { return object; }

private:
    T* object;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

namespace TESObjectREFR_Events {
void SendActivate(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
void SendExitFurniture(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& activator);
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingAdds;
    SinkArray pendingRemoves;
    bool notifying;
};

namespace Activation {
struct Event {
    Actor* activator;
    TESObjectREFR* target;
};
}

struct PickRefStateChangedEvent {
    bool refresh;
    bool activated;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource {
    public:
        explicit EventSource(KillSDMEventSource* owner);

        void* sinkVtable;
        void* singletonBase;
        BSTEventSource<Event> source;
    };

    KillSDMEventSource* GetKillSource()
    {
        return &killSource;
    }

private:
    void* globalEventData[2];
    KillSDMEventSource killSource;
};

typedef BSTGlobalEvent::EventSource<PickRefStateChangedEvent> PickRefEventSource;

extern "C" {
extern BSSpinLock DAT_1459d7488;
extern const BGSKeyword* DAT_1459d7468;
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern PlayerCamera* DAT_1458ceb28;
extern bool DAT_1459d757c;
extern unsigned DAT_1438cce04;
extern BSTGlobalEvent* DAT_1458cec18;
extern PickRefEventSource* DAT_1458d42c0;
extern PickRefEventSource DAT_1458d42d0;

Actor* FUN_140154ea0(TESObjectREFR* reference);
BSTEventSource<Activation::Event>* FUN_1404150e0();
}

bool ResolveHandle_14000ac90(const unsigned* handle, SmartPtr_14000ac90& reference);

static inline TESObjectREFR* ResolveObjectRef(const ObjectRefHandle& handle)
{
    SmartPtr_14000ac90 reference;
    reference.object = nullptr;
    ResolveHandle_14000ac90(handle.GetValueAddress(), reference);
    return reference.object;
}

static inline Actor* AsActor(TESObjectREFR& reference)
{
    return reference.formType == FormType::Actor ? static_cast<Actor*>(&reference) : nullptr;
}

static inline ObjectRefHandle GetReferenceHandle(TESObjectREFR* reference)
{
    if (!reference->HasReferences())
        return ObjectRefHandle(DAT_1438cce04);
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(reference);
}

// src: PC_PDB_2019 0x14040c750
bool TESObjectREFR::ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int count, bool suppressEvent,
                               bool skipChecks, bool tryAlternate)
{
    enum ActivationResult { kFailed = -1, kPending, kSucceeded };
    enum { kRestrictedCameraState = 5 };

    BSAutoLock<BSSpinLock> guard(DAT_1459d7488);
    ActivationResult deferredResult = kPending;
    bool activatorFading = false;

    {
        const TESForm* form;
        if (AsReference())
            form = baseObject;
        else if (IsBoundObject())
            form = this;
        else
            goto ashPileDone;

        const BGSKeywordForm* keywords = BGSKeywordForm::GetFormAsKeywordFormConst(form);
        if (keywords && keywords->HasKeyword(DAT_1459d7468, nullptr)) {
            const NiPointer<TESObjectREFR> ashPile(ResolveObjectRef(extraData->GetAshPileRef()),
                                                  NiPointer<TESObjectREFR>::kAdoptReference);
            if (TESObjectREFR* ashReference = ashPile.Get()) {
                const bool activated = ashReference->ActivateRef(activator, object, count, suppressEvent, false, false);
                deferredResult = activated ? kSucceeded : kFailed;
            }
        }
    }
ashPileDone:

    DAT_1459d757c = false;
    if (deferredResult == kPending && activator && AsActor(*activator)) {
        AIProcess* process = static_cast<Actor*>(activator)->process;
        if (process && process->GetFadeState() == AIProcess::kSuppressActivationEvents)
            activatorFading = true;
    }

    if (!skipChecks) {
        if (deferredResult != kPending)
            goto finish;

        if (activator && activator == DAT_1459d6fd0) {
            if (DAT_1458ceb28->QCameraEquals(kRestrictedCameraState)) {
                deferredResult = kFailed;
                goto finish;
            }
            if (DAT_145aa4388->IsChild() && !DAT_145aa4388->CanChildUseObject(this)) {
                deferredResult = kFailed;
                goto finish;
            }

            Actor* commandedActor = DAT_145aa4388->GetActorDoingPlayerCommand();
            Actor* targetActor = FUN_140154ea0(this);
            const bool issueCommand = commandedActor &&
                (!DAT_145aa4388->CloseEnoughForPlayerToActivate(this) || commandedActor == targetActor ||
                 DAT_145aa4388->commandState == PlayerCharacter::kSelectTarget);

            TESBoundObject* base = baseObject;
            const uint8_t type = static_cast<uint8_t>(base->formType);
            if (!(type == static_cast<uint8_t>(FormType::Door) &&
                  (static_cast<TESObjectDOOR*>(base)->doorFlags & TESObjectDOOR::kAutomatic)) && issueCommand) {
                switch (type) {
                case static_cast<uint8_t>(FormType::Armor):
                case static_cast<uint8_t>(FormType::Book):
                case static_cast<uint8_t>(FormType::Container):
                case static_cast<uint8_t>(FormType::Ingredient):
                case static_cast<uint8_t>(FormType::Light):
                case static_cast<uint8_t>(FormType::Misc):
                case static_cast<uint8_t>(FormType::Weapon):
                case static_cast<uint8_t>(FormType::Ammo):
                case static_cast<uint8_t>(FormType::Key):
                case static_cast<uint8_t>(FormType::AlchemyItem):
                case static_cast<uint8_t>(FormType::Note):
                case static_cast<uint8_t>(FormType::Projectile):
                    if (DAT_145aa4388->ObjectCloseEnoughToPickUp(this))
                        break;
                    // An out-of-reach pickup is issued as a companion command.
                default:
                    DAT_145aa4388->SetCurrentCommandTarget(this);
                    DAT_145aa4388->EvaluateAndSetCommandTypeForTarget(this);
                    DAT_145aa4388->SayCommand();
                    deferredResult = kSucceeded;
                    goto finish;
                }
            }
        }

        if ((static_cast<uint8_t>(recordFlags >> kMarkerFlagBit) & 1u) && !AsActor(*this))
            goto blocked;
        if (baseObject->formType == FormType::Door && activator && AsActor(*activator)) {
            const char* name = TESFullName::GetFullName(baseObject);
            if ((!name || !*name) && (!GetTeleport() || !GetTeleport()->destination))
                goto blocked;
        }
        if (baseObject->formType == FormType::Door && (recordFlags & kInaccessible))
            goto blocked;
        if (extraData->IsActivateParentOnly() && !extraData->GetActivateData(activator)) {
            deferredResult = kFailed;
            goto finish;
        }
    } else if (deferredResult != kPending) {
        goto finish;
    }

    if (activator && !activatorFading && !suppressEvent) {
        Actor* actor = AsActor(*activator);
        if (!skipChecks && extraData->GetExtraFlag(kSuppressActivate)) {
            deferredResult = kFailed;
            goto finish;
        }

        if (actor && actor->process) {
            const unsigned handle = GetReferenceHandle(this).GetValue();
            if (actor->process->FUN_140e753a0().GetValue() == handle) {
                TESObjectREFR_Events::SendExitFurniture(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(activator));
                goto activationEventSent;
            }
        }
        TESObjectREFR_Events::SendActivate(NiPointer<TESObjectREFR>(this), NiPointer<TESObjectREFR>(activator));
    activationEventSent:

        if (this != DAT_1459d6fd0 && !extraData->GetAction(kUseDefault)) {
            extraData->SetActionAndRef(kActivationAction, activator);
            if (!DAT_1459d757c && actor)
                actor->ActivatedReference(this, object, count, true);
            deferredResult = DAT_1459d757c ? kSucceeded : kFailed;
        }

        if (!(actor && actor == DAT_145aa4388->GetActorDoingPlayerCommand() &&
              !DAT_145aa4388->ObjectCloseEnoughToPickUp(this) && actor->process &&
              actor->process->QCommandType() == kPickUpObject) && IsActivationBlocked()) {
            deferredResult = kFailed;
            goto finish;
        }
        if (deferredResult != kPending)
            goto finish;
    }

    extraData->NotifyGuardsAboutActivation(this, activator, true);
    switch (static_cast<unsigned>(baseObject->formType)) {
    case static_cast<unsigned>(FormType::Door):
        if (GetTeleport() && activator == DAT_145aa4388 && extraData->GetOpenCloseActivateRef().HasValue()) {
            deferredResult = kFailed;
            goto finish;
        }
        break;
    case static_cast<unsigned>(FormType::Static):
    case static_cast<unsigned>(FormType::StaticCollection):
    case static_cast<unsigned>(FormType::MoveableStatic):
    case static_cast<unsigned>(FormType::IdleMarker):
    blocked:
        deferredResult = kFailed;
        goto finish;
    }

    if (!activator || activator != DAT_1459d6fd0 || !IsFurniture())
        InitChildActivates(activator);

    {
        int itemCount;
        if (tryAlternate && baseObject->ActivateDefault(this, activator)) {
            itemCount = count;
        } else {
            itemCount = count;
            if (!baseObject->Activate(this, activator, object, itemCount))
                goto finish;
        }
        if (activator) {
            if (Actor* actor = AsActor(*activator)) {
                actor->ActivatedReference(this, object, itemCount, false);
                if (activator != DAT_1459d6fd0)
                    DAT_145aa4388->CheckForQuestTargetUpdate(activator);
            }
        }
        DAT_1459d757c = true;
        deferredResult = kSucceeded;
    }

finish:
    const bool succeeded = deferredResult == kSucceeded;
    if (succeeded) {
        Actor* actor;
        if (activator) {
            if (Actor* alteredActor = AsActor(*activator))
                alteredActor->DispelAlteredStates(EffectArchetypes::kAnyArchetype);
            actor = AsActor(*activator);
        } else {
            actor = nullptr;
        }

        Activation::Event event = {actor, this};
        FUN_1404150e0()->Notify(event);

        const PickRefStateChangedEvent pickEvent = {true, true};
        PickRefEventSource* source = DAT_1458d42c0;
        if (!source) {
            source = new (&DAT_1458d42d0) PickRefEventSource(DAT_1458cec18->GetKillSource());
            DAT_1458d42c0 = source;
        }
        source->source.Notify(pickEvent);
    }
    return succeeded;
}
}   // namespace f4m_14040c750
#pragma pop_macro("FORM_SLOT")
#pragma pop_macro("FORM_SLOTS")
