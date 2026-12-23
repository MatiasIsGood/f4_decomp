// src/f4staging/f4blk_142700000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray_inst.h"

// @f4 0x14270f340
namespace f4m_14270f340 {
// The allocator registry and the state word consulted before it is used.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Engine allocator helpers used by the lazy construction path.
void FUN_141b0f450(void* registry, void* state);
void* FUN_141b0e470(void* registry);
void* FUN_141b13f70(void* allocator, uint32_t size, uint32_t alignment);
void* FUN_142714bf0(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct LazySingleton {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* FUN_14270f340();
};

void* LazySingleton::FUN_14270f340() {
    if (!instance) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* allocator = FUN_141b0e470(&DAT_1438cc980);
        const uint32_t bytes = 0x38;
        void* block = FUN_141b13f70(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? FUN_142714bf0(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace f4m_14270f340

// @f4 0x14270f3e0
namespace f4m_14270f3e0 {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    void FUN_141b41ca0();
    void FUN_141b41e60();

private:
    const void* entry; // src: reasoned from the interned string handle
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess }; // src: reasoned from the read result
class StreamBuffer;
}

// src: PC_PDB_2019 0x14270f3e0
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0; // src: reasoned from the storage interface
    virtual uint64_t GetPosition() const = 0;
    virtual void Seek(uint64_t position) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, void* buffer) const = 0;

private:
    long refCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

class ScrapHeap;
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern const char DAT_1438bd5b8;

// src: PC_PDB_2019 0x141b0e470
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton(bool initialized)
    {
        if (!initialized)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 0x142708740
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry, int Alignment> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator>
struct BSTScatterTableTraits;

template <class Key, class Value> class BSTScrapHashMap;

template <class Traits> class BSTScatterTableBase {
    template <class Key, class Value> friend class BSTScrapHashMap;
protected:
    explicit BSTScatterTableBase(bool initialized) :
        capacity(0), freeCount(0), nextFree(0), endSentinel(&DAT_1438bd5b8)
    {
        ScrapHeap* heap = MemoryManager::GetSingleton(initialized).GetThreadScrapHeap();
        entries = 0;
        scrapHeap = heap;
    }

    void FUN_142708740();

private:
    unsigned int growThreshold; // src: reasoned from the table state
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const void* endSentinel;
    ScrapHeap* scrapHeap;
    void* entries;
};

template <class Key, class Value>
class BSTScrapHashMap {
public:
    BSTScrapHashMap() : table(DAT_1438cce00 == 2) {}
    void Release() { table.FUN_142708740(); }

private:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<Key>,
                                 BSTScatterTableScrapAllocator<Entry, 8> > Traits;
    void* unk00;
    BSTScatterTableBase<Traits> table;
};

struct BSTSmartPointerIntrusiveRefCount; // src: PC_PDB_2019 0x14270f340

// src: PC_PDB_2019 0x14270f340
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    void Reset() { pointer = 0; }

    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned from the intrusive pointer layout
};

namespace BSScript {

// src: PC_PDB_2019 0x1426f42d0
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& variables,
                         bool includeParents) const;

    bool IsLinked() const { return linkState == kLinked; } // src: reasoned from the link-state check

    long refCount;

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
    BSFixedString documentation;
    BSFixedString initialState;
    void* unk30;
    void* unk38;
    enum { kLinked = 3 };
    unsigned int linkState : 2;
};

class ICachedErrorMessage;
void FUN_14270a140(ICachedErrorMessage* message);
extern const void* const DAT_14307bc10;

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    void FUN_14270a120();
    void Release() { FUN_14270a140(this); }

protected:
    const void* const* dispatch; // src: reasoned from the message interface layout
};

// src: PC_PDB_2019 0x14270f3e0
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name,
                                     BSTSmartPointer<ObjectTypeInfo>& type) = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot60() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
                                         unsigned int severity) const = 0;

private:
    long refCount;
};

