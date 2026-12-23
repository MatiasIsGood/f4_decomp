// src/f4staging/f4blk_1413b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1413b8570
namespace f4m_1413b8570 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct ScopedMemoryContext_1413b8570
{
    explicit ScopedMemoryContext_1413b8570(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413b8570() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BGSTerminal;
extern const char DAT_142d9bd10[];
extern const char DAT_142c745d8[];

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) throw() : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;
        TypeInfo type;
    };

    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount) throw();
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void (*function)(void*)) throw()
            : NativeFunctionBase_FUN_14270da50(name, className, false, 0), callback(function)
        {
            ScopedMemoryContext_1413b8570 context(0x12);
            returnType = TypeInfo(0);
        }
        virtual ~NativeFunction0();

        void (*callback)(void*);     // 0x50
    };
}

class IVirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void RegisterFunction(BSScript::NativeFunctionBase_FUN_14270da50* fn);
};

void FUN_1413b8530(void* self);

void FUN_1413b8570(IVirtualMachine** vm)
{
    ScopedMemoryContext_1413b8570 scope(0x17);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x58, 0, false);
    BSScript::NativeFunction0<BGSTerminal, void>* fn;
    if (memory)
        fn = new (memory) BSScript::NativeFunction0<BGSTerminal, void>(DAT_142d9bd10, DAT_142c745d8, FUN_1413b8530);
    else
        fn = 0;
    (*vm)->RegisterFunction(fn);
}
}   // namespace f4m_1413b8570
