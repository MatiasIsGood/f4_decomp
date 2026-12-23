// src/f4staging/f4blk_142770000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142777530
namespace f4m_142777530 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
	BSFixedString();
	BSFixedString(const BSFixedString& arOther);
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arOther);

	BSStringPool::Entry* pData;   // +0x00
};

namespace BSScript
{
class IComplexType;
class ObjectTypeInfo;
class Stack;
class StackFrame;
class IVirtualMachine;

namespace Internal
{
class CodeTasklet;
class VirtualMachine;
}

namespace ByteCode
{
class Argument
{
public:
	enum Type
	{
		kLocalVar = 6,
		kMemberVar = 7,
	};

	Type eType;             // +0x00
	char cValBuffer[8];     // +0x04
};
}

class TypeInfo
{
public:
	enum RawType
	{
		NONE = 0x0,
		OBJECT = 0x1,
		STRING = 0x2,
		INT = 0x3,
		FLOAT = 0x4,
		BOOL = 0x5,
		VAR = 0x6,
		STRUCT = 0x7,
		ARRAY_TYPE_START = 0xA,
		ARRAY_OBJECT = 0xB,
		ARRAY_TYPE_MAX = 0x12,
	};

	RawType GetRawType() const;

	bool IsArray() const
	{
		unsigned int uiType = (unsigned int)uData.uiRawType;
		return (uiType >= ARRAY_OBJECT && uiType <= 0x11) || (uiType >= ARRAY_TYPE_MAX && (uData.uiRawType & 1) != 0);
	}

	bool operator!=(const TypeInfo& arOther) const
	{
		return uData.uiRawType != arOther.uData.uiRawType;
	}

	union UData
	{
		RawType eRawType;
		unsigned long long uiRawType;
		IComplexType* pComplexTypeInfo;
	};

	UData uData;   // +0x00
};

class Variable
{
public:
	TypeInfo VarType;               // +0x00
	unsigned long long uiValue;     // +0x08
};

class IFunction
{
public:
	virtual void* DeleteThis(unsigned int auiFlags);
	virtual void F01();
	virtual void F02();
	virtual void F03();
	virtual void F04();
	virtual void F05();
	virtual void F06();
	virtual void F07();
	virtual void F08();
	virtual void F09();
	virtual void F10();
	virtual void F11();
	virtual void F12();
	virtual void F13();
	virtual void F14();
	virtual void F15();
	virtual void F16();
	virtual void F17();
	virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& arName) const;

	long lRefCount;   // +0x08
};

class StackFrame
{
public:
	Stack* pParent;                     // +0x00
	StackFrame* pPreviousFrame;         // +0x08
	IFunction* pOwningFunction;         // +0x10
	ObjectTypeInfo* pOwningObjectType;  // +0x18
	unsigned int uiIP;                  // +0x20
	unsigned int uiUnused;              // +0x24
	Variable kSelf;                     // +0x28
};

class ICachedErrorMessage
{
public:
	const void* __vftable;   // +0x00
};

class ICachedErrorMessage;
}
extern void FUN_14270a120(BSScript::ICachedErrorMessage* apMessage);   // ICachedErrorMessage::ICachedErrorMessage
extern void FUN_14270a140(BSScript::ICachedErrorMessage* apMessage);   // ICachedErrorMessage::~ICachedErrorMessage
namespace BSScript
{
class ErrorLogger
{
public:
	enum Severity
	{
		ERR_INFO = 0,
		ERR_WARNING = 1,
		ERR_ERROR = 2,
	};

	template <class T>
	void PostError(const T& arFunc, Severity aeSeverity);

private:
	friend class Internal::CodeTasklet;
	void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

namespace Internal
{
class CachedErrorMessageBase : public ICachedErrorMessage
{
public:
	CachedErrorMessageBase(const void* apVtable)
	{
		FUN_14270a120(this);
		__vftable = apVtable;
	}
	~CachedErrorMessageBase() { FUN_14270a140(this); }
};

template <class F>
class CachedErrorMessageImpl : public CachedErrorMessageBase
{
public:
	CachedErrorMessageImpl(const F& arFunc) : CachedErrorMessageBase(F::GetVtable()), rFunc(arFunc) {}

