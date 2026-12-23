#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "Scaleform_GFx_Value.h"
#include <new>
#include <xmmintrin.h>

template<class T> class NiPointer {
    T *m_pObject;
public:
    NiPointer() : m_pObject(0) {}
};
class BSFixedStringCS {
    BSStringPool::Entry *pData;
public:
    BSFixedStringCS(const char *);
    ~BSFixedStringCS();
};
class BSInputEnableManager;
class PlayerControls;
class VATS;
class BGSEquipIndex;
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT;
class PlayerCharacter : public Actor {};
class BSInputEnableLayer {
public:
    unsigned uiLayerID, uiRefCount;
};
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity;
    bool Allocate(unsigned, unsigned, unsigned);
    bool Reallocate(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
template<int Bytes> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void *data;
        unsigned char ExtendedBuffer[Bytes];
    };
    BSTSmallArrayHeapAllocator() { capacity = 0x80000000u; }
};
extern const void *DAT_142d28090[], *DAT_142d19240[], *DAT_142d28018[], *DAT_142d28068[], *DAT_142c496c8[];
struct SmallReserveFunctor {
    const void **vtable;
    BSTSmallArrayHeapAllocatorCore *allocator;
};
template<class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {
    static const void **reserveTable() {
        // Each inline buffer size has its own allocator table.
        static_assert(N * sizeof(T) == 26 || N * sizeof(T) == 128 ||
                      N * sizeof(T) == 896 || N * sizeof(T) == 2944, "Unknown inline storage");
        switch (N * sizeof(T)) {
        case 26: return DAT_142d28090;
        case 128: return DAT_142d19240;
        case 896: return DAT_142d28018;
        default: return DAT_142d28068;
        }
    }
public:
    __forceinline BSTSmallArray() {
        SmallReserveFunctor allocator = { reserveTable(), this };
        InitialReserve(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(allocator), N, sizeof(T));
        allocator.vtable = DAT_142c496c8;
    }
    void resize(unsigned count) {
        if (size != count) {
            unsigned available = capacity & 0x7fffffff;
            if (available < count) {
                if (!available) {
                    if (!Allocate(count, sizeof(T), N * sizeof(T))) return;
                } else if (!Reallocate(count, size, 0, 0, sizeof(T), N * sizeof(T))) return;
            }
        }
        size = count;
    }
    T &operator[](unsigned i) {
        return static_cast<T *>((capacity & 0x80000000u) ? ExtendedBuffer : data)[i];
    }
};

namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;  // The reference count is shared across threads.
    RefCountImplCore() : RefCount(1) {}
};
class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
};
namespace GFx {
class Movie : public RefCountVImpl {};
class FunctionHandler {
public:
    struct Params;
};
class Value::ObjectInterface {
public:
    void ObjectRelease(Value *, void *);
};
}
template<class T> class Ptr {
public:
    T *pObject;
    Ptr(T *p) { if (p) p->AddRef(); pObject = p; }
};
}
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
class ManagedValue : public Value {
public:
    enum InitType { Uninitialized };
    ManagedValue(InitType) {}
    ManagedValue() { pObjectInterface = 0; Type = VT_Undefined; }
    ManagedValue(float number) {
        pObjectInterface = 0;
        Type = VT_Number;
        mValue.NValue = number;
    }
    bool IsManagedValue() const { return ((unsigned(Type) >> 6) & 1) != 0; }
    __forceinline ~ManagedValue() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

class UsesBSGFXFunctionHandler {
    void *functions[3];
public:
    template<class Owner>
    void AddFunction(Owner &, void (Owner::*)(const Scaleform::GFx::FunctionHandler::Params &),
                     const BSFixedStringCS &, const Value &);
};
class BSGFxObject : public Value, public UsesBSGFXFunctionHandler {
public:
};
// GetMember receives a hidden result pointer after the object and returns it to the child constructor.
extern ManagedValue *FUN_1420f0dc0(const BSGFxObject *self, ManagedValue *result, const char *name);
struct ChildValue : ManagedValue {
    ChildValue() : ManagedValue(Uninitialized) {}
    const Value &get(const BSGFxObject *self, const char *name) {
        return *FUN_1420f0dc0(self, this, name);
    }
};
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject *pParentDisplayObject;
    unsigned __int64 InitialState;
};
struct ApplyColorUpdateEvent;
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxObject ShaderFX;
    BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> ShaderFXObjectsA;
    int eHUDColorType, eBackgroundColorType;
    BSGFxShaderFXTarget(const Movie &, const char *);
    BSGFxShaderFXTarget(const Value &);
    static __forceinline void AddShaderObject(BSTArray<BSGFxShaderFXTarget *, BSTArrayHeapAllocator> &objects,
                                               BSGFxShaderFXTarget *object) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&objects);
        unsigned index = objects.AddUninitialized(allocator, objects.capacity, sizeof(object));
        new (static_cast<BSGFxShaderFXTarget **>(objects.data) + index) BSGFxShaderFXTarget *(object);
    }
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
    BSInputEventUser() : InputEventHandlingEnabled(true) {}
};
class WeaponFiredEvent;
struct TESContainerChangedEvent;
class SWFToCodeFunctionHandler : public Scaleform::RefCountImplCore {
public:
    void RegisterCodeObject(Movie &, Value &);
};
extern const NiMatrix3 DAT_143848810;
namespace VATSCamera {
class Camera {
    __declspec(align(16)) unsigned char cameraState[192];
public:
    Camera();
};
struct StateOutput {
    NiMatrix3 Rotation;
    NiPoint3 Translation;
    float fFOV;
    StateOutput() {
        _mm_store_ps(Rotation.m_pEntry[0].m_pt, _mm_load_ps(DAT_143848810.m_pEntry[0].m_pt));
        _mm_store_ps(Rotation.m_pEntry[1].m_pt, _mm_load_ps(DAT_143848810.m_pEntry[1].m_pt));
        _mm_store_ps(Rotation.m_pEntry[2].m_pt, _mm_load_ps(DAT_143848810.m_pEntry[2].m_pt));
        Translation = NiPoint3::ZERO;
        fFOV = 0.0f;
    }
};
}
class VATSCommand {
public:
    long uiRefCount;
    unsigned char commandState[300];
    void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    VATSCommand();
};
struct CommandPtr {
    VATSCommand *pCommand;
    CommandPtr(VATSCommand *p = 0) : pCommand(p) {
        if (p) _InterlockedIncrement(&p->uiRefCount);
    }
};
class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
    unsigned __int64 state[7];
