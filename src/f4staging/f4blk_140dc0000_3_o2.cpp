// src/f4staging/f4blk_140dc0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140dc3010
namespace f4m_140dc3010 {
struct Event { char pad[8]; };
extern Event DAT_1458d5228;
struct ActorMain { void FUN_14081d3f0(Event*, unsigned int); };
struct ActorSub {
    void FUN_140e22eb0(unsigned int, unsigned char);
    bool FUN_140dc3010(unsigned char value);
};
bool ActorSub::FUN_140dc3010(unsigned char value) {
    FUN_140e22eb0(6, value);
    ((ActorMain*)((char*)this - 0xe0))->FUN_14081d3f0(&DAT_1458d5228, value != 0);
    return true;
}
}   // namespace f4m_140dc3010

// @f4 0x140dc3060
namespace f4m_140dc3060 {
// Actor, virtual function slot 1 of the base subobject at Actor + 0x114.
// The incoming pointer sits 0x114 bytes inside the Actor; the value read is
// the first dword of the Actor itself.
int32_t FUN_140dc3060(void* subobject)
{
    return *reinterpret_cast<int32_t*>(static_cast<char*>(subobject) - 0x114);
}
}   // namespace f4m_140dc3060

// @f4 0x140dc3070
namespace f4m_140dc3070 {
extern uint64_t DAT_1458cd038;
uint64_t FUN_140768570(uint64_t, uint64_t, uint64_t);
void FUN_1424891f0(uint64_t, uint64_t);
void FUN_1424891c0(uint64_t);

void FUN_140dc3070(int64_t argument1,uint64_t argument2)

{
  uint64_t value1;
  uint8_t value2 [48];
  
  value1 = FUN_140768570((uint64_t)(DAT_1458cd038),(uint64_t)(value2),(uint64_t)(argument1 + -0x128));
  FUN_1424891f0((uint64_t)(argument2),(uint64_t)(value1));
  FUN_1424891c0((uint64_t)(value2));
  return;
}
}   // namespace f4m_140dc3070

// @f4 0x140dc30c0
namespace f4m_140dc30c0 {
// src: REASONED copies the observed fields in order.
void CopyDwordMinus58To0AndMinus54To4AndMinus50To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[-22];
    dest[1] = src[-21];
    dest[2] = src[-20];
}
}   // namespace f4m_140dc30c0

// @f4 0x140dc3110
namespace f4m_140dc3110 {
struct ActorProcess;

struct Point3
{
    float x;
    float y;
    float z;
};

struct Actor
{
    uint8_t referenceState[0x1d8];
    ActorProcess* process;
};

extern const Point3 DAT_145c08da0;
const Point3* FUN_140e739f0(ActorProcess*);

void FUN_140dc3110(const Actor* actor, Point3& position)
{
    ActorProcess* process = actor->process;
    position = process ? *FUN_140e739f0(process) : DAT_145c08da0;
}
}   // namespace f4m_140dc3110

// @f4 0x140dc3160
namespace f4m_140dc3160 {
bool FUN_140024370(void* self);
float FUN_140e73970(void* object);

struct ComponentHost_140dc3160 {
    char unk000[0x1d8];
    void* extra;
};

struct ComponentView_140dc3160 {
    char unk000[0x300];
    void* object;
};

float FUN_140dc3160(ComponentHost_140dc3160* host)
{
    ComponentView_140dc3160* view = (ComponentView_140dc3160*)((char*)host - 0x128);
    if (host->extra != 0 && !FUN_140024370(view)) {
        return FUN_140e73970(view->object);
    }
    return 0.0f;
}
}   // namespace f4m_140dc3160

// @f4 0x140dc31b0
namespace f4m_140dc31b0 {
extern "C" __m128 FUN_140e739b0(void* self);

extern "C" __m128 FUN_140dc31b0(void* self)
{
    void* ptr = *(void**)((uint8_t*)self + 0x1d8);

    if (ptr != nullptr)
    {
        return FUN_140e739b0(ptr);
    }

    return _mm_setzero_ps();
}
}   // namespace f4m_140dc31b0

// @f4 0x140dc32c0
namespace f4m_140dc32c0 {
namespace Movement
{
    // src: PC_PDB_2019
    struct MaxSpeeds
    {
        void ModifyTranslationSpeeds(float multiplier);