namespace Internal {

// src: PC_PDB_2019 0x14270e130
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& input, BSFixedString& string) const;
};

// src: PC_PDB_2019 0x14270f3e0
class ReadableTypeTable {
    class SaveTypeInfo;
    typedef BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo> > SaveTypeMap;

    SaveTypeMap* pSaveTypeInfo;
    SaveTypeMap& GetSaveTypeInfo();
    bool ReadObjTable(const BSStorage& aInput, const ReadableStringTable& aStringTable,
                      IVirtualMachine& arVM, unsigned int auiCount);
};

// src: reasoned from the missing-type message captures
struct MissingObjectType {
    const BSFixedString* name;
};

class MissingObjectTypeMessage : public ICachedErrorMessage {
public:
    void Initialize(const MissingObjectType& format)
    {
        FUN_14270a120();
        dispatch = &DAT_14307bc10;
        formatter = &format;
        message.FUN_141b41ca0();
    }

    void Release()
    {
        message.FUN_141b41e60();
        ICachedErrorMessage::Release();
    }

private:
    const MissingObjectType* formatter;
    BSFixedString message;
};

// src: reasoned from the variable parser's callback captures
struct ValidateObjectVariable {
    const BSTSmartPointer<ObjectTypeInfo>* loadedType;
};

template <class SaveTypeMap> struct AddObjectVariable {
    const BSFixedString& parentName;
    SaveTypeMap& saveTypes;
    const BSFixedString& objectName;
};

typedef BSTScrapHashMap<BSFixedString, unsigned int> VariableLookup;

bool FUN_142713400(const BSStorage& input, const ReadableStringTable& strings, IVirtualMachine& vm,
                   unsigned int count, const BSFixedString& name, bool isStruct, bool typeIsLinked,
                   const VariableLookup& vars, const ValidateObjectVariable& validate,
                   const void* add);

// src: PC_PDB_2019 0x14270f3e0
bool ReadableTypeTable::ReadObjTable(const BSStorage& aInput,
                                     const ReadableStringTable& aStringTable,
                                     IVirtualMachine& arVM, unsigned int auiCount)
{
    SaveTypeMap& saveTypes = GetSaveTypeInfo();
    bool success = true;
    for (unsigned int index = 0; success && index < auiCount; ++index)
    {
        BSFixedString sobjTypeName;
        BSTSmartPointer<ObjectTypeInfo> ploadedObjType;
        // src: reasoned from the fields read after the object name
        struct ObjectTypeHeader {
            BSFixedString parentName;
            unsigned int variableCount;
        } header;
        BSFixedString& sparentTypeName = header.parentName;
        unsigned int& storedCount = header.variableCount;
        unsigned int varCount = 0;
        sobjTypeName.FUN_141b41ca0();
        sparentTypeName.FUN_141b41ca0();
        const bool headerRead = aStringTable.ReadString(aInput, sobjTypeName) &&
                                aStringTable.ReadString(aInput, sparentTypeName) &&
                                aInput.Read(sizeof(storedCount), &storedCount) == BSStorageDefs::kSuccess;
        if (headerRead)
            varCount = storedCount;

        ploadedObjType.Reset();
        success = arVM.GetScriptObjectType(sobjTypeName, ploadedObjType) &&
                  ploadedObjType.get() && ploadedObjType->IsLinked();

        // src: reasoned from the shared state of variable validation and lookup
        struct VariableReadState {
            ValidateObjectVariable validate;
            VariableLookup lookup;
        } variableState;
        VariableLookup& varLookup = variableState.lookup;
        if (!success)
        {
            // src: reasoned from the message and its formatter capture
            struct MissingObjectTypeReport {
                MissingObjectTypeMessage message;
                MissingObjectType formatter;
            } report;
            report.formatter.name = &sobjTypeName;
            report.message.Initialize(report.formatter);
            arVM.PostCachedErrorToLogger(report.message, 1);
            report.message.Release();
        }
        else
        {
            ploadedObjType->GetVariableHash(varLookup, false);
        }

        variableState.validate.loadedType = &ploadedObjType;
        AddObjectVariable<SaveTypeMap> addFunctor = {sparentTypeName, saveTypes, sobjTypeName};
        success = headerRead &&
                  FUN_142713400(aInput, aStringTable, arVM, varCount, sobjTypeName, false, success,
                                varLookup, variableState.validate, &addFunctor);
        varLookup.Release();
        ploadedObjType.Release();
        sparentTypeName.FUN_141b41e60();
        sobjTypeName.FUN_141b41e60();
    }
    return success;
}

}
}
}   // namespace f4m_14270f3e0

