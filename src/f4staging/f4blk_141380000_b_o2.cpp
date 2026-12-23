// src/f4staging/f4blk_141380000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14138b060
namespace f4m_14138b060 {
void* FUN_140d7ed10(void*);
void FUN_140d85010(void*, bool, void*);

void FUN_14138b060(void*, void*, void* object)
{
    FUN_140d85010(object, true, FUN_140d7ed10(object));
}
}   // namespace f4m_14138b060

// @f4 0x14138b090
namespace f4m_14138b090 {
void FUN_14009ba30(char*, uint8_t);
void FUN_140d71e60(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14138b090(void* p0, void* p1, char* p2, uint8_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p2 + 0x100));
    FUN_14009ba30(v1, p3);
    FUN_140d71e60(p2);
}
}   // namespace f4m_14138b090

// @f4 0x14138b0c0
namespace f4m_14138b0c0 {
uint64_t FUN_140db6ba0(uint64_t, uint64_t, bool, uint8_t);
uint64_t FUN_1400f73a0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_140e74920(uint64_t, uint32_t);
uint64_t FUN_1400e3d80(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_1459d6fd0;
extern uint64_t DAT_145aa4288;
extern uint64_t DAT_1458cee90;

uint64_t FUN_14138b0c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x418);
    if (arg4 == value1) {
        return arg4;
    }
    const uint64_t value2 = DAT_1459d6fd0;
    const uint64_t callResult1 = FUN_140db6ba0(arg3, arg4, arg3 == value2, 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3 + 0xb8);
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t value5 = DAT_145aa4288;
    const uint64_t callResult2 = FUN_1400f73a0(value5, value4, 0);
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3 + 0x300);
    FUN_140e74920(value7, 0x17);
    const uint64_t value9 = DAT_1458cee90;
    return FUN_1400e3d80(value9, arg3, 0, 0);
}
}   // namespace f4m_14138b0c0

// @f4 0x14138b310
namespace f4m_14138b310 {
extern void FUN_140d8a0d0(void* self, bool flag);
extern void FUN_140daeec0(void* self);

bool FUN_14138b310(void*, uint32_t, void* self, bool flag)
{
    typedef bool (*SlotFn)(void*, uint32_t);
    void* const* vtable = *reinterpret_cast<void* const* const*>(self);
    bool ok = !reinterpret_cast<SlotFn>(vtable[192])(self, 0);
    if (ok) {
        FUN_140d8a0d0(self, flag);
        if (flag) {
            FUN_140daeec0(self);
        }
    }
    return ok;
}
}   // namespace f4m_14138b310

// @f4 0x14138b370
namespace f4m_14138b370 {
uint64_t FUN_141359110(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140e72a30(uint64_t, uint8_t);

extern unsigned char DAT_142d94990[];

uint64_t FUN_14138b370(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg3 + 0x300);
    if (!(value101 == 0)) {
        return FUN_140e72a30(value101, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg4))));
    } else {
        const uint64_t callResult561 = FUN_141359110(arg3, reinterpret_cast<uintptr_t>(DAT_142d94990), arg1, static_cast<uint32_t>(arg2), 2);
        return callResult561;
    }
}
}   // namespace f4m_14138b370

// @f4 0x14138b3c0
namespace f4m_14138b3c0 {
extern void* DAT_1458e2b30;

struct Identifiable_14138b3c0
{
    uint32_t id;                     
};

Identifiable_14138b3c0* FUN_140411410(void* item, uint32_t* out);
Identifiable_14138b3c0* FUN_1409dddf0(void* holder, uint32_t* out);
void FUN_140d8a3b0(void* item, uint8_t flag, void* context);

void FUN_14138b3c0(void* unused1, void* unused2, void* item, uint8_t flag)
{
    Identifiable_14138b3c0* first;
    void* holder = DAT_1458e2b30;
    uint32_t firstId;
    first = FUN_140411410(item, &firstId);
    uint32_t secondId;
    Identifiable_14138b3c0* second = FUN_1409dddf0(holder, &secondId);
    if (second->id == first->id)
        FUN_140d8a3b0(item, flag, 0);
}
}   // namespace f4m_14138b3c0

