// src/f4staging/f4blk_142530000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14253b060
namespace f4m_14253b060 {
extern const unsigned char DAT_143033608[];
extern const unsigned char DAT_143033648[];
extern const unsigned char DAT_1430336e8[];
extern unsigned char DAT_146594c48[];

void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_1424ef0d0(void*);
void FUN_14253a2f0(void*);

struct ArbitrationScheme {
    const void* const* vftable;
    volatile long refCount;
};

typedef void (__fastcall *SchemeDtr)(ArbitrationScheme*, int);

struct RegisterInterface {
    const void* const* vftable;
};

typedef void (__fastcall *UnregisterInterfaceFn)(RegisterInterface*, const unsigned char*);

struct AgentsArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MovementPlannerArbiter {
    const void* vftableArbiter;
    unsigned int refCount;
    const void* pMovementState;
    const void* vftableSetArbitration;
    float timeSinceLastUnblockedTranslation;
    bool arbitrateResults;
    unsigned int myID;
    AgentsArray agents;
    ArbitrationScheme* spTranslation;
    ArbitrationScheme* spAngle;
    ArbitrationScheme* spParameters;
    RegisterInterface* pRegisterInterface;
    void* pDataTracker;
};

// MovementPlannerArbiter::~MovementPlannerArbiter  // src: PDB 1.10.155
void FUN_14253b060(MovementPlannerArbiter* self)
{
    self->vftableArbiter = DAT_143033648;
    self->vftableSetArbitration = DAT_1430336e8;

    RegisterInterface* registerInterface = self->pRegisterInterface;
    if (registerInterface != nullptr)
    {
        UnregisterInterfaceFn unregister =
            (UnregisterInterfaceFn)registerInterface->vftable[4];
        unregister(registerInterface, DAT_146594c48);
        self->pRegisterInterface = nullptr;
    }

    ArbitrationScheme* scheme = self->spParameters;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spAngle;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spTranslation;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    if (self->agents.allocator.data != nullptr)
    {
        self->agents.allocator.Deallocate();
        self->agents.base.size = 0;
    }
    FUN_141b10fc0(&self->agents.base);
    FUN_141b11250(&self->agents.allocator);

    self->vftableSetArbitration = DAT_143033608;
    FUN_1424ef0d0(&self->vftableSetArbitration);

    return FUN_14253a2f0(self);
}
}   // namespace f4m_14253b060

// @f4 0x14253b150
namespace f4m_14253b150 {
extern char DAT_146594c50;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14253b150() const;
};

const void* BGSProcedureRangeExecState::FUN_14253b150() const
{
    return &DAT_146594c50;
}
}   // namespace f4m_14253b150

// @f4 0x14253b160
namespace f4m_14253b160 {
extern int DAT_146594c70;
extern unsigned char DAT_146594c68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03410();

void* FUN_14253b160()
{
    if ((DAT_146594c70 & 1) == 0)
    {
        DAT_146594c70 = DAT_146594c70 | 1;
        FUN_141b41d40(DAT_146594c68, "Planner Arbiter");
        FUN_142936bcc(FUN_142c03410);
    }
    return DAT_146594c68;
}
}   // namespace f4m_14253b160

// @f4 0x14253b1c0
namespace f4m_14253b1c0 {
extern int DAT_146594c70;
extern unsigned char DAT_146594c68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03410();

void* FUN_14253b1c0()
{
    if ((DAT_146594c70 & 1) == 0)
    {
        DAT_146594c70 = DAT_146594c70 | 1;
        FUN_141b41d40(DAT_146594c68, "Planner Arbiter");
        FUN_142936bcc(FUN_142c03410);
    }
    return DAT_146594c68;
}
}   // namespace f4m_14253b1c0

// @f4 0x14253b220
namespace f4m_14253b220 {
unsigned char FUN_14253b220()
{
    return 2;
}
}   // namespace f4m_14253b220

