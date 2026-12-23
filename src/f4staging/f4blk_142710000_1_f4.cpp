// src/f4staging/f4blk_142710000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1427114f0
namespace f4m_1427114f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct StreamBuffer
    {
        size_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual int Write(unsigned __int64, const unsigned char*) = 0;

    unsigned int uiRefCount;                      // 0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> BSStorageDefs::ErrorCode Write(T akValue);

    template <class T> __forceinline int WriteData(T akValue)
    {
        int eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (!eError) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pHead) = akValue;
                pBuffer->pHead += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&akValue));
        }
        return eError;
    }
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        Attach(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
            delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

private:
    void Attach(T* const& pOther)
    {
        if (pPtr != pOther) {
            if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0) {
                delete pPtr;
            }
            pPtr = pOther;
            if (pPtr) {
                _InterlockedIncrement(&pPtr->iRefCount);
            }
        }
    }

    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class E> class BSTScatterTableScrapAllocator;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class K, class V, class Storage, class Hash, class Alloc, int N>
struct BSTScatterTableTraits;

extern char DAT_1438bd5b8[];   // scatter table sentinel

template <class Traits>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase() :
        uiCapacity(0), uiFree(0), uiGood(0), pSentinel(DAT_1438bd5b8),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0)
    {}

    unsigned int uiPad;      // 0x00
    unsigned int uiCapacity; // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiGood;     // 0x0C
    const void* pSentinel;   // 0x10
    ScrapHeap* pScrapHeap;   // 0x18
    void* pEntries;          // 0x20

protected:
    ~BSTScatterTableBase();
};

struct BSTScrapHashMapPad
{
    unsigned __int64 uiPad;
};

template <class Key, class Value>
class BSTScrapHashMap :
    public BSTScrapHashMapPad,
    public BSTScatterTableBase<BSTScatterTableTraits<
        Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& arOutMemberVariableHash,
                             bool abIncludeParents) const;
        unsigned int GetVariableCount() const;
        bool IsLinked() const { return eLinkedValid == 3; }
        unsigned int GetOwnVariableCount() const { return uiVariableCount; }

        volatile long iRefCount;                         // 0x08
        BSFixedString sName;                             // 0x10
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo; // 0x18
        char pad20[0x20];                                // 0x20
        unsigned int eLinkedValid : 2;                   // 0x40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
    };

    namespace Internal
    {
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;
        };
    }
}

struct VariableTypeClosure
{
    VariableTypeClosure(const BSTSmartPointer<BSScript::ObjectTypeInfo>& arType) : apObjTypeInfo(arType) {}
    const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo;
};

// The fifth argument points to the variable type visitor captured on the stack.
extern bool FUN_142714140(BSStorage& arOutput, const BSScript::Internal::WritableStringTable& arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int>& arVariableHash,
                          unsigned int auiParentCount, const VariableTypeClosure& arGetType);

struct WriteTypeClosure
{
    bool& bSuccess;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSStorage& rStorage;
};

// The visitor receives its captures in the first argument, followed by the name and type.
// src: PC_PDB_2019 0x1427114f0
BSContainer::ForEachResult FUN_1427114f0(WriteTypeClosure* apClosure, const BSFixedString& asTypeName,
                                         const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjTypeInfo)
{
    apClosure->bSuccess = apClosure->bSuccess &&
        apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);

    BSTSmartPointer<BSScript::ObjectTypeInfo> pParent = apObjTypeInfo->pParentTypeInfo;
    if (pParent.get()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, pParent->sName);
    } else {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStringTable.WriteString(apClosure->rStorage, BSFixedString::QEmptyString());
    }

    if (apObjTypeInfo->IsLinked()) {
        apClosure->bSuccess = apClosure->bSuccess &&
            apClosure->rStorage.Write<unsigned int>(apObjTypeInfo->GetOwnVariableCount()) == BSStorageDefs::kNone;
        if (apClosure->bSuccess) {
            BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
            apObjTypeInfo->GetVariableHash(variableHash, false);
            apClosure->bSuccess = FUN_142714140(apClosure->rStorage, apClosure->rStringTable, variableHash,
                                                pParent.get() ? pParent->GetVariableCount() : 0,
                                                VariableTypeClosure(apObjTypeInfo));
        }
    } else {
        apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.WriteData<unsigned int>(0) == 0;
    }
    return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_1427114f0

// @f4 0x142711780
namespace f4m_142711780 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64, const unsigned char *) = 0;

  unsigned int uiRefCount;                     // 0x08
  BSStorageDefs::StreamBuffer *upStreamBuffer; // 0x10
  bool UseStreamBuffer;                        // 0x18

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  // header template (Write<unsigned int> kept out of line at 0x1404447e0; MSVC inlines it at one call here)
  template <class T> BSStorageDefs::ErrorCode Write(T akValue) {
    BSStorageDefs::ErrorCode eError;
    if (UseStreamBuffer && upStreamBuffer) {
      eError = PrepareStreamBuffer(sizeof(T));
      if (!eError) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<T *>(pBuffer->pHead) = akValue;
        pBuffer->pHead += sizeof(T);
      }
    } else {
      eError = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&akValue));
    }
    return eError;
  }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class E> class BSTScatterTableScrapAllocator;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class K, class V, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits;

