// src/f4staging/f4blk_140560000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x140561020
namespace f4m_140561020 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140561020(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140561020

// @f4 0x1405610b0
namespace f4m_1405610b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405610b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405610b0

// @f4 0x1405610d0
namespace f4m_1405610d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405610d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405610d0

// @f4 0x140561120
namespace f4m_140561120 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140561120(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140561120

// @f4 0x140561170
namespace f4m_140561170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140561170(ManagedObject* const& object)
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
}   // namespace f4m_140561170

// @f4 0x140561220
namespace f4m_140561220 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
void FUN_14072a720(uint64_t);
void FUN_1405613f0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140561220(int64_t argument1,int64_t *argument2)

{
  char value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t value4 [112];
  
  if (argument2 != (int64_t *)0x0) {
    FUN_14072a720((uint64_t)(value4));
    (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x40)))((uint64_t)(argument2), (uint64_t)(value4), (uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    value1 = (char)((*reinterpret_cast<const StoredCallback2*>(*argument2))((uint64_t)(argument2), (uint64_t)(*(uint8_t *)(argument1 + 0x28)), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value4)));
    if (value1 != '\0') {
      value3 = (*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x10)))((uint64_t)(argument2));
      value2 = (uint8_t)((*reinterpret_cast<const StoredCallback4*>((*argument2 + 8)))((uint64_t)(argument2)));
      FUN_1405613f0((uint64_t)(value2),(uint64_t)(*(uint64_t *)(argument1 + 8)),(uint64_t)(*(uint32_t *)(argument1 + 0x10)),(uint64_t)(
                    *(uint8_t *)(argument1 + 0x29)),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint64_t)(value3));
    }
  }
  return 1;
}
}   // namespace f4m_140561220

// @f4 0x140561350
namespace f4m_140561350 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140561350(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140561350

// @f4 0x1405613a0
namespace f4m_1405613a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405613a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405613a0

// @f4 0x1405613f0
namespace f4m_1405613f0 {
// Dispatches to the handler registered for the given index in a table of 24-byte entries, when there is one.
// src: reasoned name unknown; kept as the placeholder.

typedef void (*Handler1405613f0)(void* target, uint32_t value, bool flag, void* first, void* second);

struct HandlerEntry1405613f0 {
    Handler1405613f0 handler;
    void* unk08;
    void* unk10;
};

extern HandlerEntry1405613f0 DAT_143713430[];

void FUN_1405613f0(int32_t index, void* target, uint32_t value, bool flag, void* first, void* second)
{
    Handler1405613f0 handler = DAT_143713430[index].handler;
    if (handler)
        handler(target, value, flag, first, second);
}
}   // namespace f4m_1405613f0

// @f4 0x140561450
namespace f4m_140561450 {
struct InputArgument;

class ValidationRule
{
public:
    virtual ~ValidationRule();
    virtual uint32_t Category() const;
};

extern uint32_t DAT_1437135a0[];

bool FUN_140561450(int32_t operation, uint8_t category, const void* context, int32_t expectedOperation,
                   uint8_t count, InputArgument* const* arguments, const ValidationRule* rule)
{
    if (operation != expectedOperation)
        return false;
    if (DAT_1437135a0[operation] != count)
        return false;

    for (uint32_t index = 0; index < count; ++index) {
        if (!*arguments)
            return false;
        ++arguments;
    }

    if (rule && rule->Category() != category)
        return false;
    return true;
}
}   // namespace f4m_140561450

// @f4 0x1405614c0
namespace f4m_1405614c0 {
class ArgumentHandler {
public:
    virtual void Unk00();
    virtual int32_t GetType();

    uint8_t unk08[0x10];
    uint32_t value;
};

extern uint32_t DAT_1437135a0;
void FUN_140562b90(ArgumentHandler* handler, void* unused, void* vm);

// Native callback: stores the handler's value into the first argument when all arguments are present.
void FUN_1405614c0(void* vm, uint32_t stackId, uint8_t argumentCount, void** arguments, ArgumentHandler* handler) {
    if (stackId) {
        return;
    }
    if (DAT_1437135a0 != argumentCount) {
        return;
    }
    for (uint32_t i = 0; i < argumentCount; ++i) {
        if (!arguments[i]) {
            return;
        }
    }
    if (handler && handler->GetType() != 1) {
        return;
    }
    *static_cast<uint32_t*>(arguments[0]) = handler->value;
    FUN_140562b90(handler, 0, vm);
}
}   // namespace f4m_1405614c0

// @f4 0x140561550
namespace f4m_140561550 {
extern uint32_t DAT_1437135a0;

struct Obj_140561550
{
    virtual void v0();
    virtual int GetState();
    char pad[0x10];
    float amount;
};

void FUN_140562b90(Obj_140561550* obj, uint32_t a, void* b);

void FUN_140561550(void* self, uint32_t a, uint8_t count, float** args, Obj_140561550* obj)
{
    if (a != 0)
        return;
    if (DAT_1437135a0 != count)
        return;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (!args[i])
            return;
    }
    if (obj && obj->GetState() != 1)
        return;
    **args += obj->amount;
    FUN_140562b90(obj, 0, self);
}
}   // namespace f4m_140561550

