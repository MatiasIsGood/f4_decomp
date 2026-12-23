// src/f4staging/f4blk_142550000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142551040
namespace f4m_142551040 {
// FUN_142551040: runs FUN_1424ef180 on its part at +0x20, then FUN_1424e84c0 on itself.
// src: reasoned (name unknown)
struct Inner_142551040 {
    uint64_t unk00;  // 00

    void FUN_1424ef180();
};

struct Object_142551040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_142551040 part;  // 20

    void FUN_1424e84c0();
    void FUN_142551040();
};

void Object_142551040::FUN_142551040()
{
    part.FUN_1424ef180();
    FUN_1424e84c0();
}
}   // namespace f4m_142551040

// @f4 0x142551080
namespace f4m_142551080 {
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
//   AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142551080

// @f4 0x1425510d0
namespace f4m_1425510d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425510d0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425510d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425510d0

// @f4 0x142551120
namespace f4m_142551120 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142551120(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142551120(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142551120

// @f4 0x142551170
namespace f4m_142551170 {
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
//   BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142551170

// @f4 0x1425511c0
namespace f4m_1425511c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1424ef180(void* ptr);
void FUN_1424e84c0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425511c0(uint8_t* self, uint32_t flags) {
    FUN_1424ef180(self + 32);
    FUN_1424e84c0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425511c0

// @f4 0x142551230
namespace f4m_142551230 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStorePlannerOutput;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_1425509b0(void* memory);  // MovementHandlerAgentStorePlannerOutput's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStorePlannerOutput on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return FUN_1425509b0(memory);
    }
    return 0;
}
}   // namespace f4m_142551230

// @f4 0x142551280
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142551280 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142551280(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142551280
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425512a0
namespace f4m_1425512a0 {
// src: PC_PDB_2019 0x1425512a0

// The same point aligned to sixteen bytes, which is how StateData holds them.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z;
};

class IMovementHandlerAgent
{
public:
    virtual void Unused0();
};

class IMovementTweenerAgent
{
public:
    virtual void Unused0();
};

class MovementAgent
{
public:
    MovementAgent();
    virtual void Unused0();
    virtual void Unused1();

    uint64_t m_uiPad08;   // 0x08
    uint64_t m_uiPad10;   // 0x10
};

class IMovementControllerRegisterInterface;

class MovementHandlerAgentStandard : public MovementAgent,
                                     public IMovementHandlerAgent,
                                     public IMovementTweenerAgent
{
public:
    struct __declspec(align(16)) StateData
    {
        void* m_pData0;         // 0x00
        void* m_pData1;         // 0x08
        NiPoint3A m_kPoint0;    // 0x10
        NiPoint3A m_kPoint1;    // 0x20
        NiPoint3A m_kPoint2;    // 0x30
        int m_iState;           // 0x40
        bool m_bFlag;           // 0x44

        void ClearState()
        {
            m_iState = 0;
            m_bFlag = false;
        }
    };

    MovementHandlerAgentStandard();

    StateData State;                                            // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x80
};

extern const NiPoint3 DAT_145c08da0;

MovementHandlerAgentStandard::MovementHandlerAgentStandard()
{
    State.m_pData0 = 0;
    State.m_pData1 = 0;

    State.m_kPoint0.x = DAT_145c08da0.x;
    State.m_kPoint0.y = DAT_145c08da0.y;
    State.m_kPoint0.z = DAT_145c08da0.z;

    State.m_kPoint1.x = DAT_145c08da0.x;
    State.m_kPoint1.y = DAT_145c08da0.y;
    State.m_kPoint1.z = DAT_145c08da0.z;

    State.m_kPoint2.x = DAT_145c08da0.x;
    State.m_kPoint2.y = DAT_145c08da0.y;
    State.m_kPoint2.z = DAT_145c08da0.z;

    State.ClearState();
    pRegisterInterface = 0;
}
}   // namespace f4m_1425512a0

// @f4 0x142551370
namespace f4m_142551370 {
extern const void* const DAT_1430359c8[];
extern const void* const DAT_143035a40[];
extern const void* const DAT_143035a68[];

struct PipelineStage
{
    const void* const* dispatch;
};

struct MovementHandlerCore
{
    const void* const* dispatch;
    void* owner;
    uint64_t state;
};

void FUN_1424ef0f0(PipelineStage* stage) throw();
void FUN_1424e6d00(MovementHandlerCore* core) throw();

struct MovementHandlerAgentStandard : MovementHandlerCore
{
    PipelineStage updateStage;
    PipelineStage outputStage;

    void FUN_142551370();
};

void MovementHandlerAgentStandard::FUN_142551370()
{
    dispatch = DAT_1430359c8;
    updateStage.dispatch = DAT_143035a40;
    outputStage.dispatch = DAT_143035a68;
    FUN_1424ef0f0(&outputStage);
    FUN_1424ef0f0(&updateStage);
    FUN_1424e6d00(this);
}
}   // namespace f4m_142551370

// @f4 0x1425513d0
namespace f4m_1425513d0 {
class MovementHandlerAgentStandard;

extern void* DAT_146594628;  // an interface id
extern void* DAT_146594748;  // an interface id

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x18 for DAT_146594628, +0x20 for DAT_146594748, otherwise null.
void* FUN_1425513d0(MovementHandlerAgentStandard* object, void* const* id)
{
    void* key = *id;
    if (key == DAT_146594628) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    if (key == DAT_146594748) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    return 0;
}
}   // namespace f4m_1425513d0

// @f4 0x142551410
namespace f4m_142551410 {
extern int DAT_146594fa0;
extern unsigned char DAT_146594f98[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03e70();

void* FUN_142551410()
{
    if ((DAT_146594fa0 & 1) == 0)
    {
        DAT_146594fa0 = DAT_146594fa0 | 1;
        FUN_141b41d40(DAT_146594f98, "Standard Handler Agent");
        FUN_142936bcc(FUN_142c03e70);
    }
    return DAT_146594f98;
}
}   // namespace f4m_142551410

// @f4 0x142551470
namespace f4m_142551470 {
extern int DAT_146594fa0;
extern unsigned char DAT_146594f98[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03e70();

void* FUN_142551470()
{
    if ((DAT_146594fa0 & 1) == 0)
    {
        DAT_146594fa0 = DAT_146594fa0 | 1;
        FUN_141b41d40(DAT_146594f98, "Standard Handler Agent");
        FUN_142936bcc(FUN_142c03e70);
    }
    return DAT_146594f98;
}
}   // namespace f4m_142551470

// @f4 0x1425514d0
namespace f4m_1425514d0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_1425514d0() { return 22; }
}   // namespace f4m_1425514d0

// @f4 0x1425514e0
namespace f4m_1425514e0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_1425514e0() { return 22; }
}   // namespace f4m_1425514e0

// @f4 0x1425514f0
namespace f4m_1425514f0 {
// The primary base: the first 0x18 bytes.
struct Primary_1425514f0
{
    virtual void unk00();
    virtual void Run(); // slot 1

    uint8_t unk08[0x10];
};

// The secondary base whose interface forwards to the primary.
struct Interface_1425514f0
{
    virtual void Forward();
};

struct Owner_1425514f0 : Primary_1425514f0, Interface_1425514f0
{
    virtual void Forward();
};

// Forwards the call to the primary base's Run.
void Owner_1425514f0::Forward()
{
    Run();
}
}   // namespace f4m_1425514f0

// @f4 0x142551510
namespace f4m_142551510 {
struct BSTArray_142551510
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void FUN_142551510(BSTArray_142551510* self)
{
    BSTArray_142551510* other = (BSTArray_142551510*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142551510*))other->vftable)[1](other);
}
}   // namespace f4m_142551510

