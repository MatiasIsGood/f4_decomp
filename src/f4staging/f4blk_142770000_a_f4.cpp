// src/f4staging/f4blk_142770000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <functional>
#include <intrin.h>

// @f4 0x14277a240
namespace f4m_14277a240 {
extern const char DAT_143081530;

class BSFixedString {
public:
  const char *pString;
  BSFixedString();
  ~BSFixedString();
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  operator bool() const { return pPtr != 0; }
  T *operator->() const { return pPtr; }
  T &operator*() const { return *pPtr; }
  T *get() const { return pPtr; }
};

template <class F> class BSTThreadScrapFunction {
public:
  std::function<F> Functor;
  template <class A> bool operator()(const A &arg) const { return Functor(arg); }
};

namespace BSScript {
class Variable {
public:
  size_t VarType;
  unsigned __int64 uiValue;
};

class Array {
public:
  unsigned uiRefCount;
  size_t ElementType;
  BSSpinLock ElementsLock;
  BSTArrayHeapAllocator ElementsAllocator;
  BSTArrayBase ElementsBase;
  Variable &operator[](unsigned i) const {
    Variable *pdata = static_cast<Variable *>(ElementsAllocator.data);
    return pdata[i];
  }
  unsigned size() const { return ElementsBase.size; }
};

// The array's scoped element lock: holds the array only when there was one to lock.
struct ArrayAutoLock {
  Array *pArray;
  ArrayAutoLock(const BSTSmartPointer<Array> &aspArray) : pArray(0) {
    if (aspArray.pPtr) {
      pArray = aspArray.pPtr;
      pArray->ElementsLock.Lock();
    }
  }
  ~ArrayAutoLock() {
    if (pArray)
      pArray->ElementsLock.Unlock();
  }
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
class CodeTasklet;
}

class ErrorLogger {
public:
  enum Severity { Info, Warning, Error, Fatal };

private:
  friend class Internal::CodeTasklet;
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor,
                       Severity aeSeverity);
};

namespace Internal {
class VirtualMachine;
class Stack;
class StackFrame;

// Q14: stand-in for CachedErrorMessageImpl<lambda_59e0bd90...>: the lambda's
// generated functions cannot be built, so the vptr is stored by address.
class __declspec(novtable) CachedLambdaErrorMessageBase : public ICachedErrorMessage {
public:
  CachedLambdaErrorMessageBase() {
    *reinterpret_cast<const void **>(this) = &DAT_143081530;
  }
};

template <class T>
class __declspec(novtable) CachedLambdaErrorMessage
    : public CachedLambdaErrorMessageBase {
  const T *pFunctor;
  BSFixedString sCache;

public:
  explicit CachedLambdaErrorMessage(const T &aFunctor) : pFunctor(&aFunctor) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};

class CodeTasklet {
public:
  char queryState[16];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;