// @f4 0x1405615f0
namespace f4m_1405615f0 {
extern "C" uint32_t DAT_1437135a0;
extern "C" void FUN_140562b90(void* self, uint32_t a, void* b);

struct Cls_1405615f0 {
    uint8_t unk00[0x18];
    float unk18;
};

extern "C" void FUN_1405615f0(void* self, uint32_t count, uint8_t flag, void** items, void* arg5)
{
    if (count != 0) {
        return;
    }
    uint32_t r8d = flag;
    void** r9 = items;
    if (DAT_1437135a0 != r8d) {
        return;
    }
    if (r8d != 0) {
        void** rax = r9;
        uint32_t edx = count;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++edx;
            ++rax;
        } while (edx < r8d);
    }
    Cls_1405615f0* rbx = static_cast<Cls_1405615f0*>(arg5);
    if (rbx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[1])(rbx);
        if (r != 1) {
            return;
        }
    }
    float* rax2 = *reinterpret_cast<float**>(r9);
    float xmm0 = rbx->unk18;
    xmm0 = xmm0 * *rax2;
    *rax2 = xmm0;
    FUN_140562b90(rbx, 0, self);
}
}   // namespace f4m_1405615f0

// @f4 0x140561690
namespace f4m_140561690 {
extern int DAT_1437135a0;

float FUN_141b12e50(float left, float right);
void FUN_140562b90(void* object, int unused, void* context);

struct SourceObject_140561690 {
    virtual void unk00();
    virtual int unk08();
    uint64_t field08;              
    uint64_t unk10;              
    float unk18;                 
    float unk1c;                 
};

void FUN_140561690(void* context, int flag, uint8_t count, float** values, SourceObject_140561690* source)
{
    if (flag)
        return;

    if (DAT_1437135a0 != count)
        return;

    for (uint32_t index = 0; index < count; ++index) {
        if (values[index] == 0)
            return;
    }

    if (source != 0) {
        if (source->unk08() != 2)
            return;
    }

    float* target = values[0];
    float sum = FUN_141b12e50(source->unk18, source->unk1c) + *target;
    *target = sum;
    FUN_140562b90(source, 0, context);
}
}   // namespace f4m_140561690

// @f4 0x140561730
namespace f4m_140561730 {
extern uint32_t DAT_1437135a0;

struct TargetObj;
struct ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void v0();
    virtual float GetValue(const ActorValueInfo* akInfo) const;
};

class TESObjectREFR
{
public:
    virtual void v0();
    char pad8[0x10];
    char pad18[2];
    uint8_t formType;       // 0x1a
    char pad1b[0x3d];
    ActorValueOwner actorValueOwner;   // 0x58
};

