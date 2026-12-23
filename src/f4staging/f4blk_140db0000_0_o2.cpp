// src/f4staging/f4blk_140db0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x140db01c0
namespace f4m_140db01c0 {
// Actor state block (vtable then two packed flag words).
class ActorState_140db01c0
{
public:
    bool FUN_140e23070(uint32_t flag);

    uint32_t GetLifeState() const { return (flags1 >> 14) & 7; }
    uint32_t GetSitSleepState() const { return (flags2 >> 11) & 7; }

    void* vtable;           // 0x00
    uint32_t flags1;        // 0x08
    uint32_t flags2;        // 0x0C
};

class Actor_140db01c0
{
public:
    uint32_t FUN_140db01c0();

    char pad000[0x128];
    ActorState_140db01c0 state;     // 0x128
};

// 2 when not alive (life state other than 0 or 5), 1 when state flag 0x400 is set, 3 when sit/sleep state is 1, else 0.
uint32_t Actor_140db01c0::FUN_140db01c0()
{
    uint32_t result = 0;
    ActorState_140db01c0& actorState = state;
    uint32_t lifeState = actorState.GetLifeState();
    if (lifeState != 0 && lifeState != 5)
        return 2;
    if (actorState.FUN_140e23070(0x400))
        return 1;
    if (state.GetSitSleepState() == 1)
        result = 3;
    return result;
}
}   // namespace f4m_140db01c0

// @f4 0x140db0240
namespace f4m_140db0240 {
extern void* DAT_1458ceb28;
extern bool DAT_143792958;

bool FUN_14124b0f0(void* camera);

class ActorState {
public:
    void* vtable;
    unsigned int flags1;
    unsigned int bWantBlocking : 1;
    unsigned int eWeaponState : 3;

    bool IsNotDrawn() const { return eWeaponState < 2 || eWeaponState > 5; }
};

class Actor {
public:
    char base[0x128];
    ActorState state;
    char pad[0x43c - 0x138];
    unsigned int uiFlags;

