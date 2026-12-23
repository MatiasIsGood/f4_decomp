// src/f4staging/f4blk_1404f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1404f6250
namespace f4m_1404f6250 {
struct ConditionTarget {
    uint8_t data[0x70];
};

bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, int*);
void FUN_14072a720(ConditionTarget*);
bool FUN_1404c7c20(ConditionTarget*, int64_t, void*, void*);

bool FUN_1404f6250(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    int value = 0;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &value))
    {
        return false;
    }
    ConditionTarget t;
    FUN_14072a720(&t);
    return FUN_1404c7c20(&t, (int64_t)value, nullptr, g);
}
}   // namespace f4m_1404f6250

// @f4 0x1404f62e0
namespace f4m_1404f62e0 {
struct GlobalObject
{
    uint8_t unk000[0x1e0];
    uint32_t count;   
};

extern GlobalObject* DAT_1458d0898;

bool FUN_1404f62e0(void* unused1, void* unused2, void* unused3, void* unused4, void* unused5, void* unused6, float* out)
{
    GlobalObject* obj = DAT_1458d0898;
    if (obj != NULL && obj->count > 0)
    {
        *out = 0.0f;
        return true;
    }
    *out = 1.0f;
    return true;
}
}   // namespace f4m_1404f62e0

// @f4 0x1404f6320
namespace f4m_1404f6320 {
uint8_t FUN_1404f6320(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg6 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg6 + 0x20);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404f6320

// @f4 0x1404f6360
namespace f4m_1404f6360 {
uint8_t FUN_1404f6360(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg6 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg6 + 0x20);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x1);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404f6360

// @f4 0x1404f63a0
namespace f4m_1404f63a0 {
uint8_t FUN_1404f63a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg5 == 0)) {
        if (!(arg5 + 0x20 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg5 + 0x31);
            if (!(value2 == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404f63a0

// @f4 0x1404f63e0
namespace f4m_1404f63e0 {
uint8_t FUN_1404f63e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (arg6 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg6 + 0x20);
    if (value2 == 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg7) = value3;
    return 1;
}
}   // namespace f4m_1404f63e0

// @f4 0x1404f67b0
namespace f4m_1404f67b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c83d0(LocalState* state, uint64_t value, int mode, uint64_t extra);

void FUN_1404f67b0(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c83d0(&state, value, 0, extra);
}
}   // namespace f4m_1404f67b0

// @f4 0x1404f67f0
namespace f4m_1404f67f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cd420(LocalState* state, uint64_t value, int mode, uint64_t extra);

void FUN_1404f67f0(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cd420(&state, value, 0, extra);
}
}   // namespace f4m_1404f67f0

// @f4 0x1404f6830
namespace f4m_1404f6830 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cd4c0(LocalState* state, uint64_t value, int mode, uint64_t extra);

void FUN_1404f6830(void* owner, void* parent, void* source, uint64_t context, uint64_t reserved, uint64_t value, uint64_t extra)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cd4c0(&state, value, 0, extra);
}
}   // namespace f4m_1404f6830

// @f4 0x1404f6870
namespace f4m_1404f6870 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cd550(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f6870(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cd550(&state, 0, 0, value);
}
}   // namespace f4m_1404f6870

// @f4 0x1404f68b0
namespace f4m_1404f68b0 {
struct SCRIPT_PARAMETER;
class Script;

// stand-in: the engine's dynamic array (only indexing is used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// stand-in: ActorHandle
struct ActorHandle {
    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_flags >> 11) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;                   // 10
    uint8_t pad14[0x20 - 0x14];
    BSHandleRefObject m_handleRefObject;    // 20
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

// stand-in: ScriptLocals (the variables of a running script)
class ScriptLocals {
public:
    uint8_t pad00[0x08];
    uint8_t m_flags;                    // 08
};

// stand-in: ProcessLists (the actors in each process level)
class ProcessLists {
public:
    uint8_t pad00[0xa0];
    BSTArray<ActorHandle>* m_allActorHandles;   // a0: the four process level arrays
};

extern ProcessLists* DAT_1458cee98;                 // the process lists

bool FUN_140023870(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)
void FUN_1404e4420(TESObjectREFR* ref, bool fade);  // disables a reference

inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    FUN_140023870(handle, actor);
    return actor;
}

