// src/f4staging/f4blk_141450000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <new>
#include <utility>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14145f030
namespace f4m_14145f030 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

// BSScript::Internal::CreateVarFromValue<Actor>
BSScript::Variable FUN_141460840(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// stand-in for the event the handler forwards (two references)
struct ActorPairEvent_14145f030
{
    TESObjectREFR* pRef00;   // 00
    TESObjectREFR* pRef08;   // 08
};

// stand-in for the owner whose virtual machine the lambda uses
struct EventHandlerOwner_14145f030
{
    uint8_t pad000[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// the lambda's closure: captures the event and the owner by reference
struct EventArgsLambda_14145f030
{
    bool FUN_14145f030(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const ActorPairEvent_14145f030& rEvent;
    EventHandlerOwner_14145f030& rOwner;
};

// src: PC_PDB_2019 0x14145f030 (lambda in BGSGameScriptBasicEventHandler.cpp)
bool EventArgsLambda_14145f030::FUN_14145f030(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);

    TESObjectREFR* pRef0 = rEvent.pRef08;
    if (pRef0 && AsActor(pRef0))
    {
        BSScript::Variable kVar = FUN_141460840(static_cast<Actor*>(pRef0), *rOwner.pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(DAT_142bd23c0);
        }
        arArgs[0] = DAT_145a69250;
    }

    TESObjectREFR* pRef1 = rEvent.pRef00;
    if (pRef1 && AsActor(pRef1))
    {
        BSScript::Variable kVar = FUN_141460840(static_cast<Actor*>(pRef1), *rOwner.pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(DAT_142bd23c0);
        }
        arArgs[1] = DAT_145a69250;
    }
    return true;
}
}   // namespace f4m_14145f030

// @f4 0x14145f220
namespace f4m_14145f220 {
struct _14145f220_VM;
struct Variable;

struct TypeInfo_14145f220
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _14145f220_Variable_14145f220
{
    void Swap(_14145f220_Variable_14145f220& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo_14145f220 type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots_14145f220
{
    _14145f220_Variable_14145f220 first;    // 0x00
    _14145f220_Variable_14145f220 second;   // 0x10
};

struct ResultBuffer_14145f220
{
    uint64_t unk00;
    ResultSlots_14145f220* slots;   // 0x08
};

struct VMOwner_14145f220
{
    uint8_t pad00[0x218];
    _14145f220_VM* vm;              // 0x218
};

struct Sources_14145f220
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor_14145f220
{
    Sources_14145f220* sources;     // 0x00
    VMOwner_14145f220* owner;       // 0x08
};

extern __declspec(thread) int32_t DAT_146a8c9c0;  // this thread's allocation context

void FUN_140551440(ResultBuffer_14145f220* results, int32_t count);
void FUN_1426f0960(Variable* variable);
_14145f220_Variable_14145f220* FUN_141460ed0(_14145f220_Variable_14145f220* out, void* object, _14145f220_VM* vm);

struct ContextScope_14145f220
{
    ContextScope_14145f220(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~ContextScope_14145f220() { DAT_146a8c9c0 = previous; }

    int32_t previous;
};

bool FUN_14145f220(Functor_14145f220* functor, ResultBuffer_14145f220* results)
{
    ContextScope_14145f220 scope(0x12);
    FUN_140551440(results, 2);

    _14145f220_Variable_14145f220 bound;
    FUN_141460ed0(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    FUN_1426f0960(reinterpret_cast<Variable*>(&bound));

    FUN_141460ed0(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    FUN_1426f0960(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace f4m_14145f220

// @f4 0x14145f340
namespace f4m_14145f340 {
struct FuncBase_14145f340 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145f340 {
    ~SmallBufGuard_14145f340() {}
};

struct ScrapFunc_14145f340 {
    void* storage[3];
    FuncBase_14145f340* impl;

    ScrapFunc_14145f340() : impl(0) {}
    ScrapFunc_14145f340(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145f340() : SmallBufGuard_14145f340());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145f340*>(storage);
    }
    ~ScrapFunc_14145f340() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145f340*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern void* DAT_145adf328;
    extern void FUN_141374fb0(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t DAT_1426fcec0;
}

struct HandlePolicy_14145f340 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145f340 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145f340 {
    CallbackObj_14145f340* ptr;
    SmartPtr_14145f340() : ptr(0) {}
    ~SmartPtr_14145f340() {
        CallbackObj_14145f340* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145f340 {
    uint8_t pad00[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x06];
    uint8_t formType;
};

struct Inner_14145f340 {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad200[0x08];
    HandlePolicy_14145f340* handlePolicy;
};

struct Visitor_14145f340 {
    Inner_14145f340* owner;

    uint32_t Visit(Form_14145f340* form);
};

// Dispatches a Papyrus event for non-deleted forms visited during iteration.
// src: PC_PDB_2019 0x14145f340
uint32_t Visitor_14145f340::Visit(Form_14145f340* form) {
    if (form && !((uint8_t)(form->formFlags >> 5) & 1)) {
        uint64_t handle = owner->handlePolicy->GetHandleForObject(form->formType, form);
        ScrapFunc_14145f340 filterFunc;
        ScrapFunc_14145f340 argFunc(&DAT_142ca2408, &DAT_1426fcec0);
        SmartPtr_14145f340 callback;
        FUN_141374fb0(owner->vm, handle, &DAT_145adf328, &argFunc, &filterFunc, &callback);
    }
    return 1;
}
}   // namespace f4m_14145f340

// @f4 0x14145fec0
#pragma push_macro("EVENT_STATE_SLOTS")
namespace f4m_14145fec0 {
namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (class), reasoned name (raw type field)
class TypeInfo
{
    uint64_t rawType;
};

// src: PC_PDB_2019 (class and Cleanup), reasoned names (fields)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& other)
    {
        std::swap(other.type, type);
        std::swap(other.data, data);
        return *this;
    }

private:
    void Cleanup();

    TypeInfo type;
    uint64_t data;
};
}

// src: PC_PDB_2019 (class and SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: RTTI
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: RTTI (form factory types and their numeric IDs)
enum FormType : uint8_t
{
    kEnchantment = 24,
    kSpell = 25,
    kIngredient = 33,
    kAlchemyItem = 48
};

// src: modding community (form layout), PC_PDB_2019 (lookup)
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    FormType formType;
};

class TESObjectREFR;

// src: RTTI (event type), reasoned names (fields)
struct TESSpellCastEvent
{
    TESObjectREFR* caster;
    uint32_t spellFormID;
};

// src: RTTI (class), reasoned name (script virtual machine field)
class GameVM
{
#define EVENT_STATE_SLOTS uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
    EVENT_STATE_SLOTS;
#undef EVENT_STATE_SLOTS
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    BSScript::IVirtualMachine* virtualMachine;
};

BSScript::Variable FUN_141460a70(TESForm* form, BSScript::IVirtualMachine& vm);

// src: PC_PDB_2019 (class), reasoned name (saved context field)
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: RTTI (closure class), reasoned names (captures)
class lambda_ebb4163806b7c3891829b7867c6fae15
{
public:
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

private:
    const TESSpellCastEvent& event;
    GameVM* gameVM;
};

// src: PC_PDB_2019 0x14145fec0
bool lambda_ebb4163806b7c3891829b7867c6fae15::operator()(
    BSScrapArray<BSScript::Variable>& arArgs) const
{
    AutoMemContext context(18);

    TESForm* spell = nullptr;
    if (event.spellFormID != 0)
    {
        spell = TESForm::GetFormByNumericID(event.spellFormID);
        switch (spell->formType)
        {
        case kEnchantment:
        case kSpell:
        case kIngredient:
        case kAlchemyItem:
            break;
        default:
            spell = nullptr;
            break;
        }
    }

    arArgs.SetSize(1);
    BSScript::Variable argument = FUN_141460a70(spell, *gameVM->virtualMachine);
    arArgs[0] = std::move(argument);

    return true;
}
}   // namespace f4m_14145fec0
#pragma pop_macro("EVENT_STATE_SLOTS")
