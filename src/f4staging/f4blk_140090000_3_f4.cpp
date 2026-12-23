// src/f4staging/f4blk_140090000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x140093100
namespace f4m_140093100 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};
enum EXTRA_DATA_TYPE {
    kExtraData_ReflectedRefs = 0x61
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t Add(const T& arItem);
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

// src: PC_PDB_2019 (class name)
class ExtraReflectedRefs : public BSExtraData {
public:
    ExtraReflectedRefs();
    virtual ~ExtraReflectedRefs();

    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> kRefs;  // 18
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetReflectsRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue);
};

// src: PC_PDB_2019 0x140093100
void ExtraDataList::SetReflectsRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abValue)
{
    ScopedMemoryContext context(94);
    ExtraReflectedRefs* pExtra = static_cast<ExtraReflectedRefs*>(FUN_1400436a0(this, kExtraData_ReflectedRefs));
    if (!pExtra && !abValue)
        return;
    uint32_t uiIndex = pExtra ? pExtra->kRefs.Find(ahRef) : (uint32_t)-1;
    if (abValue) {
        if (!pExtra) {
            pExtra = new ExtraReflectedRefs();
            AddExtra(pExtra);
        }
        if (uiIndex == (uint32_t)-1)
            pExtra->kRefs.Add(ahRef);
    } else if (uiIndex != (uint32_t)-1) {
        pExtra->kRefs.Remove(uiIndex, 1);
    }
}
}   // namespace f4m_140093100

// @f4 0x140093560
namespace f4m_140093560 {
class TESObjectREFR;

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned saved;

public:
  explicit MemoryContext(unsigned context) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class BSReadWriteLock {
public:
  unsigned uiWriterThread, uiLock;
  void LockForWrite();
  void UnlockWrite();
};
class BSAutoWriteLock {
  BSReadWriteLock *pLock;

public:
  explicit BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) {
    lock.LockForWrite();
  }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *pNext;
  unsigned short usFlags;
  unsigned char cEtype;
  explicit BSExtraData(unsigned char type)
      : pNext(0), usFlags(0), cEtype(type) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BaseExtraList {
public:
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
  BSExtraData *UnlinkExtra(unsigned char);
};
typedef BSSimpleList<TESObjectREFR *> WaterRefList;
extern void FUN_1400b4400(WaterRefList *, TESObjectREFR *const &,
                          void (*)(WaterRefList *, void *), void *);
template <class T> struct ListNode : BSSimpleList<T> {
  __forceinline void AddHead(T item) {
    if (item) {
      if (this->m_item) {
        BSSimpleList<T> *node = new ListNode<T>(this->m_item);
        node->m_pkNext = this->m_pkNext;
        this->m_pkNext = node;
      }
      this->m_item = item;
    }
  }

  ListNode() {
    this->m_item = 0;
    this->m_pkNext = 0;
  }
  explicit ListNode(const T &item) {
    this->m_item = item;
    this->m_pkNext = 0;
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class ExtraLitWaterRefs : public BSExtraData {
public:
  enum { Type = 0x81 };
  ListNode<TESObjectREFR *> RefList;
  ExtraLitWaterRefs() : BSExtraData(Type) {}
  virtual ~ExtraLitWaterRefs();
};
class ExtraDataList {
public:
  unsigned m_refCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  BSExtraData *GetExtraData(unsigned char type) const;
  BSExtraData *AddExtra(BSExtraData *);
  void SetLitWaterRef(TESObjectREFR *apRef, bool bValue);
};
// src: PC_PDB_2019 0x140093560
void ExtraDataList::SetLitWaterRef(TESObjectREFR *apRef, bool bValue) {
  TESObjectREFR *const ref = apRef;
  MemoryContext context(0x5e);
  ExtraLitWaterRefs *extra =
      static_cast<ExtraLitWaterRefs *>(GetExtraData(ExtraLitWaterRefs::Type));
  if (extra) {
    ListNode<TESObjectREFR *> &refs = extra->RefList;
    if (bValue) {
      for (WaterRefList *entry = &refs; entry; entry = entry->m_pkNext)
        if (entry->m_item == ref)
          return;
      refs.AddHead(ref);
    } else {
      FUN_1400b4400(&refs, apRef, 0, 0);
      if (!refs.m_pkNext && !refs.m_item) {
        BSAutoWriteLock locked(ExtraRWLock);
        delete ExtraData.UnlinkExtra(extra->cEtype);
      }
    }
  } else if (bValue) {
    extra = new ExtraLitWaterRefs;
    AddExtra(extra);
    extra->RefList.AddHead(ref);
  }
}
}   // namespace f4m_140093560

// @f4 0x1400938f0
namespace f4m_1400938f0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};
enum EXTRA_DATA_TYPE {
    kExtraData_Primitive = 0x67
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

// src: PC_PDB_2019 (class name)
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
};

// src: PC_PDB_2019 (class name)
class ExtraPrimitive : public BSExtraData {
public:
    explicit ExtraPrimitive(BGSPrimitive* apPrimitive) : BSExtraData(kExtraData_Primitive), pPrimitive(apPrimitive) {}
    virtual ~ExtraPrimitive();