// @f4 0x14138b430
namespace f4m_14138b430 {
// Papyrus native: sets a float sub-graph variable on the actor's animation graph; reports an error when no graph
// variable block is found.
struct VirtualMachine;

struct RefCountBlock {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct SubGraphFloatRequest {
    BSFixedString name;
    float value;
    bool enabled;
};

struct AnimationGraph {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual bool FindVariableBlock(RefCountBlock** result) { return false; }
};

struct Actor {
    unsigned char field_00[0x48];
    AnimationGraph graph;
};

extern char DAT_142d94668;

void FUN_141359110(Actor* self, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void FUN_141393da0(RefCountBlock* block, SubGraphFloatRequest* request);
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);
void FUN_141b41e60(BSFixedString* name);

void FUN_14138b430(VirtualMachine* vm, unsigned int stackId, Actor* self, const BSFixedString& variableName, float value)
{
    RefCountBlock* block = 0;
    if (self->graph.FindVariableBlock(&block)) {
        SubGraphFloatRequest request;
        FUN_141b41d70(&request.name, &variableName);
        request.value = value;
        request.enabled = true;
        FUN_141393da0(block, &request);
        FUN_141b41e60(&request.name);
    } else {
        FUN_141359110(self, &DAT_142d94668, vm, stackId, 2);
    }
    RefCountBlock* found = block;
    if (found != 0 && _InterlockedDecrement(&found->refCount) == 0) {
        found->DeleteThis(1);
    }
}
}   // namespace f4m_14138b430

// @f4 0x14138b500
namespace f4m_14138b500 {
struct VirtualMachine {
    void** vtable;
};

struct HandlerOwner;

struct ActorObject {
    void** vtable;
    uint8_t pad_0008[0x128];
    uint32_t flags_130;
    uint8_t pad_134[0x1cc];
    void* handler_300;
};

extern float DAT_142c4b1f0;

void SetTargetHandler(HandlerOwner* owner, void* target);
void FUN_140d89f50(ActorObject* actor, bool value);
void FUN_140daeec0(ActorObject* actor);
void FUN_140e3b410(void* handler, float value);

// Papyrus native: sets the actor's unconscious state; returns whether the state changed.
bool FUN_14138b500(VirtualMachine* vm, unsigned int stackId, ActorObject* actor, bool unconscious)
{
    bool changed = !reinterpret_cast<bool (*)(ActorObject*, int)>(actor->vtable[192])(actor, 0);
    if (changed) {
        if (unconscious) {
            reinterpret_cast<void (*)(ActorObject*)>(actor->vtable[256])(actor);
            if ((actor->flags_130 & 0x1e0000) != 0x60000 && actor->handler_300 != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(actor->handler_300), 0);
            }
            FUN_140d89f50(actor, true);
            FUN_140daeec0(actor);
            if (actor->handler_300 != 0) {
                FUN_140e3b410(actor->handler_300, DAT_142c4b1f0);
            }
        } else {
            if ((actor->flags_130 & 0x1e0000) == 0x60000 && actor->handler_300 != 0) {
                SetTargetHandler(reinterpret_cast<HandlerOwner*>(actor->handler_300), 0);
            }
            FUN_140d89f50(actor, false);
        }
    }
    return changed;
}
}   // namespace f4m_14138b500

// @f4 0x14138b600
namespace f4m_14138b600 {
char* FUN_140411410(char*, uint64_t*);
void FUN_140097d80(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14138b600(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    if (arg3 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg2 + 0x100));
        char* result2 = FUN_140411410(arg3, &out1);
        FUN_140097d80(value1, result2);
    }
}
}   // namespace f4m_14138b600

