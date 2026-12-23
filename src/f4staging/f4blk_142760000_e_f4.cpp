// src/f4staging/f4blk_142760000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x14276e160
namespace f4m_14276e160 {
extern BSFixedString DAT_14671ea70;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            apObj->IncRef();
    }
    static void Release(T* apObj)
    {
        if (apObj && apObj->DecRef() == 0)
            delete apObj;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pObject);
    }

    T* pObject;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;

    class IComplexType
    {
    public:
        virtual ~IComplexType() {}
        virtual unsigned int GetRawType() const = 0;

        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        volatile long uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    };

    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kArrayStart = 11,
            kArrayEnd = 17,
            kComplexStart = 18
        };

        union Data
        {
            RawType eRawType;
            IComplexType* pComplexType;
            uintptr_t uiRaw;
        };

        TypeInfo() {}
        TypeInfo(RawType aeType) { kData.uiRaw = 0; kData.eRawType = aeType; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType, bool abIsArray);

        RawType GetRawType() const;

        bool IsArray() const
        {
            return (static_cast<unsigned int>(kData.eRawType - 11) <= 6) || ((kData.eRawType & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? (kData.uiRaw & ~uintptr_t(1)) : kData.uiRaw);
        }

        RawType GetRawTypeInline() const
        {
            if (kData.eRawType < kComplexStart)
                return kData.eRawType;
            return static_cast<RawType>(GetComplexType()->GetRawType() + (IsArray() ? 10 : 0));
        }

        Data kData;
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual bool GetScriptObjectType(const BSFixedString& arName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType);

        volatile long uiRefCount;
    };

    template <class T>
    struct TypeTraits
    {
        static TypeInfo GetTypeInfo(IVirtualMachine& arVM);
        static bool TypeMatches(const Variable& akVar, IVirtualMachine& arVM);
    };

    template <>
    inline TypeInfo TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::GetTypeInfo(IVirtualMachine& arVM)
    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spObjType;
        return arVM.GetScriptObjectType(DAT_14671ea70, spObjType)
            ? TypeInfo(spObjType, false)
            : TypeInfo(TypeInfo::kObject);
    }

    // src: PC_PDB_2019 0x14276e160
    template <>
    bool TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(const Variable& akVar, IVirtualMachine& arVM)
    {
        TypeInfo kExpected = GetTypeInfo(arVM);
        TypeInfo::RawType eExpected = kExpected.GetRawTypeInline();
        return akVar.VarType.GetRawType() == eExpected;
    }
}
}   // namespace f4m_14276e160

// @f4 0x14276e380
namespace f4m_14276e380 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

typedef unsigned __int64 BitWord;
class BSBitReader {
public:
  const BitWord *words;
  size_t bitOffset;
  BSBitReader(const void *start, size_t offset)
      : words(static_cast<const BitWord *>(start) + (offset >> 6)),
        bitOffset(offset & 63) {}
  BitWord Read(unsigned width) {
    const size_t end = bitOffset + width;
    BitWord value = words[0] >> bitOffset;
    if (end > 64)
      value += words[1] << (64 - bitOffset);
    bitOffset = end & 63;
    words += end >> 6;
    return value & ((BitWord(1) << width) - 1);
  }
};

namespace BSScript {
class Variable;
class Stack;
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
  static void SkipBitStream(BSBitReader &, unsigned, unsigned);
  void GetStringLiteral(BSFixedString &) const;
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

class Object {
public:
  virtual ~Object();
  virtual void Slot1();
  virtual const BSFixedString &GetTypeName() const;
  long refCount;
};
class ObjectTypeInfo;
template <class T> class SmartPtr {
public:
  T *ptr;
  SmartPtr(const SmartPtr &other) : ptr(0) {
    if (other.ptr) {
      ptr = other.ptr;
      _InterlockedIncrement(&ptr->refCount);
    }
  }
  ~SmartPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
};
template <> class SmartPtr<ObjectTypeInfo> {
public:
  ObjectTypeInfo *ptr;
};

class Variable {
public:
  size_t type;
  size_t value;
  Variable &operator=(const Variable &other);
};
class IVirtualMachine {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual bool GetObjectTypeInfo(const BSFixedString &,
                                 SmartPtr<ObjectTypeInfo> &);
};
class StackFrame {
public:
  char pad0[0x10];
  SmartPtr<Object> spSelf;
  void *pad1;
  unsigned uiInstructionPointer;
  Variable kSelf;
};
struct ScrapArray {
  void *allocator;
  Variable *data;
  unsigned capacity;
  unsigned size;
};
} // namespace BSScript
extern void FUN_1426f0fb0(BSScript::Variable *, const BSScript::Variable *);
inline BSScript::Variable &
BSScript::Variable::operator=(const Variable &other) {
  FUN_1426f0fb0(this, &other);
  return *this;
}
extern bool FUN_1413e3730(const BSScript::Variable *);
extern const BSScript::SmartPtr<BSScript::Object> &
FUN_1426ef0f0(const BSScript::Variable *);
extern const BSScript::Variable &FUN_140c04000();
extern bool FUN_14276e160(const BSScript::Variable *,
                          BSScript::IVirtualMachine &);
