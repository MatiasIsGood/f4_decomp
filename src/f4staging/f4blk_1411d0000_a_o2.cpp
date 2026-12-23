// src/f4staging/f4blk_1411d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "IMovementInterface.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "Setting.h"
#include <stdint.h>

// @f4 0x1411da540
namespace f4m_1411da540 {
extern "C" void FUN_1411edb70(void* self, void* arg);

struct Cls_1411da540 {
    void* vtable;
};

struct RefObj_1411da540 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_1411da540(Cls_1411da540* self, void* arg)
{
    void* obj = reinterpret_cast<void* (*)(Cls_1411da540*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->vtable) + 0x88))(self);
    RefObj_1411da540* p = static_cast<RefObj_1411da540*>(obj);
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
        FUN_1411edb70(p, arg);
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            reinterpret_cast<void (*)(RefObj_1411da540*, int)>(vt[0])(p, 1);
        }
    }
}
}   // namespace f4m_1411da540

// @f4 0x1411da5a0
namespace f4m_1411da5a0 {
class KeyedNode_1411da5a0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual uint32_t unk10();

    KeyedNode_1411da5a0* field08;
    KeyedNode_1411da5a0* next;
};

struct KeyedOwner_1411da5a0
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    KeyedNode_1411da5a0* head;
};

KeyedNode_1411da5a0* FUN_1411da5a0(KeyedOwner_1411da5a0* owner, uint32_t key)
{
    KeyedNode_1411da5a0* node = owner->head;
    while (node != 0) {
        if (node->unk10() == key)
            break;
        node = node->next;
    }
    return node;
}
}   // namespace f4m_1411da5a0

// @f4 0x1411da5e0
namespace f4m_1411da5e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatObject : public NiRefObject {
};

class CombatPath;

class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

class CombatPathController : public CombatObject {
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void SetCombatPath(CombatPath* apCombatPath);
    virtual void OnStateChanged(CombatPath* apCombatPath);

    NiPointer<CombatPathController> spNextController;
};

// src: PC_PDB_2019 (layout from pack)
class CombatPath : public CombatObject {
public:
    enum STATE { STATE_0, STATE_1, STATE_2, STATE_3, STATE_4 };
    enum SPEED {};

    void AddPathController(CombatPathController* apPathController);

    uint32_t hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
};

// src: PC_PDB_2019 0x1411da5e0
void CombatPath::AddPathController(CombatPathController* apPathController) {
    if (apPathController) {
        if (!spPathController) {
            spPathController = apPathController;
        } else {
            CombatPathController* pController = spPathController;
            while (pController->spNextController)
                pController = pController->spNextController;
            pController->spNextController = apPathController;
        }
        apPathController->SetCombatPath(this);
        if (eState >= STATE_1 && eState <= STATE_4)
            apPathController->OnStateChanged(this);
    }
}
}   // namespace f4m_1411da5e0

// @f4 0x1411da690
namespace f4m_1411da690 {
// src: RTTI NiRefObject. Reference operations inferred from controller ownership.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() { return _InterlockedIncrement(&refCount); }

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

private:
    long refCount;
};

// src: PC_PDB_2019 0x1411da690. Pointer operations inferred from link replacement.
template <class T>
class NiPointer
{
public:
    explicit NiPointer(T* object = nullptr) : ptr(object)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    NiPointer& operator=(T* object)
    {
        T* previous = ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other) { return *this = other.ptr; }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath;
class Actor;

// src: RTTI CombatObject. Virtual declarations inferred from the combat controller interface.
class CombatObject : public NiRefObject
{
public:
    virtual unsigned int GetClassType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void FinishLoadGame();
};

// src: PC_PDB_2019 0x1411da690
class CombatPathController : public CombatObject
{
public:
    void SaveGame(BGSSaveGameBuffer*) const override;
    void LoadGame(BGSLoadGameBuffer*) override;

    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Finish(CombatPath*); // src: PC_PDB_2019 0x141012880. Slot inferred from the removal callback.

