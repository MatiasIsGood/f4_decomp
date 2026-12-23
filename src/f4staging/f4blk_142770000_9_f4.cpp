// src/f4staging/f4blk_142770000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142779240
namespace f4m_142779240 {
class BSFixedString {
public:
  const char *entry;
  BSFixedString();
  ~BSFixedString();
};
namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class Variable {
public:
  size_t type, value;
};
class Object {
public:
  char objectData[48];
  Variable variables[1];
};
class ErrorLogger;
class Stack;
class StackFrame {
public:
  Stack *pStack;
  char frameState[32];
  Variable self;
};
namespace ByteCode {
class Argument {
public:
  enum Type { Identifier = 1, Local = 6, Member = 7 };
  Type kType;
};
} // namespace ByteCode
namespace Internal {
class CodeTasklet {
public:
  char queryState[16];
  Stack *pStack;
  void *rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  bool GetVarForArgument(const ByteCode::Argument &akArg, bool &arbIsSelfVar,
                         bool &arbIsStateVar, Variable *&arpVariable) const;
};
} // namespace Internal
} // namespace BSScript
extern void FUN_142788fb0(const void *self, unsigned int &auiIndex);
extern void *FUN_142704060(void *self, void *apFrame, unsigned int auiIndex,
                           unsigned int auiPageHint);
extern void FUN_142788fd0(const void *self, unsigned int &auiIndex);
extern bool FUN_14276e160(void *akVar, void *arVM);
extern bool FUN_1413e3730(void *self);
extern void *FUN_1426ef0f0(void *self);
extern void FUN_14270ac20(void *apStack, char const *asText, int aeSeverity,
                          char *apOut, unsigned int auiStringSize);
extern void FUN_14270a8f0(void *self,
                          const BSScript::ICachedErrorMessage &aErrorFunctor,
                          int aeSeverity);