    bool UseScreenSpaceMovement() const;
};

// src: PC_PDB_2019 0x140db0240
bool Actor::UseScreenSpaceMovement() const {
    if (FUN_14124b0f0(DAT_1458ceb28)) {
        return false;
    }
    bool notDrawn = state.IsNotDrawn();
    bool bit = ((uiFlags >> 1) & 1) != 0;
    if (bit || notDrawn) {
        if (DAT_143792958) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140db0240

// @f4 0x140db02a0
namespace f4m_140db02a0 {
class Actor;

bool FUN_140db02a0(const Actor*)
{
    return false;
}
}   // namespace f4m_140db02a0

// @f4 0x140db02b0
namespace f4m_140db02b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140db02b0
{
    explicit ScopedMemoryContext_140db02b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140db02b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void* FUN_140dadfb0(void* owner) throw();
void FUN_140f213a0(void* self, void* a, void* b) throw();

void FUN_140db02b0(void* owner, void* a, void* b)
{
    ScopedMemoryContext_140db02b0 scope(0x4a);
    FUN_140f213a0(FUN_140dadfb0(owner), a, b);
}
}   // namespace f4m_140db02b0

// @f4 0x140db0320
namespace f4m_140db0320 {
// Actor::ComputeDistanceFromPathAndGoal  // src: PDB 1.10.155

extern unsigned int DAT_1467347b4;            // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // dynamic-initialization guard  // src: PDB 1.10.155
extern unsigned __int64 DAT_1458cd038;

void FUN_140768860(unsigned __int64 pathing, void* loc, const void* locCoord, void* cell, void* worldSpace) throw();
void* FUN_140dadfb0(void* actor) throw();
bool FUN_140f213a0(void* mover, void* loc, void* retInfo) throw();
void FUN_1424891c0(void* loc) throw();

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() throw() { DAT_146a8c9c0 = saved; }
};

struct BSPathingLocation
{
    char pad[0x30];
    ~BSPathingLocation() throw()
    {
        FUN_1424891c0(this);
    }
};

struct DistanceFromPointToPathInfo;

struct Actor
{
    bool FUN_140db0320(
        const void* arLocation,
        void* apCell,
        void* apWorldSpace,
        DistanceFromPointToPathInfo* arRetDistanceInfo);
};

bool Actor::FUN_140db0320(
    const void* arLocation,
    void* apCell,
    void* apWorldSpace,
    DistanceFromPointToPathInfo* arRetDistanceInfo)
{
    AllocationTagScope scopeOuter(74);

    BSPathingLocation loc;
    FUN_140768860(DAT_1458cd038, &loc, arLocation, apCell, apWorldSpace);

    bool result;
    {
        AllocationTagScope scopeInner(74);
        void* mover = FUN_140dadfb0(this);
        result = FUN_140f213a0(mover, &loc, arRetDistanceInfo);
    }

    return result;
}
}   // namespace f4m_140db0320

// @f4 0x140db03e0
namespace f4m_140db03e0 {
void FUN_140f20f60(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140db03e0(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f20f60(result, apArg2);
}
}   // namespace f4m_140db03e0

// @f4 0x140db0410
namespace f4m_140db0410 {
void FUN_140f21050(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140db0410(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21050(result, apArg2);
}
}   // namespace f4m_140db0410

// @f4 0x140db0440
namespace f4m_140db0440 {
// src: PC_PDB_2019 0x140db0440

extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;

void* FUN_140dadfb0(void* self);

class Actor
{
public:
    NiPoint3 GetNextNodeLocation();
};

NiPoint3 Actor::GetNextNodeLocation()
{
    FUN_140dadfb0(this);
    NiPoint3 p;
    p.x = DAT_1438487e0;
    p.y = DAT_1438487e4;
    p.z = DAT_1438487e8;
    return p;
}
}   // namespace f4m_140db0440

// @f4 0x140db0490
namespace f4m_140db0490 {
void FUN_140dadfb0();

int FUN_140db0490()
{
    FUN_140dadfb0();
    return 0;
}
}   // namespace f4m_140db0490

// @f4 0x140db04b0
namespace f4m_140db04b0 {
void FUN_140dadfb0();

uint8_t FUN_140db04b0()
{
    FUN_140dadfb0();
    return 0;
}
}   // namespace f4m_140db04b0

// @f4 0x140db04d0
namespace f4m_140db04d0 {
void FUN_140dadfb0();

int FUN_140db04d0()
{
    FUN_140dadfb0();
    return 0;
}
}   // namespace f4m_140db04d0

// @f4 0x140db05a0
namespace f4m_140db05a0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSFixedString;
extern "C" const BSFixedString DAT_1465948e0;
extern "C" float DAT_1437926a0;

enum ACTOR_LOS_LOCATION { kEyes = 1 };

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void Slot02() const = 0;
    virtual void Slot03() const = 0;
    virtual void Slot04() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void Slot06() const = 0;
    virtual void Slot07() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual void Slot10() const = 0;
    virtual void Slot11() const = 0;
    virtual void Slot12() const = 0;
    virtual void Slot13() const = 0;
    virtual void Slot14() const = 0;
    virtual bool GetPointAtPathDistance(float, NiPoint3A&) const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual IMovementInterface* GetMutableInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void Slot01() const;
    virtual void Slot02() const;
    virtual void Slot03() const;
    virtual void Slot04() const;
    virtual float GetMovementSpeed() const;
};

class Actor {
public:
    const NiPoint3& GetLocationOnActor() const;
    bool ComputePathLookAtPoint(float, float, float, NiPoint3A&) const;

private:
    typedef NiPoint3* (*LOSMethod)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
    struct VTable {
        void* precedingLOS[0x898 / sizeof(void*)];
        LOSMethod calculateLOSLocation;
    };
    const VTable* vtable;
    char precedingActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char precedingMovementController[0x318 - 0x128 - sizeof(ActorState)];
    const IMovementControllerRegisterInterface* movementController;
};

// src: PC_PDB_2019 0x140db05a0
bool Actor::ComputePathLookAtPoint(float minDistance, float maxDistance, float lookAheadTime, NiPoint3A& point) const
{
    const IMovementQueryPathFollowing* path = movementController ?
        static_cast<const IMovementQueryPathFollowing*>(movementController->GetInterface(DAT_1465948e0)) : nullptr;
    bool found = path != nullptr;
    if (found) {
        float distance = actorState.GetMovementSpeed() * lookAheadTime;
        if (distance > maxDistance)
            distance = maxDistance;
        else if (!(distance >= minDistance))
            distance = minDistance;

        struct {
            float goalRadius;
            NiPoint3 eyeLocation;
        } lookAt;

        found = path->GetPointAtPathDistance(distance, point);
        if (!found) {
            float goalDistance = 0.0f;
            if (path->GetDistanceToCurrentGoal(goalDistance) && goalDistance >= minDistance) {
                lookAt.goalRadius = 0.0f;
                found = path->GetCurrentGoalAndRadius(point, lookAt.goalRadius);
            }
        }
        if (found) {
            const float heightOffset = DAT_1437926a0;
            const NiPoint3* eyeLocation = vtable->calculateLOSLocation(this, &lookAt.eyeLocation, kEyes);
            point.z += eyeLocation->z - GetLocationOnActor().z - heightOffset;
        }
    }
    return found;
}
}   // namespace f4m_140db05a0

// @f4 0x140db0710
namespace f4m_140db0710 {
// The state word whose bit 8 selects the extra sub-object step.  src: reasoned name
struct Flags43c {
    uint32_t low : 8;       // bits 0..7
    uint32_t blocked : 1;   // bit 8
    uint32_t high : 23;     // bits 9..31
};

// The object's vtable, addressed by the slot the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad2d0[0x2d0 / sizeof(void*)];
    bool (*check)(void* self);
};

// The sub-object's vtable.  src: reasoned name
struct SubVtable {
    void* pad88[0x88 / sizeof(void*)];
    bool (*apply)(void* self, uint32_t id, uint8_t* result);
};

// The sub-object at +0x48.  src: reasoned name
struct SubObject {
    void* vtable;   // +0x00
};

// The object whose state is tested.  src: reasoned name
struct StateObject {
    void* vtable;            // +0x00
    char pad08[0x40];        // +0x08
    SubObject sub;           // +0x48
    char pad50[0x130 - 0x50];
    uint32_t flags130;       // +0x130
    uint8_t byte134;         // +0x134
    char pad135[0x300 - 0x135];
    void* field300;          // +0x300
    char pad308[0x43c - 0x308];
    Flags43c flags43c;       // +0x43c
};

extern "C" bool FUN_140d8a160(StateObject* self);

// Reads the extra-step flag.  src: reasoned name
static inline bool IsBlocked(const Flags43c& flags)
{
    return flags.blocked != 0;
}

// Tells whether the object may still change state.
bool FUN_140db0710(StateObject* self)
{
    uint8_t result = 0;

    return (self->field300 != NULL
            && (FUN_140d8a160(self)
                || (self->byte134 & 1) != 0
                || (!((ObjectVtable*)self->vtable)->check(self)
                    && (self->flags130 & 0x1e00000) == 0xc00000)))
        && (!IsBlocked(self->flags43c)
            || !((SubVtable*)self->sub.vtable)->apply(&self->sub, 0x21, &result)
            || result == 0);
}
}   // namespace f4m_140db0710

// @f4 0x140db0910
namespace f4m_140db0910 {
// Minimal stand-in for the owning object; the field of interest is at offset 0x310.
struct Fun140db0910Owner {
    char pad[0x310];
    void* field_310;
};

// Releases the contents held by the object when the held pointer is cleared.
void FUN_140db94f0(Fun140db0910Owner* obj);

void FUN_140db0910(Fun140db0910Owner* obj, void* value) {
    if (obj->field_310 != value) {
        if (!value)
            FUN_140db94f0(obj);
        obj->field_310 = value;
    }
}
}   // namespace f4m_140db0910

// @f4 0x140db0a90
namespace f4m_140db0a90 {
class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};
class TESForm {
public:
    virtual ~TESForm();
    unsigned __int64 unk08, unk10, unk18;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    unsigned int uiRefCount;
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template<class T> class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectCELL;
class BGSInventoryList;
struct OBJ_REFR {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    BGSInventoryList* pInventoryList;
    float GetScale() const;
    ExtraDataList* spExtraList;
    unsigned __int64 unk108;
};

class AIProcess;



class MagicTarget { public: virtual ~MagicTarget(); unsigned __int64 unk08, unk10; };
class ActorState { public: virtual ~ActorState(); unsigned __int64 state; };
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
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
    public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    float CalculateCachedRadius() const;
};
class TESPackage;
class ActorPackageData;
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    unsigned int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};
class CachedValues {
public:
    float fCachedRadius, fCachedWidth, fCachedLength, fCachedForwardLength;
    float fCachedDPS, fCachedEyeLevel, fCachedWalkSpeed, fCachedRunSpeed;
    float fCachedJogSpeed, fCachedFastWalkSpeed;
    unsigned int uiBooleanValues, iFlags;
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    CachedValues* QCachedValues() const { return pCachedValues; }
};