// @f4 0x14270f660
namespace f4m_14270f660 {
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern char DAT_1438bd5b8;
extern const void *DAT_14307bc28[];
class BSStorage {
public:
  struct Methods {
    void *prefix[4];
    unsigned (*Read)(const BSStorage *, unsigned, void *);
  } *methods;
};
namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  volatile long refCount;
  long DecRef() { return _InterlockedDecrement(&refCount); }
  char structMetadata[0x68 - 12];
  unsigned eLinkedValid;
};
struct StructPointer {
  StructTypeInfo *ptr;
  StructPointer() : ptr(0) {}
  void Release() {
    StructTypeInfo *type = ptr;
    if (type && type->DecRef() == 0)
      delete type;
  }
};
struct ErrorMessage {
  const void **methods;
  const BSFixedString **capture;
  BSFixedString cache;
};
extern void FUN_14270a120(ErrorMessage *);
extern void FUN_14270a140(ErrorMessage *);
class IVirtualMachine {
public:
  struct Methods {
    void *prefix[19];
    bool (*GetStruct)(IVirtualMachine *, const BSFixedString &,
                      StructPointer &);
    void *misc[41];
    void (*Trace)(IVirtualMachine *, const ErrorMessage &, unsigned);
  } *methods;
};
namespace Internal {
class ReadableStringTable {
public:
  bool ReadString(const BSStorage &, BSFixedString &) const;
};
struct VariableTable {
  struct Table {
    unsigned policy, capacity, freeCount, lastFree;
    void *sentinel;
    ScrapHeap *heap;
    void *entries;
    Table()
        : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_1438bd5b8),
          heap(MemoryManager::Instance().GetThreadScrapHeap()), entries(0) {}
    void FUN_142708740();
  };
  void *mapPolicy;
  Table table;
  void Release() { table.FUN_142708740(); }
};
extern void FUN_14271a260(const StructTypeInfo *, VariableTable &);
struct SaveMap;
struct ValidateVariables {
  StructPointer &type;
};
struct AddVariables {
  SaveMap &map;
  const BSFixedString &name;
};
extern bool FUN_142713040(const BSStorage &, const ReadableStringTable &,
                          IVirtualMachine &, unsigned, const BSFixedString &,
                          bool, bool, const VariableTable &,
                          const ValidateVariables &, const AddVariables &);