        // src: reasoned from the translation and rotation speed modifiers
        void ModifySpeeds(float multiplier)
        {
            for (size_t row = 0; row < 7; ++row) {
                for (size_t direction = 0; direction < 4; ++direction) {
                    Speeds[row][direction] *= multiplier;
                }
            }
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019
class AIProcess
{
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& maxSpeeds) const;
};

// src: PC_PDB_2019
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

private:
    // The Actor layout gives the extent of this base subobject.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    // The Actor layout gives the extent of this base subobject.
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019
class ActorState
{
protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const = 0;

private:
    uint64_t : 64;
};

// src: PC_PDB_2019
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019
class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// src: PC_PDB_2019
template <class Event>
class BSTEventSource
{
    // src: reasoned from the allocator and count in the event arrays
    struct SinkArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    };

    BSSpinLock lock;  // src: reasoned from the event dispatcher layout
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

class TESForm;
class BGSLocation;

// src: PC_PDB_2019
class Actor :
    public TESObjectREFR,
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
    bool IsMobile() const;
    bool CanMove() const;
    bool ComputeCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const;

protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;

private:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc32c0
bool Actor::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const
{
    bool haveSpeeds = false;
    const AIProcess* process = pCurrentProcess;
    if (process && process->GetCachedMovementSpeeds(arRetMaxSpeeds)) {
        haveSpeeds = true;
    } else {
        haveSpeeds = ComputeCurrentMaxSpeeds(arRetMaxSpeeds);
    }

    if (!IsMobile()) {
        arRetMaxSpeeds.ModifySpeeds(0.0f);
    } else if (!CanMove()) {
        arRetMaxSpeeds.ModifyTranslationSpeeds(0.0f);
    }
    return haveSpeeds;
}
}   // namespace f4m_140dc32c0

// @f4 0x140dc33b0
namespace f4m_140dc33b0 {
class ActorPrimaryBase {
public:
    virtual ~ActorPrimaryBase();
    char pad[0x120];
};

class ActorMovementStateBase {
public:
    virtual ~ActorMovementStateBase();
protected:
    virtual float DoGetMovementHeight() const;
};

class Actor : public ActorPrimaryBase, public ActorMovementStateBase {
public:
    float GetHeight() const;
protected:
    virtual float DoGetMovementHeight() const;
};

// src: PC_PDB_2019 0x140dc33b0
float Actor::DoGetMovementHeight() const {
    return GetHeight();
}
}   // namespace f4m_140dc33b0

// @f4 0x140dc33d0
namespace f4m_140dc33d0 {
char* FUN_140e72d50(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140dc33d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1D8));
    if (value1 != 0) {
        char* result2 = FUN_140e72d50(value1);
        if (result2 != 0) {
            float value3 = *reinterpret_cast<float*>((result2 + 0x334));
            return value3;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_140dc33d0

// @f4 0x140dc3410
namespace f4m_140dc3410 {
extern "C" void FUN_140dc3410(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* o = reinterpret_cast<uint8_t*>(out);
    *reinterpret_cast<uint32_t*>(o) = *reinterpret_cast<uint32_t*>(p - 0x58);
    *reinterpret_cast<uint32_t*>(o + 4) = *reinterpret_cast<uint32_t*>(p - 0x54);
    *reinterpret_cast<uint32_t*>(o + 8) = *reinterpret_cast<uint32_t*>(p - 0x50);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef float (*FUN_VTABLE_FUNC)(void*);
    float result = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x80 / 8])(p);
    *reinterpret_cast<float*>(o + 8) = result + *reinterpret_cast<float*>(o + 8);
}
}   // namespace f4m_140dc3410

// @f4 0x140dc3530
namespace f4m_140dc3530 {
struct Actor_140dc3530;
struct ActorData_140dc3530;
struct ActorComponent_140dc3530;

struct ActorData_140dc3530 {
    uint8_t pad0[0x4];
    float radius; // +0x4
    uint8_t pad8[0x24];
    uint32_t flags; // +0x2c
};

struct ActorComponent_140dc3530 {
    void* vtbl; // +0x0
    uint8_t pad8[0x50];
    ActorData_140dc3530* owner; // +0x58