  int FindArrayElementImpl(
      const BSTSmartPointer<Array> &aspArray, int aStartIndex,
      bool aReverseFind,
      BSTThreadScrapFunction<bool(const Variable &)> aIsTarget);
};

// Q14: the lambda's captures ([&] in the game's source).
struct FindArrayElementCaptures {
  int *pStartIndex;
  bool *pReverseFind;
  const BSTSmartPointer<Array> *pspArray;
  CodeTasklet *pThis;
};

// src: PC_PDB_2019 0x14277a240
int CodeTasklet::FindArrayElementImpl(
    const BSTSmartPointer<Array> &aspArray, int aStartIndex, bool aReverseFind,
    BSTThreadScrapFunction<bool(const Variable &)> aIsTarget) {
  int iresult = -1;
  if (aspArray) {
    ArrayAutoLock lock(aspArray);
    if (aspArray->size() != 0) {
      if (aReverseFind && aStartIndex == -1)
        aStartIndex = aspArray->size() - 1;
      if (aStartIndex >= 0 && static_cast<unsigned>(aStartIndex) < aspArray->size()) {
        int iindex = aStartIndex;
        while (iresult < 0 &&
               (aReverseFind ? iindex >= 0 : static_cast<unsigned>(iindex) < aspArray->size())) {
          if (aIsTarget((*aspArray)[iindex]))
            iresult = iindex;
          if (aReverseFind)
            --iindex;
          else
            ++iindex;
        }
      } else {
        ErrorLogger &logger = rkErrorLogger;
        FindArrayElementCaptures captures = {&aStartIndex, &aReverseFind, &aspArray, this};
        CachedLambdaErrorMessage<FindArrayElementCaptures> error(captures);
        logger.PostCachedError(error, ErrorLogger::Error);
      }
    }
  }
  return iresult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14277a240

// @f4 0x14277a420
namespace f4m_14277a420 {
class BSBitReader {
public:
    void SetPosition(const void* apBase, uint32_t auiBitOffset)
    {
        uint64_t uiWord = static_cast<uint64_t>(auiBitOffset) >> 6;
        uint64_t uiBit = auiBitOffset & 0x3F;
        pPtr = reinterpret_cast<const uint64_t*>(apBase) + uiWord;
        uiBitOffset = uiBit;
    }

    const uint64_t* pPtr;
    uint64_t uiBitOffset;
};

namespace BSScript {

class StackFrame;

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;

    uint8_t pad00[0x60];
    StackFrame* pTopFrame;
};

struct ByteCodeChunk {
    uint32_t uiInstructionDataBitCount;
    uint8_t ubJumpBitCount;
    uint8_t pad05;
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;
    const void* pInstructionDataStart;
};

class IFunction {
public:
    virtual ~IFunction();

    volatile long uiRefCount;
    uint8_t pad0C[0x3C];
    ByteCodeChunk kByteCode;
};

class StackFrame {
public:
    uint8_t pad00[0x10];
    IFunction* pFunction;
    uint8_t pad18[8];
    uint32_t uiIP;
    uint8_t pad24[0x18];
    uint8_t ucValid;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    Stack* pStack;
    uint8_t pad18[0x18];
    StackFrame* pTopFrame;
    uint32_t uiFrameMemoryPage;
    uint8_t ubJumpBitCount;
    uint8_t ubLocalVarBitCount;
    uint8_t ubMemberVarBitCount;
    uint8_t pad3F;
    uint32_t uiInstructionDataBitCount;
    uint32_t pad44;
    const void* pInstructionDataStart;

    void SetupFromStack(BSBitReader& arOutInstructionStream);
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class SmartPtr_14277a420 {
public:
    SmartPtr_14277a420() : m_ptr(0) {}
    ~SmartPtr_14277a420()
    {
        if (m_ptr && _InterlockedDecrement(&m_ptr->uiRefCount) == 0)
            delete m_ptr;
    }
    SmartPtr_14277a420& operator=(T* apPtr)
    {
        if (apPtr) {
            m_ptr = apPtr;
            _InterlockedIncrement(&apPtr->uiRefCount);
        }
        return *this;
    }

    T* m_ptr;
};

// src: PC_PDB_2019 0x14277a420
void BSScript::Internal::CodeTasklet::SetupFromStack(BSBitReader& arOutInstructionStream)
{
    SmartPtr_14277a420<IFunction> pFunction;

    pInstructionDataStart = 0;
    ubJumpBitCount = 0;
    ubLocalVarBitCount = 0;
    ubMemberVarBitCount = 0;
    uiInstructionDataBitCount = 0;
    uiFrameMemoryPage = 0;

    StackFrame* pFrame = pStack->pTopFrame;
    if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
        pTopFrame = pFrame;
    else
        pTopFrame = pFrame;

    if (pFrame == 0 || pFrame->ucValid == 0)
        return;

    pFunction = pFrame->pFunction;

    IFunction* pCodeFunction = pFunction.m_ptr;
    if (pCodeFunction) {
        ByteCodeChunk* pCode = &pCodeFunction->kByteCode;
        if (pCode) {
            const void* pData = pCode->pInstructionDataStart;
            pInstructionDataStart = pData;
            if (pData) {
                ubJumpBitCount = pCode->ubJumpBitCount;
                ubLocalVarBitCount = pCode->ubLocalVarBitCount;
                ubMemberVarBitCount = pCode->ubMemberVarBitCount;
                uiInstructionDataBitCount = pCode->uiInstructionDataBitCount;

                BSBitReader kReader;
                kReader.pPtr = reinterpret_cast<const uint64_t*>(pData) + (pTopFrame->uiIP >> 6);
                kReader.uiBitOffset = pTopFrame->uiIP & 0x3f;
                arOutInstructionStream = kReader;
            }
        }
    }

    uiFrameMemoryPage = pStack->GetPageForFrame(pTopFrame);
}
}   // namespace f4m_14277a420