class ReadableTypeTable {
  SaveMap *pSaveTypeInfo;
  SaveMap &FUN_14270f340();
  bool ReadStructTable(const BSStorage &, const ReadableStringTable &,
                       IVirtualMachine &, unsigned);
};
// src: PC_PDB_2019 0x14270f660
bool ReadableTypeTable::ReadStructTable(const BSStorage &aInput,
                                        const ReadableStringTable &aStringTable,
                                        IVirtualMachine &arVM,
                                        unsigned auiCount) {
  SaveMap &types = FUN_14270f340();
  bool ok = true;
  for (unsigned i = 0; ok && i < auiCount; ++i) {
    unsigned count = 0;
    BSFixedString sstructTypeName;
    FUN_141b41ca0(&sstructTypeName);
    unsigned storedCount;
    bool read =
        aStringTable.ReadString(aInput, sstructTypeName) &&
        aInput.methods->Read(&aInput, sizeof(storedCount), &storedCount) == 0;
    if (read)
      count = storedCount;
    StructPointer ploadedStructType;
    bool linked =
        arVM.methods->GetStruct(&arVM, sstructTypeName, ploadedStructType) &&
        ploadedStructType.ptr && ploadedStructType.ptr->eLinkedValid == 3;
    VariableTable varLookup;
    if (!linked) {
      const BSFixedString *name = &sstructTypeName;
      ErrorMessage message;
      FUN_14270a120(&message);
      message.methods = DAT_14307bc28;
      message.capture = &name;
      FUN_141b41ca0(&message.cache);
      arVM.methods->Trace(&arVM, message, 1);
      FUN_141b41e60(&message.cache);
      FUN_14270a140(&message);
    } else
      FUN_14271a260(ploadedStructType.ptr, varLookup);
    ValidateVariables validateFunctor = {ploadedStructType};
    AddVariables addFunctor = {types, sstructTypeName};
    ok = read &&
         FUN_142713040(aInput, aStringTable, arVM, count, sstructTypeName, true,
                       linked, varLookup, validateFunctor, addFunctor);
    varLookup.Release();
    ploadedStructType.Release();
    FUN_141b41e60(&sstructTypeName);
  }
  return ok;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14270f660

// @f4 0x14270fa10
namespace f4m_14270fa10 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_14270fa10(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14270fa10

// @f4 0x14270fa30
namespace f4m_14270fa30 {
uint64_t FUN_1427151a0(uint64_t);
uint64_t FUN_141b14580(uint64_t, uint64_t);
uint64_t FUN_1427150d0(uint64_t);

void FUN_14270fa30(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        FUN_1427150d0(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        FUN_141b14580(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value501 == 0)) {
        FUN_1427151a0(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        FUN_141b14580(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    }
}
}   // namespace f4m_14270fa30

// @f4 0x14270faa0
namespace f4m_14270faa0 {
// src: PC_PDB_2019 0x14270faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, template argument and layout names of the
// stand-in types; the typedef names in the scatter-table traits and the local name for the object map are
// ours; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

class ScrapHeap;

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (class BSFixedString, its member, the
// constructors, the destructor and QString; the kit's BSFixedString.h is flag-only and declares no member,
// so this private stand-in carries the PDB's)
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arString) throw();
    BSFixedString(const char* apString);
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

    // src: PDB 1.10.155 (function templates CRC, with the local uiCRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>) throw()
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue) throw()
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() throw() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() throw() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const throw() { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    const TKey& QKey() const { return Key; }
    const TValue& QValue() const { return Value; }

    TKey Key;
    TValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: the member and the static member)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    static const bool bAllocatorFreeMemoryOnClearC;

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits, the static member; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;

    static const bool bFreeMemoryOnClearC;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the nested functor and
// the member template SetAtIfNotPresent; the typedef names are ours)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPreviousValueFunctor>
    int SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                          TPreviousValueFunctor& arPreviousValueHandler) throw();

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table member, Rehash and
// SetAtIfNotPresentImpl; the typedef names are ours)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::LookupType KeyType;
    typedef typename TTraits::StoredType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    EntryType* pTable;

protected:
    template <class TPreviousValueFunctor>
    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValue) throw()
    {
        const unsigned int uiHash = this->Hash(aKey);
        int iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (iResult == 0)
        {
            Rehash();
            iResult = this->SetAtIfNotPresent(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return iResult == 1;
    }

    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue) throw()
    {
        NoOpPreviousValueFunctor functor;
        return SetAtIfNotPresentImpl<NoOpPreviousValueFunctor>(aKey, aValue, functor);
    }

private:
    void Rehash() throw();
};

template <class TTraits>
template <class TPreviousValueFunctor>
int BSTScatterTableKernel<TTraits>::SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
                                                       TPreviousValueFunctor& arPreviousValueHandler) throw()
{
    // the game's kept copy (0x142713940, 368 bytes with exception regions) is out of line: a stand-in with the same
    // reads and writes (aKey and aValue are read, the pair is stored into a free slot of the table)
    if (uiSize == 0 || uiFree == 0)
        return 0;
    unsigned int uiMask = uiSize - 1;
    unsigned int uiIndex = auiHashValue & uiMask;
    EntryType* pEntry = apTable + uiIndex;
    for (unsigned int uiProbe = 0; uiProbe < uiSize; ++uiProbe)
    {
        if (pEntry == pTerminator)
            break;
        if (pEntry->QKey().pData == aKey.pData)
            return 2;
        if (pEntry->pNext == 0)
            break;
        pEntry = pEntry->pNext;
    }
    unsigned int uiFreeIndex = uiLastFree;
    EntryType* pFree = 0;
    while (uiFreeIndex < uiSize)
    {
        EntryType* pCandidate = apTable + uiFreeIndex;
        if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
        {
            pFree = pCandidate;
            break;
        }
        ++uiFreeIndex;
    }
    if (!pFree && uiLastFree > uiSize)
    {
        for (unsigned int uiI = uiSize; uiI > 0; --uiI)
        {
            EntryType* pCandidate = apTable + (uiI - 1);
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QKey().pData == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI - 1;
                break;
            }
        }
    }
    if (!pFree)
    {
        for (unsigned int uiI = 0; uiI < uiSize; ++uiI)
        {
            EntryType* pCandidate = apTable + uiI;
            if (pCandidate != pTerminator && pCandidate->pNext == 0 && pCandidate->QValue().pPtr == 0)
            {
                pFree = pCandidate;
                uiFreeIndex = uiI;
                break;
            }
        }
    }
    if (!pFree)
        return 0;
    __try
    {
        *const_cast<KeyType*>(&pFree->QKey()) = aKey;
        *const_cast<ValueType*>(&pFree->QValue()) = aValue;
    }
    __except (1)
    {
        return 0;
    }
    uiLastFree = uiFreeIndex + 1;
    --uiFree;
    return 1;
}

