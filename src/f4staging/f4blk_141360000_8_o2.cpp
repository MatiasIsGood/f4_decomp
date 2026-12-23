// src/f4staging/f4blk_141360000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSScrapArray.h"

// @f4 0x141368d40
namespace f4m_141368d40 {
struct Object3
{
    uint8_t pad0[0x8];
    struct Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0xf];
    unsigned char m30;
    uint8_t pad31[0xf];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
};

extern __declspec(thread) int DAT_146a8c9c0;

struct TlsGuard
{
    int saved;
    TlsGuard(int val)
    {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = val;
    }
    ~TlsGuard()
    {
        DAT_146a8c9c0 = saved;
    }
};

extern int DAT_145a69260;
extern void* DAT_145a69250;
extern void* DAT_145a69258;
extern unsigned char DAT_142bd23c0[];
bool FUN_140551440(void*, uint32_t) throw();
void* FUN_14136bf10(void*, void*, void*, void*) throw();
void FUN_1426f0fb0(void*, void*) throw();
int atexit(void (__cdecl*)(void)) throw();

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char m4;
    uint8_t pad5[0xb];
    void* m10;
    void* m18;
    unsigned int m20;

    bool FUN_141368d40(Object3* arArgs);
};

bool Object2::FUN_141368d40(Object3* arArgs)
{
    TlsGuard guard(0x12);
    FUN_140551440(arArgs, m20);
    FUN_14136bf10(this, m10, m18, arArgs->m8);
    if (m20 > 1)
    {
        FUN_14136bf10(&m4, m10, m18, (uint8_t*)arArgs->m8 + 0x10);
    }
    if (m20 > 2)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)DAT_142bd23c0);
        }
        FUN_1426f0fb0(&p->m20, &DAT_145a69250);
    }
    if (m20 > 3)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)DAT_142bd23c0);
        }
        FUN_1426f0fb0(&p->m30, &DAT_145a69250);
    }
    if (m20 > 4)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)DAT_142bd23c0);
        }
        FUN_1426f0fb0(&p->m40, &DAT_145a69250);
    }
    if (m20 > 5)
    {
        int g = DAT_145a69260;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            DAT_145a69250 = 0;
            *(int*)&DAT_145a69250 = 0;
            DAT_145a69258 = 0;
            DAT_145a69260 = g | 1;
            atexit((void (__cdecl*)(void))(void*)DAT_142bd23c0);
        }
        FUN_1426f0fb0(&p->m50, &DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_141368d40

// @f4 0x141368f20
namespace f4m_141368f20 {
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
BSScript::Variable FUN_14135c860(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    BGSKeyword* QKeyword(uint32_t index) const throw();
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
        BSScript::Variable var = FUN_14135c860(
            reinterpret_cast<TESForm*>(event.QKeyword(index)), vm);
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

// src: PC_PDB_2019 0x141368f20
bool FUN_141368f20(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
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
}   // namespace f4m_141368f20
