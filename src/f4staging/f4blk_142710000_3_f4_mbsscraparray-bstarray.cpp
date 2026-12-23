// src/f4staging/f4blk_142710000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x142713040
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142713040 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage;

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  const char *pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

extern const char DAT_14307bde0;
extern const char DAT_14307bdf8;
extern const char DAT_14307be10;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline explicit BSScrapArray(unsigned int auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    size = 0;
    InitialReserve(functor, Max(auiReserve, 0), sizeof(T));
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
  __forceinline void push_back(const T &arValue) {
    unsigned int uiIndex = AddUninitialized(
        static_cast<const IAllocatorFunctor &>(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this)),
        capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (static_cast<T *>(data) + uiIndex) T(arValue);
  }
};

template <class K, class V>
struct BSTScatterTableEntry {
  K first;
  V second;
  BSTScatterTableEntry *pNext;
};

template <class K, class V>
class BSTScrapHashMap {
public:
  typedef BSTScatterTableEntry<K, V> Entry;

  static unsigned int Hash(const K &arKey) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64 *>(&arKey), 0);
    return uiHash;
  }
  __forceinline const Entry *Find(const K &arKey) const {
    unsigned int uiHash = Hash(arKey);
    const Entry *pResult = 0;
    if (pEntries) {
      const Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->first.pData == arKey.pData) {
            pResult = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(const K &arKey, V &arValue) const {
    const Entry *pEntry = Find(arKey);
    bool bFound = pEntry != 0;
    if (bFound)
      arValue = pEntry->second;
    return bFound;
  }

  unsigned __int64 uiPad0;
  unsigned int uiPad;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const Entry *pSentinel;
  void *pAllocator;
  const Entry *pEntries;
};

template <class T>
class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

namespace BSScript {
class TypeInfo {
public:
  union Data {
    unsigned __int64 uiBits;
    int iRaw;
    Data() : uiBits(0) {}
  };
  TypeInfo() { data.iRaw = 0; }
  bool operator==(const TypeInfo &arRhs) const { return data.uiBits == arRhs.data.uiBits; }
  Data data;
};

class StructTypeInfo {
public:
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

// Q14: only the slot used is real; 61 slots precede PostCachedError.
class IVirtualMachine {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
  virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
  virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
  virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
  virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
  virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
  virtual void v60();
  virtual void PostCachedError(const ICachedErrorMessage &aMessage, int aeSeverity);
};

bool StringAsType(const BSFixedString &asType, IVirtualMachine &arVM, TypeInfo &arTypeInfo);

namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &aInput, BSFixedString &arString) const;
};

// Q14: stand-in for the CachedErrorMessageImpl<lambda> classes: the lambdas'
// generated functions cannot be built, so the vptr is stored by address.
class __declspec(novtable) CachedLambdaErrorMessageBase : public ICachedErrorMessage {
public:
  explicit CachedLambdaErrorMessageBase(const char *apVtable) {
    *reinterpret_cast<const void **>(this) = apVtable;
  }
};

class __declspec(novtable) CachedLambdaErrorMessage : public CachedLambdaErrorMessageBase {
  const void *pFunctor;
  BSFixedString sCache;

public:
  CachedLambdaErrorMessage(const char *apVtable, const void *apFunctor)
      : CachedLambdaErrorMessageBase(apVtable), pFunctor(apFunctor) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

// Q14: the lambdas' captures ([&] in the game's source).
struct ValidateClosure {
  const BSTSmartPointer<BSScript::StructTypeInfo> &arStructType;
  bool operator()(const BSFixedString &asName, const BSScript::TypeInfo &arType) const {
    return arType == arStructType->GetVariable(asName, true);
  }
};
struct AddClosure;
extern void FUN_1427111e0(const AddClosure *self, BSScrapArray<unsigned int> &arIndices);

struct TypeErrorCaptures {
  const BSFixedString *psVarName;
  const bool *pbIsStruct;
  const BSFixedString *psObjTypeName;
  const BSFixedString *psVarTypeName;
};
struct NameErrorCaptures {
  const BSFixedString *psVarName;
  const bool *pbIsStruct;
  const BSFixedString *psObjTypeName;
};

// src: PC_PDB_2019 0x142713040
bool FUN_142713040(const BSStorage &aInput, const BSScript::Internal::ReadableStringTable &aStringTable,
                   BSScript::IVirtualMachine &arVM, unsigned int auiCount,
                   const BSFixedString &asObjTypeName, bool abIsStruct, bool abParseVars,
                   const BSTScrapHashMap<BSFixedString, unsigned int> &aVarLookup,
                   const ValidateClosure &aValidateTypeFunctor, const AddClosure &aAddTypeFunctor) {
  using BSScript::Internal::CachedLambdaErrorMessage;
  bool bSuccess = true;
  BSScrapArray<unsigned int> varIndiciesA(auiCount);
  for (unsigned int i = 0; bSuccess && i < auiCount; ++i) {
    BSFixedString svarName;
    BSFixedString svarTypeName;
    bSuccess = aStringTable.ReadString(aInput, svarName) &&
               aStringTable.ReadString(aInput, svarTypeName);
    if (bSuccess && abParseVars) {
      unsigned int uiIndex;
      bool bFailed = true;
      if (aVarLookup.GetAt(svarName, uiIndex)) {
        BSScript::TypeInfo kvarType;
        if (BSScript::StringAsType(svarTypeName, arVM, kvarType)) {
          // Q14: the result is bound to a reference.
          const bool &bValid = aValidateTypeFunctor(svarName, kvarType);
          if (!bValid) {
            TypeErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName, &svarTypeName};
            CachedLambdaErrorMessage error(&DAT_14307bde0, &captures);
            arVM.PostCachedError(error, 1);
          } else {
            varIndiciesA.push_back(uiIndex);
            bFailed = false;
          }
        } else {
          TypeErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName, &svarTypeName};
          CachedLambdaErrorMessage error(&DAT_14307bdf8, &captures);
          arVM.PostCachedError(error, 1);
        }
      } else {
        NameErrorCaptures captures = {&svarName, &abIsStruct, &asObjTypeName};
        CachedLambdaErrorMessage error(&DAT_14307be10, &captures);
        arVM.PostCachedError(error, 1);
      }
      if (bFailed)
        varIndiciesA.push_back(0xffffffff);
    }
  }
  if (bSuccess && abParseVars)
    FUN_1427111e0(&aAddTypeFunctor, varIndiciesA);
  return bSuccess;
}
}   // namespace f4m_142713040
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142713400
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142713400 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage;

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  bool operator==(const BSFixedString &aRhs) const {
    return pData == aRhs.pData;
  }

  BSStringPool::Entry *pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(uint32_t auiReserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   Max(auiReserve, 0), sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  static uint32_t Max(uint32_t a, uint32_t b) { return a > b ? a : b; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, capacity, sizeof(T));
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (static_cast<T *>(data) + uiIndex) T(arItem);
  }
};