// src: PDB 1.10.155 (class template BSTDefaultScrapScatterTable: the base)
template <class TKey, class TValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKey>,
                                                       BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TKey, class TValue, template <class, class> class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable<TKey, TValue> TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and SetAtIfNotPresent)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAtIfNotPresent(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) throw()
    {
        return this->SetAtIfNotPresentImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: the base)
template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable> >
{
};

// src: PDB 1.10.155 (the intrusive-refcount policy template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) throw()
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr) throw()
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignments, the conversion and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) throw() : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) throw() : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() throw() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr) throw()
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arPtr.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr) throw()
    {
        if (apPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const throw() { return pPtr; }
    operator void*() const throw() { return pPtr; }

    T* pPtr;
};

class BSStorage;

namespace BSScript
{
    class Array;
    class IComplexType;
    class IFunction;
    class IHandleReaderWriter;
    class Object;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Stack;
    class Struct;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, its union; the enumerators are not used here)
    class TypeInfo
    {
    public:
        enum RawType
        {
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (class Variable, its members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType() throw();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PC_PDB_2019 0x142710580
    bool TypeAsString(const TypeInfo& akTypeInfo, BSFixedString& arsTypeAsString) throw();

    namespace Internal
    {
        class CodeTasklet;
        class ReadableStringTable;
        class ReadableTypeTable;
        class WritableTypeTable;
        // src: PDB 1.10.155 (enumeration BSScript::Internal::StringIndexSize)
        enum StringIndexSize
        {
            Small = 0,
            Large = 1
        };

        // src: PDB 1.10.155 (class WritableStringTable, its member at its offset and AddToStringTable; the
        // size, 0x18)
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString) throw();

            uint8_t unknown000[0x10];
            const StringIndexSize IndexSize;
            uint8_t unknown014[4];
        };
    }

    // src: PDB 1.10.155 (the destructor, virtual slots 1 to 25 (overload groups in descending slot order),
    // the size, 0x8)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const BSScript::IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const BSScript::IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void MarkSaveInvalid(BSStorage&) = 0;
        virtual unsigned short GetSaveGameVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object*) const = 0;
        virtual void SetSaveHandleForObject(const BSScript::Object*, unsigned __int64) = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct*) const = 0;
        virtual void SetSaveHandleForStruct(const BSScript::Struct*, unsigned __int64) = 0;
        virtual bool GetStructBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array*) const = 0;
        virtual void SetSaveHandleForArray(const BSScript::Array*, unsigned __int64) = 0;
        virtual bool GetArrayBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSScript::Internal::WritableStringTable& GetWritableStringTable() throw() = 0;
        virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() const throw() = 0;
        virtual const BSScript::Internal::ReadableStringTable& GetReadableStringTable() const = 0;
        virtual BSScript::Internal::WritableTypeTable& GetWritableTypeTable() = 0;
        virtual const BSScript::Internal::WritableTypeTable& GetWritableTypeTable() const = 0;
        virtual const BSScript::Internal::ReadableTypeTable& GetReadableTypeTable() const = 0;
        virtual bool CreateEmptyTasklet(BSScript::Stack*, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };

    namespace Internal
    {
        class ReadableTypeTable;
    }

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs and enumeration, the
    // methods QVariables, QVariableUserFlags and the member template ForEachVariable; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder
        {
            PARENTS_FIRST = 0,
            THIS_TYPE_ONLY = 1,
            PARENTS_LAST = 2
        };

        struct UserFlagInfo
        {
            unsigned __int64 uiData;
        };

        struct VariableInfo
        {
            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        struct InitialValueInfo
        {
            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
        class PropertyTypeInfo
        {
        public:
            enum Permissions
            {
            };

            BSFixedString sParentObjName;
            BSFixedString sPropertyName;
            TypeInfo kType;
            Permissions ePermissions;
            uint8_t unknown01c[4];
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
            unsigned int uiAutoVarIndex;
            unsigned int uiUserFlags;
            BSFixedString sDocString;
        };

        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };

        struct NamedStateInfo
        {
            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
            uint8_t unknown00c[4];
        };

        virtual ~ObjectTypeInfo() throw();
        virtual TypeInfo::RawType GetRawType() const;

        const VariableInfo* QVariables() const
        {
            return reinterpret_cast<const VariableInfo*>(reinterpret_cast<const UserFlagInfo*>(pData) +
                                                          uiUserFlagCount);
        }

        const void* QVariableUserFlags() const
        {
            return reinterpret_cast<const char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                   uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                   uiPropertyCount * sizeof(PropertyInfo) +
                   uiStaticFunctionCount * sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiEmptyStateMemberFunctionCount *
                       sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                   uiNamedStateCount * sizeof(NamedStateInfo);
        }

        template <class TFunctor>
        BSContainer::ForEachResult ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw();
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
            kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(TFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const throw()
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (eLinkedValid == 3)
        {
            if (aeTraverseParents == PARENTS_FIRST && pParentTypeInfo)
                eResult = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);

            const VariableInfo* pVariables = QVariables();
            const VariableInfo* pEnd = pVariables + uiVariableCount;
            const unsigned __int64* puiData = reinterpret_cast<const unsigned __int64*>(QVariableUserFlags());
            const unsigned __int64* puiCursor = puiData;
            unsigned __int64 uiBitInWord = 0;
            for (const VariableInfo* pVariable = pVariables; pVariable != pEnd; ++pVariable)
            {
                if (eResult != BSContainer::Continue)
                    break;

                unsigned int uiFlags = 0;
                if (uiVariableUserFlagCount > 0)
                {
            if (uiVariableUserFlagCount < 32)
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + uiVariableUserFlagCount > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + uiVariableUserFlagCount;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue) & ((1u << uiVariableUserFlagCount) - 1);
            }
            else
            {
                unsigned __int64 uiValue = *puiCursor >> uiBitInWord;
                if (uiBitInWord + 32 > 64)
                    uiValue += puiCursor[1] << (64 - uiBitInWord);
                const unsigned __int64 uiSum = uiBitInWord + 32;
                uiBitInWord = uiSum & 0x3f;
                puiCursor += uiSum >> 6;
                uiFlags = static_cast<unsigned int>(uiValue);
            }
                }
                eResult = arFunctor(pVariable->name, pVariable->type, uiFlags, pVariable->isConst);
            }

            if (aeTraverseParents == PARENTS_LAST && pParentTypeInfo && eResult == BSContainer::Continue)
                return pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        }
        return eResult;
    }

    namespace Internal
    {
        // src: PDB 1.10.155 (class WritableTypeTable, its members and GetObjMap; the size, 0x10)
        class WritableTypeTable
        {
        public:
            void AddToTypeTable(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
                                BSScript::IVMSaveLoadInterface& aSaveLoadInterface);

        private:
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetObjMap() throw();

            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;
        };
    }
}

