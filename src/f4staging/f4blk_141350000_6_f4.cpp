// src/f4staging/f4blk_141350000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x141356070
namespace f4m_141356070 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_1426f0960(void *self);

namespace BSScript {
class TypeInfo {
public:
  enum RawType { kNone, kObject, kString, kInt, kFloat, kBool };
  union {
    size_t bits;
    unsigned raw;
  };
  explicit TypeInfo(RawType aType) {
    bits = 0;
    raw = aType;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  explicit Variable(const TypeInfo &type) : VarType(type), uiValue(0) {}
  ~Variable() { FUN_1426f0960(this); }
  void SetBool(bool abValue) {
    if (VarType.GetRawType() == TypeInfo::kBool)
      uiValue = abValue;
  }
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  long refCount;
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void ReturnFromLatent(unsigned auiStackID, const Variable &aReturn);
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer &operator=(const BSTSmartPointer &o) {
    T *old = ptr;
    T *next = o.ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

namespace GameScript {
struct SuspendedScript {
  unsigned uiStackID;
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};
}

template <class T, class Allocator> class BSTArray;
template <>
class BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator,
      public BSTArrayBase {
public:
  typedef GameScript::SuspendedScript Item;
  BSTArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~BSTArray();
  Item &operator[](unsigned i) { return static_cast<Item *>(data)[i]; }
  void clear() {
    Item *items = static_cast<Item *>(data);
    if (items) {
      const unsigned total = size;
      for (unsigned i = 0; i < total; ++i)
        items[i].~Item();
      Deallocate();
      size = 0;
    }
  }
};

class BSStorage {
public:
  virtual ~BSStorage();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual int Read(unsigned __int64 auiBytes, unsigned char *apBuffer) const;
};

namespace GameScript {
bool LoadSuspendedScriptArray(
    const BSStorage &akStorage,
    BSTArray<SuspendedScript, BSTArrayHeapAllocator> &arkSuspendedScripts);

namespace SoundMgrInternal {
struct BSIntrusiveRefCounted {
  unsigned uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct WaitingOnSoundScripts : public BSIntrusiveRefCounted {
  BSTArray<SuspendedScript, BSTArrayHeapAllocator> SuspendedScripts;
};
}

class GameVM {
public:
  char pad0[0xb0];
  BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

class SoundCallbackMgr {
public:
  bool LoadGame(const BSStorage &akStorage);
};
}
extern GameScript::GameVM *DAT_1458d3308;

namespace GameScript {
// src: PC_PDB_2019 0x141356070
bool SoundCallbackMgr::LoadGame(const BSStorage &akStorage) {
  BSTSmartPointer<BSScript::IVirtualMachine> spVM;
  spVM = DAT_1458d3308->spVM;
  unsigned uiCount;
  const int iError = akStorage.Read(4, (unsigned char *)&uiCount);
  unsigned uiNumSounds = iError == 0 ? uiCount : 0;
  bool bResult = iError == 0;
  for (unsigned i = 0; i < uiNumSounds && bResult; ++i) {
    unsigned uiSoundID;
    bResult = akStorage.Read(4, (unsigned char *)&uiSoundID) == 0;
    if (bResult) {
      SoundMgrInternal::WaitingOnSoundScripts tempCallbacks;
      bResult = LoadSuspendedScriptArray(akStorage, tempCallbacks.SuspendedScripts);
      if (bResult) {
        BSScript::Variable kReturn((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
        kReturn.SetBool(false);
        for (unsigned j = 0; j < tempCallbacks.SuspendedScripts.size; ++j) {
          SuspendedScript &kScript = tempCallbacks.SuspendedScripts[j];
          kScript.pVM->ReturnFromLatent(kScript.uiStackID, kReturn);
        }
        tempCallbacks.SuspendedScripts.clear();
      }
    }
  }
  return bResult;
}
}
}   // namespace f4m_141356070

// @f4 0x141356240
namespace f4m_141356240 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    inline ~TLSAutoTag() {
        DAT_146a8c9c0 = prev;
    }
};

struct WaitingObj {
    volatile long refCount;
    uint32_t unk;
    uint8_t arr[0x18];
};

struct Entry {
    uint64_t m_00;
    WaitingObj* m_08;
    uint64_t m_10;
};

extern "C" {
    void __fastcall FUN_141357820(Entry* e, WaitingObj** p); // NoOpFunctor
    void __fastcall FUN_14134f750(void* arr); // ~BSTArray<SuspendedScript>
    void __fastcall FUN_141b0f450(void* mgr, uint32_t* tlsIdx);
    extern uint32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
}

struct SoundCallbackMgr_141356240 {
    uint8_t unk0[0xc];
    BSSpinLock m_0c;
    uint8_t unk1[0x10];
    uint32_t m_24;
    uint32_t m_28;
    uint32_t m_2c;
    uint8_t unk2[0x10];
    Entry* m_40;

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x141356240
void SoundCallbackMgr_141356240::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_0c);
    Entry* e = m_40;
    if (e) {
        uint32_t n = m_24;
        while (n != 0) {
            --n;
            if (e->m_10) {
                FUN_141357820(e, &e->m_08);
                WaitingObj* obj = e->m_08;
                e->m_10 = 0;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
                    FUN_14134f750(obj->arr);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(obj, false);
                }
            }
            ++e;
        }
    } else {
        m_24 = 0;
    }
    m_28 = m_24;
    m_2c = m_24;
}
}   // namespace f4m_141356240

// @f4 0x141356380
namespace f4m_141356380 {
class MemoryManager {
public:
    void Deallocate(void* pMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr) { apPtr->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) {
        T* p = arRhs.pPtr;
        pPtr = 0;
        if (p) {
            pPtr = p;
            RefManager::Acquire(p);
        }
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        if (pPtr != pNew) {
            if (pNew)
                RefManager::Acquire(pNew);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo(RawType aType) : data(0) { rawType = aType; }

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable(const TypeInfo& aType) : varType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            uiValue = abValue ? 1 : 0;
    }

private:
    void Cleanup();

public:
    TypeInfo varType;
    uint64_t uiValue;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

}

class GameVM {
public:
    char pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVirtualMachine;
};

extern GameVM* DAT_1458d3308;

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct AlwaysMatchFunctor {
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
    bool FUN_1413566c0(Entry* apTable, unsigned int aHashValue, const Key& aKey, AlwaysMatchFunctor& arFunctor);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = CalculateHash(aKey);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    bool RemoveAt(const Key& aKey)
    {
        unsigned int hash = CalculateHash(aKey);
        AlwaysMatchFunctor functor;
        return this->FUN_1413566c0(this->pTable, hash, aKey, functor);
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint32_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

namespace GameScript {

struct SuspendedScript;

void FUN_14134f750(void* apArray);

namespace SoundMgrInternal {

class WaitingOnSoundScripts {
public:
    ~WaitingOnSoundScripts() { FUN_14134f750(&kScripts); }
    void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    void ResumeAllScripts(const BSScript::Variable& akResult);

    uint32_t uiRefCount;
    BSTArrayHeapAllocator kScripts;
    BSTArrayBase kScriptsBase;
};

}

class SoundCallbackMgr : public BSTSingletonSDM<SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~SoundCallbackMgr();

private:
    void HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded);

    BSSpinLock kWaitingOnSoundFinishedLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> > kWaitingOnSoundFinished;
};

// src: PC_PDB_2019 0x141356380
void SoundCallbackMgr::HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded)
{
    const unsigned int uiID = auiSoundHandleID;
    BSAutoLock<BSSpinLock> lock(kWaitingOnSoundFinishedLock);
    BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> spscripts;
    if (kWaitingOnSoundFinished.GetAt(uiID, spscripts) && spscripts) {
        MemoryContextScope context(0x12);
        BSTSmartPointer<BSScript::IVirtualMachine> spvm(DAT_1458d3308->spVirtualMachine);
        {
            BSScript::Variable kresult((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
            kresult.SetBool(abSucceeded);
            spscripts->ResumeAllScripts(kresult);
        }
        kWaitingOnSoundFinished.RemoveAt(auiSoundHandleID);
    }
}

}
}   // namespace f4m_141356380
