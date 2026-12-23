// src/f4staging/f4blk_142770000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142775170
namespace f4m_142775170 {
namespace BSStringPool { class Entry; }
class BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);
void FUN_141b41d70(BSFixedString *, const BSFixedString *);

class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString() { FUN_141b41ca0(this); }
  BSFixedString(const BSFixedString &other) { FUN_141b41d70(this, &other); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

void FUN_14270a120(void *);
void FUN_14270a140(void *);

extern const char DAT_143081218;
extern const char DAT_143081230;
extern const char DAT_143081248;
extern const char DAT_143081260;
extern const char DAT_143081278;

// Cached error message whose vtable is set by address.
struct ErrorMessageBase {
  const void *vtable;
  explicit ErrorMessageBase(const char *vt) {
    FUN_14270a120(this);
    vtable = vt;
  }
  ~ErrorMessageBase() { FUN_14270a140(this); }
};
template <class T> struct ErrorMessage : ErrorMessageBase {
  const T *message;
  BSFixedString cache;
  ErrorMessage(const char *vt, const T &text)
      : ErrorMessageBase(vt), message(&text) {}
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

class BSBitReader;
namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class StructTypeInfo;
class TypeInfo {
public:
  enum RawType { None, String = 2, Integer = 3, ArrayStruct = 0x11 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  bool operator!=(const TypeInfo &other) const {
    return uData.bits != other.uData.bits;
  }
  RawType GetRawType() const;
  StructTypeInfo *GetArrayStructTypeInfo() const;
};
class StructTypeInfo {
public:
  bool HasVariable(const BSFixedString &asName, bool abCheckValid) const;
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
  unsigned GetVariableIndex(const BSFixedString &asName) const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
namespace BSScript {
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
}
extern void FUN_1426f0960(BSScript::Variable *);
inline BSScript::Variable::~Variable() { FUN_1426f0960(this); }
extern const BSFixedString &FUN_1426ef030(BSScript::Variable *);
extern void *FUN_1426ef470(BSScript::Variable *);
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void FUN_142788fb0(const void *self, unsigned int &auiIndex);
extern void *FUN_142704060(void *self, void *apFrame, unsigned int auiIndex,
                           unsigned int auiPageHint);
extern void FUN_142788fd0(const void *self, unsigned int &auiIndex);
extern bool FUN_14276e160(void *akVar, void *arVM);
extern bool FUN_1413e3730(void *self);
extern void *FUN_1426ef0f0(void *self);
extern void FUN_14270ac20(void *apStack, char const *asText, int aeSeverity,
                          char *apOut, unsigned int auiStringSize);
extern void FUN_142788e00(const void *self, class BSFixedString &arsVar);
extern char const *FUN_141b41fe0(BSFixedString const *self);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...);

extern void FUN_14270a8f0(BSScript::ErrorLogger *, const void *, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet;
struct SelfLambda {
  CodeTasklet *self;
};
struct NamedLambda {
  CodeTasklet *self;
  BSFixedString name;
};
struct FindLambda {
  unsigned *index;
  bool *searchForNone;
  CodeTasklet *self;
  Variable *element;
  FindLambda(unsigned *i, bool *s, CodeTasklet *t, Variable *e)
      : index(i), searchForNone(s), self(t), element(e) {}
  const FindLambda *address() const { return this; }
};
struct FindFunc {
  void *storage[3];
  void *callable;
  FindFunc() {}
  FindFunc *address() { return this; }
};
extern FindFunc *FUN_14277ce50(FindFunc *, const FindLambda *);

class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool GetVarForArgument(const ByteCode::Argument &, bool &, bool &, Variable *&) const;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleArrayFindStruct(BSBitReader &, bool);
};

extern int FUN_14277a240(CodeTasklet *, void *, int, bool, FindFunc *);

// @f4-second-body 0x142779240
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
        FUN_14270a8f0(&logger, &msg, 2);
      }
      break;
    default:
      Variable &self = pTopFrame->self;
      if (FUN_14276e160(&self, &rkVM) && !FUN_1413e3730(&self)) {
        Object *obj = *static_cast<Object **>(FUN_1426ef0f0(&self));
        arpVariable = &obj->variables[uivarIndex - 2];
        success = true;
      } else {
        char serrorText[1024];
        FUN_14270ac20(pStack, "Static functions cannot set member variables", 2,
                      serrorText, sizeof serrorText);
        ErrorLogger &logger = rkErrorLogger;
        CachedErrorMessageImpl<char *> msg(serrorText);
        FUN_14270a8f0(&logger, &msg, 2);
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
    FUN_14270a8f0(&logger, &msg, 2);
  }
  return success;
}

// src: PC_PDB_2019 0x142775170
void CodeTasklet::HandleArrayFindStruct(BSBitReader &arArgStream,
                                        bool abReverseFind) {
  ByteCode::Argument arrayArg, destArg, structVarNameArg, elementToFindArg,
      startIndexArg;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(structVarNameArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(elementToFindArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(startIndexArg, arArgStream,
                                         ubLocalVarBitCount,
                                         ubMemberVarBitCount) &&
       ok;
  Variable structVarNameVar, elementToFindVar, startIndexVar;
  if (ok && ConvertArgument(structVarNameArg, structVarNameVar) &&
      ConvertArgument(elementToFindArg, elementToFindVar) &&
      ConvertArgument(startIndexArg, startIndexVar)) {
    if (TypeInfo(TypeInfo::String) != structVarNameVar.VarType) {
      ErrorLogger &logger = rkErrorLogger;
      SelfLambda lambda = {this};
      ErrorMessage<SelfLambda> error(&DAT_143081218, lambda);
      FUN_14270a8f0(&logger, &error, 2);
    } else if (TypeInfo(TypeInfo::Integer) != startIndexVar.VarType) {
      ErrorLogger &logger = rkErrorLogger;
      SelfLambda lambda = {this};
      ErrorMessage<SelfLambda> error(&DAT_143081230, lambda);
      FUN_14270a8f0(&logger, &error, 2);
    } else {
      Variable *parrayVar = 0;
      bool found;
      {
        bool bisState, bisSelf;
        found = GetVarForArgument(arrayArg, bisSelf, bisState, parrayVar);
      }
      if (found) {
        Variable *arrayVar = parrayVar;
        if (arrayVar &&
            arrayVar->VarType.GetRawType() == TypeInfo::ArrayStruct) {
          BSFixedString svarName(FUN_1426ef030(&structVarNameVar));
          StructTypeInfo *info = arrayVar->VarType.GetArrayStructTypeInfo();
          if (info && info->HasVariable(svarName, true)) {
            TypeInfo targetVarType = info->GetVariable(svarName, true);
            bool bsearchForNone = TypeInfo(TypeInfo::None) == elementToFindVar.VarType;
            if (!bsearchForNone && targetVarType != elementToFindVar.VarType) {
              ErrorLogger &logger = rkErrorLogger;
              SelfLambda lambda = {this};
              ErrorMessage<SelfLambda> error(&DAT_143081278, lambda);
              FUN_14270a8f0(&logger, &error, 2);
            } else {
              unsigned ivarIndex = info->GetVariableIndex(svarName);
              int found = FUN_14277a240(this, FUN_1426ef470(arrayVar),
                                        startIndexVar.GetInt(), abReverseFind,
                                        FUN_14277ce50(FindFunc().address(),
                                          FindLambda(&ivarIndex, &bsearchForNone, this, &elementToFindVar).address()));
              SetVariable(destArg, Variable(TypeInfo::Integer, found), false);
            }
          } else {
            NamedLambda lambda = {this, svarName};
            ErrorLogger &logger = rkErrorLogger;
            ErrorMessage<NamedLambda> error(&DAT_143081260, lambda);
            FUN_14270a8f0(&logger, &error, 2);
          }
        } else {
          ErrorLogger &logger = rkErrorLogger;
          SelfLambda lambda = {this};
          ErrorMessage<SelfLambda> error(&DAT_143081248, lambda);
          FUN_14270a8f0(&logger, &error, 2);
        }
      }
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142775170