// The lambda of AddToTypeTable, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// The function is WritableTypeTable::AddToTypeTable.
class lambda_7c11f344ebd99a45ac3aa48b25bd7c6b
{
public:
    BSScript::Internal::WritableStringTable& rstringTable;

    lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(BSScript::Internal::WritableStringTable& arStringTable)
        : rstringTable(arStringTable)
    {
    }

    BSContainer::ForEachResult operator()(const BSFixedString& asName, const BSScript::TypeInfo& akType,
                                          unsigned int auiUserFlags, bool abIsConst) const throw();
};

// src: PC_PDB_2019 0x142711400
BSContainer::ForEachResult lambda_7c11f344ebd99a45ac3aa48b25bd7c6b::operator()(const BSFixedString& asName,
                                                                                 const BSScript::TypeInfo& akType,
                                                                                 unsigned int, bool) const throw()
{
    BSScript::Internal::WritableStringTable& rStr = rstringTable;
    rStr.AddToStringTable(asName);
    BSFixedString sTypeName;
    BSScript::TypeAsString(akType, sTypeName);
    rStr.AddToStringTable(sTypeName);
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x14270faa0
void BSScript::Internal::WritableTypeTable::AddToTypeTable(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType,
    BSScript::IVMSaveLoadInterface& aSaveLoadInterface)
{
    BSScript::Internal::WritableStringTable& rstringTable = aSaveLoadInterface.GetWritableStringTable(); // Q14: reference to the writable string table, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pcurType = apType;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& rObjTypeMap = GetObjMap(); // Q14: reference to the object type map, kept for the bytes (the PDB lists no such local)
    while (pcurType)
    {
        if (!rObjTypeMap.SetAtIfNotPresent(pcurType->sName, pcurType))
            break;
        rstringTable.AddToStringTable(pcurType->sName);
        pcurType->ForEachVariable(lambda_7c11f344ebd99a45ac3aa48b25bd7c6b(rstringTable),
                                  BSScript::ObjectTypeInfo::THIS_TYPE_ONLY);
        pcurType = pcurType->pParentTypeInfo;
    }
}
}   // namespace f4m_14270faa0

