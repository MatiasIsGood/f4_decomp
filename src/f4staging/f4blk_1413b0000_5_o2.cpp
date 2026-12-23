// src/f4staging/f4blk_1413b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413b52b0
namespace f4m_1413b52b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b52b0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b52b0

// @f4 0x1413b5310
namespace f4m_1413b5310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b5310(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413b5310

// @f4 0x1413b5370
namespace f4m_1413b5370 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;
struct ScriptArguments;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId,
    ScriptObject* target, ScriptArguments* arguments);

extern ScriptValue DAT_145a69250;
extern uint32_t DAT_145a69260;

ScriptObject* FUN_1413b5560(const ScriptValue* receiver, ScriptVm* vm);
void FUN_142bd23c0();
int FUN_142936bcc(void (*cleanup)());
void FUN_1426f0fb0(ScriptValue* destination, const ScriptValue* source);
void FUN_1426f0960(ScriptValue* value);

bool FUN_1413b5370(const ScriptValue* receiver, NativeCallback callback,
    ScriptArguments* arguments, ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = FUN_1413b5560(receiver, vm);
    if (target)
        callback(vm, stackId, target, arguments);
    else
        invoked = false;

    const uint32_t flags = DAT_145a69260;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        DAT_145a69250.type.encoding = 0;
        DAT_145a69250.type.tag = 0;
        DAT_145a69250.payload = 0;
        DAT_145a69260 = flags | 1;
        FUN_142936bcc(FUN_142bd23c0);
    }

    ScriptValue temporary;
    FUN_1426f0fb0(&temporary, &DAT_145a69250);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    FUN_1426f0960(&temporary);
    return invoked;
}
}   // namespace f4m_1413b5370

// @f4 0x1413b5450
namespace f4m_1413b5450 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413b5560(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b5450)(void* vm, uint32_t stackID, void* object, void* first, float second, void* third);

