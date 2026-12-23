// src/f4staging/f4blk_140db0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <emmintrin.h>

// @f4 0x140db8000
namespace f4m_140db8000 {
extern float DAT_142c5442c;

struct BSFixedString_140db8000 {
    void* data;
};

struct Params_140db8000 {
    BSFixedString_140db8000 text;
    uint8_t data[0x70];
    float minValue;
    float maxValue;
};

struct Self_140db8000 {
    uint8_t unk000[0x418];
    void* source;
};

void FUN_141b41ca0(BSFixedString_140db8000* text);
void* FUN_140db7eb0(Self_140db8000* self);
bool FUN_1406029d0(void* source, void* ptr, Params_140db8000* params);
void FUN_140dc3cd0(Self_140db8000* self, Params_140db8000* params);
void FUN_141b41e60(BSFixedString_140db8000* text);
void FUN_142936d44(void* dst, const void* src, unsigned long long n);

// src: PC_PDB_2019 0x140db8000
bool FUN_140db8000(Self_140db8000* self, void* out)
{
    Params_140db8000 params;
    FUN_141b41ca0(&params.text);
    uint32_t* words = (uint32_t*)params.data;
    for (int i = 0; i < 0x1c; ++i)
        words[i] = 0;
    params.minValue = 0.0f;
    params.maxValue = DAT_142c5442c;

    bool result;
    void* ptr = FUN_140db7eb0(self);
    if (ptr != 0 && self->source != 0 && FUN_1406029d0(self->source, ptr, &params)) {
        FUN_140dc3cd0(self, &params);
        result = true;
        FUN_142936d44(out, params.data, 0x70);
    } else {
        result = false;
    }
    FUN_141b41e60(&params.text);
    return result;
}
}   // namespace f4m_140db8000

// @f4 0x140db8230
namespace f4m_140db8230 {
// Sets the 3-bit state kept in bits 14-16 of the flags at +0x130 and runs the
// enter/leave side effects for the change.

struct StateNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t flags;              // +0x10
};

struct StateRace
{
    uint64_t unk00[59];
    uint32_t flags;              // +0x1d8
};

struct StatePoint
{
    float x;
    float y;
    float z;
};

struct StateSource
{
    virtual void Unk00();
    virtual bool Contains(void* key, uint32_t mode);
};

struct StateTarget
{
    uint64_t unk00[102];
    uint32_t unk330;
    float    value;              // +0x334
};

struct StateBase
{
    virtual void Unk00();
    uint32_t lowFlags : 14;      // +0x08
    uint32_t state : 3;
    uint32_t highFlags : 15;
    uint32_t unk0c;

    uint32_t GetState() const { return state; }
    void SetState(uint32_t value) { state = value; }
    bool IsActive() const
    {
        uint32_t s = GetState();
        return s != 0 && s != 5;
    }
};

class StateFront
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33();
    virtual bool CanRevive();    // +0x110

    uint64_t    unk08[9];
    StateSource source;          // +0x50
    uint64_t    unk58[12];
    StateNode*  node;            // +0xb8
    uint64_t    unkc0;
    float       height;          // +0xc8
    uint32_t    unkcc;
    uint64_t    unkd0[11];
};

class StateActor : public StateFront, public StateBase
{
public:
    bool FUN_140db8230(uint32_t state);

    uint64_t    unk138[57];
    void*       process;         // +0x300
    uint64_t    unk308[34];
    StateRace*  race;            // +0x418
};

void  FUN_140dad2a0(StateActor* actor, bool active);
void* FUN_14040f290(StateActor* actor);
void  FUN_1404967c0(void* owner, StateActor* actor);
void  FUN_1404965f0(void* owner, StateActor* actor);
void  FUN_140dd90a0(StateActor* actor, void** owner);
void  FUN_140dd9110(StateActor* actor, void** owner);
StateTarget* FUN_140e72d50(void* process);
void  FUN_14040bd70(StateActor* actor, StatePoint* point);
void  FUN_140e03e40(StateActor* actor, bool flag);
void  FUN_140e03e80(StateActor* actor, bool flag);
void* FUN_14019bf50();
void  FUN_1407571c0(void* manager, StateActor* actor);
void  FUN_140757260(void* manager, StateActor* actor);
void  FUN_140153fa0(StateActor* actor, bool flag);
extern void* DAT_1458d0af8;

