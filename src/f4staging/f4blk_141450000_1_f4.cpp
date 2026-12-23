// src/f4staging/f4blk_141450000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1414513d0
namespace f4m_1414513d0 {
// src: PC_PDB_2019 0x1414513d0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class TESForm;
class TESNPC;
class TESObjectREFR;
class TESWeather;

namespace GameScript {
class FormOrInventoryObj {
public:
    FormOrInventoryObj();
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};
}

namespace BSScript {

class IFunction;
class ObjectTypeInfo;
class StackFrame;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

private:
    void Cleanup();
};

class Stack : public BSIntrusiveRefCounted {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    IFunction* pOwningFunction;
    ObjectTypeInfo* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};

class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
    virtual bool HasStub() const;
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetValue, const StackFrame& arFrame) const = 0;
public:
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

} // namespace BSScript

extern "C" {
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
}

BSScript::Variable FUN_1413c6270(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141450360(TESWeather*, BSScript::IVirtualMachine&);


namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static int ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.varType.GetRawType() == TypeInfo::kInt ? arVar.value.i : 0;
    }
    static __forceinline int GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return 0;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static unsigned int ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt) {
            int32_t val = arVar.value.i;
            return val < 0 ? 0U : static_cast<uint32_t>(val);
        }
        return 0U;
    }
    static __forceinline unsigned int GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return 0U;
    }
};

template <>
struct TypeTraits<float> {
    static float ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.varType.GetRawType() == TypeInfo::kFloat ? arVar.value.f : 0.0f;
    }
    static __forceinline float GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return 0.0f;
    }
};

template <>
struct TypeTraits<bool> {
    static bool ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.varType.GetRawType() == TypeInfo::kBool ? (arVar.value.raw != 0) : false;
    }
    static __forceinline bool GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return false;
    }
};

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline TESForm* GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return 0;
    }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline TESObjectREFR* GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        return 0;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline BGSLocation* GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return static_cast<BGSLocation*>(FUN_1413a90c0(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM));
        return 0;
    }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return static_cast<TESNPC*>(FUN_1413f6e70(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM));
        return 0;
    }
};

template <>
struct TypeTraits<BGSEncounterZone*> {
    static __forceinline BGSEncounterZone* GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM)
    {
        if (arFrame.uiSize > auiArg)
            return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM));
        return 0;
    }
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_1413c6270(apVal, arVM); }
};

template <>
struct TypeTraits<TESWeather*> {
    static __forceinline Variable PackToVariable(TESWeather* apVal, IVirtualMachine& arVM) { return FUN_141450360(apVal, arVM); }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};


template <class BaseT, class RetT, class P1>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler {
        static __forceinline bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetValue, const StackFrame& arFrame) const
    {
        uint32_t uiPage = arFrame.rkParent.GetPageForFrame(&arFrame);
        P1 p1 = TypeTraits<P1>::GetFromStackFrame(arFrame, 0, uiPage, arVM);
        return StubHandler<RetT, P1, StubBaseTrait<BaseT>::isStatic, DummyStruct>::CallStub(arSelf, pStub, p1, &arVM, auiStackID, arRetValue);
    }

    StubType pStub;
};

template bool NativeFunction1<BSScript::StaticFunctionTag, TESWeather*, unsigned int>::MarshallAndDispatch(Variable&, Internal::VirtualMachine&, uint32_t, Variable&, const StackFrame&) const;


} // namespace BSScript
}   // namespace f4m_1414513d0