extern void FUN_142788e00(const void *self, class BSFixedString &arsVar);
extern char const *FUN_141b41fe0(BSFixedString const *self);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142779240
bool CodeTasklet::GetVarForArgument(const ByteCode::Argument &akArg,
                                    bool &arbIsSelfVar, bool &arbIsStateVar,
                                    Variable *&arpVariable) const {
  bool success = false;
  arbIsSelfVar = false;
  arbIsStateVar = false;
  if (akArg.kType == ByteCode::Argument::Local) {
    unsigned uivarIndex = 0;
    FUN_142788fb0(&akArg, uivarIndex);
    arpVariable = static_cast<Variable *>(FUN_142704060(
        pTopFrame->pStack, pTopFrame, uivarIndex, uiFrameMemoryPage));
    success = true;
  } else if (akArg.kType == ByteCode::Argument::Member) {
    unsigned uivarIndex = 0;
    FUN_142788fd0(&akArg, uivarIndex);
    switch (uivarIndex) {
    case 0:
      arpVariable = &pTopFrame->self;
      arbIsSelfVar = true;
      success = true;
      break;
    case 1:
      if (*static_cast<Object **>(FUN_1426ef0f0(&pTopFrame->self))) {
        arpVariable = 0;
        arbIsStateVar = true;
        success = true;
      } else {
        char serrorText[1024];
        FUN_14270ac20(pStack, "Static functions cannot set state", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        FUN_14270a8f0(&logger, msg, 2);
      }
      break;
    default:
      Variable &self = pTopFrame->self;
      if (FUN_14276e160(&self, rkVM) && !FUN_1413e3730(&self)) {
        Object *obj = *static_cast<Object **>(FUN_1426ef0f0(&self));
        arpVariable = &obj->variables[uivarIndex - 2];
        success = true;
      } else {
        char serrorText[1024];
        FUN_14270ac20(pStack, "Static functions cannot set member variables", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        FUN_14270a8f0(&logger, msg, 2);
      }
      break;
    }
  } else if (akArg.kType == ByteCode::Argument::Identifier) {
    BSFixedString svarName;
    FUN_142788e00(&akArg, svarName);
    char serror[1024], serrorText[1024];
    FUN_1400431d0(serror, sizeof serror,
                  "Attempting to manipulate variable \"%s\" was not "
                  "successfully looked up",
                  FUN_141b41fe0(&svarName));
    FUN_14270ac20(pStack, serror, 2, serrorText, sizeof serrorText);
    ErrorLogger &logger = rkErrorLogger;
    CachedErrorMessageImpl<char *> msg(serrorText);
    FUN_14270a8f0(&logger, msg, 2);
  }
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142779240

// @f4 0x142779830
namespace f4m_142779830 {
// BSScript::Internal::CodeTasklet::GetStructVariable: clears the out pointer, then, when the variable holds a
// struct that has a member named asVarName, points arpVariable at that member's Variable inside the struct and
// returns true. A variable that is not a struct, an unknown member name or a none struct posts an error (kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_...>'s vtables cannot bind by name (VC2012 lambda hashes depend on the source
// path), so a novtable stand-in installs extern DAT_1430814e8 / DAT_143081500 / DAT_143081518 as the vptr
// (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted {
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class StructTypeInfo {
public:
    unsigned int GetVariableIndex(const BSFixedString& asVarName) const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };
    RawType GetRawType() const;
    StructTypeInfo* GetStructTypeInfo() const;

    unsigned __int64 uiData;
};

class Struct;

class Variable {
public:
    const BSTSmartPointer<Struct>& AsStructReference() const;

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};

class Struct : public BSIntrusiveRefCounted {
public:
    ~Struct();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSSpinLock StructLock;                          // 04
    void* spType;                                   // 10
    bool bConstructed;                              // 18
    bool bValid;                                    // 19
    Variable Variables[1];                          // 20
};

class Stack;
class StackFrame;

namespace Internal {
class VirtualMachine;

class CodeTasklet {
public:
    virtual ~CodeTasklet();
private:
    bool GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const;

    unsigned int uiRefCount;               // 08
    Stack* pStack;                         // 10
    VirtualMachine& rkVM;                  // 18
    ErrorLogger& rkErrorLogger;            // 20
    unsigned int eResumeReason;            // 28
    StackFrame* pTopFrame;                 // 30
    unsigned int uiFrameMemoryPage;        // 38
    unsigned char ubJumpBitCount;          // 3c
    unsigned char ubLocalVarBitCount;      // 3d
    unsigned char ubMemberVarBitCount;     // 3e
    unsigned int uiInstructionDataBitCount;   // 40
    const void* pInstructionDataStart;     // 48
};
}
}

extern const void* const DAT_1430814e8[];   // vtable of CachedErrorMessageImpl<lambda_db105bbcf6b344a998e2a712c4aaf918>
extern const void* const DAT_143081500[];   // vtable of CachedErrorMessageImpl<lambda_df72233bb555817fc5d61a5aef375967>
extern const void* const DAT_143081518[];   // vtable of CachedErrorMessageImpl<lambda_55b0c554b1350278029c169d86615681>

namespace BSScript {
namespace Internal {
// the none-struct lambda's closure: [this]
struct GetStructVariableNoneClosure_142779830 {
    GetStructVariableNoneClosure_142779830(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return DAT_1430814e8; }

    const CodeTasklet* pThis;
};

// the unknown-member lambda's closure: [&pstructTypeInfo, &asVarName, this]
struct GetStructVariableNameClosure_142779830 {
    GetStructVariableNameClosure_142779830(StructTypeInfo*& arpstructTypeInfo, const BSFixedString& arVarName, const CodeTasklet* apThis)
        : pstructTypeInfo(arpstructTypeInfo), asVarName(arVarName), pThis(apThis) {}
    static const void* const* Vtable() { return DAT_143081500; }

    StructTypeInfo*& pstructTypeInfo;
    const BSFixedString& asVarName;
    const CodeTasklet* pThis;
};

// the not-a-struct lambda's closure: [this]
struct GetStructVariableTypeClosure_142779830 {
    GetStructVariableTypeClosure_142779830(const CodeTasklet* apThis) : pThis(apThis) {}
    static const void* const* Vtable() { return DAT_143081518; }

    const CodeTasklet* pThis;
};

// src: PC_PDB_2019 0x142779830
bool CodeTasklet::GetStructVariable(Variable& arStructVar, const BSFixedString& asVarName, Variable*& arpVariable) const {
    bool bResult = false;
    arpVariable = 0;
    if (arStructVar.VarType.GetRawType() == TypeInfo::kStruct) {
        StructTypeInfo* pstructTypeInfo = arStructVar.VarType.GetStructTypeInfo();
        unsigned int uiIndex = pstructTypeInfo->GetVariableIndex(asVarName);
        if (uiIndex != static_cast<unsigned int>(-1)) {
            BSTSmartPointer<Struct> spStruct(arStructVar.AsStructReference());
            if (spStruct) {
                arpVariable = &spStruct->Variables[uiIndex];
                bResult = true;
            } else {
                rkErrorLogger.PostError(GetStructVariableNoneClosure_142779830(this), ErrorLogger::kError);
            }
        } else {
            rkErrorLogger.PostError(GetStructVariableNameClosure_142779830(pstructTypeInfo, asVarName, this), ErrorLogger::kError);
        }
    } else {
        rkErrorLogger.PostError(GetStructVariableTypeClosure_142779830(this), ErrorLogger::kError);
    }
    return bResult;
}
}
}
}   // namespace f4m_142779830

// @f4 0x142779a30
namespace f4m_142779a30 {
// src: PC_PDB_2019 0x142779a30

class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    const char* data;
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* ptr, bool aligned);
protected:
    static void UpdateInitState(char* state, uint32_t* flag);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct MemoryManagerHelper_142779a30 : public MemoryManager {
    static __forceinline void Free(void* p) {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(p, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {

class Object;
class Struct;

class Array {
public:
    volatile long refCount;
    uint8_t unk04[0x0c];
    BSSpinLock elementsLock;
    void* elements;
    uint64_t unk20;
    uint32_t size;

    ~Array();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~Array();
            MemoryManagerHelper_142779a30::Free(this);
        }
    }
};

} // namespace BSScript

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    RawType GetRawType() const;
    bool IsArray() const {
        uint32_t t = static_cast<uint32_t>(data.rawType);
        return (t >= 11 && t <= 17) || (t >= 18 && (t & 1) != 0);
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    ~Variable() { Cleanup(); }

    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<Struct>& AsStructReference() const;
    const BSFixedString& AsStringReference() const;
    const BSTSmartPointer<Array>& AsArrayReference() const;
    Variable AsVar() const;

    __forceinline int32_t GetInt() const { return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0; }
    __forceinline float GetFloat() const { return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f; }
    __forceinline bool GetBool() const { return (varType.GetRawType() == TypeInfo::kBool) ? (value.u != 0) : false; }

private:
    void Cleanup();
};

namespace Internal {

static __forceinline float abs_f_142779a30(float x) {
    return (x >= 0.0f) ? x : -x;
}

class CodeTasklet {
private:
    bool IsTrue(const Variable& var) const;
};

bool CodeTasklet::IsTrue(const Variable& var) const
{
    bool result = false;
    if (var.varType.IsArray()) {
        BSTSmartPointer<Array> arr(var.AsArrayReference());
        result = (arr.ptr != 0);
        if (result) {
            arr.ptr->elementsLock.Lock();
            result = (arr.ptr->size > 0);
            arr.ptr->elementsLock.Unlock();
        }
    } else {
    switch (var.varType.GetRawType()) {
    case TypeInfo::kObject:
        result = (var.AsObjectReference().ptr != 0);
        break;
    case TypeInfo::kStruct:
        result = (var.AsStructReference().ptr != 0);
        break;
    case TypeInfo::kString: {
        const BSFixedString& str = var.AsStringReference();
        result = (str != BSFixedString::QEmptyString());
        break;
    }
    case TypeInfo::kInt:
        result = (var.GetInt() != 0);
        break;
    case TypeInfo::kFloat: {
        float f = var.GetFloat();
        result = (abs_f_142779a30(f) >= 0.0001f);
        break;
    }
    case TypeInfo::kBool:
        result = var.GetBool();
        break;
    case TypeInfo::kVar: {
        Variable inner = var.AsVar();
        result = IsTrue(inner);
        break;
    }
    default:
        break;
    }
    }
    return result;
}

} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142779a30