bool StateActor::FUN_140db8230(uint32_t newState)
{
    uint32_t old = GetState();
    if (newState != old) {
        SetState(newState);
        FUN_140dad2a0(this, IsActive());

        void* owner = FUN_14040f290(this);
        if (owner) {
            StateNode* n = node;
            bool marked = n ? (bool)((n->flags >> 13) & 1) : false;
            if (state == 0) {
                if (marked) {
                    FUN_1404967c0(owner, this);
                    FUN_140dd90a0(this, &owner);
                }
            } else if (!marked) {
                FUN_1404965f0(owner, this);
                FUN_140dd9110(this, &owner);
            }
        }

        if (state == 1 && process) {
            StateTarget* target = FUN_140e72d50(process);
            if (target) {
                StatePoint point;
                point.x = target->value;
                point.y = 0.0f;
                point.z = height;
                FUN_14040bd70(this, &point);
            }
        }

        if (race && (bool)((race->flags >> 13) & 1)) {
            bool wasSet = old != 0;
            bool isSet = newState != 0;
            if (isSet && !wasSet)
                FUN_140e03e40(this, false);
            else if (!isSet && wasSet && old != 4)
                FUN_140e03e80(this, false);
        }

        if (newState == 0 && source.Contains(FUN_14019bf50(), 0)) {
            FUN_1407571c0(DAT_1458d0af8, this);
            FUN_140153fa0(this, true);
        } else if (old == 0 && source.Contains(FUN_14019bf50(), 0) && CanRevive()) {
            FUN_140757260(DAT_1458d0af8, this);
            FUN_140153fa0(this, false);
        }
    }
    return true;
}
}   // namespace f4m_140db8230

// @f4 0x140db8440
namespace f4m_140db8440 {
extern "C" {
    extern uint8_t DAT_1458d50b0;
    extern void FUN_14081d3d0(void* rcx, void* rdx, uint32_t r8, uint64_t r9);
}

extern "C" void FUN_140db8440(void* rcx, uint8_t rdx_in, uint32_t r8_in, uint64_t r9_in) {
    uint32_t r8_val = static_cast<uint32_t>(rdx_in);
    void* rdx_target = (void*)&DAT_1458d50b0;
    void* rcx_target = (void*)((uint8_t*)rcx + 0x48);

    FUN_14081d3d0(rcx_target, rdx_target, r8_val, r9_in);
}
}   // namespace f4m_140db8440

// @f4 0x140db8460
namespace f4m_140db8460 {
class SubObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(int count, int* result);
};

struct MainObject
{
    uint8_t unknown000[0x48];
    SubObject unknown048;
};

bool FUN_140db8460(MainObject* object)
{
    int result = 0;
    object->unknown048.unknown090(14, &result);
    return result > 0;
}
}   // namespace f4m_140db8460

// @f4 0x140db84a0
namespace f4m_140db84a0 {
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    uint64_t data;
};

extern BSFixedString DAT_145ac6ad0;
extern BSFixedString DAT_145ac6ae0;
extern BSFixedString DAT_145ac6ae8;
extern uint32_t DAT_145ac6ad8;
extern "C" void DAT_142bde6f0();
extern "C" void DAT_142bde700();
extern "C" void DAT_142bde710();
extern "C" int atexit(void (*func)()) throw();
extern void FUN_14081d3d0(void* target, BSFixedString* name, unsigned int value) throw();

class Actor
{
public:
    bool SetWantCasting(unsigned int aeHand, bool abTF) throw();
    uint8_t state[0x48];
};