extern void FUN_1404de9c0(BSScript::Object *,
                          BSScript::SmartPtr<BSScript::ObjectTypeInfo> &);
extern void FUN_1404dea00(BSScript::ObjectTypeInfo *,
                          BSScript::SmartPtr<BSScript::ObjectTypeInfo> &);
extern bool FUN_140551440(BSScript::ScrapArray *, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x15; }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSScript {
namespace Internal {
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  IVirtualMachine &rkVM;
  void *rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  unsigned uiInstructionDataBitCount;
  const void *pInstructionDataStart;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;

public:
  bool GetFunctionCallInfo(unsigned &areCallType,
                           SmartPtr<ObjectTypeInfo> &arkObjectType,
                           BSFixedString &arsName, Variable &arkSelf,
                           ScrapArray &arkArguments) const;
};

// src: PC_PDB_2019 0x14276e380
bool CodeTasklet::GetFunctionCallInfo(unsigned &areCallType,
                                      SmartPtr<ObjectTypeInfo> &arkObjectType,
                                      BSFixedString &arsName,
                                      Variable &arkSelf,
                                      ScrapArray &arkArguments) const {
  bool bresult = false;
  if (pTopFrame->uiInstructionPointer < uiInstructionDataBitCount) {
    BSBitReader callInstruction(pInstructionDataStart,
                                pTopFrame->uiInstructionPointer);
    unsigned opcode = static_cast<unsigned>(callInstruction.Read(6));
    unsigned numArgs = 0;
    ByteCode::Argument funcNameArg;
    bool skipDest = true;
    switch (opcode) {
    case 0x17: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 0;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              FUN_14276e160(&arkSelf, rkVM) && !FUN_1413e3730(&arkSelf))
            FUN_1404de9c0(FUN_1426ef0f0(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    case 0x18: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 0;
      bresult = ByteCode::Argument::ReadBitStream(
          funcNameArg, callInstruction, ubLocalVarBitCount,
          ubMemberVarBitCount);
      arkSelf = pTopFrame->kSelf;
      SmartPtr<Object> spSelf = pTopFrame->spSelf;
      if (bresult &&
          rkVM.GetObjectTypeInfo(spSelf.ptr->GetTypeName(), arkObjectType) &&
          arkObjectType.ptr) {
        bresult = true;
        FUN_1404dea00(arkObjectType.ptr, arkObjectType);
      } else
        bresult = false;
      break;
    }
    case 0x19: {
      numArgs = static_cast<unsigned>(callInstruction.Read(9));
      areCallType = 1;
      arkSelf = FUN_140c04000();
      ByteCode::Argument sobjectNameArg;
      if (ByteCode::Argument::ReadBitStream(sobjectNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        BSFixedString sobjectName;
        sobjectNameArg.GetStringLiteral(sobjectName);
        if (rkVM.GetObjectTypeInfo(sobjectName, arkObjectType))
          bresult = ByteCode::Argument::ReadBitStream(
              funcNameArg, callInstruction, ubLocalVarBitCount,
              ubMemberVarBitCount);
      }
      break;
    }
    case 0x1c: {
      areCallType = 2;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              FUN_14276e160(&arkSelf, rkVM) && !FUN_1413e3730(&arkSelf))
            FUN_1404de9c0(FUN_1426ef0f0(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    case 0x1d: {
      areCallType = 3;
      numArgs = 1;
      skipDest = false;
      if (ByteCode::Argument::ReadBitStream(funcNameArg, callInstruction,
                                            ubLocalVarBitCount,
                                            ubMemberVarBitCount)) {
        ByteCode::Argument selfArg;
        if (ByteCode::Argument::ReadBitStream(selfArg, callInstruction,
                                              ubLocalVarBitCount,
                                              ubMemberVarBitCount)) {
          bresult = true;
          if (ConvertArgument(selfArg, arkSelf) &&
              FUN_14276e160(&arkSelf, rkVM) && !FUN_1413e3730(&arkSelf))
            FUN_1404de9c0(FUN_1426ef0f0(&arkSelf).ptr, arkObjectType);
        }
      }
      break;
    }
    default:
      bresult = false;
      break;
    }
    if (bresult) {
      if (skipDest)
        ByteCode::Argument::SkipBitStream(callInstruction, ubLocalVarBitCount,
                                          ubMemberVarBitCount);
      ScopedMemoryContext context;
      funcNameArg.GetStringLiteral(arsName);
      FUN_140551440(&arkArguments, numArgs);
      for (unsigned i = 0; bresult && i < numArgs; ++i) {
        ByteCode::Argument funcArg;
        bresult = ByteCode::Argument::ReadBitStream(
                      funcArg, callInstruction, ubLocalVarBitCount,
                      ubMemberVarBitCount) &&
                  ConvertArgument(funcArg, arkArguments.data[i]);
      }
    }
  }
  return bresult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14276e380