// src: string in the executable (console command table: DisableAllActors)
bool Cmd_DisableAllActors_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* self = dynamic_cast<Actor*>(thisObj);
    for (uint32_t level = 0; level < 4; ++level) {
        for (uint32_t i = 0; i < DAT_1458cee98->m_allActorHandles[level].size; ++i) {
            Actor* actor = LookupActor(DAT_1458cee98->m_allActorHandles[level][i]);
            if (actor) {
                if (actor != self && !actor->IsDisabled()) {
                    FUN_1404e4420(actor, false);
                    locals->m_flags |= 1;
                }
                actor->m_handleRefObject.DecRefHandle();
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f68b0

// @f4 0x1404f69e0
namespace f4m_1404f69e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR (only the base object is used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xe0 - 0x20];
    TESForm* m_baseObject;              // e0
};

// stand-in: an entry of the form type table (indexed by form type)
struct FormTypeInfo {
    const char* m_name;                 // 00 (four-letter record name)
    uint8_t pad08[0x18 - 0x08];
};

extern FormTypeInfo DAT_1436d67d8[];                // the form type table

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetIsFormType)
bool Cmd_GetIsFormType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    char typeName[512] = "";
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, typeName))
        return false;

    if (!strcmp(DAT_1436d67d8[thisObj->m_baseObject->m_formType].m_name, typeName))
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Is Form Type >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404f69e0

// @f4 0x1404f6b30
namespace f4m_1404f6b30 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct Form;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, Form** target);
bool FUN_1404caf60(ConditionContext* context, Form* target,
    uint32_t flags, float* result);

bool FUN_1404f6b30(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ObjectReference** references, float* result, uint32_t* cursor)
{
    Form* target = 0;
    if (!FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, &target))
        return false;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    return FUN_1404caf60(&context, target, 0, result);
}
}   // namespace f4m_1404f6b30

// @f4 0x1404f6bd0
namespace f4m_1404f6bd0 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct BoundObject;

struct ReferenceCounter
{
    virtual void Dispose();
    virtual void Delete();
    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
            Delete();
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFile;
    uint32_t flags;
    uint32_t formId;
    uint16_t type;
    uint16_t loadState;
    uint32_t changeFlags;
    ReferenceCounter lifetime;
};

struct ReferenceHandle
{
    uint32_t value;
};

extern ObjectReference* DAT_145aa4388;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
ReferenceHandle* FUN_1405121d0(ReferenceHandle* handle, ObjectReference* anchor, BoundObject* object,
    uint32_t count, uint32_t persist, uint32_t initiallyDisabled, float scale, bool preventActivation);
bool FUN_14000ac90(const ReferenceHandle* handle, ObjectReference** result);
void FUN_1404e4400(const uint32_t* formId, uint32_t* result);

bool FUN_1404f6bd0(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, uint32_t* result, uint32_t* offset)
{
    *result = 0;
    BoundObject* object = 0;
    uint32_t count = 1;
    uint32_t persist = 0;
    uint32_t initiallyDisabled = 0;
    uint32_t preventActivation = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, caller, script, state,
        &object, &count, &persist, &initiallyDisabled, &preventActivation))
    {
        return false;
    }

    if (!subject)
        subject = DAT_145aa4388;
    ReferenceHandle handle;
    const ReferenceHandle* created = FUN_1405121d0(&handle, subject, object, count, persist,
        initiallyDisabled, 1.0f, preventActivation != 0);
    ObjectReference* placed = 0;
    FUN_14000ac90(created, &placed);
    ObjectReference* reference = placed;
    if (reference)
    {
        uint32_t formId = reference->formId;
        FUN_1404e4400(&formId, result);
        reference->lifetime.Release();
    }
    return true;
}
}   // namespace f4m_1404f6bd0