public:
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();
};
class ShowingVATSCritAnim {};
template<class T> class BSTValueRequestEvent;
class BSTGlobalEvent {
public:
    template<class T> class EventSource {
    public:
        void *eventState[2];
        BSTEventSource<T> source;
        EventSource(void *);
    };
    void *globalState[2];
    void *EventSourceSDMKiller;
};
typedef BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> > CritEventSource;
extern CritEventSource *DAT_145a65380;
extern CritEventSource DAT_145a65480;
extern BSTGlobalEvent *DAT_1458cec18;
// Registration takes the event source subobject and its sink.
extern void FUN_140be8220(void *self, void *pSink);
extern void FUN_140be5da0(void *self);

template<class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
    struct OptionalFlag {
        bool value, present;
        OptionalFlag() : value(false), present(true) {}
    } OptionalValue;
    struct EventLock : BSSpinLock {
        EventLock() {
            owningThread = 0;
            lockCount = 0;
        }
    } DataLock;
public:
    __forceinline BSTValueEventSource() : DataLock() {

        if (!DAT_145a65380)
            DAT_145a65380 = new (&DAT_145a65480) CritEventSource(&DAT_1458cec18->EventSourceSDMKiller);
        FUN_140be8220(&DAT_145a65380->source, this);
        FUN_140be5da0(this);
    }
};

class BGSEquipIndex { public: unsigned index; };
class TESObjectWEAP {
public:
    unsigned char formData[408];
    struct Data {
        unsigned char instanceProperties[311];
        signed char eType;
    } WeaponData;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};
template<class T> class BGSObjectInstanceT {
public:
    T *pObject;
    TBO_InstanceData *spInstanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData *data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->uiRefCount))
            delete data;
    }
};
// GetCurrentWeapon takes the actor first and writes the returned instance through the second argument.
extern BGSObjectInstanceT<TESObjectWEAP> *FUN_140dffd00(const Actor *self,
    BGSObjectInstanceT<TESObjectWEAP> *result, BGSEquipIndex index);
struct CommandActor {
    Actor *actor;
    CommandActor(Actor *p) : actor(p) { if (p) p->BSHandleRefObject::IncRefCount(); }
    ~CommandActor() { if (actor) actor->BSHandleRefObject::DecRefCount(); }
};

