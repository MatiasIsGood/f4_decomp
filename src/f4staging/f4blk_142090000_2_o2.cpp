// src/f4staging/f4blk_142090000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142092ba0
namespace f4m_142092ba0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc { namespace Code { enum OpCode { OP_pushundefined = 0x21 }; } }

class Value {
public:
    union VU {
        bool VBool;
        double Number;
    };
    unsigned long Flags;
    unsigned __int64 Bonus;
    VU value;
};

union DoubleBits { double d; unsigned __int64 u; };

namespace TR { class State; }

class Tracer {
private:
    void PushNewOpCode(Abc::Code::OpCode op);
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg);
    void EmitPopPrevResult(TR::State& st);
    bool EmitGetAbsObject(TR::State& st, const Value& value, bool objOnStack);
    bool EmitGetSlot(TR::State& st, const Value& value, unsigned __int64 index, bool objOnStack);
};

// src: PC_PDB_2019 0x142092ba0
bool Tracer::EmitGetSlot(TR::State& st, const Value& value, unsigned __int64 index, bool objOnStack)
{
    Abc::Code::OpCode op;

    int kind = value.Flags & 0x1f;
    switch (kind) {
    case 8:
    case 9:
        PushNewOpCode((Abc::Code::OpCode)0xb6, (unsigned int)(index + 1));
        return true;
    default:
        break;
    }
    switch (kind) {
    case 0:
        if (objOnStack)
            EmitPopPrevResult(st);
        op = Abc::Code::OP_pushundefined;
        break;
    case 1:
        if (objOnStack)
            EmitPopPrevResult(st);
        op = (Abc::Code::OpCode)(value.value.VBool ? 0x26 : 0x27);
        break;
    case 4: {
        DoubleBits bits;
        bits.d = value.value.Number;
        bool isNaN = (bits.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL
                  && (bits.u & 0xfffffffffffffULL) != 0;
        if (!isNaN)
            return false;
        if (objOnStack)
            EmitPopPrevResult(st);
        op = (Abc::Code::OpCode)0x28;
        break;
    }
    case 12:
        return EmitGetAbsObject(st, value, objOnStack);
    case 13:
        return EmitGetAbsObject(st, value, objOnStack);
    default:
        return false;
    }
    PushNewOpCode(op);
    return true;
}

}}}
}   // namespace f4m_142092ba0

// @f4 0x142092cc0
namespace f4m_142092cc0 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace TR { class State; }

// src: PDB 1.10.155 (Scaleform array data)
struct OpcodeArrayData {
    unsigned long long* Data;
    unsigned long long Size;
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::MethodInfo)
struct MethodInfo {
    char prefix[8];
    OpcodeArrayData OpCode;
};

// src: PDB 1.10.155 (Scaleform::GFx::AS3::Tracer)
class Tracer
{
public:
    char prefix[0x28];
    MethodInfo* MI;
    char gap[0x88 - 0x30];
    OpcodeArrayData NewOpcodePos;

private:
    void EmitPopPrevResult(TR::State& st);
};

void FUN_1420ca9b0(OpcodeArrayData* array, unsigned long long newSize);
void FUN_1420ca7a0(OpcodeArrayData* array, unsigned long long newSize);
void FUN_1420c2b00(Tracer* tracer, int opCode);

// Recalculate the previous opcode range when the last pushed opcode needs its operands rolled back.
// src: PC_PDB_2019 0x142092cc0
void Tracer::EmitPopPrevResult(TR::State& st)
{
    int code;

    if (NewOpcodePos.Size != 0) {
        code = (int)MI->OpCode.Data[NewOpcodePos.Data[NewOpcodePos.Size - 1]];
    } else {
        code = 2;
    }

    switch (code) {
    case 32:
    case 33:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 42:
    case 44:
    case 45:
    case 46:
    case 47:
    case 49:
    case 96:
    case 98:
    case 100:
    case 101:
    case 103:
    case 110:
    case 181:
    case 208:
    case 209:
    case 210:
    case 211: {
        OpcodeArrayData* pos = &NewOpcodePos;
        unsigned long long count = pos->Size;
        unsigned long long last = pos->Data[count - 1];
        FUN_1420ca9b0(pos, count - 1);
        FUN_1420ca7a0(&MI->OpCode, last);
        break;
    }
    default:
        FUN_1420c2b00(this, 41);
        break;
    }
}

}}}
}   // namespace f4m_142092cc0