extern char DAT_1438bd5b8[]; // scatter table sentinel

template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase()
      : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(DAT_1438bd5b8),
        pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}
  unsigned int uiPad;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  const void *pSentinel;
  ScrapHeap *pScrapHeap;
  void *pEntries;

protected:
  ~BSTScatterTableBase();
};
struct BSTScrapHashMapPad {
  unsigned __int64 uiPad;
};
template <class Key, class Value>
class BSTScrapHashMap
    : public BSTScrapHashMapPad,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

namespace BSScript {
// PDB: bsscript/bsscriptstructtypeinfo.h, 0x70 bytes (fields this function touches)
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int> &arOutMemberVariableHash) const;
  unsigned int iRefCount;                                    // BSIntrusiveRefCounted (IComplexType)
  BSFixedString sName;                                       // 0x10
  void *pContainingObjTypeInfo;                              // 0x18: BSTSmartPointer<ObjectTypeInfo>
  struct : BSTArrayHeapAllocator, BSTArrayBase {} Variables; // 0x20: BSTArray<StructVar> (nested type: layout only)
  char VarNameIndexMap[0x30];                                // 0x38: BSTHashMap<BSFixedString, unsigned int>
  int eLinkedValid;                                          // 0x68: LinkValidState (3 = linked)
};
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
}
}

template <class T> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

// the inner lambda of SortAndWriteVarEntries<lambda_3074a605> captures the struct type by reference
struct VariableTypeClosure {
  const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo;
};
// BSScript::Internal::`anonymous namespace'::SortAndWriteVarEntries<lambda_3074a605>
extern bool FUN_142713df0(BSStorage &arOutput, const BSScript::Internal::WritableStringTable &arStrings,
                          const BSTScrapHashMap<BSFixedString, unsigned int> &arVariableHash, unsigned int auiParentCount,
                          const VariableTypeClosure &arGetType);

// captures of lambda_0a851708 (BSScriptUtilities.cpp), in capture order
struct WriteTypeClosure {
  bool &bSuccess;
  const BSScript::Internal::WritableStringTable &rStringTable;
  BSStorage &rStorage;
};

// <lambda_0a85170852a15ac57c5d1fca0283d6a4>::operator(), written as a plain function over its closure
// src: PC_PDB_2019 0x142711780
BSContainer::ForEachResult FUN_142711780(WriteTypeClosure *apClosure, const BSFixedString &asTypeName,
                                         const BSTSmartPointer<BSScript::StructTypeInfo> &apStructTypeInfo) {
  apClosure->bSuccess = apClosure->bSuccess && apClosure->rStringTable.WriteString(apClosure->rStorage, asTypeName);
  if (apStructTypeInfo->eLinkedValid == 3) {
    apClosure->bSuccess = apClosure->bSuccess &&
                          apClosure->rStorage.Write<unsigned int>(apStructTypeInfo->Variables.size) == BSStorageDefs::kNone;
    if (apClosure->bSuccess) {
      BSTScrapHashMap<BSFixedString, unsigned int> variableHash;
      apStructTypeInfo->GetVariableHash(variableHash);
      VariableTypeClosure getType = {apStructTypeInfo};
      apClosure->bSuccess = FUN_142713df0(apClosure->rStorage, apClosure->rStringTable, variableHash, 0, getType);
    }
  } else {
    apClosure->bSuccess = apClosure->bSuccess && apClosure->rStorage.Write<unsigned int>(0) == BSStorageDefs::kNone;
  }
  return apClosure->bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_142711780

// @f4 0x142711ef0
namespace f4m_142711ef0 {
// <lambda_f85adb581cccb68194607cd78f76c131>::operator()
// src: PC_PDB_2019 0x142711ef0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

class BSStorage;

namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() : uiRawType(0) {}
    unsigned __int64 uiRawType;
};

bool TypeAsString(const TypeInfo& arType, BSFixedString& arString);

class ObjectTypeInfo
{
public:
    TypeInfo GetVariable(const BSFixedString& arName, bool abIncludeParents) const;
};

namespace Internal {
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arString) const;
};
}

}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct TypeHolder_142711ef0
{
    BSTSmartPointer<BSScript::ObjectTypeInfo> spType;
};

struct Lambda_142711ef0
{
    bool& rbSuccess;
    BSStorage& rStorage;
    TypeHolder_142711ef0* const& rpHolder;
    const BSScript::Internal::WritableStringTable& rStringTable;
    BSContainer::ForEachResult operator()(const BSFixedString& arName) const;
};

BSContainer::ForEachResult Lambda_142711ef0::operator()(const BSFixedString& arName) const
{
    BSScript::TypeInfo kType = rpHolder->spType->GetVariable(arName, true);
    const BSScript::Internal::WritableStringTable& kTable = rStringTable;
    BSStorage& kStorage = rStorage;
    bool bResult = kTable.WriteString(kStorage, arName);
    {
        BSFixedString kTypeName;
        BSScript::TypeAsString(kType, kTypeName);
        bResult = bResult && kTable.WriteString(kStorage, kTypeName);
    }
    rbSuccess = bResult;
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_142711ef0