	const F& rFunc;               // +0x08
	BSFixedString sCachedMsg;     // +0x10
};

}

template <class T>
__forceinline void ErrorLogger::PostError(const T& arFunc, Severity aeSeverity)
{
	PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunc), aeSeverity);
}

namespace Internal
{
class CodeTasklet
{
public:
	bool ValidateType(const ByteCode::Argument& aDestArgument, const TypeInfo& aDestType,
		const TypeInfo& aSourceType, bool abAssignNoneOnMismatch, bool& arbForceNone);

	void* __vftable;                  // +0x00
	long lRefCount;                   // +0x08
	Stack* pStack;                    // +0x10
	VirtualMachine* rkVM;             // +0x18
	ErrorLogger* rkErrorLogger;       // +0x20
	int eResumeReason;                // +0x28
	StackFrame* pTopFrame;            // +0x30
};
}
}

extern const char DAT_143081458[];
extern const char DAT_143081470[];
extern const char DAT_143081488[];

struct InvalidDestNameCapture
{
	InvalidDestNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return DAT_143081458; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct AssignErrorNameCapture
{
	AssignErrorNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return DAT_143081470; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct ForceNoneNameCapture
{
	ForceNoneNameCapture(BSScript::Internal::CodeTasklet* apThis, const BSFixedString& arName) : pThis(apThis), svarName(arName) {}
	static const void* GetVtable() { return DAT_143081488; }
	BSScript::Internal::CodeTasklet* pThis;
	BSFixedString svarName;
};

struct ObjectRef { struct ObjectData { unsigned int uiFlags; BSScript::ObjectTypeInfo* pType; }* pObject; };

extern bool FUN_1413e3730(const BSScript::Variable* apVariable);   // Variable::IsNone
extern const ObjectRef& FUN_1426ef0f0(const BSScript::Variable* apVariable);   // Variable::AsObjectReference
extern bool FUN_1426f4590(BSScript::ObjectTypeInfo* apType, BSFixedString& arName, unsigned int auiIndex);   // ObjectTypeInfo::GetNameForVariable
extern bool FUN_14276e160(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);   // TypeTraits<...>::TypeMatches
extern void FUN_142788fb0(const BSScript::ByteCode::Argument* apArg, unsigned int& aruiIndex);
extern void FUN_142788fd0(const BSScript::ByteCode::Argument* apArg, unsigned int& aruiIndex);

extern BSFixedString DAT_14671ea98;
extern BSFixedString DAT_14671eaa0;

// src: PC_PDB_2019 0x142777530
bool BSScript::Internal::CodeTasklet::ValidateType(const ByteCode::Argument& aDestArgument, const TypeInfo& aDestType,
	const TypeInfo& aSourceType, bool abAssignNoneOnMismatch, bool& arbForceNone)
{
	bool bResult = true;
	arbForceNone = false;
	if (aSourceType != aDestType)
	{
		BSFixedString svarName;
		TypeInfo::RawType eDestType = aDestType.GetRawType();
		TypeInfo::RawType eSourceType = aSourceType.GetRawType();
		if (eSourceType != TypeInfo::NONE
			|| (!aDestType.IsArray() && eDestType != TypeInfo::OBJECT && eDestType != TypeInfo::STRUCT))
		{
			if (aDestArgument.eType == ByteCode::Argument::kLocalVar)
			{
				IFunction* pFunc = 0;
				unsigned int uivarIndex = 0;
				FUN_142788fb0(&aDestArgument, uivarIndex);
				IFunction* pSrc = pTopFrame->pOwningFunction;
				if (pSrc)
				{
					pFunc = pSrc;
					_InterlockedIncrement(&pSrc->lRefCount);
				}
				pFunc->GetVarNameForStackIndex(uivarIndex, svarName);
				if (_InterlockedDecrement(&pFunc->lRefCount) == 0)
					pFunc->DeleteThis(1);
			}
			else if (aDestArgument.eType == ByteCode::Argument::kMemberVar)
			{
				unsigned int uivarIndex = 0;
				FUN_142788fd0(&aDestArgument, uivarIndex);
				switch (uivarIndex)
				{
				case 0:
					svarName = DAT_14671eaa0;
					break;
				case 1:
					svarName = DAT_14671ea98;
					break;
				default:
					{
						Variable& rSelf = pTopFrame->kSelf;
						if (FUN_14276e160(rSelf, *rkVM) && !FUN_1413e3730(&rSelf))
							FUN_1426f4590(FUN_1426ef0f0(&rSelf).pObject->pType, svarName, uivarIndex - 2);
					}
					break;
				}
			}
		}

		if (eSourceType == TypeInfo::NONE)
		{
			if (!aDestType.IsArray() && eDestType != TypeInfo::OBJECT && eDestType != TypeInfo::STRUCT)
			{
				rkErrorLogger->PostError(InvalidDestNameCapture(this, svarName), ErrorLogger::ERR_WARNING);
			}
		}
		else if (!abAssignNoneOnMismatch)
		{
			rkErrorLogger->PostError(AssignErrorNameCapture(this, svarName), ErrorLogger::ERR_ERROR);
			bResult = false;
		}
		else
		{
			rkErrorLogger->PostError(ForceNoneNameCapture(this, svarName), ErrorLogger::ERR_WARNING);
			arbForceNone = true;
		}
	}
	return bResult;
}
}   // namespace f4m_142777530

// @f4 0x142777850
namespace f4m_142777850 {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSStringPool::Entry* pData;
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPointer;
};

template <class Sig>
class BSTThreadScrapFunction;

template <class R, class Arg>
class BSTThreadScrapFunction<R(Arg)> {
public:
    struct IFunction {
        virtual ~IFunction();
        virtual void Clone();
        virtual R Invoke(Arg) const = 0;
    };
    uint8_t pad[0x18];
    IFunction* pImpl;