// src: reasoned name (unpacks the object, calls the native function pointer with 3 more arguments, then resets the result to none)
bool CallNativeFunction_1413b5450(void* stack, NativeFunction1413b5450 function, void* first, float second, void* third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_1413b5560(stack, vm);
    if (object)
        function(vm, stackID, object, first, second, third);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413b5450

// @f4 0x1413b5560
namespace f4m_1413b5560 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7e30* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7e30* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* FUN_1413b5560(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x3cu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x3cu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b5560

// @f4 0x1413b5620
namespace f4m_1413b5620 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b5620(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b5620

// @f4 0x1413b5630
namespace f4m_1413b5630 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b5630(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b5630

// @f4 0x1413b5640
namespace f4m_1413b5640 {
class NiObject {
public:
    bool FUN_1413b5640();

    void* vtable;
};

bool NiObject::FUN_1413b5640()
{
    return vtable != 0;
}
}   // namespace f4m_1413b5640

// @f4 0x1413b5650
namespace f4m_1413b5650 {
class BGSReferenceEffect;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413b5370(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSReferenceEffect, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413b5370(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSReferenceEffect, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b5650

// @f4 0x1413b56f0
namespace f4m_1413b56f0 {
class BGSReferenceEffect;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool FUN_1413b5450(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSReferenceEffect*, TESObjectREFR*, float, TESObjectREFR*),
    TESObjectREFR* aArg1, float aArg2, TESObjectREFR* aArg3, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<float>
{
    static float ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kFloat)
            return arVar.value.f;
        return 0.0f;
    }
    static float GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0.0f;
    }
};

// src: PC_PDB_2019 (NativeFunction3)
template <class Self, class R, class A1, class A2, class A3> class NativeFunction3
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3);
};

// src: PC_PDB_2019 0x1413b56f0
template <>
bool NativeFunction3<BGSReferenceEffect, void, TESObjectREFR*, float, TESObjectREFR*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    TESObjectREFR* p1 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    float p2 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    return FUN_1413b5450(arSelf, pStub, p1, p2, p3, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413b56f0

// @f4 0x1413b5830
namespace f4m_1413b5830 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b5830_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b5830_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b5830(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x3c, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b5830

// @f4 0x1413b5900
namespace f4m_1413b5900 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_1413b5900: notify the optional object, then report success.
int FUN_1413b5900(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1413b5900

// @f4 0x1413b5930
namespace f4m_1413b5930 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1413b5930(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413b5930

// @f4 0x1413b5960
namespace f4m_1413b5960 {
extern const char DAT_142d9b4b0[];  // error text: the scene's quest is not running

class TESForm {
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class TESQuest : public TESForm {
public:
    enum { QUEST_RUNNING = 0x01, QUEST_STOPPING = 0x80 };

    bool IsRunning() const { return (usFlags & QUEST_RUNNING) != 0; }
    bool IsStopping() const { return (usFlags & QUEST_STOPPING) != 0; }

    char pad08[0xf4 - 0x08];
    unsigned short usFlags;     // F4
    char padf6[0x2d0 - 0xf6];
    void* pStartingEvent;       // 2D0
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSScene : public TESForm {
public:
    void ForceSceneStart();

    char pad08[0xa8 - 0x08];
    TESQuest* pParentQuest;     // A8
};

namespace BSScript {
    class IVirtualMachine;

    class ErrorLogger {
    public:
        enum Severity { kInfo, kWarning, kError, kFatal };
    };
}

namespace GameScript {
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace {
        // src: PC_PDB_2019 0x1413b5960
        void mem_Scene_ForceStart(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSScene* apSelf)
        {
            TESQuest* pQuest = apSelf->pParentQuest;
            if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->pStartingEvent)
                apSelf->ForceSceneStart();
            else
                LogFormError(apSelf, DAT_142d9b4b0, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }

}
}   // namespace f4m_1413b5960

// @f4 0x1413b59d0
namespace f4m_1413b59d0 {
extern "C" void FUN_14058da70(void* object, bool flag);
extern "C" void FUN_141359110(void* object, const char* message, void* argument,
                              uint32_t value, uint32_t kind);
extern "C" char DAT_142d9b4f8[];

// The state object the third argument may carry at +0xa8.
// src: reasoned name
struct SubState {
    char pad0[0xf4];
    // The flag byte is also observed from other threads, so the shared view is
    // volatile while the owning thread reads it plainly.
    union {
        uint8_t flags;            // +0xf4
        volatile uint8_t shared;  // +0xf4
    };
    char padf5[0x2d0 - 0xf5];
    void* blocker;  // +0x2d0
};

// The object the caller passes third.
// src: reasoned name
struct Owner {
    char pad0[0xa8];
    SubState* state;  // +0xa8
};

// Reports the action, or forwards it when the state says it may be combined.
// src: reasoned name
void ReportAction(void* argument, uint32_t value, Owner* owner)
{
    SubState* state = owner->state;
    if (state == NULL)
        goto report;
    if ((state->flags & 1) == 0)
        goto report;
    {
        uint8_t flags = state->shared >> 7;
        if ((flags & 1) != 0)
            goto report;
    }
    if (state->blocker != NULL)
        goto report;
    FUN_14058da70(owner, true);
    return;
report:
    FUN_141359110(owner, DAT_142d9b4f8, argument, value, 2);
}
}   // namespace f4m_1413b59d0

// @f4 0x1413b5a40
namespace f4m_1413b5a40 {
struct Arg2;

struct Arg2
{
	char pad00[0x28];
	unsigned int u28;
};

unsigned __int64 FUN_14058f050(Arg2*);

void FUN_1413b5a40(void*, void*, Arg2* apArg2)
{
	unsigned __int64 r0 = FUN_14058f050(apArg2);
	unsigned __int64 v0 = r0;
	apArg2->u28 = apArg2->u28 | 0x100000;
}
}   // namespace f4m_1413b5a40

// @f4 0x1413b5a70
namespace f4m_1413b5a70 {
// src: STRING "Scene" (the script object type name it passes); reasoned name. It forwards the type id 0x7E and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b5a70(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x7E, "Scene");
}
}   // namespace f4m_1413b5a70

// @f4 0x1413b5a90
namespace f4m_1413b5a90 {
struct ScriptTypeInfo { virtual ~ScriptTypeInfo(); long references; };

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() {}
    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual bool GetType(unsigned formType, ScriptTypeInfo** result);
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142d9b548[];
void FUN_1413b5960();
extern const void* const DAT_142d9b618[];
const ScriptType* FUN_1426fcb40(ScriptType* result, ScriptTypeInfo* const* info, bool array);
void DAT_1413b5fd0();
extern const void* const DAT_142d9b6d8[];
void DAT_1413b5fe0();
extern const void* const DAT_142d9b7b8[];
void DAT_1413b6000();
extern const void* const DAT_142d9b888[];
void DAT_1413b6010();
void FUN_1413b59d0();
void FUN_1413b5a40();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}



inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

inline ScriptType QuestType(VirtualMachine* registry) {
    ScriptTypeInfo* info = 0;
    ScriptType resolved;
    ScriptType fallback;
    const ScriptType* type;
    if (registry->GetType(0x50, &info))
        type = FUN_1426fcb40(&resolved, &info, false);
    else {
        fallback.encoding = 0;
        fallback.primitive.kind = ScriptType::kObject;
        type = &fallback;
    }
    ScriptType selected;
    selected = *type;
    ScriptTypeInfo* retained = info;
    if (retained && !_InterlockedDecrement(&retained->references))
        delete retained;
    return selected;
}

void FUN_1413b5a90(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("ForceStart", "Scene", false, FUN_1413b5960, DAT_142d9b548, ScriptType::kNone));
    {
        NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        NativeFunction* registration;
        if (function) {
            FUN_14270da50(function, "GetOwningQuest", "Scene", false, 0);
            function->dispatch = DAT_142d9b618;
            function->callback = DAT_1413b5fd0;
            AllocationContext context;
            context.Enter(0x12);
            function->returnType = QuestType(machine);
            context.Leave();
            registration = function;
        } else {
            registration = 0;
        }
        machine->BindNativeMethod(registration);
    }
    machine->BindNativeMethod(NewFunction1("IsActionComplete", "Scene", false, DAT_1413b5fe0, DAT_142d9b6d8, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsPlaying", "Scene", false, DAT_1413b6000, DAT_142d9b7b8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("Pause", "Scene", false, DAT_1413b6010, DAT_142d9b888, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Start", "Scene", false, FUN_1413b59d0, DAT_142d9b548, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("Stop", "Scene", false, FUN_1413b5a40, DAT_142d9b548, ScriptType::kNone));

    context.Leave();
}
}   // namespace f4m_1413b5a90

// @f4 0x1413b5fd0
namespace f4m_1413b5fd0 {
struct Record_1413b5fd0
{
    unsigned char unknown[0xa8];
    unsigned __int64 value;
};

unsigned __int64 FUN_1413b5fd0(void*, void*, const Record_1413b5fd0* self)
{
    return self->value;
}
}   // namespace f4m_1413b5fd0

// @f4 0x1413b5fe0
namespace f4m_1413b5fe0 {
void FUN_14058e4c0(void*, unsigned);

void FUN_1413b5fe0(void*, void*, void* object, unsigned value)
{
    FUN_14058e4c0(object, value);
}
}   // namespace f4m_1413b5fe0
