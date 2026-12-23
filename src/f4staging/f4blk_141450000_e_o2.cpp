// src/f4staging/f4blk_141450000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <utility>

// @f4 0x14145ea50
namespace f4m_14145ea50 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

class Actor : public TESForm
{
};

namespace BSScript
{
    struct TypeInfo
    {
        uint64_t raw;
    };

    union VariableValue
    {
        uint64_t raw;
        void* ptr;
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }
        void InitNone()
        {
            varType.raw = 0;
            value.raw = 0;
            *reinterpret_cast<uint32_t*>(&varType) = 0;
        }
        void CopyFrom(const Variable& other) { Assign(other); }
        void Swap(Variable& other)
        {
            TypeInfo tmpType = varType;
            varType = other.varType;
            other.varType = tmpType;

            uint64_t tmpVal = value.raw;
            value.raw = other.value.raw;
            other.value.raw = tmpVal;
        }

        TypeInfo varType;
        VariableValue value;

    private:
        void Cleanup();
        void Assign(const Variable& other);
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct EventHandlerInfo
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    void* vmHandle;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

BSScript::Variable FUN_141460840(Actor* actor, void* vmHandle);
extern "C" int atexit(void (*fn)(void));
extern "C" void DAT_142bd23c0(void);
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;

struct EventCallback
{
    TESForm** formRef;
    EventHandlerInfo* handlerInfo;

    bool FUN_14145ea50(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x14145ea50
bool EventCallback::FUN_14145ea50(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    arArgs.SetSize(1);

    TESForm* form = *formRef;
    Actor* actor = 0;
    if (form != 0)
    {
        actor = (form->cFormType == 0x41) ? static_cast<Actor*>(form) : 0;
    }
    if (actor != 0)
    {
        BSScript::Variable createdVar = FUN_141460840(static_cast<Actor*>(form), handlerInfo->vmHandle);
        createdVar.Swap(arArgs[0]);
    }
    else
    {
        if ((DAT_145a69260 & 1) == 0)
        {
            DAT_145a69250.InitNone();
            DAT_145a69260 |= 1;
            atexit(&DAT_142bd23c0);
        }
        arArgs[0].CopyFrom(DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_14145ea50

// @f4 0x14145ec90
namespace f4m_14145ec90 {
struct TypeInfo
{
    uint64_t v;
};

struct Variable
{
    TypeInfo m0;
    void* m8;

    ~Variable()
    {
        void FUN_1426f0960(Variable*) throw();
        FUN_1426f0960(this);
    }
};

struct Object3
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x218];
    void* m218;
};

struct Object4
{
    uint8_t pad0[0x8];
    Variable* m8;
};

extern "C" __declspec(thread) int DAT_146a8c9c0;
bool FUN_140551440(void*, uint32_t) throw();
Variable* FUN_141460a70(Variable*, void*, void*) throw();
void FUN_1426f0960(Variable*) throw();

struct Guard
{
    int oldValue;

    Guard(int val)
    {
        oldValue = DAT_146a8c9c0;
        DAT_146a8c9c0 = val;
    }

    ~Guard()
    {
        DAT_146a8c9c0 = oldValue;
    }
};

struct Object
{
    Object3* m0;
    Object2* m8;

    bool FUN_14145ec90(Object4* apArg2);
};

bool Object::FUN_14145ec90(Object4* apArg2)
{
    Guard guard(0x12);
    FUN_140551440(apArg2, 1);
    Variable tmp;
    FUN_141460a70(&tmp, m0->m0, m8->m218);
    Variable* value2 = apArg2->m8;
    std::swap(tmp.m0, value2->m0);
    std::swap(tmp.m8, value2->m8);
    return true;
}
}   // namespace f4m_14145ec90

// @f4 0x14145ed70
namespace f4m_14145ed70 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_141460a70(void* var, const void* a1, const void* a2);
void __fastcall FUN_141460ca0(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145ed70 {
    uint32_t saved;
    MemCtx_14145ed70(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_14145ed70() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_14145ed70 {
    uint64_t raw;
    TypeInfo_14145ed70() {}
    TypeInfo_14145ed70(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145ed70 {
    TypeInfo_14145ed70 type;
    uint64_t value;
    Variable_14145ed70() {}
    Variable_14145ed70(TypeInfo_14145ed70 ty) : type(ty), value(0) {}
    ~Variable_14145ed70() { FUN_1426f0960(this); }
    void Swap(Variable_14145ed70& other) {
        TypeInfo_14145ed70 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145ed70 {
    uint64_t pad;
    Variable_14145ed70* data;
};

struct Inner0_14145ed70 {
    const void* f0;
    const void* f8;
};
struct Inner1_14145ed70 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145ed70 {
    const Inner0_14145ed70* p0;
    const Inner1_14145ed70* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145ed70
bool PackStruct_14145ed70(const Src_14145ed70& src, VarArray_14145ed70& outArr) {
    MemCtx_14145ed70 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_14145ed70 tmp;
        FUN_141460a70(&tmp, src.p0->f0, src.p1->vm);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145ed70 tmp;
        FUN_141460ca0(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145ed70