// @f4 0x142092e50
namespace f4m_142092e50 {

// Scaleform::GFx::AS3::Tracer::EmitSetProperty
// src: PC_PDB_2019 0x142092e50
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:8050 (function body)

namespace Scaleform {

typedef unsigned int UInt32;
typedef int SInt32;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {
namespace AS3 {

class VM;
class Object;
class VMAbcFile;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h (SPtr)
template <typename T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

class GASRefCountBase;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h (layout: Flags, Bonus, value)
class Value
{
    UInt32 Flags;
    void* Bonus;
    void* value[2];
};

namespace Abc {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h (MultinameKindBits)
enum MultinameKindBits
{
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
    MN_NS_Multi = 0x02,
    MN_NameLate = 0x04,
    MN_Attr = 0x08
};

enum MultinameKind
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Code.h (opcodes used here)
namespace Code {
enum OpCode
{
    op_swap = 0x2b,
    op_pop = 0x29,
    op_callmethod = 0x43,
    op_setsuper = 0x05,
    op_initproperty = 0x68,
    op_setabsslot = 0xb7,
    op_initabsslot = 0xb8,
    op_callsupermethod = 0xb9
};
}

} // namespace Abc

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Index.h (AbsoluteIndex, GlobalSlotIndex)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
        : Index(ind)
    {
    }

    UInt32 Get() const
    {
        return static_cast<UInt32>(Index);
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(ind.Get() + 1)
    {
    }

    UInt32 Get() const
    {
        return Index;
    }

protected:
    UInt32 Index;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Slot.h (SlotInfo)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray,
        BT_Value,
        BT_ObjectAS,
        BT_ObjectCpp,
        BT_Boolean,
        BT_Int,
        BT_UInt,
        BT_Number,
        BT_String,
        BT_ConstChar,
        BT_Code,
        BT_Get,
        BT_Set,
        BT_GetSet
    };

    bool IsCode() const
    {
        return GetBindingType() > BT_ConstChar;
    }
    bool IsSetter() const
    {
        const BindingType bt = GetBindingType();
        return bt > BT_Get;
    }
    BindingType GetBindingType() const
    {
        return static_cast<BindingType>(BindType);
    }
    SInt32 GetValueInd() const
    {
        return static_cast<SInt32>(ValueInd);
    }
    AbsoluteIndex GetAValueInd() const
    {
        return AbsoluteIndex(ValueInd);
    }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Multiname.h (Multiname)
class Multiname
{
public:
    Abc::MultinameKind GetKind() const
    {
        return Kind;
    }
    Abc::MultinameKindBits getNamespaceBits() const
    {
        return (Abc::MultinameKindBits)(Kind & Abc::MN_NS_Mask);
    }
    bool IsNameLate() const
    {
        return (GetKind() & Abc::MN_NameLate) != 0;
    }
    bool IsAttr() const
    {
        return (GetKind() & Abc::MN_Attr) != 0;
    }
    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
    bool IsRunTime() const
    {
        return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate();
    }
    bool IsAnyNamespace() const
    {
        return IsQName() && Obj.GetPtr() == 0;
    }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h (Traits, layout from the PDB)
class Traits
{
public:
    bool IsInterface() const { return (Flags & IsInterfaceMask) != 0; }

private:
    enum
    {
        IsInterfaceMask = 1 << 2
    };

    char pad_00[0x70];
    SPInt Flags;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VMRead.h (ReadValueMnObject and its bases)
namespace TR {

class State;

class StackReader
{
public:
    State& GetState() const
    {
        return StateRef;
    }

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
private:
    VMAbcFile& File;
};

struct ReadValue : public StackReader
{
    const Value ArgValue;
};

struct ReadValueMn : public ReadValue, public MnReader
{
    Multiname ArgMN;
};

struct ReadValueMnObject : public ReadValueMn
{
    const Value ArgObject;
};

} // namespace TR

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h (VMFile::GetVM)
class VMAbcFile
{
public:
    VM& GetVM() const
    {
        return VMRef;
    }

private:
    char pad_00[0x28];
    VM& VMRef;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h (CallFrame::GetFile)
class CallFrame
{
public:
    VMAbcFile& GetFile() const
    {
        return *pFile;
    }

private:
    char pad_00[0x28];
    VMAbcFile* pFile;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_FlashUI.h
class FlashUI
{
public:
    virtual ~FlashUI();

protected:
    int State;
    bool NeedToCheck;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.h (Tracer, layout from the PDB)
class Tracer : public FlashUI
{
public:
    VMAbcFile& GetFile() const
    {
        return CF.GetFile();
    }
    VM& GetVM() const
    {
        return GetFile().GetVM();
    }
    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

private:
    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:7592 (the game inlines it; built without
    // ENABLE_STRICT_SETSLOT, where the slot and the value traits are unused)
    // Q14: the unused SlotInfo and value-traits parameters are left out (see EmitSetProperty)
    void EmitSetAbsSlot(TR::State& st, const UPInt index)
    {
        using namespace Abc;

        const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
        PushNewOpCode(Code::op_setabsslot, gsind.Get());
    }

    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:7653 (the game inlines it)
    void EmitInitAbsSlot(TR::State& st, const UPInt index)
    {
        using namespace Abc;

        const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
        PushNewOpCode(Code::op_initabsslot, gsind.Get());
    }

    bool EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index);

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1, UPInt arg2);

    bool Done;
    void* Heap;
    const CallFrame& CF;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Tracer.cpp:8050
bool Tracer::EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index)
{
    using namespace Abc;

    TR::State& st = args.GetState();
    const Value& obj = args.ArgObject;
    const AS3::Multiname& mn = args.ArgMN;

    const bool super_tr = (opcode == Code::op_setsuper);
    const Traits* obj_tr = GetValueTraits(obj, super_tr);
    // Q14: the library also computes GetValueTraits(args.ArgValue) for EmitSetAbsSlot, which ignores it
    // in this build; the game makes no such call.

    // Ignore run-time multinames for the time being.
    if (!mn.IsRunTime() && !mn.IsAttr() && !(mn.IsQName() && mn.IsAnyNamespace()))
    {
        if (obj_tr)
        {
            VM& vm = GetVM();
            UPInt slot_ind = 0;
            const SlotInfo* si = FindFixedSlot(vm, *obj_tr, mn, slot_ind, 0);

            if (si)
            {
                if (si->IsCode())
                {
                    if (si->GetAValueInd().IsValid() && !obj_tr->IsInterface())
                    {
                        if (si->IsSetter())
                        {
                            // Get rid of Multiname on stack.
                            if (mn.IsNameLate())
                            {
                                PushNewOpCode(Code::op_swap);
                                PushNewOpCode(Code::op_pop);
                            }

                            // One argument. It is supposed to be on stack.
                            PushNewOpCode(
                                super_tr ? Code::op_callsupermethod : Code::op_callmethod,
                                si->GetValueInd() + 1,
                                1
                                );
                            PushNewOpCode(Code::op_pop);
                            goto end;
                        }
                    }
                }
                else
                {
                    // Get rid of Multiname on stack.
                    if (mn.IsNameLate())
                    {
                        PushNewOpCode(Code::op_swap);
                        PushNewOpCode(Code::op_pop);
                    }

                    if (opcode == Code::op_initproperty)
                        EmitInitAbsSlot(st, slot_ind);
                    else
                        EmitSetAbsSlot(st, slot_ind);

                    goto end;
                }
            }
        }
    }

    // Restore back old opcode.
    PushNewOpCode(opcode, mn_index);

end:
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142092e50