// @f4 0x14253b230
namespace f4m_14253b230 {
// Returns a small constant stage index.
unsigned char FUN_14253b230()
{
    return 2;
}
}   // namespace f4m_14253b230

// @f4 0x14253b240
namespace f4m_14253b240 {
struct RefObject_14253b240
{
    virtual void unk00(int flags);
    long refCount;                                
};

struct Interface_14253b240
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct Embedded_14253b240
{
    virtual void unk00();
    virtual void unk08(RefObject_14253b240** value);
    virtual void unk10(RefObject_14253b240** value);
    virtual void unk18(RefObject_14253b240** value);
    uint64_t field08;                               
};

struct Context_14253b240
{
    void* unk00;                                  
    void* field08;                                  
    Interface_14253b240* iface;                   
    Embedded_14253b240 embedded;                  
    uint32_t result;                              
};

struct Globals_14253b240
{
    RefObject_14253b240* field00;                 
    void* field08;                                  
    RefObject_14253b240* field10;                 
    RefObject_14253b240* field18;                 
};

extern Globals_14253b240* DAT_146593dc0;

static inline void retain_14253b240(RefObject_14253b240** dest, RefObject_14253b240* const* src)
{
    *dest = *src;
    if (*src)
        _InterlockedIncrement(&(*src)->refCount);
}

static inline void releaseRef_14253b240(RefObject_14253b240* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);
}

void FUN_14253b240(Context_14253b240* context)
{
    context->result = context->iface->unk08();

    RefObject_14253b240* ref1;
    retain_14253b240(&ref1, &DAT_146593dc0->field00);
    context->embedded.unk08(&ref1);
    releaseRef_14253b240(ref1);

    RefObject_14253b240* ref2;
    retain_14253b240(&ref2, &DAT_146593dc0->field10);
    context->embedded.unk10(&ref2);
    releaseRef_14253b240(ref2);

    RefObject_14253b240* ref3;
    retain_14253b240(&ref3, &DAT_146593dc0->field18);
    context->embedded.unk18(&ref3);
    releaseRef_14253b240(ref3);
}
}   // namespace f4m_14253b240

// @f4 0x14253b340
namespace f4m_14253b340 {
struct Obj {
    char m_pad_0x0[0x20];
    int m_value;
};

void FUN_14253b340(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14253b340

// @f4 0x14253b350
namespace f4m_14253b350 {
class MovementPlannerArbiter;

extern const void* DAT_146594c48;  // an interface id

struct Registry_14253b350 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface DAT_146594c48, stored at +0x18.
void FUN_14253b350(MovementPlannerArbiter* object, Registry_14253b350* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14253b350**>(bytes + 0x60) = registry;
    registry->Find(&DAT_146594c48, bytes + 0x18);
}
}   // namespace f4m_14253b350

// @f4 0x14253b380
namespace f4m_14253b380 {
class MovementPlannerArbiter;

extern const void* DAT_146594c48;

struct Registry_14253b380 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface DAT_146594c48 from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void FUN_14253b380(MovementPlannerArbiter* object)
{
    Registry_14253b380*& registry = *reinterpret_cast<Registry_14253b380**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&DAT_146594c48);
        registry = 0;
    }
}
}   // namespace f4m_14253b380

// @f4 0x14253b3c0
namespace f4m_14253b3c0 {
class MovementPlannerArbiter;

void FUN_14253b9f0(MovementPlannerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementPlannerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x8 and +0x10) on to FUN_14253b9f0.
void FUN_14253b3c0(MovementPlannerArbiter* object, char* record)
{
    FUN_14253b9f0(object, record + 0x8, record + 0x10);
}
}   // namespace f4m_14253b3c0

// @f4 0x14253b3e0
namespace f4m_14253b3e0 {
struct Input_14253b3e0
{
    char pad00[8];
    char data[1];               // 0x08
};

class Planner_14253b3e0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Plan(void* input);     // 0x18
};