    bool HasTarget() const { return pImpl != 0; }
    R operator()(Arg aArg) const { return pImpl->Invoke(aArg); }
};

extern "C" void* const DAT_1430814a0[];
extern "C" void* const DAT_1430814b8[];

namespace BSScript {
    namespace ByteCode {
        class Argument;
    }

    namespace Internal {
        class CodeTasklet;
    }

    class Object {
    public:
        uint8_t pad00[0x10];
        BSFixedString currentState;
    };

    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kObject = 1,
            kString = 2
        };
        uint64_t rawType;
        RawType GetRawType() const;
    };

    class Variable {
        friend class Internal::CodeTasklet;
    public:
        TypeInfo varType;
        uint64_t value;

        const BSTSmartPointer<Object>& AsObjectReference() const;
        const BSFixedString& AsStringReference() const;
        bool IsNone() const;
        void SetToNone();

    private:
        void Assign(const Variable& arOther);
    };

    class ICachedErrorMessage {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    class ErrorLogger {
    public:
        enum Severity {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        struct __declspec(novtable) CachedMsgBase : public ICachedErrorMessage {
            CachedMsgBase(const void* apVtbl) {
                *reinterpret_cast<const void**>(this) = apVtbl;
            }
        };

        struct __declspec(novtable) CachedMsg : public CachedMsgBase {
            const void* pClosure;
            BSFixedString kCachedString;
            CachedMsg(const void* apVtbl, const void* apClosure)
                : CachedMsgBase(apVtbl), pClosure(apClosure) {}
        };

        template <class T>
        void PostError(const void* apVtbl, const T& arFunc, Severity aeSeverity) {
            CachedMsg kMsg(apVtbl, &arFunc);
            PostCachedError(kMsg, aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMsg, Severity aeSeverity);
    };

    class StackFrame {
    public:
        uint8_t pad00[0x28];
        Variable kSelf;
    };

    namespace Internal {
        class CodeTasklet {
        public:
            uint8_t pad00[0x20];
            ErrorLogger* pErrorLogger;
            uint8_t pad28[0x08];
            StackFrame* pTopFrame;

        private:
            bool GetVarForArgument(
                const ByteCode::Argument& arArg,
                bool& arbIsSelf,
                bool& arbIsState,
                Variable*& arpVar) const;

            bool ValidateType(
                const ByteCode::Argument& arArg,
                const TypeInfo& arDestType,
                const TypeInfo& arSrcType,
                bool abFlag,
                bool& arbSetToNone);

            bool SetVariable(
                const ByteCode::Argument& arArg,
                const Variable& arValue,
                bool abFlag,
                const BSTThreadScrapFunction<Variable*(Variable&)>& arTransformFunc,
                const BSTThreadScrapFunction<void(Variable&)>& arPreFunc,
                const BSTThreadScrapFunction<void(Variable&)>& arPostFunc);
        };
    }
}

struct TaskletClosure {
    BSScript::Internal::CodeTasklet* pThis;
    TaskletClosure(BSScript::Internal::CodeTasklet* apThis) : pThis(apThis) {}
};

// Sets a script variable on a CodeTasklet with pre/transform/post hooks, state handling, and type validation.
// src: PC_PDB_2019 0x142777850
bool BSScript::Internal::CodeTasklet::SetVariable(
    const ByteCode::Argument& arArg,
    const Variable& arValue,
    bool abFlag,
    const BSTThreadScrapFunction<Variable*(Variable&)>& arTransformFunc,
    const BSTThreadScrapFunction<void(Variable&)>& arPreFunc,
    const BSTThreadScrapFunction<void(Variable&)>& arPostFunc)
{
    Variable* pRawVar = 0;
    bool bIsSelf = false;
    bool bIsState = false;

    bool bSuccess = GetVarForArgument(arArg, bIsSelf, bIsState, pRawVar);
    Variable* pVar = pRawVar;
    Variable* pOrigVar = pRawVar;

    const BSTThreadScrapFunction<void(Variable&)>& rPreFunc = arPreFunc;
    if (pVar && rPreFunc.HasTarget()) {
        rPreFunc(*pVar);
    }

    if (bSuccess && pVar && arTransformFunc.HasTarget()) {
        pVar = arTransformFunc(*pVar);
        bSuccess = (pVar != 0);
    }

    if (bIsSelf) {
        pErrorLogger->PostError(DAT_1430814a0, TaskletClosure(this), ErrorLogger::kError);
        bSuccess = false;
    } else if (bIsState) {
        const BSTSmartPointer<Object>& rObj = pTopFrame->kSelf.AsObjectReference();
        if (rObj.pPointer) {
            if (arValue.varType.GetRawType() == TypeInfo::kString) {
                rObj.pPointer->currentState = arValue.AsStringReference();
            } else {
                pErrorLogger->PostError(DAT_1430814b8, TaskletClosure(this), ErrorLogger::kError);
                bSuccess = false;
            }
        }
    }

    if (bSuccess && pVar) {
        bool bSetToNone = false;
        bSuccess = ValidateType(arArg, pVar->varType, arValue.varType, abFlag, bSetToNone);
        if (bSuccess) {
            if (bSetToNone || arValue.IsNone()) {
                pVar->SetToNone();
            } else {
                pVar->Assign(arValue);
            }
        }
    }

    if (pOrigVar && arPostFunc.HasTarget()) {
        arPostFunc(*pOrigVar);
    }

    return bSuccess;
}
}   // namespace f4m_142777850

// @f4 0x142777b10
namespace f4m_142777b10 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {

class Stack;

class Object {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString sCurrentState;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) : uiRawType(0) {
        eRawType = aeType;
    }

    RawType GetRawType() const;

    union {
        uint64_t uiRawType;
        RawType eRawType;
    };
};

class Variable {
public:
    ~Variable() {
        Cleanup();
    }

    Variable& operator=(Variable&& arOther) {
        TypeInfo tempType = arOther.VarType;
        arOther.VarType = VarType;
        VarType = tempType;

        uint64_t tempVal = arOther.uiValue;
        arOther.uiValue = uiValue;
        uiValue = tempVal;
        return *this;
    }

    const BSFixedString& AsStringReference() const;
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

    TypeInfo VarType;
    uint64_t uiValue;

private:
    void Cleanup();
};

class StackFrame {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Variable kSelf;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}

    T kMessage;
    BSFixedString sCachedMessage;
};