template <class K, class V> struct BSTScatterTableEntry {
  K first;
  V second;
  BSTScatterTableEntry *pNext;
};

template <class K, class V> class BSTScrapHashMap {
public:
  typedef BSTScatterTableEntry<K, V> Entry;

  __forceinline const Entry *Find(const K &arKey) const {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(
        uiHash, *reinterpret_cast<const unsigned __int64 *>(&arKey), 0);
    const Entry *pResult = 0;
    if (pEntries) {
      const Entry *pEntry = &pEntries[uiHash & (uiCapacity - 1)];
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->first == arKey) {
            pResult = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(const K &arKey, V &arValue) const {
    const Entry *pEntry = Find(arKey);
    bool bFound = pEntry != 0;
    if (bFound)
      arValue = pEntry->second;
    return bFound;
  }

  unsigned __int64 uiPad00;
  unsigned int uiPad08;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const Entry *pSentinel;
  void *pAllocator;
  const Entry *pEntries;
};

template <class T> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

namespace BSScript {
class TypeInfo {
public:
  union {
    unsigned int uiRawType;
    void *pComplexTypeInfo;
  } data;
  TypeInfo() {
    data.pComplexTypeInfo = 0;
    data.uiRawType = 0;
  }
  bool operator==(const TypeInfo &arRhs) const {
    return data.pComplexTypeInfo == arRhs.data.pComplexTypeInfo;
  }
};

class ObjectTypeInfo {
public:
  TypeInfo GetVariable(const BSFixedString &asName, bool abCheckValid) const;
};

class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
};

class IVirtualMachine {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void PostCachedErrorToLogger(const ICachedErrorMessage &arMessage,
                                       int aeSeverity);
};

bool StringAsType(const BSFixedString &asType, IVirtualMachine &arVM,
                  TypeInfo &arTypeInfo);
} // namespace BSScript

extern const char DAT_14307bd98;
extern const char DAT_14307bdb0;
extern const char DAT_14307bdc8;

namespace BSScript {
namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &arInput, BSFixedString &arsString) const;
};

// Q14: the game's three error messages are instances for lambda types, whose
// vtable symbol names source cannot reproduce. The base stores the game's
// vtable by its address.
template <const char *Table>
class __declspec(novtable) StoredErrorMessage : public ICachedErrorMessage {
public:
  __forceinline StoredErrorMessage() {
    *reinterpret_cast<const char **>(this) = Table;
  }
};

