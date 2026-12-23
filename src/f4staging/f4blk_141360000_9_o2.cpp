// src/f4staging/f4blk_141360000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSScrapArray.h"

// @f4 0x1413690b0
namespace f4m_1413690b0 {
// src: PC_PDB_2019 0x1413690b0

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope_1413690b0
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct StoryEvent_1413690b0;
struct Form_1413690b0;

struct Variable_1413690b0
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_1413690b0
{
    void* unk00;                      
    Variable_1413690b0* data;         
};

struct Invocation_1413690b0
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_1413690b0* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_1413690b0
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_1413690b0 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char DAT_142bd23c0;

bool FUN_140551440(VariableArray_1413690b0* array, uint32_t count);
void FUN_14136bf10(uint32_t* slot, StoryEvent_1413690b0* event, void* context, Variable_1413690b0* variable);
Form_1413690b0* FUN_1407ec6f0(StoryEvent_1413690b0* event, uint32_t index);
void FUN_14135c860(Variable_1413690b0* output, Form_1413690b0* form, void* context);
void FUN_1426f0960(Variable_1413690b0* variable);
void FUN_14136bfc0(uint32_t* slot, StoryEvent_1413690b0* event, void* context, Variable_1413690b0* variable);
void FUN_142936bcc(char* data);
void FUN_1426f0fb0(Variable_1413690b0* destination, const NoneGlobal_1413690b0* source);

static inline void EnsureNoneVariable_1413690b0(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

bool FUN_1413690b0(Invocation_1413690b0* invocation, VariableArray_1413690b0* arguments)
{
    AllocationContextScope_1413690b0 scope;
    scope.Enter(0x12);

    FUN_140551440(arguments, invocation->argCount);

    FUN_14136bf10(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        FUN_14136bf10(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_1413690b0* event = invocation->event;
        Variable_1413690b0* data = arguments->data;
        void* context = invocation->context;

        Form_1413690b0* form = FUN_1407ec6f0(event, index);
        Variable_1413690b0 temp;
        FUN_14135c860(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 3)
        FUN_14136bfc0(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_1413690b0* data = arguments->data;
        EnsureNoneVariable_1413690b0(flags);
        FUN_1426f0fb0(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_1413690b0* data = arguments->data;
        EnsureNoneVariable_1413690b0(flags);
        FUN_1426f0fb0(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_1413690b0

// @f4 0x141369270
namespace f4m_141369270 {
// src: PC_PDB_2019 0x141369270

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope_141369270
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct StoryEvent_141369270;
struct Form_141369270;

struct Variable_141369270
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369270
{
    void* unk00;                      
    Variable_141369270* data;         
};

struct Invocation_141369270
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369270* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369270
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369270 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char DAT_142bd23c0;

bool FUN_140551440(VariableArray_141369270* array, uint32_t count);
void FUN_14136bf10(uint32_t* slot, StoryEvent_141369270* event, void* context, Variable_141369270* variable);
Form_141369270* FUN_1407ec700(StoryEvent_141369270* event, uint32_t index);
void FUN_14135ca90(Variable_141369270* output, Form_141369270* form, void* context);
void FUN_1426f0960(Variable_141369270* variable);
void FUN_14136bcc0(uint32_t* slot, StoryEvent_141369270* event, void* context, Variable_141369270* variable);
void FUN_142936bcc(char* data);
void FUN_1426f0fb0(Variable_141369270* destination, const NoneGlobal_141369270* source);

static inline void EnsureNoneVariable_141369270(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

bool FUN_141369270(Invocation_141369270* invocation, VariableArray_141369270* arguments)
{
    AllocationContextScope_141369270 scope;
    scope.Enter(0x12);

    FUN_140551440(arguments, invocation->argCount);

    FUN_14136bf10(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        FUN_14136bf10(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369270* event = invocation->event;
        Variable_141369270* data = arguments->data;
        void* context = invocation->context;

        Form_141369270* form = FUN_1407ec700(event, index);
        Variable_141369270 temp;
        FUN_14135ca90(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 3)
        FUN_14136bcc0(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369270* data = arguments->data;
        EnsureNoneVariable_141369270(flags);
        FUN_1426f0fb0(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369270* data = arguments->data;
        EnsureNoneVariable_141369270(flags);
        FUN_1426f0fb0(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369270

// @f4 0x141369620
namespace f4m_141369620 {
// src: PC_PDB_2019 0x141369620

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope_141369620
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct StoryEvent_141369620;
struct Form_141369620;

struct Variable_141369620
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369620
{
    void* unk00;                      
    Variable_141369620* data;         
};

struct Invocation_141369620
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369620* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369620
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369620 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char DAT_142bd23c0;

bool FUN_140551440(VariableArray_141369620* array, uint32_t count);
void FUN_14136bf10(uint32_t* slot, StoryEvent_141369620* event, void* context, Variable_141369620* variable);
void* FUN_1407ec700(void* event, uint32_t index);
void FUN_14135ca90(void* output, void* form, void* context);
void FUN_1426f0960(Variable_141369620* variable);
void* FUN_1407ec6f0(void* event, uint32_t index);
void FUN_14135c860(void* output, void* form, void* context);
void FUN_14136bcc0(uint32_t* slot, StoryEvent_141369620* event, void* context, Variable_141369620* variable);
void FUN_142936bcc(char* data);
void FUN_1426f0fb0(Variable_141369620* destination, const NoneGlobal_141369620* source);

static inline void EnsureNoneVariable_141369620(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

bool FUN_141369620(Invocation_141369620* invocation, VariableArray_141369620* arguments)
{
    AllocationContextScope_141369620 scope;
    scope.Enter(0x12);

    FUN_140551440(arguments, invocation->argCount);

    FUN_14136bf10(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        FUN_14136bf10(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable_141369620 temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369620* event = invocation->event;
        Variable_141369620* data = arguments->data;
        void* context = invocation->context;

        void* form = FUN_1407ec700(event, index);
        FUN_14135ca90(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent_141369620* event = invocation->event;
        Variable_141369620* data = arguments->data;
        void* context = invocation->context;

        void* form = FUN_1407ec6f0(event, index);
        FUN_14135c860(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369620* data = arguments->data;
        EnsureNoneVariable_141369620(flags);
        FUN_1426f0fb0(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369620* data = arguments->data;
        EnsureNoneVariable_141369620(flags);
        FUN_1426f0fb0(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369620

// @f4 0x141369810
namespace f4m_141369810 {
// src: PC_PDB_2019 0x141369810

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope_141369810
{
    int32_t previous;                 

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct StoryEvent_141369810;
struct Form_141369810;

struct Variable_141369810
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369810
{
    void* unk00;                      
    Variable_141369810* data;         
};

struct Invocation_141369810
{
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t eventIndex;              
    uint32_t unk0c;                   
    uint32_t unk10;                   
    uint32_t unk14;                   
    StoryEvent_141369810* event;      
    void* context;                    
    uint32_t argCount;                
};

struct NoneGlobal_141369810
{
    union {
        uint64_t unk00;               
        uint32_t unk00Low;            
    };
    uint64_t unk08;                   
};

extern NoneGlobal_141369810 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char DAT_142bd23c0;

bool FUN_140551440(VariableArray_141369810* array, uint32_t count);
void FUN_14136bf10(uint32_t* slot, StoryEvent_141369810* event, void* context, Variable_141369810* variable);
void* FUN_1407ec700(void* event, uint32_t index);
void FUN_14135ca90(void* output, void* form, void* context);
void FUN_1426f0960(Variable_141369810* variable);
void* FUN_1407ec6f0(void* event, uint32_t index);
void FUN_14135c860(void* output, void* form, void* context);
void FUN_14136bfc0(uint32_t* slot, void* event, void* context, void* variable);
void FUN_14136bcc0(uint32_t* slot, StoryEvent_141369810* event, void* context, Variable_141369810* variable);
void FUN_142936bcc(char* data);
void FUN_1426f0fb0(Variable_141369810* destination, const NoneGlobal_141369810* source);

static inline void EnsureNoneVariable_141369810(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

bool FUN_141369810(Invocation_141369810* invocation, VariableArray_141369810* arguments)
{
    AllocationContextScope_141369810 scope;
    scope.Enter(0x12);

    FUN_140551440(arguments, invocation->argCount);

    FUN_14136bf10(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        FUN_14136bf10(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable_141369810 temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent_141369810* event = invocation->event;
        Variable_141369810* data = arguments->data;
        void* context = invocation->context;

        void* form = FUN_1407ec700(event, index);
        FUN_14135ca90(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent_141369810* event = invocation->event;
        Variable_141369810* data = arguments->data;
        void* context = invocation->context;

        void* form = FUN_1407ec6f0(event, index);
        FUN_14135c860(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 4)
        FUN_14136bfc0(&invocation->unk10, invocation->event, invocation->context, arguments->data + 4);

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369810* data = arguments->data;
        EnsureNoneVariable_141369810(flags);
        FUN_1426f0fb0(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369810

// @f4 0x1413699d0
namespace f4m_1413699d0 {
class TESForm;
class BGSKeyword;
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable FUN_14135ca90(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    TESForm* QForm(uint32_t index) const throw();
};

template <class T, class Allocator> class BSTArray;

template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
void DAT_142bd23c0();

extern __declspec(thread) uint32_t DAT_146a8c9c0;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = FUN_14135ca90(
            event.QForm(index), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(DAT_145a69260 & 1)) {
            DAT_145a69260 |= 1;
            new (&DAT_145a69250) BSScript::Variable();
            atexit(DAT_142bd23c0);
        }
        out.Assign(DAT_145a69250);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x1413699d0
bool FUN_1413699d0(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace f4m_1413699d0

// @f4 0x141369b60
namespace f4m_141369b60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope_141369b60
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

class TESForm;
class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int index) const;
};

struct Variable_141369b60
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray_141369b60
{
    void* unk00;
    Variable_141369b60* data;
};

struct Invocation_141369b60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    BGSStoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal_141369b60
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal_141369b60 DAT_145a69250;
extern uint32_t DAT_145a69260;
extern char DAT_142bd23c0;

bool FUN_140551440(VariableArray_141369b60* array, uint32_t count);
void FUN_14136bf10(uint32_t* slot, BGSStoryEvent* event, void* context, Variable_141369b60* variable);
void FUN_14135ca90(Variable_141369b60* output, TESForm* form, void* context);
void FUN_1426f0960(Variable_141369b60* variable);
void FUN_14136bfc0(uint32_t* slot, BGSStoryEvent* event, void* context, Variable_141369b60* variable);
void FUN_142936bcc(char* data);
void FUN_1426f0fb0(Variable_141369b60* destination, const NoneGlobal_141369b60* source);

static inline void EnsureNoneVariable_141369b60(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

// Serializes the story-event arguments into the script VM argument array.
bool FUN_141369b60(Invocation_141369b60* invocation, VariableArray_141369b60* arguments)
{
    AllocationContextScope_141369b60 scope;
    scope.Enter(0x12);

    FUN_140551440(arguments, invocation->argCount);

    FUN_14136bf10(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        FUN_14136bf10(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        BGSStoryEvent* event = invocation->event;
        Variable_141369b60* data = arguments->data;
        void* context = invocation->context;

        TESForm* form = event->QForm(index);
        Variable_141369b60 temp;
        FUN_14135ca90(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct TypeWord { uint64_t value; };
        TypeWord fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.value;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        FUN_1426f0960(&temp);
    }

    if (invocation->argCount > 3)
        FUN_14136bfc0(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369b60* data = arguments->data;
        EnsureNoneVariable_141369b60(flags);
        FUN_1426f0fb0(&data[4], &DAT_145a69250);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = DAT_145a69260;
        Variable_141369b60* data = arguments->data;
        EnsureNoneVariable_141369b60(flags);
        FUN_1426f0fb0(&data[5], &DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_141369b60

// @f4 0x141369ea0
namespace f4m_141369ea0 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int DAT_146a8c9c0;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~StoryEventMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    int previous;
};

extern int DAT_145a69260;
extern BSScript::Variable DAT_145a69250;
void FUN_142bd23c0();
int atexit(void (__cdecl*)(void)) throw();
void* FUN_14136bf10(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* FUN_14136bcc0(const bool*, void*, void*, BSScript::Variable*) throw();

struct RefBoolStoryEventArguments
{
    uint32_t reference;
    bool boolean;
    uint8_t unusedConverters[11];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141369ea0 (ref/bool specialization of StoryEventArguments::operator())
bool RefBoolStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    FUN_14136bf10(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        FUN_14136bcc0(&boolean, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[2].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 3)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[3].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 4)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[4].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 5)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[5].SetFrom(DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141369ea0
