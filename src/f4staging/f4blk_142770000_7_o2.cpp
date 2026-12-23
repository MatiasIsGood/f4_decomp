// src/f4staging/f4blk_142770000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <string.h>

// @f4 0x1427772e0
namespace f4m_1427772e0 {
class BSBitReader;
extern void FUN_141b41e60(BSFixedString __unaligned *) throw();
extern void *FUN_141b13f70(ScrapHeap *, size_t, size_t);

namespace BSScript {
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
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned,
                            unsigned) throw();
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      FUN_141b41e60(reinterpret_cast<BSFixedString __unaligned *>(cValBuffer));
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  union {
    size_t bits;
    unsigned raw;
  } uData;
  TypeInfo() {
    uData.bits = 0;
    uData.raw = 0;
  }
};
class Variable {
  TypeInfo varType;
  size_t value;
  void Cleanup() throw();

public:
  Variable() : value(0) {}
  ~Variable() { Cleanup(); }
};

namespace Internal {
class CodeTasklet;
}
} // namespace BSScript
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods DAT_143081708, DAT_1430816c8, DAT_143081688;

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    return static_cast<T *>(
        FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(),
                      n * sizeof(T), __alignof(T)));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};

struct MemberLookup {
  BSScript::ByteCode::Argument &member;
  BSScript::Internal::CodeTasklet *tasklet;
};
struct LockMember {};
struct UnlockMember {};
inline FunctionMethods *tableOf(const MemberLookup &) { return &DAT_143081688; }
inline FunctionMethods *tableOf(const LockMember &) { return &DAT_1430816c8; }
inline FunctionMethods *tableOf(const UnlockMember &) { return &DAT_143081708; }
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> class BSTThreadScrapFunction {
public:
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
namespace BSScript {
namespace Internal {
class CodeTasklet {
  void *queryState[2];
  class Stack *pStack;
  class VirtualMachine &rkVM;
  class ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  class StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const throw();
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar &, const LockFunc &,
                   const LockFunc &) throw();
  void HandleStructSet(BSBitReader &) throw();
};
// src: PC_PDB_2019 0x1427772e0
void CodeTasklet::HandleStructSet(BSBitReader &arArgStream) throw() {
  ByteCode::Argument structVarArg, memberArg, sourceArg;
  bool valid = true;
  valid = ByteCode::Argument::ReadBitStream(structVarArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(memberArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  valid = ByteCode::Argument::ReadBitStream(sourceArg, arArgStream,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount) &&
          valid;
  Variable source;
  if (valid && ConvertArgument(sourceArg, source)) {
    MemberLookup capture = {memberArg, this};
    const LockFunc unlock = LockFunc(UnlockMember());
    const LockFunc lock = LockFunc(LockMember());
    SetVariable(structVarArg, source, false, GetDestVar(capture), lock, unlock);
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427772e0

// @f4 0x142777a60
namespace f4m_142777a60 {
struct BSScript_TypeInfo {
    unsigned int eRawType;
};

struct BSScript_VarType {
    union {
        BSScript_TypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } uData;
};

struct BSScript_Variable {
    BSScript_VarType VarType;
    unsigned __int64 uiValue;
};

struct BSScript_ByteCode_Argument;
struct BSScript_Internal_CodeTasklet;
struct BSThreadScrapFunction_void_Var;
struct BSThreadScrapFunction_pVar_Var;

bool FUN_142778d10(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* arg, BSScript_Variable* pVariable);
bool FUN_142777850(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* destArg, BSScript_Variable* pVariable, bool bIsLocal, BSThreadScrapFunction_pVar_Var* p_aGetDestVar, BSThreadScrapFunction_void_Var* p_aLockFunc, BSThreadScrapFunction_void_Var* p_aUnlockFunc);
void FUN_1426f0960(BSScript_Variable* pVariable);

bool FUN_142777a60(BSScript_Internal_CodeTasklet* pThis, const BSScript_ByteCode_Argument* destArg, const BSScript_ByteCode_Argument* srcArg, bool bIsLocal, BSThreadScrapFunction_pVar_Var* p_aGetDestVar, BSThreadScrapFunction_void_Var* p_aLockFunc, BSThreadScrapFunction_void_Var* p_aUnlockFunc)
{
    BSScript_Variable value;
    value.VarType.uData.pComplexTypeInfo = 0;
    value.VarType.uData.eRawType = 0;
    value.uiValue = 0;
    bool ok = FUN_142778d10(pThis, srcArg, &value);
    if (ok)
    {
        ok = FUN_142777850(pThis, destArg, &value, bIsLocal, p_aGetDestVar, p_aLockFunc, p_aUnlockFunc);
    }
    FUN_1426f0960(&value);
    return ok;
}
}   // namespace f4m_142777a60