// @f4 0x142551530
namespace f4m_142551530 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_142551530(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142551530

// @f4 0x142551540
namespace f4m_142551540 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void FUN_142551540(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_142551540

// @f4 0x142551560
namespace f4m_142551560 {
extern char DAT_146594690;

class MovementUpdateSource
{
public:
    virtual ~MovementUpdateSource();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void GetActive(bool* active);
};

class MovementGraphInterface
{
public:
    virtual ~MovementGraphInterface();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Activate();
    virtual bool IsReady();
};

class MovementInterfaceProvider
{
public:
    virtual ~MovementInterfaceProvider();
    virtual void V01();
    virtual void V02();
    virtual MovementGraphInterface* QueryInterface(const void* id);
};

class MovementController
{
public:
    virtual ~MovementController();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual float GetSpeed();
    virtual void V06();
    virtual void V07();
    virtual void Apply(void* data);
};

class MovementHandlerAgentStandard
{
public:
    const void* const* vtable;
    void* unk08;
    MovementController* controller;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int state;
    bool unk74;
    void* unk78;
    MovementInterfaceProvider* provider;

    void FUN_142551560(MovementUpdateSource* source);
};

void MovementHandlerAgentStandard::FUN_142551560(MovementUpdateSource* source)
{
    bool active = true;
    source->GetActive(&active);
    if (state == 2 || state == 3) {
        MovementGraphInterface* graph;
        if (provider && (graph = provider->QueryInterface(&DAT_146594690)) != 0) {
            if (state == 3 && !graph->IsReady())
                state = 2;
            if (state == 2 && active)
                graph->Activate();
        } else {
            state = 0;
        }
    } else if (state == 8 && active) {
        state = 0;
    } else if (state == 5) {
        state = 4;
    }
    unk74 = false;
    if (controller->GetSpeed() >= 5.0f)
        controller->Apply(&unk60);
}
}   // namespace f4m_142551560