struct Holder
{
    virtual void v0();
    virtual int GetType();
    char pad[0x10];
    ActorValueInfo* pActorValue;    // 0x18
    float fMult;                    // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { kNone = 0 };
    static void AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561730
void BGSEntryPointFunction::AddActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 0)
        return;
    if (DAT_1437135a0 != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* h = (Holder*)apData;
    if (h && h->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = h->fMult;
    ActorValueInfo* av = h->pActorValue;
    if (actor && av)
    {
        *pValue += actor->actorValueOwner.GetValue(av) * mult;
        h->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace f4m_140561730

// @f4 0x140561820
namespace f4m_140561820 {
extern "C" {
    extern uint32_t DAT_1437135a0;
    void FUN_140562b90(void* refObj, void* firstRef, void* secondRef);
}

// Stand-in interfaces: the second virtual slot is the one the engine calls here.
struct IScaleQuery {
    virtual float slot0() { return 0.0f; }
    virtual float slot1(void* guard) { return 0.0f; }
};

struct IStateQuery {
    virtual int slot0() = 0;
    virtual int slot1() = 0;
};

// Object reached through rcx: a flag byte and a nested interface at +0x58.
struct SourceObj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t kind1A;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    IScaleQuery scalePart;
};

// Object passed as the fifth (stack) argument: vtable, guard pointer, scale.
struct ContextObj : IStateQuery {
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    void* guard18;
    float scale20;
};

// src: staging f4blk_140560000_o2 / engine call structure
void FUN_140561820(SourceObj* source, uint32_t skip, uint8_t countByte, void** slots, ContextObj* context)
{
    if (skip != 0)
        return;

    const uint32_t count = countByte;
    if (DAT_1437135a0 != count)
        return;

    uint32_t i = 0;
    if (count != 0)
    {
        void** cursor = slots;
        do
        {
            if (*cursor == nullptr)
                return;
            ++i;
            ++cursor;
        } while (i < count);
    }

    if (context != nullptr && context->slot1() != 8)
        return;

    void* first = *slots;

    SourceObj* matched = nullptr;
    if (source != nullptr && source->kind1A == 0x41)
        matched = source;

    const float scale = context->scale20;
    void* guard = context->guard18;

    if (matched != nullptr && guard != nullptr)
    {
        const float value = matched->scalePart.slot1(guard) * scale;
        *static_cast<float*>(first) = value;
        FUN_140562b90(context, nullptr, source);
    }
}
}   // namespace f4m_140561820

// @f4 0x140561910
namespace f4m_140561910 {
extern uint32_t DAT_1437135a0;

class ActorValueInfo;

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint32_t uiFormID;
    uint16_t usUnknown18;   // meaning unknown
    uint8_t cFormType;
    uint8_t cUnknown1B;     // meaning unknown
    uint32_t uiUnknown1C;   // meaning unknown
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    uint32_t uiRefCount;
    uint32_t uiUnknown0C;   // meaning unknown
};

class BSTEventSinkA
{
public:
    virtual ~BSTEventSinkA();
};

class BSTEventSinkB
{
public:
    virtual ~BSTEventSinkB();
};

class BSTEventSinkC
{
public:
    virtual ~BSTEventSinkC();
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
    virtual float GetValue(ActorValueInfo* apInfo);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA, public BSTEventSinkB,
    public BSTEventSinkC, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
};

class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();
    virtual uint32_t GetType();   // guess

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    ActorValueInfo* pActorValueInfo;   // guess
    float fMultiplier;                 // guess
};

// `anonymous namespace'::SendPerkEntryRun
void FUN_140562b90(BGSPerkEntry* apEntry, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE
    {
        ENTRY_POINT_FUNCTION_TYPE_INVALID = 0
    };

protected:
    static void MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561910
void BGSEntryPointFunction::MultiplyActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != ENTRY_POINT_FUNCTION_TYPE_INVALID)
        return;
    if (DAT_1437135a0 != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i)
    {
        if (!apFunctionArgument[i])
            return;
    }

    BGSPerkEntry* pEntry = static_cast<BGSPerkEntry*>(apData);
    if (pEntry && pEntry->GetType() != 8)
        return;

    float* pfValue = static_cast<float*>(apFunctionArgument[0]);
    TESObjectREFR* pActor = 0;
    if (apPerkOwner && apPerkOwner->cFormType == 0x41)
        pActor = apPerkOwner;

    float fMultiplier = pEntry->fMultiplier;
    ActorValueInfo* pInfo = pEntry->pActorValueInfo;
    if (pActor && pInfo)
    {
        *pfValue = pActor->GetValue(pInfo) * fMultiplier * *pfValue;
        FUN_140562b90(pEntry, 0, apPerkOwner);
    }
}
}   // namespace f4m_140561910

// @f4 0x140561a00
namespace f4m_140561a00 {
struct TargetObj;
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual void Slot0();
    virtual float GetValue(const ActorValueInfo* av) const;
};

class TESObjectREFR
{
public:
    char pad00[0x1a];
    unsigned char formType;                 // 0x1a
    char pad1b[0x58 - 0x1b];
    ActorValueOwner avOwner;                // 0x58
};