// src: PC_PDB_2019 0x140db0a90
float Actor::CalculateCachedRadius() const {
    NiPoint3 boundMax, boundMin;
    typedef void (*GetBound)(const Actor*, NiPoint3*);
    const void* const* vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x94]))(this, &boundMax);
    vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x93]))(this, &boundMin);
    float width = (boundMax.x > -boundMin.x ? boundMax.x : -boundMin.x) * 2.0f;
    float length = (boundMax.y > -boundMin.y ? boundMax.y : -boundMin.y) * 2.0f;
    float radius = width > length ? width : length;
    if (radius > 0.0f) {
        radius = GetScale() * radius * 0.5f;
        radius = radius > 16.0f ? radius : 16.0f;
        CachedValues* cache = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
        if (cache) {
            cache->fCachedRadius = radius;
            cache->iFlags |= 1;
        }
        return radius;
    }
    return 16.0f;
}
}   // namespace f4m_140db0a90

// @f4 0x140db0b80
namespace f4m_140db0b80 {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Obj {
    void** vtable;
};

float FUN_1403f8540(Obj* self);

float FUN_140db0b80(Obj* self)
{
    Vec3 v1;
    Vec3 v2;
    ((void (*)(Obj*, Vec3*))self->vtable[148])(self, &v1);
    ((void (*)(Obj*, Vec3*))self->vtable[147])(self, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = FUN_1403f8540(self) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid = *(void**)((uint8_t*)self + 0x300);
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 4) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 2;
        }
    }
    return r;
}
}   // namespace f4m_140db0b80