    ActorData_140dc3530* QOwner() const;
};

inline ActorData_140dc3530* ActorComponent_140dc3530::QOwner() const
{
    return owner;
}

struct ActorRef_140dc3530 {
    uint8_t pad0[0x1d8];
    ActorComponent_140dc3530* component; // +0x1d8
};

const float DAT_142c4b1a0 = 0.5f;
const float DAT_142c4b1b8 = 5.0f;

float FUN_140db0b80(const Actor_140dc3530* apActor);

float FUN_140dc3530(const ActorRef_140dc3530* self)
{
    const Actor_140dc3530* actor = (const Actor_140dc3530*)((const uint8_t*)self - 0x128);
    ActorData_140dc3530* data = self->component ? self->component->QOwner() : NULL;
    float radius;
    if (data != nullptr && ((uint8_t)~(data->flags >> 1) & 1) == 0)
        radius = data->radius;
    else
        radius = FUN_140db0b80(actor);
    return radius * DAT_142c4b1a0 + DAT_142c4b1b8;
}
}   // namespace f4m_140dc3530

// @f4 0x140dc3590
namespace f4m_140dc3590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142c4ad08[];
extern float DAT_143792ba0;
extern float DAT_143792ba4;
extern float DAT_143792ba8;
extern float DAT_143792bac;
extern float DAT_143792bb0;
extern float DAT_143792bb4;
extern float DAT_143792bb8;

extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b0efd0(void*, int, int, int);

struct SmartPtrBase
{
    virtual void Release(int);
    long refCount;
};

struct MovementParameters
{
    void* vtable;
    long refCount;
    uint8_t padc[0x4];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
};

struct SmartPtr
{
    MovementParameters* ptr;
};

class Actor
{
public:
    bool FUN_140dc3590(SmartPtr& a);
};

bool Actor::FUN_140dc3590(SmartPtr& a)
{
    float f6 = DAT_143792ba0;
    float f7 = DAT_143792ba4;
    float f8 = DAT_143792ba8;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x30, 0, 0);
    MovementParameters* p = (MovementParameters*)mem;
    if (p != 0)
    {
        float f3 = DAT_143792bb8;
        float f2 = DAT_143792bb4;
        float f1 = DAT_143792bb0;
        void* vt = DAT_142c4ad08;
        float f0 = DAT_143792bac;
        p->refCount = 0;
        (&p->vtable)[0] = vt;
        p->f10 = f6;
        p->f14 = f7;
        p->f18 = f8;
        (&p->f1c)[0] = f0;
        (&p->f20)[0] = f1;
        (&p->f24)[0] = f2;
        (&p->f28)[0] = f3;
    }
    MovementParameters* old = a.ptr;
    if (p != old)
    {
        if (p != 0)
        {
            _InterlockedIncrement(&p->refCount);
        }
        a.ptr = p;
        if (old != 0)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
            {
                ((SmartPtrBase*)old)->Release(1);
            }
        }
    }
    return true;
}
}   // namespace f4m_140dc3590

// @f4 0x140dc36a0
namespace f4m_140dc36a0 {
extern char DAT_143792b90;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140dc36a0() const;
};

const void* BGSProcedureRangeExecState::FUN_140dc36a0() const
{
    return &DAT_143792b90;
}
}   // namespace f4m_140dc36a0

// @f4 0x140dc36b0
namespace f4m_140dc36b0 {
class ActorState;
class MagicTarget;
class Object;

class ActorState {
public:
    uint8_t pad0[0x2c];
    uint8_t flags; // +0x2c
};

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    float value; // +0x0
    uint8_t pad4[0x28];
    uint8_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

extern "C" float FUN_140db0a90(ActorState* state);

float FUN_140dc36b0(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj) {
        uint8_t flag = (uint8_t)~obj->flags;
        if ((flag & 1) == 0) {
            return obj->value;
        }
    }
    return FUN_140db0a90(state);
}
}   // namespace f4m_140dc36b0

// @f4 0x140dc36f0
namespace f4m_140dc36f0 {
class Object;
class ActorState;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x4];
    float value; // +0x4
    uint8_t padc[0x24];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float FUN_140db0b80(ActorState* state);

float FUN_140dc36f0(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 1)) & 1) == 0) {
        return obj->value;
    }
    return FUN_140db0b80(state);
}
}   // namespace f4m_140dc36f0