struct PlannerArray_14253b3e0
{
    Planner_14253b3e0** data;       // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return !(size > 0); }
    Planner_14253b3e0** begin() { return size == 0 ? 0 : data; }
    Planner_14253b3e0** end() { return size == 0 ? 0 : data + size; }
};

class MovementPlannerArbiter_14253b3e0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void FUN_14253b3e0(Input_14253b3e0* input);     // slot 9

    char pad08[0x30 - 0x08];
    PlannerArray_14253b3e0 planners;    // 0x30
};

void MovementPlannerArbiter_14253b3e0::FUN_14253b3e0(Input_14253b3e0* input)
{
    if (!planners.empty())
    {
        Planner_14253b3e0** it = planners.begin();
        Planner_14253b3e0** last = planners.end();
        for (; it != last; ++it)
            (*it)->Plan(input->data);
    }
}
}   // namespace f4m_14253b3e0

// @f4 0x14253b450
namespace f4m_14253b450 {
class BSFixedString;
struct IMovementPlannerAgent;

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue) {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual IMovementPlannerAgent* QueryArbiterInterface(const BSFixedString& arArbiterType);   // vtable +0x18
};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& QArbiterType() const;   // vtable +0x08

    uint8_t pad08[0x10];
};

class IMovementPlannerSetArbitration {
public:
    virtual ~IMovementPlannerSetArbitration();
};

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t State;      // MovementPlannerArbiter::StateData
    unsigned int MyID;
    BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator> pAgentsA;
};

// src: PC_PDB_2019 0x14253b450
bool MovementPlannerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementPlannerAgent* pAgent = aspAgent->QueryArbiterInterface(QArbiterType());
        bAdded = pAgent != 0;
        if (bAdded) {
            pAgentsA.Add(pAgent);
        }
    }
    return bAdded;
}
}   // namespace f4m_14253b450

// @f4 0x14253b510
namespace f4m_14253b510 {
struct Holder_14253b510 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj_14253b510 {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x28];
    void** data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

bool FUN_14253b510(Obj_14253b510* obj, Holder_14253b510** h) {
    bool ok = false;
    Holder_14253b510* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            uint32_t moveCount = 1;
            if (size - (uint32_t)idx - 1 < moveCount) {
                moveCount = size - (uint32_t)idx - 1;
            }
            obj->base.MoveItems(obj->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(void*));
            obj->base.size--;
        }
    }
    return ok;
}
}   // namespace f4m_14253b510