    BGSPrimitive* pPrimitive;  // 18
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPrimitive(BGSPrimitive* apPrimitive);

    uint64_t uiRefCount;           // 00
    char ExtraData[0x18];          // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400938f0
void ExtraDataList::SetPrimitive(BGSPrimitive* apPrimitive)
{
    ScopedMemoryContext context(94);
    if (apPrimitive) {
        ExtraPrimitive* pExtra = static_cast<ExtraPrimitive*>(FUN_1400436a0(this, kExtraData_Primitive));
        if (pExtra) {
            delete pExtra->pPrimitive;
            pExtra->pPrimitive = apPrimitive;
        } else {
            AddExtra(new ExtraPrimitive(apPrimitive));
        }
    } else {
        RemoveExtra(kExtraData_Primitive);
    }
}
}   // namespace f4m_1400938f0

// @f4 0x140093a40
namespace f4m_140093a40 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_PatrolRefData = 0x6b
};

class PatrolRefData;

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class ExtraPatrolRefData : public BSExtraData {
public:
    ExtraPatrolRefData() : BSExtraData(kExtraData_PatrolRefData) {}
    virtual ~ExtraPatrolRefData();

    void Clear();

    PatrolRefData* pPatrolRefData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPatrolRefData(PatrolRefData* apPatrolRefData);
};

// src: PC_PDB_2019 0x140093a40
void ExtraDataList::SetPatrolRefData(PatrolRefData* apPatrolRefData)
{
    ScopedMemoryContext context(94);
    if (apPatrolRefData) {
        ExtraPatrolRefData* pExtra = static_cast<ExtraPatrolRefData*>(FUN_1400436a0(this, kExtraData_PatrolRefData));
        if (pExtra) {
            pExtra->Clear();
        } else {
            pExtra = new ExtraPatrolRefData();
            AddExtra(pExtra);
        }
        pExtra->pPatrolRefData = apPatrolRefData;
    } else {
        RemoveExtra(kExtraData_PatrolRefData);
    }
}
}   // namespace f4m_140093a40

// @f4 0x140093cb0
namespace f4m_140093cb0 {
// the per-thread memory context id
extern __declspec(thread) int DAT_146a8c9c0;

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char ucType;
};

class SayOnceTopicInfos;

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    ExtraSayTopicInfoOnceADay(SayOnceTopicInfos* pInfos);

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    BSSimpleList<SayOnceTopicInfos*>* pList;
};

struct MemoryContextGuard
{
    MemoryContextGuard(int iContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = iContext; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = iOld; }

    int iOld;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char ucType);
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    void SetExtraSayTopicInfoOnceADayExtra(SayOnceTopicInfos* pInfos);
};

template <class T>
struct SimpleListNode : public BSSimpleList<T>
{
    SimpleListNode(T item)
    {
        this->m_item = item;
        this->m_pkNext = 0;
    }

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }
};

template <class T>
__forceinline bool ListFind(const BSSimpleList<T>* pList, T item)
{
    for (const BSSimpleList<T>* pNode = pList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* pList, T item)
{
    if (pList->m_item)
    {
        BSSimpleList<T>* pNode = new SimpleListNode<T>(pList->m_item);
        pNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNode;
    }
    pList->m_item = item;
}

// src: PC_PDB_2019 0x140093cb0
void ExtraDataList::SetExtraSayTopicInfoOnceADayExtra(SayOnceTopicInfos* pInfos)
{
    MemoryContextGuard kGuard(0x5e);
    if (!pInfos)
    {
        RemoveExtra(0x6f);
    }
    else
    {
        ExtraSayTopicInfoOnceADay* pExtra = static_cast<ExtraSayTopicInfoOnceADay*>(GetExtraData(0x6f));
        if (pExtra)
        {
            if (!ListFind(pExtra->pList, pInfos))
                ListAddHead(pExtra->pList, pInfos);
        }
        else
        {
            AddExtra(new ExtraSayTopicInfoOnceADay(pInfos));
        }
    }
}
}   // namespace f4m_140093cb0