// @f4 0x140dc3730
namespace f4m_140dc3730 {
class Object;
class ActorState;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x8];
    float value; // +0x8
    uint8_t padc[0x20];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float FUN_140db0c40(ActorState* state);

float FUN_140dc3730(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 2)) & 1) == 0) {
        return obj->value;
    }
    return FUN_140db0c40(state);
}
}   // namespace f4m_140dc3730

// @f4 0x140dc3770
namespace f4m_140dc3770 {
// src: PC_PDB_2019 0x140dc3770
// Actor::DoGetFlightAngleGain (virtual slot 20 of the ActorState base at +0x128)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};



namespace Movement
{
    // named namespace-scope const (not a bare literal): the ctor store goes through a register copy
    static const float DEFAULT_FLIGHT_ANGLE_GAIN = 0.1f;
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }
        float Speeds[7][4];
    };

    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(DEFAULT_FLIGHT_ANGLE_GAIN) {}
        BSFixedString typeName;   // 0x00
        MaxSpeeds defaultData;    // 0x08
        float floatHeight;        // 0x78
        float flightAngleGain;    // 0x7c
    };
}

class AIProcess;
class BGSMovementType;
class TESRace;
class Actor;

extern "C" bool FUN_140e47980(const AIProcess* apProcess, Movement::TypeData& arData);
extern "C" const BGSMovementType* FUN_140db7eb0(const Actor* apActor);
extern "C" bool FUN_1406029d0(const TESRace* apRace, const BGSMovementType* apType, Movement::TypeData& arData);
extern "C" void FUN_140dc3cd0(const Actor* apActor, Movement::TypeData& arData);

class ActorState
{
public:
    char pad0[0x1d8];
    AIProcess* pCurrentProcess;   // Actor+0x300
    char pad1[0x2f0 - 0x1e0];
    TESRace* pRace;               // Actor+0x418
};

float FUN_140dc3770(const ActorState* apThis)
{
    float fGain = Movement::DEFAULT_FLIGHT_ANGLE_GAIN;
    Movement::TypeData movementType;
    const Actor* pActor = (const Actor*)((const char*)apThis - 0x128);
    if (apThis->pCurrentProcess && FUN_140e47980(apThis->pCurrentProcess, movementType))
    {
        fGain = movementType.flightAngleGain;
    }
    else
    {
        const BGSMovementType* pType = FUN_140db7eb0(pActor);
        if (pType && apThis->pRace && FUN_1406029d0(apThis->pRace, pType, movementType))
        {
            FUN_140dc3cd0(pActor, movementType);
            fGain = movementType.flightAngleGain;
        }
    }
    return fGain;
}
}   // namespace f4m_140dc3770