// @f4 0x140db0c40
namespace f4m_140db0c40 {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    uint8_t gap1[0x4];
    float x;
    float y;
    float z;
};

struct Obj {
    void** vtable;
    float FUN_140db0c40();
    ~Obj() throw() {}
};

float FUN_1403f8540(Obj* self);

float Obj::FUN_140db0c40()
{
    Vec3 v1;
    ((void (*)(Obj*, Vec3*))this->vtable[148])(this, &v1);
    union {
    Vec3 v2;
    uint8_t pad_1[4]; };
    ((void (*)(Obj*, Vec3*))this->vtable[147])(this, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = FUN_1403f8540(this) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid;
        {
          mid = *(void**)(((uint8_t*)this) + 0x300);
        }
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 8) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 4;
        }
    }
    return r;
}
}   // namespace f4m_140db0c40

// @f4 0x140db0d00
namespace f4m_140db0d00 {
extern float DAT_142c4b1bc;

struct Object_140db0d00 {
    float x;
    float y;
    float z;
};

// src: RTTI
class TESObjectREFR;

struct RefVtbl_140db0d00 {
    void* unk000[147];
    void (*unk498)(const TESObjectREFR* self, Object_140db0d00* out);
    void (*unk4a0)(const TESObjectREFR* self, Object_140db0d00* out);
};

// src: PC_PDB_2019 0x1403f8540
class TESObjectREFR {
public:
    RefVtbl_140db0d00* vtbl;

    float GetScale() const;  // src: PC_PDB_2019 0x1403f8540
};

struct MiddleHigh_140db0d00 {
    char unk00[0xc];
    float cachedForwardLength;
    char unk10[0x1c];
    uint32_t flags;
};

struct Process_140db0d00 {
    char unk00[0x58];
    MiddleHigh_140db0d00* middleHigh;
};

// src: RTTI
class Actor : public TESObjectREFR {
public:
    char unk008[0x2f8];
    Process_140db0d00* pCurrentProcess;

