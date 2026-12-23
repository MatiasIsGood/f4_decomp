// src/f4staging/f4blk_142780000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14278cf40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14278cf40 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* asString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    void Swap(BSScrapArray& arOther)
    {
        uint32_t uiSize = size;
        size = arOther.size;
        arOther.size = uiSize;
        ScrapHeap* pHeap = heap;
        heap = arOther.heap;
        arOther.heap = pHeap;
        void* pData = data;
        data = arOther.data;
        arOther.data = pData;
        uint32_t uiCapacity = capacity;
        capacity = arOther.capacity;
        arOther.capacity = uiCapacity;
    }
};

template <class Key, class Value>
class BSTScrapHashMap;

template <class F>
class BSTThreadScrapFunction;

template <class R, class A1, class A2>
class BSTThreadScrapFunction<R(A1, A2)> {
public:
    class ICallable {
    public:
        virtual ICallable* Copy(void* apWhere) const = 0;
        virtual ICallable* Move(void* apWhere) = 0;
        virtual R Call(A1 aArg1, A2 aArg2) = 0;
    };

    R operator()(A1 aArg1, A2 aArg2) const
    {
        if (!pCallable)
            std::_Xbad_function_call();
        return pCallable->Call(aArg1, aArg2);
    }

    uint64_t Storage[3];
    ICallable* pCallable;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {

namespace UnlinkedTypes { class Function; }

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo() { Data.pComplex = 0; Data.eRawType = kNone; }

    union {
        RawType eRawType;
        void* pComplex;
    } Data;
};

class ICachedErrorMessage;
}

// BSScript::ICachedErrorMessage's virtual destructor
void FUN_14270a140(BSScript::ICachedErrorMessage* apMessage);

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { FUN_14270a140(this); }
};

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

private:
    friend class UnlinkedTypes::Function;
    void PostCachedError(const ICachedErrorMessage& arMsg, Severity aeSeverity);
};

class IFunction {
public:
    enum FunctionType { kNormal = 0 };

    virtual ~IFunction() {}

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

namespace ByteCode {
class PackedInstructionStream {
public:
    ~PackedInstructionStream();
    uint64_t Data[2];
};
}

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const void* apVTable, const T& arFunctor) : pVTable(apVTable), pFunctor(&arFunctor), sMessage() {}

    const void* pVTable;
    const T* pFunctor;
    BSFixedString sMessage;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class VDescTable {
public:
    VDescTable();
    VDescTable(unsigned int auiParams, unsigned int auiLocals);
    ~VDescTable();
    void Adopt(VDescTable& arOther);

    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};

class StackIndexMap {
public:
    StackIndexMap(const VDescTable& arDesc);
    ~StackIndexMap();
    uint64_t Data[2];
};

class NativeFunctionStub : public IFunction {
public:
    struct CreationParameters {
        CreationParameters() : bStatic(false), uiUserFlags(0), sDocString(BSShaderDataEmptyPath()) {}

        BSFixedString sName;
        BSFixedString sObjectName;
        BSFixedString sStateName;
        TypeInfo kReturnType;
        VDescTable kDescTable;
        bool bStatic;
        uint32_t uiUserFlags;
        BSFixedString sDocString;
    };
    NativeFunctionStub(CreationParameters& arParams);

    uint64_t Data[8];
};

class ScriptFunction : public IFunction {
public:
    struct CreationParameters {
        CreationParameters();

        BSFixedString sName;
        BSFixedString sObjectName;
        BSFixedString sStateName;
        TypeInfo kReturnType;
        VDescTable kDescTable;
        bool bStatic;
        IFunction::FunctionType eFunctionType;
        uint32_t uiUserFlags;
        BSFixedString sDocString;
        ByteCode::PackedInstructionStream kCode;
        BSFixedString sSourceFileName;
        BSScrapArray<unsigned int> LineNumbersA;
    };
    ScriptFunction(CreationParameters& arParams);

    uint64_t Data[14];
};

}

