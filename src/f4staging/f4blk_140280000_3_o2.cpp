// src/f4staging/f4blk_140280000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140283050
namespace f4m_140283050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140283050(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140283050

// @f4 0x1402830a0
namespace f4m_1402830a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402830a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402830a0

// @f4 0x140283120
namespace f4m_140283120 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140283120(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140283120

// @f4 0x140283140
namespace f4m_140283140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140283140(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140283140

// @f4 0x140283170
namespace f4m_140283170 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140283170 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_140283170(Source140283170* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140283170

// @f4 0x1402831a0
namespace f4m_1402831a0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentGraphDrivenAnimationDriven;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140282840(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140282470();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140282470()->factories.FUN_140282840(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1402831a0(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > GraphDrivenMovementCreator;

template <>
GraphDrivenMovementCreator* GraphDrivenMovementCreator::FUN_1402831a0(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1402831a0

// @f4 0x1402831f0
namespace f4m_1402831f0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c691d8;

class BSFixedString;

void* FUN_140282470();
void FUN_140282840(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentGraphDrivenAnimationDriven(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c691d8;
    const void* self = creator;
    FUN_140282840(static_cast<char*>(FUN_140282470()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1402831f0

// @f4 0x140283240
namespace f4m_140283240 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,MovementAgent,64> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven> // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char DAT_142c691d8[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_142c69218[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* FUN_140282470();                                   // src: PDB 1.10.155 — QInstance
extern "C" void FUN_140282840(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void FUN_1424e6dc0(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<...>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
Creator* FUN_140283240(Creator* thisObj, const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    Creator* registeredCreator = thisObj;
    thisObj->vftable = &DAT_142c691d8;

    FactoryManager* instance = FUN_140282470();
    FUN_140282840(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &DAT_142c69218;
    FUN_1424e6dc0(aucSaveType, arIdentifier);
    return thisObj;
}
}   // namespace f4m_140283240

// @f4 0x140283320
namespace f4m_140283320 {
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
//   AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentGraphDrivenAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_140283320

// @f4 0x140283370
namespace f4m_140283370 {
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

// src: RTTI (AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>> vtable slot 0,
// the scalar deleting destructor)
IBSTCreator<MovementAgent>* MovementHandlerAgentGraphDrivenAnimationDrivenCreator_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_140283370

// @f4 0x1402833c0
namespace f4m_1402833c0 {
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
void* FUN_1402833c0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1402833c0

// @f4 0x140283410
namespace f4m_140283410 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_140283410(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace f4m_140283410

// @f4 0x140283460
namespace f4m_140283460 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	char pad20[0x8];
	unsigned __int64 u28;
};
extern void* DAT_142c69118[];
extern void* DAT_142c69190[];
void FUN_1424e84c0(Object* apThis);

Object* FUN_140283460(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c69118;
	apThis->u28 = 0;
	apThis->pVtable18 = DAT_142c69190;
	FUN_1424e84c0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140283460

// @f4 0x1402834e0
namespace f4m_1402834e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6B@
extern const void* const DAT_142c69118[];
// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142c69190[];

// MovementHandlerAgentGraphDrivenAnimationDriven (src: RTTI), 0x38 bytes
struct MovementHandlerAgentGraphDrivenAnimationDriven {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint32_t field30;
    char unknown34[0x04];
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentGraphDrivenAnimationDriven* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentGraphDrivenAnimationDriven)
MovementHandlerAgentGraphDrivenAnimationDriven* CreateMovementHandlerAgentGraphDrivenAnimationDriven()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentGraphDrivenAnimationDriven* object = static_cast<MovementHandlerAgentGraphDrivenAnimationDriven*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentGraphDrivenAnimationDriven), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_142c69118;
        object->vtableIMovementHandlerAgent = DAT_142c69190;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1402834e0

// @f4 0x140283560
namespace f4m_140283560 {
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
};

class MovementHandlerAgentGraphDrivenAnimationDrivenCreator
{
public:
    void FUN_140283560(MovementHandlerAgentGraphDrivenAnimationDriven* agent);
};

void MovementHandlerAgentGraphDrivenAnimationDrivenCreator::FUN_140283560(MovementHandlerAgentGraphDrivenAnimationDriven* agent)
{
    delete agent;
}
}   // namespace f4m_140283560

// @f4 0x140283580
namespace f4m_140283580 {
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
};


void FUN_140283580(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_140283580

// @f4 0x140283590
namespace f4m_140283590 {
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
};


void FUN_140283590(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140283590

// @f4 0x1402835a0
namespace f4m_1402835a0 {
extern float DAT_145c08da0;      // NiPoint3::ZERO.x
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct NiPoint3
{
    NiPoint3() throw() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

struct MovementData
{
    MovementData() throw() : Pad20(0) {}

    NiPoint3 Position;      // 0x00
    float pad0c;
    NiPoint3 Velocity;      // 0x10
    float pad1c;
    int Pad20;              // 0x20
    float pad24[3];
};

struct PlayerControlsMovementData : MovementData
{
    PlayerControlsMovementData() throw();
    NiPoint3 TargetAngle_WS;    // 0x30
    float pad3c;
};

// src: PC_PDB_2019 0x1402835a0
PlayerControlsMovementData::PlayerControlsMovementData() throw()
{
}
}   // namespace f4m_1402835a0

// @f4 0x140283630
namespace f4m_140283630 {
struct Blk40 { __m128 a, b; uint32_t c; uint32_t pad[3]; __m128 d; };
Blk40* CopyVectorBlock_140283630(Blk40* dst, const Blk40* src) { _mm_store_ps((float*)&dst->a, _mm_load_ps((const float*)&src->a)); _mm_store_ps((float*)&dst->b, _mm_load_ps((const float*)&src->b)); dst->c = src->c; _mm_store_ps((float*)&dst->d, _mm_load_ps((const float*)&src->d)); return dst; }
}   // namespace f4m_140283630

// @f4 0x140283660
namespace f4m_140283660 {
struct FUN_140283660_Struct {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint8_t unk24[0x0c];
    __m128 unk30;
};

extern "C" FUN_140283660_Struct* FUN_140283660(FUN_140283660_Struct* self, FUN_140283660_Struct* src) {
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk00));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk10));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);
    self->unk20 = src->unk20;
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk30));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v2);
    return self;
}
}   // namespace f4m_140283660

// @f4 0x140283690
namespace f4m_140283690 {
struct Point3 {
    float x, y, z;
    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const Point3 DAT_145c08da0;

struct Frame_140283690 {
    Point3 a;           // 0x00
    float pad0c;
    Point3 b;           // 0x10
    float pad1c;
    uint32_t flags;     // 0x20
    char pad24[0xc];
    Point3 c;           // 0x30
    void FUN_140283690();
};

void Frame_140283690::FUN_140283690() {
    a = DAT_145c08da0;
    b = DAT_145c08da0;
    flags = 0;
    c = DAT_145c08da0;
}
}   // namespace f4m_140283690

// @f4 0x140283720
namespace f4m_140283720 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) IMovementSetPlayerControls {
public:
    virtual void SetControls() = 0;
};

class __declspec(novtable) IMovementQueryDesiredDeltas {
public:
    virtual void QueryDeltas() = 0;
};

class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual void Tween() = 0;
};

class __declspec(novtable) HandlerBase_FUN_1424e8480
    : public MovementAgent, public IMovementHandlerAgent, public IMovementSetPlayerControls,
      public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
public:
    HandlerBase_FUN_1424e8480() throw();
};

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

struct Slots_140283720 {
    Slots_140283720() throw() : slot38(0), slot40(0), slot48(0), slot50(0), slot58(0) {}
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
};

extern const float DAT_1436decb8, DAT_1436decd0;

class MovementHandlerAgentPlayerControls : public HandlerBase_FUN_1424e8480 { // src: named vtables
public:
    MovementHandlerAgentPlayerControls();
    virtual void Update();
    virtual void Handle();
    virtual void SetControls();
    virtual void QueryDeltas();
    virtual void Tween();

private:
    Slots_140283720 slots;
    BSSpinLock_FUN_141b10910 lock;
    void* pointer68;
    uint8_t flag70;
    float scale74;
    float zero78;
    float zero7c;
    float zero80;
    float value84;
    float value88;
    uint16_t word8c;
};

MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls() {
    pointer68 = 0;
    flag70 = 0;
    scale74 = 1.0f;
    zero78 = 0.0f;
    zero7c = 0.0f;
    zero80 = 0.0f;
    value84 = DAT_1436decb8;
    value88 = DAT_1436decd0;
    word8c = 0;
}
}   // namespace f4m_140283720

// @f4 0x1402837e0
namespace f4m_1402837e0 {
uint64_t FUN_1424ef0f0(uint64_t);
uint64_t FUN_1424ef180(uint64_t);
uint64_t FUN_1424ef0d0(uint64_t);
uint64_t FUN_1424e84c0(uint64_t);
class DispatchInterface1402837e0_61 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1402837e0_72 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142c69328[];
extern unsigned char DAT_142c693a0[];
extern unsigned char DAT_142c693c8[];
extern unsigned char DAT_142c693e0[];
extern unsigned char DAT_142c69408[];
extern unsigned char DAT_1458e1b20[];
extern unsigned char DAT_1465946b0[];

uint64_t FUN_1402837e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c69328);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c693a0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c693c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_142c693e0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142c69408);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value6 == 0) {
        const uint64_t callResult1 = FUN_1424ef0f0(arg1 + 0x30);
        const uint64_t callResult2 = FUN_1424ef180(arg1 + 0x28);
        const uint64_t callResult3 = FUN_1424ef0d0(arg1 + 0x20);
        return FUN_1424e84c0(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1402837e0_61*>(value6)->Invoke(reinterpret_cast<uintptr_t>(DAT_1458e1b20));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1402837e0_72*>(value9)->Invoke(reinterpret_cast<uintptr_t>(DAT_1465946b0));
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    const uint64_t callResult3 = FUN_1424ef0f0(arg1 + 0x30);
    FUN_1424ef180(arg1 + 0x28);
    FUN_1424ef0d0(arg1 + 0x20);
    return FUN_1424e84c0(arg1);
}
}   // namespace f4m_1402837e0

// @f4 0x1402838a0
namespace f4m_1402838a0 {
extern "C" void* DAT_1458e1b20;
extern "C" void* DAT_1465946b0;

struct Vtbl_1402838a0 {
    void* unk00;
    void (*func08)(void* self, void* a, void* b);
};

struct Obj_1402838a0 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x30];
    void* unk58;
};

extern "C" void FUN_1402838a0(Obj_1402838a0* self, void* arg)
{
    self->unk58 = arg;
    Vtbl_1402838a0* vtbl = *reinterpret_cast<Vtbl_1402838a0**>(arg);
    vtbl->func08(arg, &DAT_1458e1b20, self->unk20);
    void* p = self->unk58;
    Vtbl_1402838a0* vtbl2 = *reinterpret_cast<Vtbl_1402838a0**>(p);
    vtbl2->func08(p, &DAT_1465946b0, self->unk28);
}
}   // namespace f4m_1402838a0

// @f4 0x1402838f0
namespace f4m_1402838f0 {
extern "C" void* DAT_1458e1b20;
extern "C" void* DAT_1465946b0;

struct FUN_1402838f0_Obj {
    uint64_t unk00[11];
    void* unk58;
};

extern "C" void FUN_1402838f0(FUN_1402838f0_Obj* self)
{
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        reinterpret_cast<Fn>(vtable[4])(p, &DAT_1458e1b20);
        void* q = self->unk58;
        void** vtable2 = *reinterpret_cast<void***>(q);
        reinterpret_cast<Fn>(vtable2[4])(q, &DAT_1465946b0);
        self->unk58 = nullptr;
    }
}
}   // namespace f4m_1402838f0

// @f4 0x140283940
namespace f4m_140283940 {
extern float DAT_1436decb8;
extern float DAT_1436decd0;

struct Object_140283940
{
    uint8_t unk00[0x10];
    void* handle;               
    uint8_t unk18[0x84 - 0x18];
    float field84;              
    float field88;              
};

bool FUN_1424cbac0(void* handle);

void FUN_140283940(Object_140283940* object)
{
    object->field84 = FUN_1424cbac0(object->handle) ? 0.0f : DAT_1436decb8;
    object->field88 = FUN_1424cbac0(object->handle) ? 0.0f : DAT_1436decd0;
}
}   // namespace f4m_140283940

// @f4 0x1402839c0
namespace f4m_1402839c0 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1402839c0
{
    explicit BSAutoWriteLock_1402839c0(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_1402839c0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class Stream_1402839c0
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Read(uint32_t* out);      // 0x20
};

// Value read from the save stream on construction.
struct LoadedValue_1402839c0
{
    explicit LoadedValue_1402839c0(Stream_1402839c0* stream) { stream->Read(&value); }

    uint32_t value;
};

class MovementHandlerAgentPlayerControls
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void FUN_1402839c0(Stream_1402839c0* stream);     // 0x38

    void FUN_140284cb0();

    void SetValue(const LoadedValue_1402839c0& loaded)
    {
        BSAutoWriteLock_1402839c0 guard(&lock);
        value = loaded.value;
    }

    char pad08[0x58];
    BSReadWriteLock lock;           // 0x60
    uint32_t value;                 // 0x68
};

void MovementHandlerAgentPlayerControls::FUN_1402839c0(Stream_1402839c0* stream)
{
    SetValue(LoadedValue_1402839c0(stream));
    FUN_140284cb0();
}
}   // namespace f4m_1402839c0

// @f4 0x140283a20
namespace f4m_140283a20 {
extern int DAT_1458e1b38;
extern unsigned char DAT_1458e1b30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b61af0();

void* FUN_140283a20()
{
    if ((DAT_1458e1b38 & 1) == 0)
    {
        DAT_1458e1b38 = DAT_1458e1b38 | 1;
        FUN_141b41d40(DAT_1458e1b30, "Player Controls");
        FUN_142936bcc(FUN_142b61af0);
    }
    return DAT_1458e1b30;
}
}   // namespace f4m_140283a20

// @f4 0x140283a80
namespace f4m_140283a80 {
extern int DAT_1458e1b38;
extern unsigned char DAT_1458e1b30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b61af0();

void* FUN_140283a80()
{
    if ((DAT_1458e1b38 & 1) == 0)
    {
        DAT_1458e1b38 = DAT_1458e1b38 | 1;
        FUN_141b41d40(DAT_1458e1b30, "Player Controls");
        FUN_142936bcc(FUN_142b61af0);
    }
    return DAT_1458e1b30;
}
}   // namespace f4m_140283a80

// @f4 0x140283ae0
namespace f4m_140283ae0 {
// MovementHandlerAgentPlayerControls, virtual slot 2 (RTTI): returns a fixed flag byte.
unsigned char FUN_140283ae0()
{
    return 0x80;
}
}   // namespace f4m_140283ae0

// @f4 0x140283af0
namespace f4m_140283af0 {
// FUN_140283af0: 3 bytes.
unsigned char FUN_140283af0() { return 0x80; }
}   // namespace f4m_140283af0