struct Holder
{
    virtual void Slot0();
    virtual int GetType();
    char pad08[0x10];
    const ActorValueInfo* pActorValue;      // 0x18
    float fMult;                            // 0x20
    void Run(TargetObj* a, TargetObj* b);
};

extern int DAT_1437135a0;

class BGSEntryPointFunction
{
public:
    enum ENTRY_POINT_FUNCTION_TYPE { TYPE_0 };
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

// src: PC_PDB_2019 0x140561a00
void BGSEntryPointFunction::MultiplyOnePlusActorValueMultFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 0)
        return;
    if (DAT_1437135a0 != acArgumentCount)
        return;
    for (unsigned int i = 0; i < acArgumentCount; i++)
    {
        if (!apFunctionArgument[i])
            return;
    }
    Holder* holder = (Holder*)apData;
    if (holder && holder->GetType() != 8)
        return;
    float* pValue = (float*)apFunctionArgument[0];
    TESObjectREFR* actor = 0;
    if (apPerkOwner && apPerkOwner->formType == 0x41)
        actor = apPerkOwner;
    float mult = holder->fMult;
    const ActorValueInfo* av = holder->pActorValue;
    if (actor && av)
    {
        float value = actor->avOwner.GetValue(av);
        *pValue = (value * mult + 1.0f) * *pValue;
        holder->Run(0, (TargetObj*)apPerkOwner);
    }
}
}   // namespace f4m_140561a00