template <class T, const char *Table>
class __declspec(novtable) CachedErrorMessageImpl
    : public StoredErrorMessage<Table> {
public:
  explicit CachedErrorMessageImpl(const T &arText) : rMessage(arText) {}

  const T &rMessage;
  BSFixedString sCache;
};
} // namespace Internal
} // namespace BSScript

struct ValidateTypeClosure {
  const BSTSmartPointer<BSScript::ObjectTypeInfo> &spObjTypeInfo;
  bool operator()(const BSFixedString &asName,
                  const BSScript::TypeInfo &arType) const {
    return arType == spObjTypeInfo->GetVariable(asName, true);
  }
};

// The second lambda's body is kept out of line at 0x142710f30.
struct AddTypeClosure {
  void FUN_142710f30(BSScrapArray<uint32_t> &arIndicies) const;
};

struct MissingVariableText {
  const BSFixedString &sName;
  const bool &bIsStruct;
  const BSFixedString &sObjTypeName;
};

struct VariableTypeText {
  const BSFixedString &sName;
  const bool &bIsStruct;
  const BSFixedString &sObjTypeName;
  const BSFixedString &sTypeName;
};

using BSScript::IVirtualMachine;
using BSScript::TypeInfo;
using BSScript::Internal::CachedErrorMessageImpl;
using BSScript::Internal::ReadableStringTable;

// BSScript::Internal::`anonymous namespace'::ReadAndParseVars. Its template
// arguments are two lambdas, so the target keeps its FUN_ name.
// src: PC_PDB_2019 0x142713400
bool FUN_142713400(
    const BSStorage &aInput, const ReadableStringTable &aStringTable,
    IVirtualMachine &arVM, unsigned int auiCount,
    const BSFixedString &asObjTypeName, bool abIsStruct, bool abParseVars,
    const BSTScrapHashMap<BSFixedString, unsigned int> &aVarLookup,
    const ValidateTypeClosure &aValidateTypeFunctor,
    const AddTypeClosure &aAddTypeFunctor) {
  bool bResult = true;
  BSScrapArray<uint32_t> varIndiciesA(auiCount);
  for (unsigned int i = 0; bResult && i < auiCount; ++i) {
    BSFixedString svarName;
    BSFixedString svarTypeName;
    bResult = aStringTable.ReadString(aInput, svarName) &&
              aStringTable.ReadString(aInput, svarTypeName);
    if (bResult && abParseVars) {
      uint32_t uiIndex;
      bool bValid = false;
      if (aVarLookup.GetAt(svarName, uiIndex)) {
        TypeInfo kvarType;
        if (StringAsType(svarTypeName, arVM, kvarType)) {
          bValid = aValidateTypeFunctor(svarName, kvarType);
          if (!bValid) {
            VariableTypeText text = {svarName, abIsStruct, asObjTypeName,
                                     svarTypeName};
            CachedErrorMessageImpl<VariableTypeText, &DAT_14307bd98> message(
                text);
            arVM.PostCachedErrorToLogger(message, 1);
          }
        } else {
          VariableTypeText text = {svarName, abIsStruct, asObjTypeName,
                                   svarTypeName};
          CachedErrorMessageImpl<VariableTypeText, &DAT_14307bdb0> message(
              text);
          arVM.PostCachedErrorToLogger(message, 1);
        }
      } else {
        MissingVariableText text = {svarName, abIsStruct, asObjTypeName};
        CachedErrorMessageImpl<MissingVariableText, &DAT_14307bdc8> message(
            text);
        arVM.PostCachedErrorToLogger(message, 1);
      }
      if (bValid)
        varIndiciesA.push_back(uiIndex);
      else
        varIndiciesA.push_back(0xffffffff);
    }
  }
  if (bResult && abParseVars)
    aAddTypeFunctor.FUN_142710f30(varIndiciesA);
  return bResult;
}
}   // namespace f4m_142713400
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142713df0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142713df0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage;

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }

    static __forceinline const BSFixedString& QEmptyStringInline();

    BSStringPool::Entry* pData;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern void FUN_142b57d10();

