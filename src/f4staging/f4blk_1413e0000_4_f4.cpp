// src/f4staging/f4blk_1413e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <utility>
#include <new>

// @f4 0x1413e47c0
namespace f4m_1413e47c0 {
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

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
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

    // src: PC_PDB_2019 0x1413e47c0
    template <>
    bool NativeFunction2<Object, bool, const BSFixedString&, Variable>::MarshallAndDispatch(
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
        return StubHandler<bool, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, kArg2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace f4m_1413e47c0
