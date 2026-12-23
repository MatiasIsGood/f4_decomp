// src/f4staging/f4blk_1413e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <new>

// @f4 0x1413e33b0
namespace f4m_1413e33b0 {
namespace BSScript
{
    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kVar = 6,
            kArrayOffset = 10
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        TypeInfo() { data = 0; }
        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
        TypeInfo(const TypeInfo& other) { data = other.data; }

        TypeInfo ArrayType() const
        {
            TypeInfo result(*this);
            result.rawType += kArrayOffset;
            return result;
        }

        bool operator==(const TypeInfo& other) const { return data == other.data; }
    };

    class Variable;
}

void FUN_1426f0960(BSScript::Variable* var);
void FUN_1426f0fb0(BSScript::Variable* dst, const BSScript::Variable* src);

namespace BSScript
{
    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable() : type(TypeInfo::kNone), value(0) {}
        static TypeInfo VarArrayType() { return TypeInfo(TypeInfo::kVar).ArrayType(); }

        Variable(const Variable& other) : type(TypeInfo::kNone), value(0) { FUN_1426f0fb0(this, &other); }
        // An empty (none) array of the given element type.
        explicit Variable(const TypeInfo& elementType) : type(TypeInfo::kNone), value(0) { SetNoneArray(elementType.ArrayType()); }
        // A copy of src when it holds a Var[] array, otherwise an empty Var[] array.
        explicit Variable(const Variable* src) : type(TypeInfo::kNone), value(0)
        {
            if (VarArrayType() == src->type)
                *this = *src;
            else
                SetNoneArray(VarArrayType());
        }
        ~Variable() { FUN_1426f0960(this); }

        Variable& operator=(const Variable& other)
        {
            FUN_1426f0fb0(this, &other);
            return *this;
        }

        void SetNoneArray(const TypeInfo& arrayType)
        {
            Variable old;
            old.type = type;
            old.value = value;
            value = 0;
            type = arrayType;
        }
    };

    struct Stack;

    struct StackFrame
    {
        Stack* parent;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint32_t size;
    };
}

BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t pageHint);

// Reads argument index of a native call frame as a Var[] array; empty when the argument is missing.
BSScript::Variable FUN_1413e33b0(const BSScript::StackFrame* frame, uint32_t index, uint32_t pageHint)
{
    return index < frame->size ? BSScript::Variable(FUN_142704060(frame->parent, frame, index, pageHint))
                               : BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kVar));
}
}   // namespace f4m_1413e33b0

// @f4 0x1413e34f0
namespace f4m_1413e34f0 {
namespace BSScript {

class Stack;
class StackFrame;
class IVirtualMachine;

class TypeInfo {
public:
    union {
        uint64_t uiRawType;
        uint32_t eType;
    };

    TypeInfo() : uiRawType(0) {
        eType = 0;
    }
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;

    Variable() : VarType(), uiValue(0) {}

    Variable(Variable&& arOther) : VarType(), uiValue(0) {
        std::swap(arOther.VarType, VarType);
        std::swap(arOther.uiValue, uiValue);
    }

    ~Variable() {
        Cleanup();
    }

    Variable AsVar() const;

private:
    void Cleanup();
};

class Stack {
public:
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    uint32_t uiRefCount;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);
};

inline Variable UnpackVariable(const Variable& arVar, IVirtualMachine&) {
    return arVar.AsVar();
}

// src: PC_PDB_2019 0x1413e34f0
Variable TypeTraits<Variable>::GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM) {
    return (auiIndex < aFrame.uiSize)
        ? UnpackVariable(aFrame.rkParent.GetStackFrameVariable(&aFrame, auiIndex, auiPageHint), arVM)
        : Variable();
}

}
}   // namespace f4m_1413e34f0

// @f4 0x1413e3f10
namespace f4m_1413e3f10 {
class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString()
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    void* pData;
};

namespace BSScript
{
    class Object;
    class Stack;
    class IVirtualMachine;
    class StackFrame;

    namespace Internal
    {
        class VirtualMachine;
    }

    union TypeData
    {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    };

    struct TypeInfo
    {
        TypeData uData;

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = 0;
        }
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;

        Variable() : uiValue(0) {}

        Variable(const Variable& arOther) : uiValue(0)
        {
            Assign(arOther);
        }

        Variable(Variable&& arOther)
        {
            std::swap(arOther.VarType, VarType);
            uint64_t uiOtherVal = arOther.uiValue;
            arOther.uiValue = 0;
            uiValue = uiOtherVal;
        }

        ~Variable()
        {
            Cleanup();
        }

        const BSFixedString& AsStringReference() const;
        Variable AsVar() const;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    class Stack
    {
    public:
        uint32_t GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        uint32_t uiIP;
        Variable kSelf;
        uint32_t uiSize;
        bool bInstructionsValid;
    };

    template <typename TBase, typename TRet, typename TArg1, typename TArg2>
    class NativeFunction2
    {
    public:
        struct DummyStruct {};

        typedef TRet(__cdecl* StubFunc)(IVirtualMachine*, uint32_t, TBase*, TArg1, TArg2);

        template <typename R, typename A1, typename A2, int N, typename TDummy>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, StubFunc apStub, A1 aArg1, A2 aArg2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arRetVal);
        };

        uint8_t pad08[0x48];
        StubFunc pStub;

        virtual bool MarshallAndDispatch_1413e3f10(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
    };

    template <typename T>
    T UnpackValue(const Variable& arVar);

    template <>
    inline const BSFixedString& UnpackValue<const BSFixedString&>(const Variable& arVar)
    {
        return arVar.AsStringReference();
    }

    template <>
    inline Variable UnpackValue<Variable>(const Variable& arVar)
    {
        return arVar.AsVar();
    }

    // src: PC_PDB_2019 0x1413e3f10
    template <>
    bool NativeFunction2<Object, void, const BSFixedString&, Variable>::MarshallAndDispatch_1413e3f10(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        uint32_t auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const
    {
        uint32_t uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        const BSFixedString& rArg1 = (arStackFrame.uiSize > 0)
            ? UnpackValue<const BSFixedString&>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage))
            : BSFixedString::QEmptyString();
        Variable kArg2 = (arStackFrame.uiSize > 1)
            ? UnpackValue<Variable>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage))
            : Variable();
        return StubHandler<void, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, kArg2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace f4m_1413e3f10