// @f4 0x14138b640
namespace f4m_14138b640 {
void FUN_14009bce0(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14138b640(void* p0, void* p1, char* p2, void* p3)
{
    char* v1 = *reinterpret_cast<char**>((p2 + 0x100));
    FUN_14009bce0(v1, p3);
    char* v3 = *reinterpret_cast<char**>(p2);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p2))[13](p2, 0x80000000);
}
}   // namespace f4m_14138b640

// @f4 0x14138b680
namespace f4m_14138b680 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140af9e70(void*, void*, void*);

void FUN_14138b680(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140af9e70(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14138b680

// @f4 0x14138b690
namespace f4m_14138b690 {
struct Reference;
struct SceneNode;
struct ScriptVM;

struct ReferenceDispatch
{
    void* referenceOperations[0x460 / sizeof(void*)];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

void FUN_141359110(Reference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);
bool FUN_140d8a160(Reference* actor);
bool FUN_140ca6e10(Reference* actor, Reference* interactionObject);

bool FUN_14138b690(ScriptVM* vm, uint32_t stackId, Reference* actor,
                   Reference* interactionObject)
{
    if (!actor->Get3D())
        FUN_141359110(actor, "Cannot call SnapIntoInteraction on actors without 3D", vm, stackId, 2);

    bool snapped = false;
    if (FUN_140d8a160(actor))
    {
        FUN_141359110(actor, "An actor that wants to be ragdolled should not SnapIntoInteraction", vm, stackId, 2);
    }
    else if (interactionObject)
    {
        if (!interactionObject->Get3D())
            FUN_141359110(interactionObject, "Cannot SnapIntoInteraction into an object without 3D", vm, stackId, 2);
        else
            snapped = FUN_140ca6e10(actor, interactionObject);
    }
    return snapped;
}
}   // namespace f4m_14138b690

// @f4 0x14138b760
namespace f4m_14138b760 {
typedef uint64_t vfunc_t(...);

class TESForm;
namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity {};
}
}
namespace GameScript { void LogFormError(TESForm const *, char const *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
void FUN_14138b760(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4);

extern uint8_t DAT_142d8dce0;

uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);

void FUN_14138b760(uint8_t *a1,uint32_t a2,uint8_t *a3,uint8_t *a4)
{
    char v1;
    uint8_t *v2;
    struct { uint8_t **f0; char *f1; } m_s28;
    uint8_t s18[16];

    if (a4 != (uint8_t *)0x0) {
        v2 = a4[0x1a] == 0x41 ? a4 : (uint8_t *)0x0;
        if (v2 != (uint8_t *)0x0) {
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x600)))(a4,0));
            if ((v1 != '\0') && (*(int64_t *)(a4 + 0x300) != 0)) {
                (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a3 + 0x720)))(a3,a4);
                return;
            }
            v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a4 + 0x600)))(a4,0));
            if (v1 == '\0') {
                GameScript::LogFormError((TESForm const *)(a4), (char const *)("Actor param is not dead so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(a1), a2, (BSScript::ErrorLogger::Severity)(2));
                return;
            }
            if (*(int64_t *)(a4 + 0x300) != 0) {
                return;
            }
            GameScript::LogFormError((TESForm const *)(a3), (char const *)("Actor param has no AI process so actor cannot start cannibal on the actor"), (BSScript::IVirtualMachine *)(a1), a2, (BSScript::ErrorLogger::Severity)(2));
            return;
        }
    }
    FUN_14270a120((uint8_t *)&m_s28.f0);
    m_s28.f0 = (uint8_t **)(&DAT_142d8dce0);
    m_s28.f1 = "Cannot start cannibal  with a None actor";
    FUN_141b41ca0(s18);
    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 0x1e0)))(a1,&m_s28.f0,a2,2);
    FUN_141b41e60(s18);
    FUN_14270a140((uint8_t *)&m_s28.f0);
    return;
}
}   // namespace f4m_14138b760

// @f4 0x14138bab0
namespace f4m_14138bab0 {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* pManager, int* pState);
extern "C" void* FUN_141b0efd0(void* pManager, size_t uiSize, bool bAligned, uint32_t uiExtra);

