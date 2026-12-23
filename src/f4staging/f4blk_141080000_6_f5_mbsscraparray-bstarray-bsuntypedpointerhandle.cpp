// src/f4staging/f4blk_141080000_6_f5_mbsscraparray-bstarray-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1410866a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_1410866a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class CombatBlackboard;
class HandleManager;

class BGSSaveLoadScrapBuffer {
public:
  char *pBuffer;
  ScrapHeap *pScrapHeap;
  unsigned uiSize;
};
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  BGSSaveLoadScrapBuffer Buffer;
  unsigned iBufferSize, iBufferPosition;
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &aiFormID);
};

extern TESForm *FUN_140152c90(unsigned aiSearchID);
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned DAT_1438cce04;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->m_uiRefCount & 0x3ff)) {
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > invalid;
    invalid.iBits = DAT_1438cce04;
    return invalid;
  }
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(FUN_140152c90(formID));
  out = MakeHandle<T>(form);
}

class PathingRefObject {
public:
  virtual ~PathingRefObject();
  volatile long refCount;
};
class Container14249c4f0 {
public:
  ~Container14249c4f0();
  void operator delete(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
  }
  volatile long refCount;
};
class PathingVirtualRef {
public:
  virtual ~PathingVirtualRef();
  virtual void Unk1();
  virtual void IncRef();
  virtual int DecRef();
};
template <class T> class PathingPointer {
public:
  static void Release(T *object) {
    if (_InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  ~PathingPointer() {
    T *object = ptr;
    if (object)
      Release(object);
  }
  T *ptr;
};
class PathingVirtualPointer {
public:
  static void Release(PathingVirtualRef *object) {
    if (object->DecRef() == 0)
      delete object;
  }
  ~PathingVirtualPointer() {
    if (ptr)
      Release(ptr);
  }
  PathingVirtualRef *ptr;
};
template <class P> struct PathingMapEntry {
  unsigned __int64 key;
  P value;
};

template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i) items[i].~T();
  }
};

class PathingSmartPointerMaps;
class CombatObjectLoadManager;
extern __declspec(thread) PathingSmartPointerMaps *DAT_146a8c8d8;
extern __declspec(thread) CombatObjectLoadManager *DAT_146a8c8e8;

class PathingSmartPointerMaps {
public:
  PathingSmartPointerMaps() { DAT_146a8c8d8 = this; }
  __forceinline ~PathingSmartPointerMaps() { DAT_146a8c8d8 = 0; }
  BSScrapArray<PathingMapEntry<PathingPointer<PathingRefObject> > > objects;
  BSScrapArray<PathingMapEntry<PathingPointer<Container14249c4f0> > > containers;
  BSScrapArray<PathingMapEntry<PathingVirtualPointer> > requests;
};

extern const char DAT_143789d2c;
struct CombatObjectTable {
  CombatObjectTable()
      : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_143789d2c),
        entries(0) {}
  unsigned flags, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocator;
  void *entries;
};
// The table destructor receives the kernel after the map policy.
extern void FUN_140cf7e00(CombatObjectTable *self);
struct CombatObjectMap {
  ~CombatObjectMap() { FUN_140cf7e00(&table); }
  void *state;
  CombatObjectTable table;
};
class CombatObjectLoadManager {
public:
  CombatObjectLoadManager() { DAT_146a8c8e8 = this; }
  __forceinline ~CombatObjectLoadManager() { DAT_146a8c8e8 = 0; }
  CombatObjectMap objects;
};