namespace UnlinkedTypes {

class InstructionStream {
public:
    void LookupVariables(const Internal::VDescTable& arDesc, const Internal::StackIndexMap& arStackMap, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
    void BuildLinkedStreamAndClearSelf(ByteCode::PackedInstructionStream& arStream);
    uint64_t Data[9];
};

// the vtable of CachedErrorMessageImpl over the native-function error lambda in ConvertFunction
extern const void* const DAT_1430827c8[];

struct NativeFlagsError {
    const BSFixedString& sObjectName;
    const BSFixedString& sFunctionName;
    const class Function* pFunction;
};

class Function {
public:
    bool ConvertFunction(const BSFixedString& aSourceFilename, const BSFixedString& aObjectName, const BSFixedString& aStateName, const BSFixedString& aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& aConvertTypeFunctor, BSScrapArray<unsigned int>* apLineNumbers, ErrorLogger& arErrorLogger, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& aspFuncOut);

    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    IFunction::FunctionType eFunctionType;
    unsigned int uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;
};

// src: PC_PDB_2019 0x14278cf40
bool Function::ConvertFunction(const BSFixedString& aSourceFilename, const BSFixedString& aObjectName, const BSFixedString& aStateName, const BSFixedString& aFunctionName, const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& aConvertTypeFunctor, BSScrapArray<unsigned int>* apLineNumbers, ErrorLogger& arErrorLogger, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& aspFuncOut)
{
    TypeInfo retType;
    bool bResult = aConvertTypeFunctor(sReturnType, retType);
    aspFuncOut = 0;
    if (bResult) {
        if (bNative) {
            Internal::VDescTable desc(ArgumentNamesA.size, 0);
            BSFixedString typeName;
            for (unsigned int i = 0; bResult && i < desc.usParamCount; ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[i];
                rEntry.first = ArgumentNamesA[i];
                typeName = ArgumentTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            if (bResult) {
                if (eFunctionType != IFunction::kNormal) {
                    {
                        const NativeFlagsError kError = { aObjectName, aFunctionName, this };
                        Internal::CachedErrorMessageImpl<NativeFlagsError> kMessage(DAT_1430827c8, kError);
                        arErrorLogger.PostCachedError(kMessage, ErrorLogger::kError);
                    }
                    bResult = false;
                } else {
                    Internal::NativeFunctionStub::CreationParameters kParams;
                    kParams.sName = aFunctionName;
                    kParams.sObjectName = aObjectName;
                    kParams.sStateName = aStateName;
                    kParams.kReturnType = retType;
                    kParams.kDescTable.Adopt(desc);
                    kParams.bStatic = bStatic;
                    kParams.uiUserFlags = uiUserFlags;
                    kParams.sDocString = sDocString;
                    aspFuncOut = new Internal::NativeFunctionStub(kParams);
                }
            }
        } else {
            Internal::VDescTable desc(ArgumentNamesA.size, LocalNamesA.size);
            BSFixedString typeName;
            for (unsigned int i = 0; bResult && i < desc.usParamCount; ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[i];
                rEntry.first = ArgumentNamesA[i];
                typeName = ArgumentTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            for (unsigned int i = 0; bResult && i < (unsigned int)(desc.usTotalEntries - desc.usParamCount); ++i) {
                Internal::BSTTuple<BSFixedString, TypeInfo>& rEntry = desc.pEntries[desc.usParamCount + i];
                rEntry.first = LocalNamesA[i];
                typeName = LocalTypesA[i];
                bResult = aConvertTypeFunctor(typeName, rEntry.second);
            }
            if (bResult) {
                {
                    Internal::StackIndexMap stackMap(desc);
                    FunctionCode.LookupVariables(desc, stackMap, apMemberVariableLookup, arErrorLogger, aObjectName, aFunctionName);
                }
                Internal::ScriptFunction::CreationParameters funcCreationParams;
                funcCreationParams.sName = aFunctionName;
                funcCreationParams.sObjectName = aObjectName;
                funcCreationParams.sStateName = aStateName;
                funcCreationParams.kReturnType = retType;
                funcCreationParams.kDescTable.Adopt(desc);
                funcCreationParams.sSourceFileName = aSourceFilename;
                funcCreationParams.bStatic = bStatic;
                funcCreationParams.eFunctionType = eFunctionType;
                funcCreationParams.uiUserFlags = uiUserFlags;
                funcCreationParams.sDocString = sDocString;
                FunctionCode.BuildLinkedStreamAndClearSelf(funcCreationParams.kCode);
                if (apLineNumbers)
                    apLineNumbers->Swap(funcCreationParams.LineNumbersA);
                aspFuncOut = new Internal::ScriptFunction(funcCreationParams);
            }
        }
    }
    return bResult;
}

}
}
}   // namespace f4m_14278cf40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
