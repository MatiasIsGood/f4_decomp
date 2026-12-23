// src/f4staging/f4blk_1426e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1426e43a0
namespace f4m_1426e43a0 {
typedef unsigned __int64 Handle;
void FUN_141b10830(unsigned &, Handle, unsigned);
namespace BSScript {
struct BoundScript {
  long refCount;
  char state[12];
  unsigned flags;
};
struct ScriptPtr {
  BoundScript *object;
};
void FUN_1412dcc10(ScriptPtr *, const ScriptPtr *);
void FUN_141324470(ScriptPtr *, BoundScript *);
struct Scripts {
  unsigned count;
  union {
    ScriptPtr single;
    ScriptPtr *multiple;
  };

  Scripts() : count(0) {}
  ~Scripts() {
    if (count == 1)
      FUN_141324470(&single, 0);
  }
  void Assign(const Scripts &other) {
    if (other.count == 1) {
      if (count == 1) {
        FUN_1412dcc10(&single, &other.single);
      } else {
        single = other.single;
        if (other.single.object)
          _InterlockedIncrement(&other.single.object->refCount);
      }
    } else {
      if (count == 1)
        FUN_141324470(&single, 0);
      multiple = other.multiple;
    }
    count = other.count;
  }
  template <class Visitor> void ForEach(Visitor &visit) const {
    const ScriptPtr *entries = count > 1 ? multiple : &single;
    int result = 1;
    for (unsigned i = 0; i < count && result == 1; ++i)
      result = visit(entries[i]);
  }
};
struct ScriptMap {
  struct Entry {
    Handle key;
    Scripts value;
    Entry *next;
  };
  unsigned header[3], capacity, limits[2];
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(Handle key) {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    return hash;
  }
  const Entry *Find(Handle key, unsigned hash) const {

    const Entry *found = 0;
    if (entries) {
      const Entry *cursor = entries + ((capacity - 1) & hash);
      if (cursor && cursor->next) {
        while (cursor) {
          if (cursor->key == key)
            break;
          cursor = cursor->next;
          if (!cursor)
            break;
          if (cursor == sentinel)
            return 0;
        }
        found = cursor;
      }
    }
    return found;
  }
};
struct IFindBoundObjectFunctor {
  virtual ~IFindBoundObjectFunctor();
  virtual bool operator()(const ScriptPtr &) const = 0;
};
struct ParentVisitor {
  int operator()(const ScriptPtr &);
  ParentVisitor(const Scripts &child, const IFindBoundObjectFunctor &fun)
      : rChildScripts(child), kFunctor(fun), bFound(false) {}
  const Scripts &rChildScripts;
  const IFindBoundObjectFunctor &kFunctor;
  bool bFound;
};
int FUN_1426e99a0(ParentVisitor *, const ScriptPtr &);
inline int ParentVisitor::operator()(const ScriptPtr &obj) {
  return FUN_1426e99a0(this, obj);
}
struct ChildCall {
  const IFindBoundObjectFunctor &kFunctor;
  bool found;
  int operator()(const ScriptPtr &obj) {
    found =
        found || (obj.object && (obj.object->flags & 7) != 3 && kFunctor(obj));
    return !found;
  }
};
struct HandlePolicy {
  struct Methods {
    void *typeChecks[6];
    Handle (*empty)(HandlePolicy *);
    void *other[2];
    Handle (*parent)(HandlePolicy *, Handle);
  } *methods;
};
struct IVirtualMachine {
  struct Methods {
    void *operations[51];
    HandlePolicy *(*getPolicy)(IVirtualMachine *);
  } *methods;
};
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock *l) : lock(l) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
class ObjectBindPolicy {
public:
  void *vtable;
  IVirtualMachine *pVM;
  void *pBindInterface;
  mutable BSSpinLock kAttachedScriptsLock;
  ScriptMap kAttachedScripts;
  bool FindBoundObject(Handle auiCObjHandle,
                       const IFindBoundObjectFunctor &akFunctor) const;
};

// src: PC_PDB_2019 0x1426e43a0
bool ObjectBindPolicy::FindBoundObject(
    Handle auiCObjHandle, const IFindBoundObjectFunctor &akFunctor) const {
  bool result = false;
  HandlePolicy *handles = pVM->methods->getPolicy(pVM);
  if (auiCObjHandle != handles->methods->empty(handles)) {
    Handle parent = handles->methods->parent(handles, auiCObjHandle);
    LockGuard guard(&kAttachedScriptsLock);
    Scripts childScripts;
    {
      const ScriptMap::Entry *entry =
          kAttachedScripts.Find(auiCObjHandle, ScriptMap::Hash(auiCObjHandle));
      if (entry) {
        childScripts.Assign(entry->value);
      }
    }
    Scripts parentScripts;
    if (parent != handles->methods->empty(handles)) {
      const ScriptMap::Entry *entry =
          kAttachedScripts.Find(parent, ScriptMap::Hash(parent));
      if (entry) {
        parentScripts.Assign(entry->value);
      }
    }
    ParentVisitor kparentFunctor(childScripts, akFunctor);
    parentScripts.ForEach(kparentFunctor);
    bool found = kparentFunctor.bFound;
    if (!found) {
      ChildCall visit = {akFunctor, found};
      childScripts.ForEach(visit);
      found = visit.found;
    }
    result = found;
  }
  return result;
}
} // namespace BSScript
}   // namespace f4m_1426e43a0