class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  char groupData[0x120];
  CombatGroup(unsigned);
  void LoadGame(BGSLoadGameBuffer *);
  void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class CombatGroupArray {
public:
  virtual ~CombatGroupArray();
  CombatGroup **entries;
  unsigned short capacity, size, count, growBy;
  // SetSize receives the array as its first argument and the new capacity as its second.
  void FUN_14108a3f0(unsigned);
  void SetAt(unsigned index, CombatGroup *group) {
    if (index >= capacity) FUN_14108a3f0(index + growBy);
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      ++count;
    } else if (!entries[index]) ++count;
    entries[index] = group;
  }
};
// Rehash receives the actor map kernel at the start of its storage policy.
extern void FUN_141089ef0(void *);
namespace BSCRC32 {
void GenerateCRC(unsigned &crc, unsigned data, unsigned initial);
}
__forceinline unsigned HashKey(const ActorHandle &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, key.iBits, 0);
  return crc;
}

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
    Entry(const ActorHandle &k, __int64 v, Entry *n) {
      key = k;
      value = v;
      next = n;
    }
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline bool Insert(Entry *cells, unsigned h, const ActorHandle &key, const __int64 &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = cells + (h & mask);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key.iBits == key.iBits) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->next = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(const ActorHandle &key, const __int64 &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, key.iBits, 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      FUN_141089ef0(this);
  }
};

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};
class CombatThreatMap;
class CombatPositionMap;
extern CombatThreatMap *DAT_1458d3478;
extern CombatPositionMap *DAT_145a5cd58;
extern const float DAT_142c4b1f4;
extern const char DAT_142c4bb83[];
extern void FUN_140e8f200(AITimeStamp*, BGSLoadGameBuffer*);
extern void FUN_140e8f110(AITimer*, BGSLoadGameBuffer*);
class BSMusicType { public: virtual ~BSMusicType(); };
class BGSMusicType : public TESForm, public BSMusicType {};
struct BSMusicEvent {
  BSMusicType *type; unsigned event; const char *name;
  BSMusicEvent(BSMusicType *music, unsigned kind, const char *label) : type(music), event(kind), name(label) {}
};

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
  CombatGroupArray CombatGroups;
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;
  AITimeStamp fCombatMusicStartedTimeStamp;
  AITimer CombatMusicStopTimer, CombatMusicUpdateTimer;
  unsigned uiCombatantCount, uiNextGroupID;
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};
extern void FUN_1410a9450(CombatThreatMap *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern void FUN_1408c1790(CombatPositionMap *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern void FUN_1410017d0(CombatBlackboard *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern class BGSMusicType * FUN_14082fd60();
extern void FUN_142486d40(struct BSMusicEvent const & arEvt);

// src: PC_PDB_2019 0x1410866a0
void CombatManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  PathingSmartPointerMaps pathingSmartPointerMaps;
  CombatObjectLoadManager combatObjectLoadManager;
  apLoadGameBuffer->LoadDataEndian(&uiNextGroupID, 4, 4);
  if (unsigned count = apLoadGameBuffer->LoadVariableSizedValue()) {
    CombatGroupArray *groups = &CombatGroups;
    size_t left = count;
    do {
      unsigned igroupNum = 0;
      apLoadGameBuffer->LoadDataEndian(&igroupNum, 4, 4);
      unsigned igroupID = 0;
      apLoadGameBuffer->LoadDataEndian(&igroupID, 4, 4);
      CombatGroup *group = new CombatGroup(0);
      group->uiGroupNum = igroupNum;
      group->uiGroupID = igroupID;
      group->LoadGame(apLoadGameBuffer);
      groups->SetAt(igroupNum, group);
    } while (--left);
  }
  FUN_1410a9450(DAT_1458d3478, apLoadGameBuffer);
  FUN_1408c1790(DAT_145a5cd58, apLoadGameBuffer);
  unsigned skip = apLoadGameBuffer->LoadVariableSizedValue();
  unsigned end = apLoadGameBuffer->iBufferPosition + skip;
  if (apLoadGameBuffer->iBufferPosition < end) apLoadGameBuffer->iBufferPosition = end;
  if (unsigned count = apLoadGameBuffer->LoadVariableSizedValue()) {
    size_t left = count;
    do {
      ActorHandle handle;
      LoadHandle(apLoadGameBuffer, handle);
      pLocalActorTargetingMap->table.SetAt(handle, 0);
    } while (--left);
  }
  if (apLoadGameBuffer->GetVersion() >= 24)
    FUN_1410017d0(pCombatBlackboard, apLoadGameBuffer);
  FUN_140e8f200(&fCombatMusicStartedTimeStamp, apLoadGameBuffer);
  FUN_140e8f110(&CombatMusicStopTimer, apLoadGameBuffer);
  FUN_140e8f110(&CombatMusicUpdateTimer, apLoadGameBuffer);
  if (fCombatMusicStartedTimeStamp.fTimeStamp != DAT_142c4b1f4) {
    BGSMusicType *music = FUN_14082fd60();
    BSMusicType *type = music;
    FUN_142486d40(BSMusicEvent(type, 0, DAT_142c4bb83));
  }
}
}   // namespace f4m_1410866a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