// @f4 0x140dc3850
namespace f4m_140dc3850 {
char* FUN_140e72d50(char*);
uint32_t FUN_1416a60d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc3850(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1D8));
    if (value1 != 0) {
        char* result2 = FUN_140e72d50(value1);
        if (result2 != 0) {
            return FUN_1416a60d0((result2 + 0x2A0));
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140dc3850

// @f4 0x140dc3890
namespace f4m_140dc3890 {
extern bool DAT_143792940;

struct FUN_140dc3890_Data
{
    uint8_t unk00[0x1d8];
    uint8_t flag : 1; // 0x1d8
    uint8_t unkHigh : 7;
};

// Reasoned: when enabled, whether the data (0x2f0) has flag bit 0 (0x1d8) set.
struct FUN_140dc3890_Object
{
    bool FUN_140dc3890() const;

    uint8_t             unk00[0x2f0];
    FUN_140dc3890_Data* data; // 0x2f0
};

bool FUN_140dc3890_Object::FUN_140dc3890() const
{
    bool result = DAT_143792940;
    if (result && data)
        result = data->flag;
    return result;
}
}   // namespace f4m_140dc3890

// @f4 0x140dc38c0
namespace f4m_140dc38c0 {
struct ProcessData;

struct HighProcess {
    uint32_t* FUN_141d80640(uint32_t* handle);
};

HighProcess* FUN_140e72d50(ProcessData* data);

struct ActorProcess {
    uint32_t FUN_140dc38c0();

    uint8_t unk00[0x1d8];
    ProcessData* data;
};

// Handle of the process target, or 0.
uint32_t ActorProcess::FUN_140dc38c0() {
    uint32_t handle;
    const uint32_t* result;
    HighProcess* process;
    if (data && (process = FUN_140e72d50(data)) != 0) {
        result = process->FUN_141d80640(&handle);
    } else {
        result = &handle;
        handle = 0;
    }
    return *result;
}
}   // namespace f4m_140dc38c0

// @f4 0x140dc3910
namespace f4m_140dc3910 {
struct IMovementQueryInterface {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool IsRotationBlocked() const;
};

struct MovementControllerNPC {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementQueryInterface* QueryInterface(const void* pID) const;
};

extern const char DAT_1465946b8;

class Actor {
protected:
    virtual bool DoCanRotate() const;

public:
    unsigned int uiFlags1;
    char pad1[0x1a8 - 0x0c];
    unsigned int m_uFlags;
    char pad2[0x1f0 - 0x1a8 - 4];
    MovementControllerNPC* spMovementController;

    bool IsFlag4Set() const { return ((m_uFlags >> 4) & 1) != 0; }
};

// src: PC_PDB_2019 0x140dc3910
bool Actor::DoCanRotate() const
{
    IMovementQueryInterface* pIface;
    unsigned int blocked =
        (IsFlag4Set() || (((uiFlags1 >> 21) & 0xf) != 0 && ((uiFlags1 >> 21) & 0xf) != 7)) &&
        (!spMovementController ||
         !(pIface = spMovementController->QueryInterface(&DAT_1465946b8)) ||
         pIface->IsRotationBlocked());

    return (blocked & 0xff) == 0;
}
}   // namespace f4m_140dc3910

// @f4 0x140dc3990
namespace f4m_140dc3990 {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};

struct Request_140dc3990 {
    char pad0[8];
    PathingLocation location;           // 0x10
    float value;                        // 0x40
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

void FUN_142488da0(PathingLocation*);
void FUN_1424891c0(PathingLocation*);
void FUN_1424891f0(PathingLocation*, const PathingLocation&);

class Actor_140dc3990 {
public:
    virtual void v0();
    virtual void v1();
    virtual void GetLocation(PathingLocation* out);
    bool FUN_140dc3990(Request_140dc3990** request);
};

float FUN_1424cb530(Actor_140dc3990* actor);

bool Actor_140dc3990::FUN_140dc3990(Request_140dc3990** request)
{
    PathingLocation loc;
    FUN_142488da0(&loc);
    GetLocation(&loc);
    Request_140dc3990* r = *request;
    uint8_t status = r->location.status;
    FUN_1424891f0(&r->location, loc);
    r->location.status = status;
    r = *request;
    PathingLocation* l = &r->location;
    r->value = FUN_1424cb530(this);
    l->status &= 0xfd;
    l->status |= 1;
    bool result = (*request)->v7();
    FUN_1424891c0(&loc);
    return result;
}
}   // namespace f4m_140dc3990

// @f4 0x140dc3a30
namespace f4m_140dc3a30 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiMatrix3, reduced)
class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& arZAngle, float& arXAngle, float& arYAngle) const throw();

    float entry[3][4];
};

// src: PC_PDB_2019 (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3c
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    char pad08[0x70 - 0x08];
    NiTransform m_kWorld;    // 70
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    NiAVObject* GetFaceTargetSourceNode() const throw();
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3 Angle;          // 00
    char pad0c[4];
    NiPoint3 Location;       // 10
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    char pad08[0xc0 - 0x08];
    OBJ_REFR data;           // c0
    char pade0[0x110 - 0xe0];
};

// src: PC_PDB_2019 (MagicTarget, reduced)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    char pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (ActorState, reduced): the movement-state interface of an actor
class ActorState
{
public:
    virtual ~ActorState();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const = 0;   // 26
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void FUN_140dc3410(NiPoint3& arLocation) const throw();                               // 30

    unsigned int moveMode : 14;   // 08
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int pad08 : 11;
    unsigned int flags0C;         // 0c
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
protected:
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;

public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;   // 300
};

// src: PC_PDB_2019 0x140dc3a30
void Actor::DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const
{
    NiAVObject* pNode = 0;
    if (pCurrentProcess)
        pNode = pCurrentProcess->GetFaceTargetSourceNode();
    if (pNode)
    {
        arLocation = pNode->m_kWorld.m_Translate;
        if (flyState == 0 || flyState == 5)
            arOrientation = data.Angle;
        else
            pNode->m_kWorld.m_Rotate.ToEulerAnglesZXY(arOrientation.z, arOrientation.x, arOrientation.y);
    }
    else
    {
        FUN_140dc3410(arLocation);
        arOrientation = data.Angle;
    }
}
}   // namespace f4m_140dc3a30