// @f4 0x1426e4960
namespace f4m_1426e4960 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1426e4960
{
    explicit ScopedMemoryContext_1426e4960(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1426e4960() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class Source_1426e4960
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual int Query(uint32_t id, void** out);     // 0x20
};

class Handler_1426e4960
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual bool Forward(Source_1426e4960* source, void** out);   // 0x18
};

bool FUN_1426e4960(Source_1426e4960* source, Handler_1426e4960* handler, uint16_t kind, void** out)
{
    ScopedMemoryContext_1426e4960 scope(0x16);
    bool result;
    if (kind < 2)
    {
        void* value;
        void* object = 0;
        int hr = source->Query(8, &value);
        if (hr == 0)
            object = value;
        *out = object;
        result = hr == 0;
    }
    else
    {
        result = handler->Forward(source, out);
    }
    return result;
}
}   // namespace f4m_1426e4960

// @f4 0x1426e4b20
namespace f4m_1426e4b20 {
// src: PC_PDB_2019 0x1426e4b20

// Reads one bound script (type name, diff type and property values) from a save stream.

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    bool operator==(const BSFixedString& aRhs) const { return pData == aRhs.pData; }
    bool operator!=(const BSFixedString& aRhs) const { return pData != aRhs.pData; }

    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kNoError = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& aValue) const
    {
        T tmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), (unsigned char*)&tmp);
        if (eResult == BSStorageDefs::kNoError) {
            aValue = tmp;
        }
        return eResult;
    }
};

// The scatter table's empty-chain sentinel.
extern char DAT_14380e1f8;

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)aKey.pData, 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
};

// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}

    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef Alloc allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // src: PC_PDB_2019 (class name)
    struct NoOpPreviousValueFunctor {
    };

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, F& aFunctor);

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;

protected:
    BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((entry_type*)&DAT_14380e1f8) {}
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void FUN_1426eadd0();

    bool Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(kAllocator.pEntries, uiHash, aKey, aValue, kFunctor)) {
            FUN_1426eadd0();
        }
        return true;
    }

    typename Traits::allocator_type kAllocator;

protected:
    BSTScatterTableBase() {}
    ~BSTScatterTableBase();
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTScrapHashMap : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager>
class BSTSmartPointer;

namespace BSScript {
// src: PC_PDB_2019 (class name)
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    // src: PC_PDB_2019 (enum name)
    enum DiffType {
        kDiffNone = 0
    };

    // src: PC_PDB_2019 (class name)
    class SimpleValue {
    public:
        SimpleValue() : uiType(0x10000) { uiData1 = 0; uiData0 = 0; }
        ~SimpleValue();

        uint32_t uiType;
        uint64_t uiData0;
        uint64_t uiData1;
    };

    ~BoundScript()
    {
        ClearProperties();
    }

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundScript, const BSFixedString& aTypeName, DiffType aeDiffType,
                       const BSTScrapHashMap<BSFixedString, SimpleValue>& aProperties);
    void ClearProperties();

    uint32_t uiRefCount;
    BSFixedString sTypeName;
};
}

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer& operator=(T* apObject)
    {
        if (pPtr != apObject) {
            T* pOld = pPtr;
            pPtr = apObject;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) {
                delete pOld;
            }
        }
        return *this;
    }

    T* pPtr;
};

// The function-local empty type name and its guard.
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
void FUN_142b57d10();

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool ReadString(const BSStorage& aStorage, BSFixedString& aString);
    static bool ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                              BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo);

private:
    static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, BSFixedString& aName,
                                  BoundScript::SimpleValue& aValue);
};

// src: PC_PDB_2019 0x1426e4b20
bool ObjectBindPolicy::ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                                     BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo)
{
    BSFixedString stypeName;
    bool bretVal = ReadString(aStorage, stypeName);
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (stypeName != DAT_1458d4170) {
        __declspec(align(8)) unsigned char ucDiffType;
        unsigned char ucDiff = 0;
        if (bretVal && aStorage.Read(1, &ucDiffType) == BSStorageDefs::kNoError) {
            ucDiff = ucDiffType;
            bretVal = true;
        } else {
            bretVal = false;
        }
        BoundScript::DiffType eDiffType = (BoundScript::DiffType)ucDiff;
        __declspec(align(8)) unsigned short usCountRead;
        unsigned short usCount = 0;
        if (bretVal && aStorage.Read(2, (unsigned char*)&usCountRead) == BSStorageDefs::kNoError) {
            usCount = usCountRead;
            bretVal = true;
        } else {
            bretVal = false;
        }

        BSFixedString spropName;
        BoundScript::SimpleValue propValue;
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> properties;
        for (uint32_t i = 0; bretVal && i < usCount; ++i) {
            bretVal = ReadPropertyValue(aStorage, aHandleReaderWriter, ausHandleVersion, spropName, propValue);
            properties.Insert(spropName, propValue);
        }
        BoundScript::Create(arpBoundInfo, stypeName, eDiffType, properties);
    } else {
        arpBoundInfo = 0;
    }
    return bretVal;
}
}
}   // namespace f4m_1426e4b20