// Builds the random target selector.  src: reasoned name
extern "C" void* FUN_1410a40e0(void* pNew, void* pParent, uint32_t uiFlags, float fFirst, float fSecond);

// Stores the new selector in the container's smart pointer.  src: reasoned name
extern "C" void FUN_14089ea20(void* pContainer, void* pNew);

// The constructed selector, 0x38 bytes.  src: reasoned name
struct TargetSelector
{
    uint8_t m_auData[0x38];
};

// The owning object with the selector container at 0x328.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x328];
    void* m_pSelector;  // 0x328
};

// Replaces the container's selector when the given limit is positive.  src: reasoned name
void FUN_14138bab0(int iA, float fB, Owner* pOwner, float fArg4, float fLimit)
{
    if (fLimit > 0.0f)
    {
        void* pContainer = pOwner->m_pSelector;
        if (pContainer != NULL)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            void* pNew = FUN_141b0efd0(DAT_1438cc980, sizeof(TargetSelector), false, 0);
            if (pNew != NULL)
                pNew = FUN_1410a40e0(pNew, pContainer, 3, fArg4, fLimit);

            FUN_14089ea20(pContainer, pNew);
        }
    }
}
}   // namespace f4m_14138bab0

// @f4 0x14138bd00
namespace f4m_14138bd00 {
void FUN_140094a60(char*, char*);
void FUN_140d87870(char*, uint32_t);
extern char* DAT_1459d6fd0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14138bd00(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x328));
    if (value1 != 0) {
        *reinterpret_cast<uint8_t*>((value1 + 0x189)) = 1;
    } else {
        char* value2 = DAT_1459d6fd0;
        if (arg2 == value2) {
            char* value3 = *reinterpret_cast<char**>(arg2);
            (*reinterpret_cast<void (***)(char*)>(arg2))[256](arg2);
        }
    }
    char* value7 = *reinterpret_cast<char**>((arg2 + 0x100));
    FUN_140094a60(value7, arg2);
    FUN_140d87870(arg2, 0);
}
}   // namespace f4m_14138bd00

// @f4 0x14138bd60
namespace f4m_14138bd60 {
void FUN_140d87870(char*, uint32_t);
void FUN_140f094e0(char*, char*, uint32_t);
extern char* DAT_1458cee98;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_14138bd60(void* p0, void* p1, char* p2)
{
    char* v1 = DAT_1458cee98;
    FUN_140f094e0(v1, p2, 0);
    char* v3 = *reinterpret_cast<char**>(p2);
    (*reinterpret_cast<void (***)(char*)>(p2))[256](p2);
    FUN_140d87870(p2, 0);
}
}   // namespace f4m_14138bd60

// @f4 0x14138bda0
namespace f4m_14138bda0 {
extern void* DAT_1459d6fd0;

uint8_t FUN_1409ccb90(void*, int);
void FUN_1409cee60(void*);
void FUN_140db5cc0(void*);

bool FUN_14138bda0(void* object)
{
    if (FUN_1409ccb90(object, 0) != 0) {
        FUN_1409cee60(object);
        return true;
    }
    if (object != DAT_1459d6fd0) {
        FUN_140db5cc0(object);
        return true;
    }
    return false;
}
}   // namespace f4m_14138bda0

// @f4 0x14138bf80
namespace f4m_14138bf80 {
namespace BSScript {
class IVirtualMachine;
}

class Actor
{
public:
    bool TrapSoul(Actor* apTarget);
};

namespace GameScript {

// src: STRING "TrapSoul" (native function of the script class Actor)
bool TrapSoul(BSScript::IVirtualMachine*, unsigned int, Actor* apActor, Actor* apTarget)
{
    return apActor->TrapSoul(apTarget);
}

}
}   // namespace f4m_14138bf80

// @f4 0x14138bfa0
namespace f4m_14138bfa0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140d8e370(void*, void*, void*);

void FUN_14138bfa0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d8e370(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14138bfa0