// @f4 0x140dc3af0
namespace f4m_140dc3af0 {
struct TargetStruct
{
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" bool FUN_140dc3af0(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140dc3af0

// @f4 0x140dc3bf0
namespace f4m_140dc3bf0 {
extern float DAT_145ac6708;
extern float DAT_145ac6788;
extern float DAT_1437925d8;
extern float DAT_14372bbc8;
extern float DAT_14372bbe0;

struct Actor;

extern Actor* DAT_145aa4388;

uint8_t FUN_140db4ff0(Actor*, Actor*);

void FUN_140dc3bf0(Actor* a, float* out)
{
    float* __restrict rbx = out;
    float xmm0 = DAT_145ac6708;
    void* rax = *(void**)((uint8_t*)a + 752);
    out[0] = xmm0;
    out[1] = xmm0;
    xmm0 = DAT_145ac6788;
    out[2] = xmm0;
    if (rax) {
        float xmm1 = DAT_1437925d8;
        xmm0 = xmm1;
        xmm0 *= *(float*)((uint8_t*)rax + 0x270);
        out[0] = xmm0;
        xmm1 *= *(float*)((uint8_t*)rax + 0x274);
        out[1] = xmm1;
    }
    uint32_t eax = *(uint32_t*)((uint8_t*)a + 8);
    eax = (eax >> 14) & 7;
    if (eax != 0 && 5 != eax) {
        Actor* rcx = (Actor*)((uint8_t*)a - 0x128);
        if (FUN_140db4ff0(rcx, DAT_145aa4388)) {
            xmm0 = DAT_14372bbc8;
            xmm0 *= DAT_1437925d8;
            rbx[0] = xmm0;
            xmm0 = DAT_14372bbe0;
            xmm0 *= DAT_1437925d8;
            rbx[1] = xmm0;
        }
    }
}
}   // namespace f4m_140dc3bf0

// @f4 0x140dc3cb0
namespace f4m_140dc3cb0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140dc3cb0(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    uint32_t value2 = value1 & 0x1c000;
    bool value3 = value2 == 0xC000;
    return value3;
}
}   // namespace f4m_140dc3cb0

// @f4 0x140dc3e90
namespace f4m_140dc3e90 {
class BSExtraData;
class ExtraDataList;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);
void FUN_140147ea0(void* dest, void* source, void* extra) throw();
void FUN_140148010(void* dest, void* source) throw();

class FactionHolder
{
public:
    char pad00[0xb8];
    char block[0x28];                 // 0xb8
};

class FactionOwner
{
public:
    // src: reasoned name
    void FUN_140dc3e90(void* dest);

    char pad00[0xe0];
    FactionHolder* holder;            // 0xe0
    char pade8[0x18];
    ExtraDataList* extraList;         // 0x100
};

void FactionOwner::FUN_140dc3e90(void* dest)
{
    char* block = holder->block;
    ExtraDataList* list = extraList;
    char* extra = (char*)GetFactionChangesExtraData(list);
    if (extra)
        FUN_140147ea0(dest, block, extra + 0x20);
    else
        FUN_140148010(dest, block);
}
}   // namespace f4m_140dc3e90

// @f4 0x140dc3ef0
namespace f4m_140dc3ef0 {
// The sub-object the value is applied to.  src: reasoned name
struct ValueTarget {
    char pad00[0x128];
};

// The object that owns the sub-object.  src: reasoned name
struct ValueOwner {
    char pad00[0x128];
    ValueTarget target;  // +0x128
};

// Produces the current value.  src: reasoned name
extern "C" float FUN_140d872f0(ValueOwner* self);

// Applies the value to the sub-object.  src: reasoned name
extern "C" void FUN_1424cbc30(ValueTarget* target, float value);

// Recomputes the owner's value and applies it.  src: reasoned name
void FUN_140dc3ef0(ValueOwner* self)
{
    float value = FUN_140d872f0(self);

    FUN_1424cbc30(&self->target, value);
}
}   // namespace f4m_140dc3ef0