// src: PC_PDB_2019 0x140db84a0
bool Actor::SetWantCasting(unsigned int aeHand, bool abTF) throw()
{
    unsigned int hand = 1u << aeHand;
    hand &= 7u;
    if (hand <= 0)
        return true;

    uint32_t flags = DAT_145ac6ad8;
    if ((flags & 1u) == 0)
    {
        DAT_145ac6ad8 = flags | 1u;
        new (&DAT_145ac6ad0) BSFixedString("bWantCastLeft");
        atexit(DAT_142bde6f0);
        flags = DAT_145ac6ad8;
    }
    if ((flags & 2u) == 0)
    {
        DAT_145ac6ad8 = flags | 2u;
        new (&DAT_145ac6ae0) BSFixedString("bWantCastRight");
        atexit(DAT_142bde700);
        flags = DAT_145ac6ad8;
    }
    if ((flags & 4u) == 0)
    {
        DAT_145ac6ad8 = flags | 4u;
        new (&DAT_145ac6ae8) BSFixedString("bWantCastVoice");
        atexit(DAT_142bde710);
    }

    void* base = (uint8_t*)this + 0x48;
    unsigned int value = (unsigned int)abTF;
    if (hand == 1)
        FUN_14081d3d0(base, &DAT_145ac6ad0, value);
    else if (hand == 2)
        FUN_14081d3d0(base, &DAT_145ac6ae0, value);
    else
        FUN_14081d3d0(base, &DAT_145ac6ae8, value);
    return true;
}
}   // namespace f4m_140db84a0

// @f4 0x140db86a0
namespace f4m_140db86a0 {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xC and
// returns the bool it writes back, false if it writes nothing).
bool FUN_140db86a0(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xC, &result);
    return result;
}
}   // namespace f4m_140db86a0

// @f4 0x140db86e0
namespace f4m_140db86e0 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class BSFixedString;
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

class MovementControllerAI : public IMovementControllerRegisterInterface {};
class MovementControllerNPC : public MovementControllerAI {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetTranslationSpeed() const = 0;
};

// The static initializer constructs this key from "IMovementQueryDeltas".
extern "C" BSFixedString DAT_146594b18;

class Actor
{
public:
    bool GetMoving() const;
private:
    const IMovementQueryDeltas* MovementDeltas() const
    {
        typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ControllerPtr;
        MovementControllerNPC* controller = FieldAt<ControllerPtr>(this, 0x318).get();
        return controller ? static_cast<IMovementQueryDeltas*>(controller->GetInterface(DAT_146594b18)) : 0;
    }
};

// src: PC_PDB_2019 0x140db86e0
bool Actor::GetMoving() const
{
    bool moving = false;
    const IMovementQueryDeltas* deltas = MovementDeltas();
    if (deltas)
        moving = deltas->GetTranslationSpeed() >= 5.0f;
    return moving;
}
}   // namespace f4m_140db86e0

// @f4 0x140db8730
namespace f4m_140db8730 {
struct StandInAnimDriver {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual void* GetDriver(const void* key);   // vtable +0x18
};
struct StandInMovement {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual struct StandInTurnState* GetState();   // vtable +0x18
};
struct StandInTurnState { char pad[8]; float turn; };
struct StandInActorHolder {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual StandInMovement* GetMovement(const void* key);   // vtable +0x18
};
struct StandInActor { char pad[0x318]; StandInActorHolder* pHolder; };

extern char DAT_146594b18;
extern float DAT_145ac66e8;

// src: PC_PDB_2019 0x140db8730
bool FUN_140db8730(const StandInActor* self) {
    bool result = false;
    StandInActorHolder* holder = self->pHolder;
    if (holder) {
        StandInMovement* m = holder->GetMovement(&DAT_146594b18);
        if (m) {
            float t = m->GetState()->turn;
            float a = (t < 0.0f) ? -t : t;
            result = a >= DAT_145ac66e8;
        }
    }
    return result;
}
}   // namespace f4m_140db8730