    NiPointer<CombatPathController> spNextController;
};

// src: PC_PDB_2019 0x1411da690. The following data types use the storage implied by the path layout.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class AITimer
{
    float startTime;
    float duration;
};

template <class T>
class CombatFlagsT
{
    T bits;
};

// src: PC_PDB_2019 0x1411da690
class CombatPath : public CombatObject
{
public:
    void RemovePathController(CombatPathController* apPathController);

private:
    enum STATE : int;
    enum SPEED : int;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1411da690
void CombatPath::RemovePathController(CombatPathController* apPathController)
{
    if (!apPathController)
        return;

    // Keep the controller alive while its incoming link is replaced.
    apPathController->IncRefCount();
    CombatPathController* previous = spPathController;
    if (previous == apPathController)
    {
        spPathController = previous->spNextController;
    }
    else
    {
        while (previous && previous->spNextController != apPathController)
            previous = previous->spNextController;

        if (previous)
            previous->spNextController = apPathController->spNextController;
    }
    apPathController->spNextController = nullptr;
    apPathController->Finish(this);
    apPathController->DecRefCount();
}
}   // namespace f4m_1411da690

// @f4 0x1411da780
namespace f4m_1411da780 {
struct Node_1411da780 {
    void* vtable;
    uint64_t unk08;
    Node_1411da780* next;
};

struct List_1411da780 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Node_1411da780* head;
};

extern "C" void FUN_1411da780(List_1411da780* self)
{
    Node_1411da780* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            Node_1411da780* next = node->next;
            typedef void (*Func)(Node_1411da780*, List_1411da780*);
            reinterpret_cast<Func>(vtable[6])(node, self);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1411da780

// @f4 0x1411da7d0
namespace f4m_1411da7d0 {
struct Node_1411da7d0 {
    void** vtable;
    uint64_t unk08;
    Node_1411da7d0* next;
};

struct Cls_1411da7d0 {
    uint8_t unk00[0x30];
    Node_1411da7d0* head;
};

extern "C" void FUN_1411da7d0(Cls_1411da7d0* self)
{
    Node_1411da7d0* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = node->vtable;
            Node_1411da7d0* next = node->next;
            typedef void (*Fn)(Node_1411da7d0*, Cls_1411da7d0*);
            Fn fn = reinterpret_cast<Fn>(vtable[7]);
            fn(node, self);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_1411da7d0

// @f4 0x1411da820
namespace f4m_1411da820 {
extern "C" void FUN_140023740(unsigned int* handle, void** object);

// One entry of the combat speed value table.  src: reasoned name
struct SpeedValueEntry
{
    char gap00[8];
    float value;  // 0x08
};

// src: PDB 1.10.155
struct CombatPath
{
    char gap00[0x10];
    unsigned int actorHandle;  // 0x10
    float CalculateSpeed(int speed);
};

// The reference-counted base embedded in the resolved actor.  src: PDB 1.10.155
struct RefObject
{
    void* vtable;            // 0x00
    volatile long refCount;  // 0x08

    void release()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if ((remaining & 0x3ff) == 0)
            ((void (**)(RefObject*))vtable)[1](this);
    }
};

// src: PDB 1.10.155
struct MovementState
{
    float FUN_1424cbc30(float speed);
};

// src: PDB 1.10.155
struct Actor
{
    char gap00[0x20];
    RefObject refObject;  // 0x20
    char gap30[0xf8];
    MovementState movementState;  // 0x128
};

// src: reasoned name
struct CombatHandlePtr
{
    void* object;             // 0x00
    unsigned __int64 spare;   // 0x08
};

extern "C" SpeedValueEntry* DAT_1437efc40[];

// src: PDB 1.10.155
float CombatPath::CalculateSpeed(int speed)
{
    unsigned int handle = actorHandle;
    CombatHandlePtr resolved;
    resolved.object = nullptr;
    FUN_140023740(&handle, &resolved.object);
    Actor* actor = (Actor*)resolved.object;
    if (actor != nullptr)
    {
        float value = DAT_1437efc40[speed]->value;
        float result = actor->movementState.FUN_1424cbc30(value);
        actor->refObject.release();
        return result;
    }
    return 0.0f;
}
}   // namespace f4m_1411da820

// @f4 0x1411da8c0
namespace f4m_1411da8c0 {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

struct Owner {
    uint8_t pad0[0x1c];
    int32_t index;
};

extern Entry* DAT_1437efc40[];

void FUN_1411daf60(Owner* owner, float scale);

void FUN_1411da8c0(Owner* owner, int32_t value)
{
    if (owner->index == value)
    {
        return;
    }
    owner->index = value;
    FUN_1411daf60(owner, DAT_1437efc40[value]->scale);
}
}   // namespace f4m_1411da8c0

// @f4 0x1411da8f0
namespace f4m_1411da8f0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef;
    uint8_t unk30[0xf8];
    uint8_t animation[8];
};

void FUN_140023740(uint32_t* handle, TESObjectREFR** result);
float FUN_1424cbbc0(void* animation, float time);
extern const float DAT_1437244e8;

struct AnimationDriver {
    void FUN_1411da8f0(float time, void* a, void* b);
    void FUN_1411daf60(float progress);

    uint8_t unk00[0x10];
    uint32_t targetHandle;
};

// Feeds the target's clamped animation progress.
void AnimationDriver::FUN_1411da8f0(float time, void* a, void* b) {
    uint32_t handle = targetHandle;
    TESObjectREFR* target = 0;
    FUN_140023740(&handle, &target);
    TESObjectREFR* object = target;
    if (object) {
        float limit = DAT_1437244e8;
        float progress = FUN_1424cbbc0(object->animation, time);
        float clamped = limit;
        if (!(progress > limit)) {
            clamped = 0.0f;
            if (progress >= 0.0f) {
                clamped = progress;
            }
        }
        FUN_1411daf60(clamped);
        BSHandleRefObject* ref = &object->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1411da8f0

// @f4 0x1411da9a0
namespace f4m_1411da9a0 {
// Computes the value for the owner's field.  src: reasoned name
extern "C" float FUN_1411da820(void* aSelf, int aValue);

// The part of the owner's virtual table this routine reaches.  src: reasoned name
struct OwnerVtbl
{
    char pad000[0x68];
    void (*m_pfn68)(void* aSelf, float aValue);  // 0x68
};

// The owner object.  src: reasoned name
struct Owner
{
    OwnerVtbl* m_pVtbl;  // 0x00
    char pad008[0x14];
    int m_i1C;           // 0x1C
};

// Passes the computed value to the owner's virtual function.
// src: reasoned name
void FUN_1411da9a0(Owner* self)
{
    float value = FUN_1411da820(self, self->m_i1C);
    self->m_pVtbl->m_pfn68(self, value);
}
}   // namespace f4m_1411da9a0

// @f4 0x1411dac00
namespace f4m_1411dac00 {
// Target name from PDB 1.10.155: CombatPath::CalculateSpeed.

struct IMovementState
{
    float DenormalizeSpeed(float value) const;
};

struct CombatPath
{
    uint8_t unk_00[0x128];
    IMovementState movementState;
};

struct SpeedEntry
{
    uint8_t unk_00[8];
    float speed;
};

extern SpeedEntry* DAT_1437efc40[];

float FUN_1411dac00(CombatPath* self, int index)
{
    float value = DAT_1437efc40[index]->speed;
    return self->movementState.DenormalizeSpeed(value);
}
}   // namespace f4m_1411dac00

// @f4 0x1411dac30
namespace f4m_1411dac30 {
// CombatPath::CalculateSpeed(Actor*, SPEED, DIRECTION): the actor's speed for a combat path speed and direction.
// Source: disassembly of 0x1411dac30; PDB function facts (names of params and local); PDB class layouts of
// Movement::MaxSpeeds and CombatPath; shared TESObjectREFR.h / MagicTarget.h / IMovementInterface.h / Setting.h.

namespace Movement {
// src: PC_PDB_2019 Movement::MaxSpeeds (bspathfinding/movementdefines.h:85, 112 bytes: float[7][4])
struct MaxSpeeds
{
    // Q14: element loop chosen because it gives the game's 28-dword zero fill (a memset or {} gives a memset call)
    MaxSpeeds()   // src: reasoned (every caller zero-fills its local the same way)
    {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                Speeds[i][j] = 0.0f;
    }
    float Speeds[7][4];   // 0x0
};

// src: PC_PDB_2019 Movement::SPEED_DIRECTION (named in MovementUtils::DenormalizeSpeedForDirection)
enum SPEED_DIRECTION : int;
}

namespace MovementUtils {
bool CanStrafe(const Movement::MaxSpeeds& arSpeeds);   // src: PC_PDB_2019 0x1424ea5a0
}

// src: map name ?Interpolate@CombatAIFormulas@@SAMMMMMMMM@Z (static, seven floats)
class CombatAIFormulas
{
public:
    static float Interpolate(float afValue, float afIn0, float afIn1, float afIn2, float afOut0, float afOut1, float afOut2);   // src: reasoned (seven floats from the decorated name; roles from the call)
};

// IMovementState.h layout (Q5: copy of the layout-only header), slot 10 named from Actor's override in the vftable
struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();   // slot 0
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;   // slot 10 (+0x50): src: PC_PDB_2019 0x140dc32c0 Actor::DoGetCurrentMaxSpeeds (access not in the facts)
};

// ActorState.h layout (Q5 copy), only the base this function needs
class ActorState : public IMovementState
{
};

// Actor.h layout (Q5 copy), bases up to ActorState (at 0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 CombatPath (game/ai/combat/combatpath.h:77)
class CombatPath
{
public:
    enum SPEED : int;       // src: PC_PDB_2019 CombatPath::SPEED
    enum DIRECTION : int;   // src: PC_PDB_2019 CombatPath::DIRECTION (enumerator names not in the facts; 2 and 3 are the strafe directions)
    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
    static float GetNormalizedSpeed(SPEED aeSpeed);
};

// src: PC_PDB_2019 0x1437efc40 pCombatPathSpeedValues (file static of CombatPath.cpp; placeholder name for the map)
extern "C" SettingT<GameSettingCollection>* DAT_1437efc40[];
// src: PC_PDB_2019 0x1437efcc0 eMovementDirectionArray (file static of CombatPath.cpp; placeholder name for the map)
extern "C" Movement::SPEED_DIRECTION DAT_1437efcc0[];

// @f4-second-body 0x1411dad10
// src: PC_PDB_2019 0x1411dad10
float CombatPath::GetNormalizedSpeed(SPEED aeSpeed)
{
    return DAT_1437efc40[aeSpeed]->uValue.f;
}

// src: PC_PDB_2019 0x1411dac30
float CombatPath::CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection)
{
    Movement::MaxSpeeds maxSpeeds;
    float fSpeed = 100.0f;   // Q14: one result local, which gives the game's argument load order
    if (apActor->DoGetCurrentMaxSpeeds(maxSpeeds)) {
        if ((aeDirection == 2 || aeDirection == 3) && !MovementUtils::CanStrafe(maxSpeeds))
            aeDirection = static_cast<DIRECTION>(0);
        const Movement::SPEED_DIRECTION eDir = DAT_1437efcc0[aeDirection];
        // Q14: the normalized speed read through the same-unit helper, as the game inlines it
        fSpeed = CombatAIFormulas::Interpolate(GetNormalizedSpeed(aeSpeed), 0.0f, 1.0f, 2.0f, 0.0f, maxSpeeds.Speeds[eDir][1], maxSpeeds.Speeds[eDir][2]);
    }
    return fSpeed;
}

}   // namespace f4m_1411dac30

// @f4 0x1411dad10
namespace f4m_1411dad10 {
extern "C" {
    extern void* DAT_1437efc40[];
}

float FUN_1411dad10(int32_t index) {
    void* ptr = DAT_1437efc40[index];
    struct Target {
        uint64_t unk00;
        float val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_1411dad10

// @f4 0x1411dad30
namespace f4m_1411dad30 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual Result0* V17();
};

struct Result0
{
	char pad00[0x14c];
	float f14c;
};



void FUN_1411dad30(Object* apThis, float afArg1)
{
	Result0* r0 = apThis->V17();
	Result0* v0 = r0;
	r0->f14c = afArg1;
}
}   // namespace f4m_1411dad30

// @f4 0x1411dad60
namespace f4m_1411dad60 {
struct CombatSettings;
struct CombatController;

struct CombatControllerOperations
{
    void (*reserved[17])();
    CombatSettings* (*getSettings)(CombatController*);
};

struct CombatSettings
{
    float tuningValues[84];
    float responseTime;
};

struct CombatController
{
    const CombatControllerOperations* operations;

    void FUN_1411dad60(float responseTime);
};

void CombatController::FUN_1411dad60(float responseTime)
{
    operations->getSettings(this)->responseTime = responseTime;
}
}   // namespace f4m_1411dad60

// @f4 0x1411dae90
namespace f4m_1411dae90 {
uint64_t FUN_14108b4c0();
uint64_t FUN_14001de60(uint64_t, uint64_t);
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140e8f110(uint64_t, uint64_t);
uint64_t FUN_1408ab020(uint64_t, uint64_t);
uint64_t FUN_14108b190(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1411dae90_b0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1411dae90(uint64_t arg1, uint64_t arg2)
{
    FUN_14108b4c0();
    FUN_14001de60(arg2, arg1 + 0x10);
    FUN_140d06e20(arg2, arg1 + 0x14, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x18, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x1c, 4, 4);
    FUN_140e8f110(arg1 + 0x28, arg2);
    FUN_140e8f110(arg1 + 0x20, arg2);
    FUN_1408ab020(arg1 + 0x38, arg2);
    const uint64_t callResult1351 = FUN_14108b190(arg2);
    const uint64_t value1401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1401 == callResult1351)) {
        if (!(callResult1351 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1351)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult1351;
        if (!(value1401 == 0)) {
            const uint32_t atomicValue1671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1401)->value));
            if (!(atomicValue1671 != 0)) {
                const uint64_t value1731 = *reinterpret_cast<const uint64_t*>(value1401);
                const uint64_t callResult1761 = reinterpret_cast<DispatchInterface1411dae90_b0*>(value1401)->Invoke();
                return callResult1761;
            } else {
                return callResult1351;
            }
        } else {
            return callResult1351;
        }
    } else {
        return callResult1351;
    }
}
}   // namespace f4m_1411dae90
