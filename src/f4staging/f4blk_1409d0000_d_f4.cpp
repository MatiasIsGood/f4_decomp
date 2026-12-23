// src/f4staging/f4blk_1409d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409dd880
namespace f4m_1409dd880 {
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

enum SEX {
    kMale = 0,
    kFemale = 1
};

namespace ActionPoints {
enum Action {
    kAction_Sighting = 11
};
}

class BSStringPool { public: class Entry; };

class BSFixedString {
public:
    explicit BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

int BSsprintf(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

class AIProcess {
public:
    bool TransitionToExpression(Actor& arActor, const BSFixedString& arExpression);
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // Member name inferred.
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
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
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;   // +300
    SEX GetSex() const;
};

struct BSIntrusiveRefCounted { uint32_t uiRefCount; };

class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
};

class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
struct TESDeathEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class VATSCameraContext;
class Projectile;

class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>,
             public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer> {
public:
    enum VATS_MODE_ENUM : int;
    // Member names inferred from the camera, command and actor routines.
    BSTArray<BSTSmartPointer<VATSCommand> > commands;
    VATS_MODE_ENUM mode;
    VATSCameraContext* cameraContext;
    uint32_t uiUnknown50;  // meaning unknown
    NiPointer<Projectile> firstProjectile;
    NiPointer<Projectile> lastProjectile;
    uint32_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint32_t uiUnknown88;  // meaning unknown
    NiPointer<Actor> spUnknown90;  // meaning unknown
    NiPointer<Actor> spAttacker;
};

extern "C" {
    extern VATS* DAT_1458e2a30;
    extern const BSFixedString DAT_145a5f698;  // sSighting
    extern const BSFixedString DAT_145a5f6a0;  // sShooting
    extern const char* DAT_1437152b8;
}

namespace {

class VATSFaceEmotionManager : public BSTEventSink<VATSCommand> {
public:
    virtual BSEventNotifyControl ProcessEvent(const VATSCommand& arEvt, BSTEventSource<VATSCommand>* apEventSource);
};

// src: PC_PDB_2019 0x1409dd880
BSEventNotifyControl VATSFaceEmotionManager::ProcessEvent(const VATSCommand& arEvt, BSTEventSource<VATSCommand>*) {
    Actor* actor = DAT_1458e2a30->spAttacker;
    NiPointer<Actor> spActor(actor);
    if (actor) {
        AIProcess* pProcess = actor->pCurrentProcess;
        if (pProcess) {
            if (arEvt.eAction == ActionPoints::kAction_Sighting) {
                bool transitioned = false;
                if (actor->GetSex() == kFemale) {
                    char buffer[256];  // Holds the prefixed expression name.
                    BSsprintf(buffer, sizeof(buffer), "%s%s", DAT_1437152b8, DAT_145a5f698.QString());
                    transitioned = pProcess->TransitionToExpression(*actor, BSFixedString(buffer));
                }
                if (!transitioned)
                    pProcess->TransitionToExpression(*actor, DAT_145a5f698);
            } else {
                bool transitioned = false;
                if (actor->GetSex() == kFemale) {
                    char buffer[256];  // Holds the prefixed expression name.
                    BSsprintf(buffer, sizeof(buffer), "%s%s", DAT_1437152b8, DAT_145a5f6a0.QString());
                    transitioned = pProcess->TransitionToExpression(*actor, BSFixedString(buffer));
                }
                if (!transitioned)
                    pProcess->TransitionToExpression(*actor, DAT_145a5f6a0);
            }
        }
    }
    return kContinue;
}

}
}   // namespace f4m_1409dd880

// @f4 0x1409ddfa0
namespace f4m_1409ddfa0 {
// src: PC_PDB_2019 0x1409ddfa0
// ViewCasterData ViewCasterBase::GetViewCasterData() const: copies the view caster's current data under its
// read lock.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// Read-lock scope guard.  Reasoned name.
struct BSReadLockGuard1409ddfa0
{
    BSReadLockGuard1409ddfa0(BSReadWriteLock* lock_) : lock(lock_) { lock->LockForRead(); }
    ~BSReadLockGuard1409ddfa0()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle1409ddfa0
{
    ObjectRefHandle1409ddfa0(const ObjectRefHandle1409ddfa0& other) : handle(other.handle) {}

    uint32_t handle;
};

class NiAVObject;

// src: PC_PDB_2019 (ViewCasterData)
struct ViewCasterData
{
    ObjectRefHandle1409ddfa0 hActivatePickRef;      // 00
    ObjectRefHandle1409ddfa0 hMagnetismRef;         // 04
    ObjectRefHandle1409ddfa0 hTelekinesisPickRef;   // 08
    ObjectRefHandle1409ddfa0 hDialoguePickRef;      // 0c
    NiAVObject* pAVObject;                          // 10
    NiAVObject* pShapeCastAVObject;                 // 18
    uint32_t uiCollisionGroup;                      // 20
};

// ViewCasterBase::GetViewCasterDataRef, declared as in this unit's other match.
struct Object_1409de140;
void* FUN_1409de140(Object_1409de140* object);

// src: PC_PDB_2019 (ViewCasterBase)
class ViewCasterBase
{
public:
    ViewCasterData GetViewCasterData() const;

    char ViewCasterEvent[0x50];       // 00 BSTValueEventSource<ViewCasterUpdateEvent>
    char PickContactPoint[0x10];      // 50 BSTOptional<NiPoint3>
    BSReadWriteLock ViewCasterLock;   // 60
};

ViewCasterData ViewCasterBase::GetViewCasterData() const
{
    BSReadLockGuard1409ddfa0 locker(const_cast<BSReadWriteLock*>(&ViewCasterLock));
    return *(const ViewCasterData*)FUN_1409de140((Object_1409de140*)this);
}
}   // namespace f4m_1409ddfa0