extern BSInputEnableManager *DAT_1458d0780;
extern PlayerControls *DAT_1459da218;
extern VATS *DAT_1458e2a30;
extern PlayerCharacter *DAT_145aa4388;
extern BGSEquipIndex DAT_1458e2998;
extern const unsigned DAT_143782bd0[16];
extern float DAT_143782d78, DAT_143782d90, DAT_143782e50, DAT_143728b20, DAT_143728b38;
extern bool DAT_143782da8;
extern unsigned __int64 DAT_145c08fd8;
// The layer output is passed by address, followed by the name.
extern bool FUN_141b20a70(BSInputEnableManager *self, void * arpNewLayer, char const * asDebugName);
extern void FUN_141b21ea0(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, int aeSenderID);
extern void FUN_141b21fc0(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiOtherEventFlags, bool abEnable, int aeSenderID);
extern void FUN_140f435a0(PlayerControls *self);
extern void FUN_1420f1c20(BSGFxShaderFXTarget *self, int aeColorType, float aBackgroundRectScale);
extern void FUN_1420f1d90(BSGFxShaderFXTarget *self, int aeColorType, float aBrightness);
// SetMember takes the address of the numeric movie value.
extern bool FUN_1420f0b50(BSGFxObject *self, char const * name, void * val);
extern class Actor * FUN_140eb5ce0(PlayerCharacter *self);
extern void FUN_140d8a3b0(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern void FUN_140fe3de0(VATS *self);
extern void FUN_140fe4d90(VATS *self);
extern int FUN_140699220(int aeWeaponType);
extern bool FUN_140699530(int aeAction);
extern bool FUN_140560d00(int entryPoint, Actor *actor, ...);
class ImageSpaceModifierInstance;

namespace VATSMenuPrivate {
class VatsMenuObj;
class ASFunctionHandler : public SWFToCodeFunctionHandler {
    VatsMenuObj &refVatsMenuObj;
public:
    ASFunctionHandler(VatsMenuObj &menu) : refVatsMenuObj(menu) {}
    virtual ~ASFunctionHandler();
};
struct GameState {
    float fWorldFOV, fActionPointRestoreMult;
    bool bCullFirstPerson, bCullBloodSplatter;
    GameState() : fWorldFOV(0), fActionPointRestoreMult(100), bCullFirstPerson(false), bCullBloodSplatter(false) {}
};
struct ThumbstickInputHandler {
    unsigned __int64 Input;
    float fHeldTimeSec;
    bool bInputAllowed;
    ThumbstickInputHandler() : Input(DAT_145c08fd8), fHeldTimeSec(0), bInputAllowed(true) {}
};
struct TargetHeading;
struct PartInfo { unsigned __int64 partState[7]; };
struct ActionInfo { unsigned __int64 actionState[7]; };
class VatsMenuObj : public BSGFxShaderFXTarget, public BSInputEventUser,
                    public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<TESContainerChangedEvent> {
    Scaleform::Ptr<Movie> spMovie;
    ManagedValue ASCodeObj;
    GameState GState;
    ASFunctionHandler ASHandler;
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
    BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
    BSTSmallArray<bool, 26> BodyPartTargetableA;
    class FXPartInfo;
    BSTSmallArray<FXPartInfo *, 16> FXPartsA;
    BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
    BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;
    unsigned uiHeadingTargetIndex, uiSelectedPartIndex;
    int eStateIndex;
    NiPointer<ImageSpaceModifierInstance> spMenuImagespace;
    BSGFxShaderFXTarget ResistancesInstance, ResistanceBracketsInstance, ApplyCriticalInstance, FourLeafInstance;
    BSInputEnableLayer *spInputLayer;
    CommandPtr spPredictionCommand, spPrevPlaybackCommand;
    ThumbstickInputHandler PartSelectionInput, TargetSelectionInput;
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent CurrentPerkVB;
    BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;
    float fTransitionDurationSec, fTransitionElapsedSec, fTransitionBeginTimeMult, fTransitionEndTimeMult;
    float fPrevActionPoints, fPrevCriticalCharge;
    unsigned uiPrevCriticalCount;
    float fPartChanceUpdateTimer, fOccQueryIssueTimer, fTargetSelectTimer, fUpdateTargetsTimer;
    float MeleeMaxStraightLineDist, MeleeMaxValidDistance, MeleeMinDistToApplyDmgBonus, MeleeDmgMultAtMaxDist;
    bool bWantFreeLook, bExitInputPressed, bCameraFocusedOnPart, bMeleeAttacking, bPlayerCoverPeeking;
    void OnCritAnimationComplete(const Scaleform::GFx::FunctionHandler::Params &);
public:
    virtual ~VatsMenuObj();
    VatsMenuObj(Movie &arMovie);
};
static_assert(sizeof(VatsMenuObj) == 5600, "Menu layout");

// src: PC_PDB_2019 0x140bd5f20
VatsMenuObj::VatsMenuObj(Movie &arMovie)
    : BSGFxShaderFXTarget(arMovie, "root1.MenuInstance"), spMovie(&arMovie), ASHandler(*this),
      uiHeadingTargetIndex(~0u), uiSelectedPartIndex(~0u), eStateIndex(8),
      ResistancesInstance(ChildValue().get(this, "ResistancesInstance")),
      ResistanceBracketsInstance(ChildValue().get(this, "ResistanceBracketsInstance")),
      ApplyCriticalInstance(ChildValue().get(this, "ApplyCriticalInstance")),
      FourLeafInstance(ChildValue().get(this, "FourLeafInstance")),
      spInputLayer(0), spPredictionCommand(new VATSCommand),
      fTransitionDurationSec(0), fTransitionElapsedSec(0), fTransitionBeginTimeMult(0), fTransitionEndTimeMult(0),
      fPrevActionPoints(0), fPrevCriticalCharge(0), uiPrevCriticalCount(0),
      fPartChanceUpdateTimer(DAT_143782d78), fOccQueryIssueTimer(DAT_143782d90),
      fTargetSelectTimer(0), fUpdateTargetsTimer(0), MeleeMaxStraightLineDist(0), MeleeMaxValidDistance(0),
      MeleeMinDistToApplyDmgBonus(0), MeleeDmgMultAtMaxDist(0), bWantFreeLook(false), bExitInputPressed(false),
      bCameraFocusedOnPart(false), bMeleeAttacking(false), bPlayerCoverPeeking(false) {
    FUN_141b20a70(DAT_1458d0780, &spInputLayer, "VATS Menu Input Layer");
    FUN_141b21ea0(DAT_1458d0780, spInputLayer->uiLayerID, ~0u, false, 2);
    FUN_141b21ea0(DAT_1458d0780, spInputLayer->uiLayerID, 0x80a, true, 2);
    if (DAT_143782da8)
        FUN_141b21ea0(DAT_1458d0780, spInputLayer->uiLayerID, 1, true, 2);
    FUN_141b21fc0(DAT_1458d0780, spInputLayer->uiLayerID, 0x20, false, 2);
    FUN_140f435a0(DAT_1459da218);

    BodyPartTargetableA.resize(26);
    for (unsigned i = 0; i < BodyPartTargetableA.size; ++i)
        BodyPartTargetableA[i] = false;
    for (unsigned i = 0; i < 16; ++i)
        BodyPartTargetableA[DAT_143782bd0[i]] = true;

    ASHandler.RegisterCodeObject(*spMovie.pObject, *this);
    AddShaderObject(ShaderFXObjectsA, &ResistancesInstance);
    AddShaderObject(ShaderFXObjectsA, &ResistanceBracketsInstance);
    AddShaderObject(ShaderFXObjectsA, &ApplyCriticalInstance);
    AddShaderObject(ShaderFXObjectsA, &FourLeafInstance);
    AddFunction(*this, &VatsMenuObj::OnCritAnimationComplete, BSFixedStringCS("OnCritAnimationComplete"), ApplyCriticalInstance);
    AddFunction(*this, &VatsMenuObj::OnCritAnimationComplete, BSFixedStringCS("OnCritAnimationComplete"), FourLeafInstance);
    FUN_1420f1c20(&ResistancesInstance, 1, 1.0f);
    FUN_1420f1d90(&ApplyCriticalInstance, 2, 1.0f);
    FUN_1420f1d90(&FourLeafInstance, 2, 1.0f);
    ManagedValue partDistMult(DAT_143782e50);
    FUN_1420f0b50(this, "PartSelectDistanceWeight", &partDistMult);
    CommandActor commandActor(FUN_140eb5ce0(DAT_145aa4388));
    if (commandActor.actor)
        FUN_140d8a3b0(commandActor.actor, false, false);
    FUN_140fe3de0(DAT_1458e2a30);
    FUN_140fe4d90(DAT_1458e2a30);
    BGSObjectInstanceT<TESObjectWEAP> playerWeapon;
    FUN_140dffd00(DAT_145aa4388, &playerWeapon, DAT_1458e2998);
    bMeleeAttacking = FUN_140699530(FUN_140699220(playerWeapon.pObject ? playerWeapon.pObject->WeaponData.eType : 0));
    if (bMeleeAttacking) {
        MeleeMaxStraightLineDist = DAT_143728b20;
        FUN_140560d00(0x97, DAT_145aa4388, &playerWeapon, &MeleeMaxStraightLineDist);
        if (DAT_143728b20 > MeleeMaxStraightLineDist)
            MeleeMaxStraightLineDist = DAT_143728b20;
        MeleeMaxValidDistance = MeleeMaxStraightLineDist + DAT_143728b38;
        MeleeMinDistToApplyDmgBonus = MeleeMaxStraightLineDist;
        FUN_140560d00(0x99, DAT_145aa4388, &playerWeapon, &MeleeMinDistToApplyDmgBonus);
        MeleeDmgMultAtMaxDist = 1.0f;
        FUN_140560d00(0x98, DAT_145aa4388, &playerWeapon, &MeleeDmgMultAtMaxDist);
    }
}
}