// @f4 0x140561b00
namespace f4m_140561b00 {
extern "C" int DAT_1437135a0;
extern "C" __m128 DAT_142c48f30;

extern "C" void FUN_140561b00(void* self, int mode, uint8_t count, void** items, void* obj)
{
    if (mode != 0) {
        return;
    }
    uint32_t n = count;
    if (DAT_1437135a0 != static_cast<int>(n)) {
        return;
    }
    uint32_t i = 0;
    if (count != 0) {
        void** p = items;
        do {
            if (*p == nullptr) {
                return;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    if (obj != nullptr) {
        void** vt = *static_cast<void***>(obj);
        typedef int (*Fn)(void*);
        if (reinterpret_cast<Fn>(vt[1])(obj) != 0) {
            return;
        }
    }
    float* f = static_cast<float*>(items[0]);
    __m128 v = _mm_load_ss(f);
    v = _mm_and_ps(v, DAT_142c48f30);
    _mm_store_ss(f, v);
}
}   // namespace f4m_140561b00

// @f4 0x140561b70
namespace f4m_140561b70 {
extern "C" int DAT_1437135a0;
extern "C" __m128 DAT_142c48f30;
extern "C" __m128 DAT_142c49190;

extern "C" void FUN_140561b70(int a1, int a2, uint8_t a3, void** a4, void* a5)
{
    if (a2 != 0) {
        return;
    }
    uint32_t edx = a3;
    if (DAT_1437135a0 != (int)edx) {
        return;
    }
    uint32_t ecx = 0;
    if (a3 != 0) {
        void** rax = a4;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (a5 != nullptr) {
        void** vtable = *static_cast<void***>(a5);
        int result = reinterpret_cast<int(__fastcall*)(void*)>(vtable[1])(a5);
        if (result != 0) {
            return;
        }
    }
    float* rax = static_cast<float*>(*a4);
    __m128 xmm0 = _mm_load_ss(rax);
    xmm0 = _mm_and_ps(xmm0, DAT_142c48f30);
    xmm0 = _mm_xor_ps(xmm0, DAT_142c49190);
    _mm_store_ss(rax, xmm0);
}
}   // namespace f4m_140561b70

// @f4 0x140561db0
namespace f4m_140561db0 {
class TESObjectREFR;
class MagicItem;
class TESBoundObject;
class BGSEntryPointFunctionDataActivateChoice;

class BGSEntryPointFunction {
public:
    enum ENTRY_POINT_FUNCTION_TYPE { };
protected:
    static void AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData);
};

class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual void UnknownVirtual00();
    virtual int GetType();
    void* pUnknown08;
    uint16_t usUnknown10;
    uint16_t usUnknown12;
    uint32_t uiUnknown14;
    uint64_t uiUnknown18;
    MagicItem* pSpell;
    uint16_t usFlags; // meaning unknown (bit 0 and bit 1 tested below)
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);
};

extern uint32_t DAT_1437135a8;
class TESObjectREFR {
public:
    void QuickRelease(MagicItem* apSpell, TESObjectREFR* apTarget, TESBoundObject* apObject);
};

extern TESObjectREFR* DAT_145aa4388;

void FUN_140562b90(BGSEntryPointFunctionDataActivateChoice* apData, TESObjectREFR* apTarget, TESObjectREFR* apOwner);

// src: PC_PDB_2019 0x140561db0
void BGSEntryPointFunction::AddActivateChoiceFunction(TESObjectREFR* apPerkOwner, ENTRY_POINT_FUNCTION_TYPE aeFunctionType, unsigned char acArgumentCount, void** apFunctionArgument, void* apData)
{
    if (aeFunctionType != 2 || DAT_1437135a8 != acArgumentCount)
        return;
    for (uint32_t i = 0; i < acArgumentCount; ++i) {
        if (!apFunctionArgument[i])
            return;
    }
    BGSEntryPointFunctionDataActivateChoice* pData = (BGSEntryPointFunctionDataActivateChoice*)apData;
    if (pData && pData->GetType() != 4)
        return;
    BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >* pArray = (BSTArray<BGSEntryPointFunctionDataActivateChoice*, BSTSmallArrayHeapAllocator<32> >*)apFunctionArgument[0];
    TESObjectREFR* pTarget = (TESObjectREFR*)apFunctionArgument[1];
    float* pResult = (float*)apFunctionArgument[2];
    BGSEntryPointFunctionDataActivateChoice* pfunctionData = pData;
    if (!pArray || !pData)
        return;
    if (pData->usFlags & 1) {
        FUN_140562b90(pData, pTarget, apPerkOwner);
        if (pData->pSpell && pTarget)
            DAT_145aa4388->QuickRelease(pData->pSpell, pTarget, 0);
    } else {
        pArray->Add(pfunctionData);
    }
    bool bSetResult = (pData->usFlags & 2) != 0;
    if (bSetResult && pResult)
        *pResult = 1.0f;
}
}   // namespace f4m_140561db0

// @f4 0x140561eb0
namespace f4m_140561eb0 {
extern "C" int DAT_1437135b0;

struct Cls_140561eb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_140561eb0(void* a1, int a2, uint8_t a3, void** a4, Cls_140561eb0* a5)
{
    if (a2 != 4) {
        return;
    }
    uint32_t edx = a3;
    if (DAT_1437135b0 != static_cast<int>(edx)) {
        return;
    }
    uint32_t ecx = 0;
    if (a3 != 0) {
        void** rax = a4;
        do {
            if (*rax == nullptr) {
                return;
            }
            ++ecx;
            ++rax;
        } while (ecx < edx);
    }
    if (a5 != nullptr) {
        int r = reinterpret_cast<int(*)(Cls_140561eb0*)>((*reinterpret_cast<void***>(a5))[1])(a5);
        if (r != 5) {
            return;
        }
    }
    *static_cast<void**>(*a4) = a5->unk18;
}
}   // namespace f4m_140561eb0

// @f4 0x140561ff0
namespace f4m_140561ff0 {
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

struct MessageTarget;
void FUN_140044040(MessageTarget* target, const char* text, uint32_t flags);

extern int32_t DAT_1437135b8;

// A script-visible object carrying a name.
class NamedSource {
public:
    virtual void Unk00();
    virtual int32_t GetKind();

    uint64_t unk08;
    uint64_t unk10;
    detail::BSFixedString<char, true>* nameStart;
};

inline const detail::BSFixedString<char, true>& Name(NamedSource* source) {
    return *reinterpret_cast<const detail::BSFixedString<char, true>*>(reinterpret_cast<char*>(source) + 0x18);
}

// Shows source's name on the first argument for kind-6 events whose arguments are all present.
void FUN_140561ff0(void* handler, int32_t kind, uint8_t argCount, MessageTarget** args, NamedSource* source) {
    if (kind == 6 && DAT_1437135b8 == argCount) {
        for (uint32_t i = 0; i < argCount; ++i) {
            if (!args[i]) {
                return;
            }
        }
        if (!source || source->GetKind() == 7) {
            MessageTarget* target = args[0];
            FUN_140044040(target, GetTextAfterLocalizationId_1401b2e10(Name(source)), 0);
        }
    }
}
}   // namespace f4m_140561ff0