    float CalculateCachedForwardLength() const;
};

// src: PC_PDB_2019 0x140db0d00
float Actor::CalculateCachedForwardLength() const
{
    Object_140db0d00 boundMax;
    vtbl->unk4a0(this, &boundMax);
    Object_140db0d00 boundMin;
    vtbl->unk498(this, &boundMin);
    float result;
    float length = boundMax.y;
    if (length - boundMin.y > 0.0f) {
        length *= GetScale();
        MiddleHigh_140db0d00* middleHigh = pCurrentProcess ? pCurrentProcess->middleHigh : 0;
        result = length;
        if (middleHigh) {
            middleHigh->cachedForwardLength = length;
            middleHigh->flags |= 0x8000;
        }
    } else {
        result = DAT_142c4b1bc;
    }
    return result;
}
}   // namespace f4m_140db0d00

// @f4 0x140db0e90
namespace f4m_140db0e90 {
// FUN_140db0e90: Actor::PrecalculateCachedValues  // src: PDB 1.10.155

void FUN_140db0a90(void* actor);
void FUN_140db0b80(void* actor);
void FUN_140db0c40(void* actor);
void FUN_140db0d00(void* actor);
void FUN_140db0da0(void* actor);
void FUN_140e015c0(void* actor);

struct CachedValuesVTable
{
    unsigned char pad0[0x788];
    void (*inCombatantFaction)(void* actor);
    unsigned char pad1[0x160];
    void (*ownerIsUndead)(void* actor);
    void (*ownerIsNPC)(void* actor);
};

void FUN_140db0e90(void* actor)
{
    FUN_140db0a90(actor);
    FUN_140db0b80(actor);
    FUN_140db0c40(actor);
    FUN_140db0d00(actor);
    FUN_140e015c0(actor);
    FUN_140db0da0(actor);

    CachedValuesVTable* vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsNPC(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsUndead(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->inCombatantFaction(actor);
}
}   // namespace f4m_140db0e90

// @f4 0x140db0f00
namespace f4m_140db0f00 {
extern "C" void* DAT_145ad3b60;

extern "C" void FUN_140db0f00(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* inner = *reinterpret_cast<void**>(p + 0x318);
    void** vt = *reinterpret_cast<void***>(inner);
    void* result = reinterpret_cast<void* (*)(void*, void*)>(vt[3])(inner, &DAT_145ad3b60);
    if (result != nullptr) {
        void** rvt = *reinterpret_cast<void***>(result);
        reinterpret_cast<void (*)(void*, uint8_t)>(rvt[5])(result, flag);
    }
}
}   // namespace f4m_140db0f00

// @f4 0x140db0f40
namespace f4m_140db0f40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ac6b70;
extern SingletonSource DAT_145ac6b80;
Singleton* FUN_140de1f80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140db0f40()
{
    if (!DAT_145ac6b70)
        DAT_145ac6b70 = FUN_140de1f80(&DAT_145ac6b80);
}
}   // namespace f4m_140db0f40

// @f4 0x140db0f70
namespace f4m_140db0f70 {
struct MessageHandlerNodePool;
struct MovementMessageHandlerList
{
    const void* dispatch;
    std::aligned_storage<0x218, 8>::type listState;
    std::aligned_storage<8, 8>::type nodePool;
};

extern MovementMessageHandlerList* DAT_145ac6b70;
extern const char DAT_142d40f10;
void FUN_140de44f0(MessageHandlerNodePool* pool);

void FUN_140db0f70()
{
    MovementMessageHandlerList* list = DAT_145ac6b70;
    if (list)
    {
        MessageHandlerNodePool* pool = reinterpret_cast<MessageHandlerNodePool*>(&list->nodePool);
        DAT_145ac6b70 = 0;
        FUN_140de44f0(pool);
        list->dispatch = &DAT_142d40f10;
        DAT_145ac6b70 = 0;
    }
}
}   // namespace f4m_140db0f70