// @f4 0x140db8790
namespace f4m_140db8790 {
extern "C" void* DAT_146594990;

struct Cls_140db8790 {
    uint8_t unk00[0x318];
    void* ptr318;
};

extern "C" bool FUN_140db8790(Cls_140db8790* self)
{
    void* p = self->ptr318;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn0)(void*, void*);
        void* r = reinterpret_cast<Fn0>(vt[3])(p, &DAT_146594990);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef bool (__fastcall *Fn1)(void*);
            if (reinterpret_cast<Fn1>(vt2[3])(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140db8790

// @f4 0x140db87e0
namespace f4m_140db87e0 {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xB and
// returns the bool it writes back, false if it writes nothing).
bool FUN_140db87e0(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xB, &result);
    return result;
}
}   // namespace f4m_140db87e0

// @f4 0x140db8820
namespace f4m_140db8820 {
uint8_t FUN_140024370();
float FUN_140e73970(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140db8820(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        uint8_t result2 = FUN_140024370();
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
            return FUN_140e73970(value3);
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_140db8820

// @f4 0x140db8860
namespace f4m_140db8860 {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetDirection(void)  // src: modding community (Buffout 4 PDB)
    float FUN_140e73a10();
};

// src: RTTI
class Actor {
public:
    float GetDirection();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetDirection()
{
    if (aIProcess) {
        return aIProcess->FUN_140e73a10();
    }
    return 0.0f;
}
}   // namespace f4m_140db8860

// @f4 0x140db8880
namespace f4m_140db8880 {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitch (reasoned: same member as its siblings)  // src: modding community (Buffout 4 PDB)
    float FUN_140e73a50();
};

// src: RTTI
class Actor {
public:
    float GetPitch();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitch()
{
    if (aIProcess) {
        return aIProcess->FUN_140e73a50();
    }
    return 0.0f;
}
}   // namespace f4m_140db8880

// @f4 0x140db88a0
namespace f4m_140db88a0 {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetRoll(void)  // src: modding community (Buffout 4 PDB)
    float FUN_140e73a90();
};

// src: RTTI
class Actor {
public:
    float GetRoll();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetRoll()
{
    if (aIProcess) {
        return aIProcess->FUN_140e73a90();
    }
    return 0.0f;
}
}   // namespace f4m_140db88a0

// @f4 0x140db88c0
namespace f4m_140db88c0 {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitchRotationSpeed(void)  // src: modding community (Buffout 4 PDB)
    float FUN_140e73b10();
};

// src: RTTI
class Actor {
public:
    float GetPitchSpeed();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitchSpeed()
{
    if (aIProcess) {
        return aIProcess->FUN_140e73b10();
    }
    return 0.0f;
}
}   // namespace f4m_140db88c0

// @f4 0x140db88e0
namespace f4m_140db88e0 {
struct Part;
bool FUN_140e3c5b0(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140db88e0();
};

// Hands the part on when there is one.
bool Owner::FUN_140db88e0()
{
    if (part)
        return FUN_140e3c5b0(part);
    return false;
}
}   // namespace f4m_140db88e0

// @f4 0x140db8900
namespace f4m_140db8900 {
struct FUN_140db8900_Process;
void* FUN_140e3c5d0(FUN_140db8900_Process* process);

extern uint8_t DAT_145c08da0[]; // the default

// Reasoned: FUN_140e3c5d0 of the actor's process (0x300), or the default without one.
struct FUN_140db8900_Actor
{
    void* FUN_140db8900() const;

    uint8_t           unk000[0x300];
    FUN_140db8900_Process* process; // 0x300
};

void* FUN_140db8900_Actor::FUN_140db8900() const
{
    if (process)
        return FUN_140e3c5d0(process);
    return DAT_145c08da0;
}
}   // namespace f4m_140db8900

// @f4 0x140db8920
namespace f4m_140db8920 {
extern "C" uint32_t FUN_140db8920(void* rcx)
{
    uint64_t* ptr_ptr = (uint64_t*)((uint8_t*)rcx + 0x300);
    uint64_t rax = *ptr_ptr;

    if (rax != 0)
    {
        uint8_t* target = (uint8_t*)rax + 0xdf;
        return (uint32_t)*target;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140db8920

// @f4 0x140db8da0
namespace f4m_140db8da0 {
extern "C" void* DAT_146594698;

struct VTable_140db7a60 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_140db8da0(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable_140db7a60* vt = *reinterpret_cast<VTable_140db7a60**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &DAT_146594698);
    if (result == nullptr) {
        return;
    }
    VTable_140db7a60* rvt = *reinterpret_cast<VTable_140db7a60**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace f4m_140db8da0

// @f4 0x140db8de0
namespace f4m_140db8de0 {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x22 and
// returns the bool it writes back, false if it writes nothing).
bool FUN_140db8de0(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x22, &result);
    return result;
}
}   // namespace f4m_140db8de0

// @f4 0x140db8e20
namespace f4m_140db8e20 {
struct Object;

struct Object
{
	char pad00[0x134];
	unsigned int u134;
};



void FUN_140db8e20(Object* apThis, unsigned int auiArg1)
{
	apThis->u134 = apThis->u134 & 0xffffc7ff;
	apThis->u134 = apThis->u134 | (((unsigned int)auiArg1 & 7) << 0xb);
}
}   // namespace f4m_140db8e20

// @f4 0x140db8e40
namespace f4m_140db8e40 {
// Actor::GetFullStance: the actor's stance with its modifier (sighted or not) and, while the actor is in cover, whether
// the stance is mirrored, which the animation graph's boolean variable 0x22 answers.
// src: PC_PDB_2019 0x140db8e40

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE_MODIFIER
{
    STANCE_MODIFIER_NONE = 0,
    STANCE_MODIFIER_SIGHTED = 1,
    STANCE_MODIFIER_COUNT = 2
};

// src: PDB 1.10.155 (enumerators)
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

// src: PDB 1.10.155 (members, the constructor and its parameters)
class ActorStance
{
public:
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier, bool abMirrored)
        : ucStance(static_cast<unsigned char>(aeStance)),
          ucStanceModifier(static_cast<unsigned char>(aeModifier)),
          bMirrored(abMirrored)
    {
    }

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the virtual slots up to GetGraphVariableImpl for a boolean, and GetGraphVariable); the slots the
// function does not use are named by their offsets
class IAnimationGraphManagerHolder
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual bool GetGraphVariableImpl(unsigned int aiVariableID, bool& abValue) const;

    bool GetGraphVariable(unsigned int aiVariableID, bool& abValue) const
    {
        return GetGraphVariableImpl(aiVariableID, abValue);
    }
};

// The bases of TESObjectREFR in front of its animation graph holder (the PDB lists TESForm, BSHandleRefObject and
// three event sinks there, 0x48 bytes in all) as one gap; the name is ours.
class TESObjectREFRLeadingBases
{
public:
    virtual void unknown000();
    unsigned char unknown008[0x40];
};

// src: PDB 1.10.155 (the base order and the offsets); the bases after the holder are a gap
class TESObjectREFR : public TESObjectREFRLeadingBases, public IAnimationGraphManagerHolder
{
public:
    unsigned char unknown050[0xC0];
};

class MagicTarget
{
public:
    virtual void unknown000();
    unsigned char unknown008[0x10];
};

class IMovementState
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (the bit fields of the second word, GetStance, GetStanceModifier and QGunSighted); the bodies are
// ours, written from the game's code
class ActorState : public IMovementState
{
public:
    unsigned int unknown008;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;

    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }
    bool QGunSighted() const { return nGunState == GUN_STATE_SIGHTED || nGunState == GUN_STATE_FIRING_SIGHTED; }
    ACTOR_STANCE_MODIFIER GetStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(QGunSighted()); }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ActorStance GetFullStance() const;
};

ActorStance Actor::GetFullStance() const
{
    ACTOR_STANCE eStance = GetStance();
    ACTOR_STANCE_MODIFIER eModifier = GetStanceModifier();
    bool bMirrored;
    if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
    {
        // 0x22 is the animation graph variable's number as the game passes it
        bool bValue = false;
        GetGraphVariable(0x22, bValue);
        bMirrored = bValue;
    }
    else
    {
        bMirrored = false;
    }
    return ActorStance(eStance, eModifier, bMirrored);
}
}   // namespace f4m_140db8e40