// @f4 0x14270fcf0
namespace f4m_14270fcf0 {
class DispatchInterface14270fcf0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14270ffd0(uint64_t);
uint64_t FUN_142717b60(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14270e710(uint64_t, uint64_t);
uint64_t FUN_142712690(uint64_t, uint64_t);

uint64_t FUN_14270fcf0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14270fcf0_1b*>(arg3)->Invoke();
    const uint64_t callResult2 = FUN_14270ffd0(arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value4 == 0) {
        return callResult2;
    }
    const uint64_t callResult3 = FUN_142717b60(callResult2 + 0x8, (value4 + 16), arg2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_14270e710(callResult1, (value6 + 16));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2);
    localState1.value1 = value8;
    localState2 = callResult1;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    const uint64_t callResult5 = FUN_142712690((value8 + 0x40), reinterpret_cast<uintptr_t>(&localState1));
    return callResult5;
}
}   // namespace f4m_14270fcf0

// @f4 0x14270fd90
namespace f4m_14270fd90 {
uint64_t FUN_1427151a0(uint64_t);
uint64_t FUN_141b14580(uint64_t, uint64_t);
uint64_t FUN_1427150d0(uint64_t);

void FUN_14270fd90(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        FUN_1427150d0(value101 + 0x8);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value101 - 0x8);
        FUN_141b14580(value301, value101 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value501 == 0)) {
        FUN_1427151a0(value501 + 0x8);
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501 - 0x8);
        FUN_141b14580(value681, value501 - 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    }
}
}   // namespace f4m_14270fd90

