// src/f4staging/f4blk_140280000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140285000
namespace f4m_140285000 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695d8;

class BSFixedString;

void* FUN_140282470();
void FUN_140282840(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c695d8;
    const void* self = creator;
    FUN_140282840(static_cast<char*>(FUN_140282470()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140285000

// @f4 0x140285050
namespace f4m_140285050 {
// Vtables stored into the object during construction.
extern void* DAT_142c695d8;
extern void* DAT_142c69618;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_140285050(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142c695d8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142c69618;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140285050

// @f4 0x140285250
namespace f4m_140285250 {
extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

enum MOVEMENT_IDLE_TYPE : int32_t {
    MOVEMENT_IDLE_INVALID = -1
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
};

struct CurrentMovementData {
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

struct DesiredMovementData {
    NiPoint3A Position;
    NiPoint3A Orientation;
    NiPoint3A MovementSpeed;
    NiPoint3A RotationSpeed;
};

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
}

struct IdleSelectionMovementData {
    MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;
};

// IdleSelectionMovementData::IdleSelectionMovementData  // src: PDB 1.10.155
IdleSelectionMovementData* __fastcall FUN_140285250(IdleSelectionMovementData* thisPtr) {
    thisPtr->eType = MOVEMENT_IDLE_INVALID;
    thisPtr->CurrentMovement.MovementSpeed.x = DAT_145c08da0;
    thisPtr->CurrentMovement.MovementSpeed.y = DAT_145c08da4;
    thisPtr->CurrentMovement.MovementSpeed.z = DAT_145c08da8;
    thisPtr->CurrentMovement.RotationSpeed.x = DAT_145c08da0;
    thisPtr->CurrentMovement.RotationSpeed.y = DAT_145c08da4;
    thisPtr->CurrentMovement.RotationSpeed.z = DAT_145c08da8;
    thisPtr->DesiredMovement.Position.x = DAT_145c08da0;
    thisPtr->DesiredMovement.Position.y = DAT_145c08da4;
    thisPtr->DesiredMovement.Position.z = DAT_145c08da8;
    thisPtr->DesiredMovement.Orientation.x = DAT_145c08da0;
    thisPtr->DesiredMovement.Orientation.y = DAT_145c08da4;
    thisPtr->DesiredMovement.Orientation.z = DAT_145c08da8;
    thisPtr->DesiredMovement.MovementSpeed.x = DAT_145c08da0;
    thisPtr->DesiredMovement.MovementSpeed.y = DAT_145c08da4;
    thisPtr->DesiredMovement.MovementSpeed.z = DAT_145c08da8;
    thisPtr->DesiredMovement.RotationSpeed.x = DAT_145c08da0;
    thisPtr->DesiredMovement.RotationSpeed.y = DAT_145c08da4;
    thisPtr->DesiredMovement.RotationSpeed.z = DAT_145c08da8;
    float* p_Speeds = &thisPtr->Speeds.Speeds[0][0];
    for (int i = 28; i != 0; --i) {
        *p_Speeds++ = 0.0f;
    }
    thisPtr->bRequestQuickTurn = false;
    return thisPtr;
}
}   // namespace f4m_140285250

// @f4 0x140285370
namespace f4m_140285370 {
struct Block_140285370
{
    uint32_t words[28];
};

Block_140285370* FUN_140285370(Block_140285370* self)
{
    for (int i = 0; i < 28; ++i) self->words[i] = 0;
    return self;
}
}   // namespace f4m_140285370

// @f4 0x140285560
namespace f4m_140285560 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140285560

// @f4 0x1402855b0
namespace f4m_1402855b0 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentPlayerControls_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402855b0

// @f4 0x140285600
namespace f4m_140285600 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69048;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140285600(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69048;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140285600

// @f4 0x140285650
namespace f4m_140285650 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentPlayerControls_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140285650

// @f4 0x1402856a0
namespace f4m_1402856a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424ef0d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402856a0(void* object, uint32_t flags)
{
    FUN_1424ef0d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402856a0

// @f4 0x140285700
namespace f4m_140285700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424ef180(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140285700(void* object, uint32_t flags)
{
    FUN_1424ef180(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285700

// @f4 0x140285760
namespace f4m_140285760 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424ef0d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140285760(void* object, uint32_t flags)
{
    FUN_1424ef0d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285760

// @f4 0x1402857c0
namespace f4m_1402857c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424ef0f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402857c0(void* object, uint32_t flags)
{
    FUN_1424ef0f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402857c0

// @f4 0x140285820
namespace f4m_140285820 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424ef0f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140285820(void* object, uint32_t flags)
{
    FUN_1424ef0f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140285820

// @f4 0x140285880
namespace f4m_140285880 {
// src: RTTI (??_7MovementHandlerAgentPlayerControls@@6B@), virtual function slot 0:
// the deleting destructor of MovementHandlerAgentPlayerControls. It releases the
// controller's engine side through the agent base, then, when asked to, detaches
// the object from the manager that owns it before reporting it as freed.
class MovementHandlerAgentPlayerControls {
public:
    MovementHandlerAgentPlayerControls* FUN_140285880(int flags);
};

// The manager that owns the controller, and the state word of its one-time setup.
extern char DAT_1438cc980[];
extern int32_t DAT_1438cce00;

// Tears down the agent half of the controller (vtable and owned members).
void FUN_1402837e0(void* self);
// Takes the manager's setup guard once before it is used.
void FUN_141b0f450(void* manager, int32_t* guardState);
// Detaches an object from the manager.
void FUN_141b0f2e0(void* manager, void* object, bool remove);

MovementHandlerAgentPlayerControls* MovementHandlerAgentPlayerControls::FUN_140285880(int flags)
{
    FUN_1402837e0(this);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140285880

// @f4 0x140285940
namespace f4m_140285940 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
MovementAgent* FUN_140283720(void* memory);

class PlayerControlsAgentCreator
{
public:
    MovementAgent* FUN_140285940() const;
};

MovementAgent* PlayerControlsAgentCreator::FUN_140285940() const
{
    const size_t playerControlsAgentSize = 0x90;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, playerControlsAgentSize, 0, false);
    return memory ? FUN_140283720(memory) : 0;
}
}   // namespace f4m_140285940

// @f4 0x140285990
namespace f4m_140285990 {
class MovementHandlerAgentPlayerControls
{
public:
    virtual ~MovementHandlerAgentPlayerControls();
};

class MovementHandlerAgentPlayerControlsCreator
{
public:
    void FUN_140285990(MovementHandlerAgentPlayerControls* agent);
};

void MovementHandlerAgentPlayerControlsCreator::FUN_140285990(MovementHandlerAgentPlayerControls* agent)
{
    delete agent;
}
}   // namespace f4m_140285990

// @f4 0x1402859b0
namespace f4m_1402859b0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void FUN_1402859b0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_1402859b0

// @f4 0x1402859c0
namespace f4m_1402859c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_1402859c0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1402859c0

// @f4 0x1402859d0
namespace f4m_1402859d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
};


void FUN_1402859d0(Object* apArg1)
{
    apArg1->vf31();
}
}   // namespace f4m_1402859d0

// @f4 0x1402859e0
namespace f4m_1402859e0 {
// src: reasoned name

extern unsigned char DAT_1465946a0[];

void* FUN_1402859e0()
{
    return DAT_1465946a0;
}
}   // namespace f4m_1402859e0

// @f4 0x1402859f0
namespace f4m_1402859f0 {
// src: reasoned name

extern unsigned char DAT_1458e1b10[];

void* FUN_1402859f0()
{
    return DAT_1458e1b10;
}
}   // namespace f4m_1402859f0

// @f4 0x140285a00
namespace f4m_140285a00 {
// src: reasoned name

extern unsigned char DAT_1458e1b18[];

void* FUN_140285a00()
{
    return DAT_1458e1b18;
}
}   // namespace f4m_140285a00

// @f4 0x140285a10
namespace f4m_140285a10 {
// src: reasoned name

extern unsigned char DAT_1465946b0[];

void* FUN_140285a10()
{
    return DAT_1465946b0;
}
}   // namespace f4m_140285a10

// @f4 0x140285a20
namespace f4m_140285a20 {
// src: reasoned name

extern unsigned char DAT_146594690[];

void* FUN_140285a20()
{
    return DAT_146594690;
}
}   // namespace f4m_140285a20

// @f4 0x140285a30
namespace f4m_140285a30 {
// src: reasoned name

extern unsigned char DAT_1458e1b20[];

void* FUN_140285a30()
{
    return DAT_1458e1b20;
}
}   // namespace f4m_140285a30

// @f4 0x140285a40
namespace f4m_140285a40 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" bool FUN_140285a40(TargetStruct* self)
{
    if (self->unk00 == self->unk08)
    {
        if (self->unk04 == self->unk0c)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_140285a40

// @f4 0x140285a60
namespace f4m_140285a60 {
extern char DAT_146594628;

void *FUN_140285a60()
{
    return &DAT_146594628;
}
}   // namespace f4m_140285a60

// @f4 0x140285a70
namespace f4m_140285a70 {
// src: reasoned name

extern unsigned char DAT_146594748[];

void* FUN_140285a70()
{
    return DAT_146594748;
}
}   // namespace f4m_140285a70

// @f4 0x140285a80
namespace f4m_140285a80 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void FUN_140285a80(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_140285a80

// @f4 0x140285a90
namespace f4m_140285a90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140285a90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140285a90

// @f4 0x140285ab0
namespace f4m_140285ab0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140285ab0(void **item);
};

bool HolderStub::FUN_140285ab0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140285ab0

// @f4 0x140285af0
namespace f4m_140285af0 {
extern "C" float DAT_1438a52f8;

struct TESObjectREFR;
namespace AnimationSystemUtils
{
	struct UtilsClipData;
}
template <typename T>
struct BSScrapArray;

struct NiPoint3A
{
	float x;
	float y;
	float z;
	float pad;
};

struct IdleMovementData
{
	NiPoint3A Translation;
	NiPoint3A Rotation;
	NiPoint3A StartVelocity;
	NiPoint3A EndVelocity;
	NiPoint3A StartRotSpeed;
	NiPoint3A EndRotSpeed;
	NiPoint3A AverageRotSpeed;
	NiPoint3A TranslationUntilAllowRotation;
	NiPoint3A VelocityAtAllowRotation;
	NiPoint3A RotSpeedAtAllowRotation;
	float fDuration;
	float fTweenStart;
	float fTweenEnd;
	float fRotationTweenStart;
	float fRotationTweenEnd;
	float SyncAnimTimes[4];
	bool bUsesAllowRotation;
};

extern "C" float FUN_1403f8540(TESObjectREFR const* object);
extern "C" bool FUN_140801a40(float scale, BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* translation, NiPoint3A* rotation, float* endTime,
	NiPoint3A* startVelocity, NiPoint3A* endVelocity,
	NiPoint3A* startRotSpeed, NiPoint3A* endRotSpeed);
extern "C" bool FUN_140285c90(BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* rotation, float endTime, NiPoint3A* averageRotSpeed);
extern "C" void FUN_140286020(BSScrapArray<AnimationSystemUtils::UtilsClipData> const* clips,
	float endTime, float* tweenStart, float* tweenEnd, float* rotationTweenStart,
	float* rotationTweenEnd, float (*syncAnimTimes)[4], bool* usesAllowRotation,
	NiPoint3A* translationUntilAllowRotation, NiPoint3A* velocityAtAllowRotation,
	NiPoint3A* rotSpeedAtAllowRotation);

namespace MovementTweenerAnimationUtils
{

bool GetAnimationMovementData(TESObjectREFR const& object,
	BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	IdleMovementData& out, bool requireTweenability) // src: PC_PDB_2019 0x140285af0
{
	float* endTime = &out.fDuration;

	bool ok = FUN_140801a40(FUN_1403f8540(&object), clips, &out.Translation, &out.Rotation,
		endTime, &out.StartVelocity, &out.EndVelocity,
		&out.StartRotSpeed, &out.EndRotSpeed)
		&& FUN_140285c90(clips, &out.Rotation, *endTime, &out.AverageRotSpeed)
		&& !(requireTweenability && DAT_1438a52f8 >= *endTime);
	if (ok)
	{
		FUN_140286020(&clips, *endTime, &out.fTweenStart, &out.fTweenEnd,
			&out.fRotationTweenStart, &out.fRotationTweenEnd,
			&out.SyncAnimTimes, &out.bUsesAllowRotation,
			&out.TranslationUntilAllowRotation, &out.VelocityAtAllowRotation,
			&out.RotSpeedAtAllowRotation);
	}
	return ok;
}

} // namespace MovementTweenerAnimationUtils
}   // namespace f4m_140285af0

// @f4 0x140285c30
namespace f4m_140285c30 {
struct Arg4;

struct Memberd0_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0xd0];
	Memberd0_Arg4 kd0;
	unsigned int ud8;
};

void FUN_141b41ed0(void*, unsigned __int64);
void FUN_140285af0(unsigned __int64, unsigned __int64, Arg4*, unsigned int);

void FUN_140285c30(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, Arg4* apArg4, unsigned char auiArg5)
{
	apArg4->ud8 = (unsigned int)auiArg1;
	FUN_141b41ed0(&apArg4->kd0, auiArg2);
	FUN_140285af0(auiArg0, auiArg3, apArg4, (unsigned char)auiArg5);
}
}   // namespace f4m_140285c30
