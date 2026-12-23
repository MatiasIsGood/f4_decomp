// src/f4staging/f4blk_1400e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x1400e5000
namespace f4m_1400e5000 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

typedef BSSimpleList<const char *> FilenameList;

struct FilenameNode : FilenameList {
    explicit FilenameNode(const char *const &name = 0) {
        m_item = name;
        m_pkNext = 0;
    }

    static void *operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class ModelLoader {
public:
    FilenameList *CopyFilenameList(FilenameList *apList, FilenameList *apDestList);
};

// src: PC_PDB_2019 0x1400e5000
FilenameList *ModelLoader::CopyFilenameList(FilenameList *apList, FilenameList *apDestList) {
    MemoryContext context(0x56);
    FilenameList *dest = apDestList ? apDestList : new FilenameNode;
    for (; apList; apList = apList->m_pkNext) {
        const char *pName = apList->m_item;
        size_t uiLen = strlen(pName) + 1;
        char *pCopy = static_cast<char *>(MemoryManager::Instance().Allocate(uiLen, 0, false));
        strcpy_s(pCopy, uiLen, pName);
        if (pCopy) {
            if (dest->m_item) {
                FilenameList *pNode = new FilenameNode(dest->m_item);
                pNode->m_pkNext = dest->m_pkNext;
                dest->m_pkNext = pNode;
                dest->m_item = pCopy;
            } else {
                dest->m_item = pCopy;
            }
        }
    }
    return dest;
}
}   // namespace f4m_1400e5000

// @f4 0x1400e51e0
namespace f4m_1400e51e0 {
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > Handle;
class IOManager;
class BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned lockCount;

public:
  void UnlockWrite();
};
extern void FUN_141b109b0(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class QueuedReference {
public:
  virtual ~QueuedReference();
  char queueState[0x28];
  volatile long references;
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      delete this;
  }
};
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) { if (value) value->IncRefCount(); ptr = value; if (old) old->Release(); }
  }
  void set(T *next) { ptr = next; }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap;
typedef BSTHashMap<Handle, NiPointer<QueuedReference>, BSTDefaultScatterTable>
    QueueTable;

extern void FUN_1400eff00(const Handle &, const NiPointer<QueuedReference> &);