__forceinline const BSFixedString& BSFixedString::QEmptyStringInline()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray(unsigned int auiReserve, unsigned int auiSize)
    {
        ScrapArrayFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        size = 0;
        bool bReserved = InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                        Max(auiSize, auiReserve), sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (bReserved && auiSize) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0; i < auiSize; ++i, ++pItem) {
                new (pItem) T;
            }
            size = auiSize;
        }
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem) {
                pItem->~T();
            }
            Deallocate();
            size = 0;
        }
    }
    static unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }
    bool empty() const { return size == 0; }
    T* begin() { T* p = static_cast<T*>(data); if (empty()) p = 0; return p; }
    T* end() { return empty() ? 0 : static_cast<T*>(data) + size; }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    struct const_iterator {
        const_iterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.AtEmpty()) {
                ++it.pEntry;
            }
        }
        return it;
    }
    const_iterator end() const
    {
        const Entry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + uiCapacity;
        }
        return const_iterator(pEnd, pEnd);
    }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class F>
    __forceinline void ForEach(F aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (BSContainer::ForEachResult eResult = BSContainer::kContinue; it != itEnd && eResult == BSContainer::kContinue; ++it) {
            eResult = aFunctor(*it);
        }
    }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
    __forceinline bool GetAt(const K& arKey, V& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->second;
        }
        return bFound;
    }

    __forceinline const Entry* Find(const K& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        const Entry* pResult = 0;
        if (pEntries) {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->first == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    unsigned int uiPad;        // 0x00
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiGood;       // 0x0C
    const Entry* pSentinel;    // 0x10
    void* pAllocator;          // 0x18
    const Entry* pEntries;     // 0x20
};

struct BSTHashMapPad {
    unsigned __int64 uiPad;
};

template <class K, class V>
class BSTHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapPad, public BSTScatterTableBase<K, V> {};

namespace BSScript {
class TypeInfo {
public:
    unsigned __int64 uiData;
};
bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString);

class StructTypeInfo {
public:
    TypeInfo GetVariable(const BSFixedString& asName, bool abCheckValid) const;
};

namespace Internal {
class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;

    __forceinline bool WriteStringInline(BSStorage& arOutput, const BSFixedString& aString) const
    {
        unsigned int uiIndex;
        return pStringMap->GetAt(aString, uiIndex) && WriteSizedInt(uiIndex, arOutput);
    }

    void* pStrings;                                    // 0x00
    BSTHashMap<BSFixedString, unsigned int>* pStringMap;   // 0x08

private:
    bool WriteSizedInt(unsigned int aValue, BSStorage& arOutput) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OrderNamesClosure {
    __forceinline BSContainer::ForEachResult operator()(const BSTScatterTableEntry<BSFixedString, unsigned int>& aEntry) const
    {
        bSuccess = aEntry.second >= auiOffset;
        if (bSuccess) {
            unsigned int uiIndex = aEntry.second - auiOffset;
            bSuccess = uiIndex < arNames.size && arNames[uiIndex] == BSFixedString::QEmptyStringInline();
            if (bSuccess) {
                arNames[uiIndex] = aEntry.first;
            }
        }
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& bSuccess;
    BSScrapArray<BSFixedString>& arNames;
    const unsigned int& auiOffset;
};

struct VariableTypeClosure {
    const BSTSmartPointer<BSScript::StructTypeInfo>& apObjTypeInfo;
};

struct BSTArrayIterator {
    BSTArrayIterator(BSFixedString* apItem) : pItem(apItem) {}
    BSFixedString* pItem;
};

static __forceinline bool WriteVarEntry(BSStorage& arOutput,
                                        const BSScript::Internal::WritableStringTable& arStringTable,
                                        const VariableTypeClosure& aGetType, const BSFixedString& asName)
{
    BSScript::TypeInfo type = aGetType.apObjTypeInfo->GetVariable(asName, true);
    bool bWritten = arStringTable.WriteString(arOutput, asName);
    BSFixedString sType;
    BSScript::TypeAsString(type, sType);
    return bWritten && arStringTable.WriteStringInline(arOutput, sType);
}

// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda> (BSScriptUtilities.cpp). The template
// argument is the aGetType lambda, so the target keeps its FUN_ name; the lambda and the ForEach visitor are inlined.
// src: PC_PDB_2019 0x142713df0
bool FUN_142713df0(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStringTable,
                   const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash, unsigned int auiOffset,
                   const VariableTypeClosure& aGetType)
{
    BSScrapArray<BSFixedString> orderedNamesA(arVariableHash.size(), arVariableHash.size());
    bool bSuccess = true;
    OrderNamesClosure orderNames = {bSuccess, orderedNamesA, auiOffset};
    arVariableHash.ForEach(orderNames);

    if (bSuccess) {
        for (BSTArrayIterator itName = orderedNamesA.begin(), itEnd = orderedNamesA.end(); itName.pItem != itEnd.pItem; ++itName.pItem) {
            bSuccess = WriteVarEntry(arOutput, arStringTable, aGetType, *itName.pItem);
            if (!bSuccess) {
                break;
            }
        }
    }
    return bSuccess;
}
}   // namespace f4m_142713df0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