// @f4 0x14270fe00
namespace f4m_14270fe00 {
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Write(uint64_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    uint8_t buffered;
};

struct Range {
    uint8_t pad[0xc];
    uint32_t end;
    uint32_t begin;
};

struct Owner {
    Range* first;
    Range* second;
};

int FUN_140466520(Stream* s, uint64_t size);
bool FUN_142710070(Owner* self, Stream* s, void* extra);
bool FUN_142710150(Owner* self, Stream* s, void* extra);

bool FUN_14270fe00(Owner* self, Stream* stream, void* extra)
{
    uint32_t firstCount;
    uint32_t secondCount = 0;
    Range* r = self->first;
    if (!r) {
        if (!self->second) return false;
        firstCount = 0;
    } else {
        firstCount = r->end - r->begin;
    }
    r = self->second;
    if (r)
        secondCount = r->end - r->begin;

    uint32_t value = firstCount;
    int rc;
    if (stream->buffered && stream->buffer) {
        rc = FUN_140466520(stream, 4);
        if (!rc) {
            StreamBuffer* b = stream->buffer;
            *(uint32_t*)b->cursor = value;
            b->cursor += 4;
        }
    } else {
        rc = stream->Write(4, &value);
    }
    if (rc == 0) {
        value = secondCount;
        if (stream->buffered && stream->buffer) {
            rc = FUN_140466520(stream, 4);
            if (!rc) {
                StreamBuffer* b = stream->buffer;
                *(uint32_t*)b->cursor = value;
                b->cursor += 4;
            }
        } else {
            rc = stream->Write(4, &value);
        }
        if (rc == 0) {
            if (FUN_142710070(self, stream, extra)) {
                if (FUN_142710150(self, stream, extra))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14270fe00

// @f4 0x14270ff30
namespace f4m_14270ff30 {
// The allocator registry and the state word consulted before it is used.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

// Engine allocator helpers used by the lazy construction path.
void FUN_141b0f450(void* registry, void* state);
void* FUN_141b0e470(void* registry);
void* FUN_141b13f70(void* allocator, uint32_t size, uint32_t alignment);
void* FUN_142714b90(void* storage);

// Holder of a lazily created singleton: the cached pointer lives at offset zero.
struct LazySingleton {
    void* instance;

    // Returns the cached object, creating it on first use.
    void* FUN_14270ff30();
};

void* LazySingleton::FUN_14270ff30() {
    if (!instance) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* allocator = FUN_141b0e470(&DAT_1438cc980);
        const uint32_t bytes = 0x38;
        void* block = FUN_141b13f70(allocator, bytes, bytes - 0x30);
        if (block) {
            *static_cast<void**>(block) = allocator;
            block = static_cast<unsigned char*>(block) + 8;
            instance = block ? FUN_142714b90(block) : nullptr;
        } else {
            instance = nullptr;
        }
    }
    return instance;
}
}   // namespace f4m_14270ff30