template <>
class BSTHashMap<Handle, NiPointer<QueuedReference>, BSTDefaultScatterTable> {
public:
  struct Entry {
    Handle key;
    NiPointer<QueuedReference> value;
    Entry *next;
    void clear() {
      QueuedReference *old = value.get();
      next = 0;
      if (old)
        value.~NiPointer<QueuedReference>();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    bool operator==(const Iterator &other) const {
      return current == other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
  __forceinline void Clear() {
    if (entries) {
      Entry *e = entries;
      unsigned n = capacity;
      while (n) {
        --n;
        if (e->next) {
          Handle k = e->key;
          FUN_1400eff00(k, e->value);
          e->clear();
        }
        ++e;
      }
    } else {
      capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
  }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class TESForm {public: virtual ~TESForm(); char formData[0x18];};
class TESObjectREFR : public TESForm, public BSHandleRefObject {public:
  void Release() { DecRefCount(); }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->refCount) >> 11) != index) {
                aHandle.handle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

extern IOManager *DAT_145fff088;
extern const Handle DAT_1438cce04;
extern __declspec(thread) bool DAT_146a8c6d0;
extern void FUN_141ca40a0(IOManager *);
extern void FUN_141ca3f10(IOManager *);
extern void FUN_141ca4100(IOManager *);

class ModelLoader {
  char singletonState[8];
  QueueTable QueuedReferences, DelayedQueue;
  BSReadWriteLock LockReferences;

public:
  void CancelAllFiles();
};
extern void FUN_1400e5880(ModelLoader *, TESObjectREFR *, Handle,
                          QueuedReference *);

// src: PC_PDB_2019 0x1400e51e0
void ModelLoader::CancelAllFiles() {
  FUN_141ca40a0(DAT_145fff088);
  {
    Handle href = DAT_1438cce04;
    BSWriteLockGuard guard(LockReferences);
    DAT_146a8c6d0 = false;
    QueueTable::Iterator first = QueuedReferences.begin();
    QueueTable::Iterator iter = {first.current, first.limit};
    while (iter != QueuedReferences.end()) {
      if (iter.current)
        href = iter.current->key;
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
      typedef QueueTable::Entry Entry;
      Entry *const &slot = iter.current;
      Entry *next = slot;
      if (slot) {
        Entry *vacated = slot->next;
        if (vacated) {
          if (vacated == QueuedReferences.sentinel) {
            unsigned hash;
            FUN_141b107a0(&hash, slot->key.handle, 0);
            Entry *previous = QueuedReferences.entries +
                              (hash & (QueuedReferences.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = QueuedReferences.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            slot->key = vacated->key;
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++QueuedReferences.freeCount;
        }
        while (QueueTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
      FUN_1400e5880(this, spref.get(), href, 0);
    }
    DAT_146a8c6d0 = true;
    QueuedReferences.Clear();
    DelayedQueue.Clear();
  }
  FUN_141ca3f10(DAT_145fff088);
  FUN_141ca4100(DAT_145fff088);
}
}   // namespace f4m_1400e51e0

// @f4 0x1400e5580
namespace f4m_1400e5580 {
// src: PC_PDB_2019 0x1400e5580
// Shared/FileIO/ModelLoader.cpp

// The database flags read at 0x360; bit 1 marks the state that keeps the
// delayed-free flag set.
struct ModelDBFlags
{
    uint8_t unk0000[0x360];
    unsigned int unkFlag0 : 1;
    unsigned int bUnused : 1;
};

extern ModelDBFlags* DAT_145a73360;
extern unsigned char* DAT_1458cd0a0;

namespace BGSCombinedCellGeometryDB
{
    void PurgeCache(bool abMemoryPass);
}

namespace BSStaticTriShapeDB
{
    void FlushReleases(bool abMemoryPass);
}

void ProcessEmbeddedRegion(unsigned char* apData, bool abMemoryPass);

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

class ModelLoader
{
public:
    uint8_t unk0000[0x1308];
    bool bHasDelayedFree;   // 0x1308

    void ClearUnusedModels(bool abMemoryPass);
};

void ModelLoader::ClearUnusedModels(bool abMemoryPass)
{
    BSMemoryContext context(0x10);

    BGSCombinedCellGeometryDB::PurgeCache(abMemoryPass);

    if (!abMemoryPass && DAT_145a73360 != 0)
    {
        bool bUnused = DAT_145a73360->bUnused;
        if (bUnused)
        {
            bHasDelayedFree = true;
            return;
        }
    }

    ProcessEmbeddedRegion(DAT_1458cd0a0, abMemoryPass);
    BSStaticTriShapeDB::FlushReleases(abMemoryPass);
    bHasDelayedFree = false;
}
}   // namespace f4m_1400e5580

// @f4 0x1400e5690
namespace f4m_1400e5690 {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
  char pad08[0x120 - 8];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
};

template <class T> struct NiTObjectArray {
  void *vtbl;
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject> > m_children;
  char pad138[8];
};

class BSValueNode : public NiNode {
public:
  char pad140[4];
  int iValue;
};

class TESModel {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel();
};

class BGSAddonNode {
public:
  char pad00[0x68];
  TESModel model;
  char pad70[0xc2 - 0x70];
  unsigned char flags;
  bool IsDisabled() const { return (flags & 1) != 0; }
};

class TESDataHandler {
public:
  BGSAddonNode *GetAddonNode(unsigned int aiIndex) throw();
};

struct ModelEntry {
  char entryState[0x20];
  NiNode *model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(0), priority(0) {
    useLOD = 1;
    forceLoad = 0;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int FUN_141c8df60(const char *, void *, void *);

extern NiRTTI DAT_145fff100;
extern TESDataHandler *DAT_1458cf080;

class ModelLoader {
public:
  void LoadAddons(NiNode *apNode);
};

// src: PC_PDB_2019 0x1400e5690
void ModelLoader::LoadAddons(NiNode *apNode) {
  if (!apNode)
    return;
  if (apNode->IsKindOf(&DAT_145fff100)) {
    BGSAddonNode *pAddon = DAT_1458cf080->GetAddonNode(static_cast<BSValueNode *>(apNode)->iValue);
    if (pAddon && !pAddon->IsDisabled()) {
      ModelHandle handle;
      ModelArgs args;
      FUN_141c8df60(pAddon->model.GetModel(), &handle, &args);
    }
  }
  for (unsigned int i = 0; i < apNode->m_children.GetSize(); ++i) {
    NiAVObject *pChild = apNode->m_children.GetAt(i).m_pObject;
    if (pChild) {
      NiNode *pNode = pChild->IsNode();
      if (pNode)
        LoadAddons(pNode);
    }
  }
}
}   // namespace f4m_1400e5690

// @f4 0x1400e5880
namespace f4m_1400e5880 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t threadID;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class RefCountedObject
{
public:
    virtual void Destroy(uint32_t a_flags);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct ObjectPtr
{
    ObjectPtr(RefCountedObject* a_ptr) : ptr(a_ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~ObjectPtr()
    {
        RefCountedObject* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }

    RefCountedObject* ptr;
};

struct StoreFunctor
{
    ObjectPtr* result;
};

void FUN_141b107a0(uint32_t* a_out, uint32_t a_key, uint32_t a_seed);

struct ObjectMap;
void FUN_1400e7200(ObjectMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, StoreFunctor* a_functor);
void FUN_1400e7360(ObjectMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_wasRemoved);

struct ObjectMap
{
    void Find(const uint32_t& a_key, ObjectPtr& a_result)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, a_key, 0);
        StoreFunctor functor = { &a_result };
        FUN_1400e7200(this, entries, hash, &a_key, &functor);
    }

    void Remove(const uint32_t& a_key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, a_key, 0);
        bool wasRemoved;
        FUN_1400e7360(this, entries, hash, &a_key, &wasRemoved);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

struct Handler
{
    uint64_t unk00;
    uint64_t unk08;
    ObjectMap pending;
    uint64_t unk38;
    ObjectMap active;
    BSReadWriteLock lock;
};

struct Requester
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint16_t unk108;
    uint8_t state;
};

extern void* DAT_145fff088;

void FUN_141ca3420(void* a_manager, RefCountedObject* a_object, uint32_t a_flags);

void FUN_1400e5880(Handler* a_this, Requester* a_requester, const uint32_t* a_key, RefCountedObject* a_object)
{
    ObjectPtr object(a_object);
    bool moved = false;
    {
        BSAutoWriteLock locker(&a_this->lock);
        if (!object.ptr)
            a_this->pending.Find(*a_key, object);
        if (object.ptr) {
            a_this->active.Remove(*a_key);
            moved = true;
        }
    }
    if (moved) {
        FUN_141ca3420(DAT_145fff088, object.ptr, 0);
        if (a_requester)
            a_requester->state = 3;
    }
}
}   // namespace f4m_1400e5880

// @f4 0x1400e5a70
namespace f4m_1400e5a70 {
// src: PC_PDB_2019 0x1400e5a70

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern __declspec(thread) uint32_t DAT_146a8c6d4;

struct ContextScope_1400e5a70 {
    int32_t iPrevious;

    ContextScope_1400e5a70(int32_t aiContext) : iPrevious(DAT_146a8c9c0) {
        DAT_146a8c9c0 = aiContext;
    }
    ~ContextScope_1400e5a70() {
        DAT_146a8c9c0 = iPrevious;
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint32_t uiFormFlags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;

    bool HasDistantFlag() const {
        return (uiFormFlags >> 6) & 1;
    }
};

class QueuedFile;

class TESModel {
public:
    virtual ~TESModel();
    void QueueChildData(QueuedFile* apFile, unsigned int auiArg) const;
    uint64_t unk08;
};

class TESBoundObject : public TESForm {
public:
    uint8_t unk20[0x48];
};

class TESObjectTREE : public TESBoundObject, public TESModel {
public:
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk30[0xB0];
    TESObjectTREE* pObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry_14000ac90 {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry_14000ac90 DAT_1438cd030[];

struct SmartPtr_14000ac90 : NiPointer<TESObjectREFR> {
    using NiPointer<TESObjectREFR>::operator=;
};

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut)
{
    unsigned int uiHandle = *apHandle;
    if (uiHandle == 0) {
        arOut = nullptr;
        return false;
    }
    unsigned int uiIndex = uiHandle & 0x1FFFFF;
    unsigned int uiAge = uiHandle & 0x3E00000;
    HandleEntry_14000ac90& rEntry = DAT_1438cd030[uiIndex];
    TESObjectREFR* pObj = rEntry.pObject ? static_cast<TESObjectREFR*>(rEntry.pObject) : nullptr;
    arOut = pObj;
    if ((rEntry.uiFlags & 0x3E00000) != uiAge || (rEntry.uiFlags & 0x4000000) == 0) {
        arOut = nullptr;
        return false;
    }
    return arOut.m_pObject != nullptr;
}

struct ArgsType {
    int32_t eLODFadeMult;
    uint32_t uiUnk04;
    uint8_t bFlag0 : 1;
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;

    ArgsType(int32_t aeLOD)
        : eLODFadeMult(aeLOD), uiUnk04(0),
          bFlag0(1), bFlag1(0), bFlag2(1), bFlag3(1), bFlag4(0), bFlag5(1) {}
};

class QueuedFile {
public:
    virtual ~QueuedFile();
    uint8_t unk08[0x38];
    int32_t iContext;
    uint8_t unk44[0x7C];
    uint32_t uiCount;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t uiFirstHandle;
    uint8_t unkD4[0x234];
    uint32_t uiRefHandle;
};

class QueuedReference : public QueuedFile {
public:
};

class QueuedTree : public QueuedReference {
public:
    virtual void QueueModels();
    void QueueModel(TESModel* apModel, const ArgsType& arArgs);
};

int32_t FUN_1400fead0(TESBoundObject* apObject);
bool FUN_1403f4c90(const TESObjectREFR* apRef);
void FUN_1401376b0(QueuedReference* apHandles, TESModel* apModel, const ArgsType& arArgs);

inline void QueuedTree::QueueModel(TESModel* apModel, const ArgsType& arArgs)
{
    uint32_t uiPrevCount = uiCount;
    FUN_1401376b0(this, apModel, arArgs);
    if (uiPrevCount < uiCount) {
        uiFirstHandle = uiPrevCount;
    }
}

// src: PC_PDB_2019 0x1400e5a70
void QueuedTree::QueueModels()
{
    ContextScope_1400e5a70 kScope(iContext);

    uint32_t hRef = uiRefHandle;
    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&hRef, spref);

    if (spref) {
        TESObjectTREE* pTree = spref->pObject;
        pTree->QueueChildData(this, DAT_146a8c6d4);

        int32_t eLOD = FUN_1400fead0(pTree);
        bool bDistant = FUN_1403f4c90(spref);
        if (!bDistant) {
            TESObjectTREE* pBase = spref->pObject;
            if (pBase && pBase->cFormType == 0x1B && pBase->HasDistantFlag()) {
                bDistant = true;
            }
        }
        if (bDistant) {
            eLOD = 6;
        }

        QueueModel(static_cast<TESModel*>(pTree), ArgsType(eLOD));
    }
}
}   // namespace f4m_1400e5a70

// @f4 0x1400e5be0
namespace f4m_1400e5be0 {
class HandleManager;
class BSTreeNode;
class BSLeafAnimNode;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: RTTI (NiRTTI: the run-time type record of a scene graph class)
class NiRTTI
{
public:
    const char* m_pcName;       // 00
    const NiRTTI* m_pkBaseRTTI; // 08
};

// The type records of the two tree node classes.
extern const NiRTTI DAT_146721a48;     // src: reasoned name (BSTreeNode::ms_RTTI)
extern const NiRTTI DAT_146721a38;     // src: reasoned name (BSLeafAnimNode::ms_RTTI)

// src: RTTI (NiObject; its NiRefObject base is folded in)
// src: modding-community layout (GetRTTI in virtual slot 2)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI (NiAVObject; only its NiObject base is needed here)
class NiAVObject : public NiObject
{
};

// src: PC_PDB_2019 (BSTreeManager)
class BSTreeManager
{
public:
    void AddSkinnedTree(BSTreeNode* apNode);        // src: PC_PDB_2019 0x140695000
    void AddTree(BSLeafAnimNode* apNode);           // src: PC_PDB_2019 0x1406956d0
};

// The tree manager singleton.
extern BSTreeManager* DAT_1458d0890;   // src: PC_PDB_2019 (BSTreeManager::pinstanceS)

// src: RTTI (QueuedReference; its base classes are folded in, the members before 308 are not used here)
class QueuedReference
{
public:
    virtual ~QueuedReference();

protected:
    void DoAttach3D();                              // src: PC_PDB_2019 0x1400e20c0

    // src: reasoned name (the handle of the reference, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetRefHandle() const { return hRef; }

public:
    uint64_t unk008;                    // 008
    uint64_t unk010;                    // 010
    uint64_t unk018;                    // 018
    uint64_t unk020;                    // 020
    uint64_t unk028;                    // 028
    uint64_t unk030;                    // 030
    uint64_t unk038;                    // 038
    uint64_t unk040;                    // 040
    uint64_t unk048;                    // 048
    uint64_t unk050;                    // 050
    uint64_t unk058;                    // 058
    uint64_t unk060;                    // 060
    uint64_t unk068;                    // 068
    uint64_t unk070;                    // 070
    uint64_t unk078;                    // 078
    uint64_t unk080;                    // 080
    uint64_t unk088;                    // 088
    uint64_t unk090;                    // 090
    uint64_t unk098;                    // 098
    uint64_t unk0a0;                    // 0a0
    uint64_t unk0a8;                    // 0a8
    uint64_t unk0b0;                    // 0b0
    uint64_t unk0b8;                    // 0b8
    uint64_t unk0c0;                    // 0c0
    uint64_t unk0c8;                    // 0c8
    uint64_t unk0d0;                    // 0d0
    uint64_t unk0d8;                    // 0d8
    uint64_t unk0e0;                    // 0e0
    uint64_t unk0e8;                    // 0e8
    uint64_t unk0f0;                    // 0f0
    uint64_t unk0f8;                    // 0f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t unk1e8;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t unk200;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t unk240;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t unk280;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t unk298;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t unk2f0;                    // 2f0
    uint64_t unk2f8;                    // 2f8
    uint64_t unk300;                    // 300
    BSPointerHandle<TESObjectREFR> hRef;            // 308
    NiAVObject* p3D;                                // 310
};

// src: PC_PDB_2019 (QueuedTree; 0x328 bytes)
class QueuedTree : public QueuedReference
{
public:
    virtual void DoAttach();
};

// src: PC_PDB_2019 0x1400e5be0
void QueuedTree::DoAttach()
{
    // Q14: the handle is copied first by the by-value getter; the member handed straight to the lookup is
    // passed by its address and compiles to different code (no copy of the handle on the stack).
    // The reference this tree is queued for, if it still exists.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(GetRefHandle()));
    if (spref) {
        // Hand the loaded tree to the tree manager by its exact node class.
        NiAVObject* pTree = p3D;
        if (pTree) {
            if (pTree->GetRTTI() == &DAT_146721a48)
                DAT_1458d0890->AddSkinnedTree((BSTreeNode*)pTree);
            else if (pTree->GetRTTI() == &DAT_146721a38)
                DAT_1458d0890->AddTree((BSLeafAnimNode*)pTree);
        }
        // Attach the loaded model to the reference.
        DoAttach3D();
    }
}
}   // namespace f4m_1400e5be0

// @f4 0x1400e5eb0
namespace f4m_1400e5eb0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class ExtraDataList;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint32_t uiUnknown14;   // meaning unknown
    uint16_t usUnknown18;   // meaning unknown
    uint8_t ucFormType;     // +0x1A, 0x41 is an actor
    uint8_t ucUnknown1B;    // meaning unknown
    uint32_t uiUnknown1C;   // meaning unknown
};

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

enum IO_TASK_PRIORITY : uint8_t
{
    IO_TASK_PRIORITY_UNKNOWN
};

class AIProcess;

class Actor : public TESObjectREFR
{
public:
    void PreloadPermanentMagic();

    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    AIProcess* pProcess;   // +0x300 (name is a guess)
};

class AIProcess
{
public:
    void QueueBodyPartData(const Actor& arActor, IO_TASK_PRIORITY aePriority);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// Base of QueuedActor; only the fields this function reads are named.
class QueuedReference
{
protected:
    virtual void QueueModels();

public:
    uint32_t uiUnknown08;   // meaning unknown
    uint16_t usUnknown0C;   // meaning unknown
    uint8_t ucUnknown0E;    // meaning unknown
    IO_TASK_PRIORITY ePriority;   // +0x0F (name is a guess)
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    int32_t iMemoryContext;   // +0x40 (name is a guess)
    uint32_t uiUnknown44;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hRef;   // +0x308 (name is a guess)
    uint32_t uiUnknown30C;   // meaning unknown
};

class QueuedActor : public QueuedReference
{
protected:
    virtual void QueueModels();
};

// src: PC_PDB_2019 0x1400e5eb0
void QueuedActor::QueueModels()
{
    MemoryContextScope kContext(iMemoryContext);

    NiPointer<TESObjectREFR> spref;
    BSPointerHandle<TESObjectREFR> hRefCopy(hRef);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefCopy, spref);
    Actor* pActor = 0;
    if (spref)
        pActor = spref->ucFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
    if (pActor)
    {
        pActor->PreloadPermanentMagic();
        AIProcess* pProcess = pActor->pProcess;
        if (pProcess)
            pProcess->QueueBodyPartData(*pActor, ePriority);
    }
    QueuedReference::QueueModels();
}
}   // namespace f4m_1400e5eb0

// @f4 0x1400e5fe0
namespace f4m_1400e5fe0 {
// src: PC_PDB_2019 0x1400e5fe0
// QueuedCharacter::BackgroundClone (Shared/FileIO/ModelLoader.cpp): clones the queued reference on the loader thread,
// then attaches the head parts with the reference and its 3D published to this thread.

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    char m_pad08[0x20 - 0x08];
};

class NiAVObject;

// src: PC_PDB_2019 (NiPointer<T> over a BSHandleRefObject count)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* p, Adopt) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The shared map's name for NiPointer<TESObjectREFR> as filled by the handle lookup.
// (a reference the caller then owns)
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : pObject(0) {}
    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle_14000ac90(const unsigned int* phHandle, SmartPtr_14000ac90& arspObject);

// The reference a handle points to, or none.
inline NiPointer<TESObjectREFR> GetSmartPointer(uint32_t hHandle)
{
    SmartPtr_14000ac90 spObject;
    ResolveHandle_14000ac90(&hHandle, spObject);
    return NiPointer<TESObjectREFR>(spObject.pObject, NiPointer<TESObjectREFR>::Adopt());
}

extern __declspec(thread) TESObjectREFR* DAT_146a8c720;   // the reference whose 3D this thread is building
extern __declspec(thread) NiAVObject* DAT_146a8c718;      // that 3D

// src: PC_PDB_2019 (QueuedReference, reduced)
class QueuedReference
{
public:
    virtual ~QueuedReference();

protected:
    virtual bool BackgroundClone();

public:
    char m_pad08[0x40 - 0x08];
    uint32_t uiMemoryContext;              // 40
    char m_pad44[0x308 - 0x44];
    uint32_t hRef;                         // 308
    NiAVObject* p3D;                       // 310
};

class QueuedActor : public QueuedReference
{
};

// src: PC_PDB_2019 (QueuedCharacter)
class QueuedCharacter : public QueuedActor
{
public:
    virtual bool BackgroundClone();
    void AttachHeadParts();
};

bool QueuedCharacter::BackgroundClone()
{
    MemoryContextScope scope(uiMemoryContext);
    bool bResult = QueuedReference::BackgroundClone();
    if (bResult && p3D)
    {
        NiPointer<TESObjectREFR> spref(GetSmartPointer(hRef));
        NiAVObject* pClone3D = p3D;
        DAT_146a8c720 = spref;
        DAT_146a8c718 = pClone3D;
        AttachHeadParts();
        DAT_146a8c720 = 0;
        DAT_146a8c718 = 0;
    }
    return bResult;
}
}   // namespace f4m_1400e5fe0