class VirtualMachine;
class IFuncCallQuery {
public:
    virtual ~IFuncCallQuery();
    uint32_t uiRefCount;
};

}  // namespace Internal

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    template <class T>
    void PostError(T aMessage, Severity aeSeverity) {
        Internal::CachedErrorMessageImpl<T> kCached(aMessage);
        PostCachedError(kCached, aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

void FormatError(Stack* apStack, const char* apMessage, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

namespace ByteCode {

class Argument {
public:
    enum Type {
        kInvalid = 0
    };

    Type kType;
    char cValBuffer[8];
};

}  // namespace ByteCode

namespace Internal {

class CodeTasklet : public IFuncCallQuery {
public:
    enum ResumeReason {
        kNotResuming = 0
    };

    Stack* pStack;
    VirtualMachine& rkVM;
    ErrorLogger& rkErrorLogger;
    ResumeReason eResumeReason;
    StackFrame* pTopFrame;
    unsigned int uiFrameMemoryPage;
    unsigned char ubJumpBitCount;
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

private:
    bool GetVarForArgument(
        const ByteCode::Argument& arArgument,
        bool& arbIsSelf,
        bool& arbIsState,
        Variable*& arpVariable) const;

    Variable CastVariable(
        const TypeInfo& arDestType,
        const Variable& arValue,
        bool abAllowAutoCast) const;

    bool CastAndSetVariable(
        const ByteCode::Argument& arDestArgument,
        const Variable& akNewValue);
};

// src: PC_PDB_2019 0x142777b10
bool CodeTasklet::CastAndSetVariable(
    const ByteCode::Argument& arDestArgument,
    const Variable& akNewValue) {
    Variable* ktarget = 0;
    bool bisState;
    bool bSuccess;
    bool bWasSelf;
    {
        bool bisSelf = false;
        bisState = false;
        bSuccess = GetVarForArgument(arDestArgument, bisSelf, bisState, ktarget);
        bWasSelf = bisSelf;
    }
    if (bWasSelf) {
        char serrorText[1024];
        FormatError(
            pStack,
            "Self variable is read-only, cannot assign a value to it",
            ErrorLogger::kError,
            serrorText,
            sizeof(serrorText));
        rkErrorLogger.PostError(serrorText, ErrorLogger::kError);
        bSuccess = false;
    } else {
        if (bisState) {
            const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spSelf = pTopFrame->kSelf.AsObjectReference();
            if (spSelf.pPtr) {
                Variable kcastedValue = CastVariable(TypeInfo(TypeInfo::kString), akNewValue, false);
                if (kcastedValue.VarType.GetRawType() == TypeInfo::kString) {
                    spSelf.pPtr->sCurrentState = kcastedValue.AsStringReference();
                }
            }
        }

        if (bSuccess && ktarget) {
            Variable& rTarget = *ktarget;
            rTarget = CastVariable(rTarget.VarType, akNewValue, false);
        }
    }

    return bSuccess;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_142777b10
