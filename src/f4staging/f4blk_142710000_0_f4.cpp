// src/f4staging/f4blk_142710000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142710470
namespace f4m_142710470 {
extern "C" int __cdecl atexit(void (__cdecl* func)(void));

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* pString);
    BSFixedString& operator=(const BSFixedString& rhs);
    void* pData;
};

namespace BSScript {

struct VDescEntry_
{
    BSFixedString kName;
    uint64_t kType;
};

}

extern "C" uint32_t DAT_14671e6f8;
extern "C" BSScript::VDescEntry_ DAT_14671e6e8;
extern "C" void __cdecl DAT_142c074e0(void);
extern "C" uint32_t DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" void __cdecl DAT_142b57d10(void);

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();
    volatile long uiRefCount;
};

namespace Internal {

class NativeFunctionStub : public IFunction
{
public:
    virtual bool GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const;
    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    uint64_t kRetType;
    struct VDescTable_
    {
        const VDescEntry_& GetEntry(unsigned int idx) const;
        VDescEntry_* pEntries;
        uint16_t uiParamCount;
        uint16_t uiTotalEntries;
    } kDescTable;
};

inline const VDescEntry_& NativeFunctionStub::VDescTable_::GetEntry(unsigned int idx) const
{
    if (idx < uiTotalEntries)
        return pEntries[idx];
    if (!(DAT_14671e6f8 & 1))
    {
        DAT_14671e6f8 |= 1;
        new (&DAT_14671e6e8.kName) BSFixedString();
        DAT_14671e6e8.kType = 0;
        *reinterpret_cast<uint32_t*>(&DAT_14671e6e8.kType) = 0;
        atexit(DAT_142c074e0);
    }
    return DAT_14671e6e8;
}

// src: PC_PDB_2019 0x142710470
bool NativeFunctionStub::GetVarNameForStackIndex(unsigned int auiIndex, BSFixedString& asName) const
{
    const bool bValid = auiIndex < kDescTable.uiTotalEntries;
    if (bValid)
    {
        asName = kDescTable.GetEntry(auiIndex).kName;
    }
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
        asName = DAT_1458d4170;
    }
    return bValid;
}

} }
}   // namespace f4m_142710470

// @f4 0x1427107c0
namespace f4m_1427107c0 {
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  long refCount;
  char metadata[0x5c];
  unsigned linkState;
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  char metadata[0x34];
  unsigned linkState : 2;
};
class TypeInfo {
public:
  enum RawType {
    None,
    Object,
    String,
    Integer,
    Float,
    Bool,
    Var,
    Struct,
    ObjectArray = 11,
    StringArray,
    IntegerArray,
    FloatArray,
    BoolArray,
    VarArray
  };
  union Data {
    unsigned __int64 bits;
    RawType raw;
    Data() : bits(0) {}
  };
  Data data;
  TypeInfo(RawType type = None) { data.raw = type; }

  TypeInfo(const BSTSmartPointer<ObjectTypeInfo> &, bool);
  TypeInfo(const BSTSmartPointer<StructTypeInfo> &, bool);
};
class IVirtualMachine {
public:
  struct Dispatch {
    void *first[8];
    bool (*objectType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<ObjectTypeInfo> &);
    void *beforeStruct[10];
    bool (*structType)(IVirtualMachine *, const BSFixedString &,
                       BSTSmartPointer<StructTypeInfo> &);
  } *vtable;
};
bool StringIsArrayType(const char *, BSFixedString &);
bool StringIsStructType(const char *, BSFixedString &);
bool StringAsType(const BSFixedString &, IVirtualMachine &, TypeInfo &);
} // namespace BSScript
extern BSFixedString DAT_14671e838, DAT_14671e840, DAT_14671e850, DAT_14671e860,
    DAT_14671e870, DAT_14671e880;
// src: PC_PDB_2019 0x1427107c0
bool BSScript::StringAsType(const BSFixedString &asType, IVirtualMachine &arVM,
                            TypeInfo &arTypeInfo) {
  bool success = true;
  BSFixedString selementType(asType);
  bool array = StringIsArrayType(asType.QString(), selementType);
  if (selementType == DAT_14671e838)
    arTypeInfo = TypeInfo();
  else if (selementType == DAT_14671e840)
    arTypeInfo = TypeInfo(array ? TypeInfo::StringArray : TypeInfo::String);
  else if (selementType == DAT_14671e850)
    arTypeInfo = TypeInfo(array ? TypeInfo::IntegerArray : TypeInfo::Integer);
  else if (selementType == DAT_14671e860)
    arTypeInfo = TypeInfo(array ? TypeInfo::FloatArray : TypeInfo::Float);
  else if (selementType == DAT_14671e870)
    arTypeInfo = TypeInfo(array ? TypeInfo::BoolArray : TypeInfo::Bool);
  else if (selementType == DAT_14671e880)
    arTypeInfo = TypeInfo(array ? TypeInfo::VarArray : TypeInfo::Var);
  else {
    BSFixedString sobjType(selementType);
    if (StringIsStructType(selementType.QString(), sobjType)) {
      BSTSmartPointer<StructTypeInfo> structType;
      if (arVM.vtable->structType(&arVM, selementType, structType) &&
          structType.ptr && structType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(structType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    } else {
      BSTSmartPointer<ObjectTypeInfo> objType;
      if (arVM.vtable->objectType(&arVM, sobjType, objType) && objType.ptr &&
          objType.ptr->linkState == 3)
        arTypeInfo = TypeInfo(objType, array);
      else {
        arTypeInfo = TypeInfo();
        success = false;
      }
    }
  }
  return success;
}
}   // namespace f4m_1427107c0