// @f4 0x14253b5e0
namespace f4m_14253b5e0 {
struct Obj {
    char m_pad_0x0[0x30];
    void* m_guard;
    char m_pad_0x38[0x8];
    int m_value;
};

void FUN_14253b5e0(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace f4m_14253b5e0

// @f4 0x14253b600
namespace f4m_14253b600 {
// Intrusive-refcounted object: vtable at +0x00, atomic refcount at +0x08.
// src: reasoned name (refcount slot at +0x08 and virtual release at slot 0 in the setter).
struct RefCountedObject14253b600
{
    virtual void Release(int a_destroy) = 0;   // vtable slot 0
    volatile long refCount;                    // +0x08
};

// Owner of the intrusive pointer at +0x30.  src: reasoned name (MovementPlannerArbiter, virtual slot 1).
struct MovementPlannerArbiter14253b600
{
    void* m_standin00;
    void* m_standin08;
    void* m_standin10;
    void* m_standin18;
    void* m_standin20;
    void* m_standin28;
    RefCountedObject14253b600* m_currentPlan;   // +0x30

    // Installs a new intrusive-refcounted plan, releasing the previous one.
    // src: reasoned name (MovementPlannerArbiter virtual function slot 1).
    void SetCurrentPlan(RefCountedObject14253b600*& a_plan);
};

void MovementPlannerArbiter14253b600::SetCurrentPlan(RefCountedObject14253b600*& a_plan)
{
    RefCountedObject14253b600* pNew = a_plan;
    RefCountedObject14253b600* pOld = m_currentPlan;
    if (pNew == pOld)
        return;
    if (pNew)
        _InterlockedIncrement(&pNew->refCount);
    m_currentPlan = pNew;
    if (pOld)
    {
        if (_InterlockedDecrement(&pOld->refCount) == 0)
            pOld->Release(1);
    }
}
}   // namespace f4m_14253b600

// @f4 0x14253b640
namespace f4m_14253b640 {
class RefCounted_14253b640
{
public:
    virtual ~RefCounted_14253b640();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void FUN_14253b640(RefCounted_14253b640* const& object);

    char pad08[0x38 - 0x08];
    RefCounted_14253b640* target;   // 0x38
};

void MovementPlannerArbiter::FUN_14253b640(RefCounted_14253b640* const& object)
{
    RefCounted_14253b640* old = target;
    RefCounted_14253b640* incoming = object;
    if (incoming != old)
    {
        if (incoming)
            incoming->IncRef();
        target = incoming;
        if (old)
            old->DecRef();
    }
}
}   // namespace f4m_14253b640

// @f4 0x14253b680
namespace f4m_14253b680 {
class MovementPlannerArbiter;

struct Counted_14253b680 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// src: RTTI (slot 3 of MovementPlannerArbiter's vtable); the function's name is not known. Stores the reference-counted
// pointer it is given at +0x40, taking a reference on it and releasing the old one.
void FUN_14253b680(MovementPlannerArbiter* object, Counted_14253b680* const* source)
{
    Counted_14253b680* incoming = *source;
    Counted_14253b680*& slot = *reinterpret_cast<Counted_14253b680**>(reinterpret_cast<char*>(object) + 0x40);
    Counted_14253b680* old = slot;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_14253b680

// @f4 0x14253b6c0
namespace f4m_14253b6c0 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void FUN_14253b6c0(UnkObject* self) {
    self->unk0C = 0;
}
}   // namespace f4m_14253b6c0

// @f4 0x14253b6d0
namespace f4m_14253b6d0 {
struct Getter14253b6d0 {
    void* f00;
    int f08;
    unsigned char value0c;
};

unsigned char FUN_14253b6d0(Getter14253b6d0* self) {
    return self->value0c;
}
}   // namespace f4m_14253b6d0

// @f4 0x14253b6e0
namespace f4m_14253b6e0 {
// movss xmm0, dword ptr [rcx + 8]. // src: reasoned name

float FUN_14253b6e0(void* self, void* a2)
{
    return *(float*)((char*)self + 8);
}
}   // namespace f4m_14253b6e0

// @f4 0x14253b6f0
namespace f4m_14253b6f0 {
class MovementPlannerArbiter;

struct Stream_14253b6f0 {
    virtual void Unused0();
    virtual void WriteFloat(float value);
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void WriteFlag(bool value);
};

// src: RTTI (slot 13 of MovementPlannerArbiter's vtable); the function's name is not known. Writes the flag at +0x24
// and the float at +0x20 to the stream.
void FUN_14253b6f0(MovementPlannerArbiter* object, Stream_14253b6f0* stream)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    stream->WriteFlag(*reinterpret_cast<const bool*>(bytes + 0x24));
    stream->WriteFloat(*reinterpret_cast<const float*>(bytes + 0x20));
}
}   // namespace f4m_14253b6f0

// @f4 0x14253b730
namespace f4m_14253b730 {
extern "C" void FUN_14253b730(void* self, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func50)(void*, void*);
    reinterpret_cast<Func50>(vtable[0x50 / 8])(obj, p + 0x24);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    typedef void (*Func8)(void*, void*);
    reinterpret_cast<Func8>(vtable2[1])(obj, p + 0x20);
}
}   // namespace f4m_14253b730
