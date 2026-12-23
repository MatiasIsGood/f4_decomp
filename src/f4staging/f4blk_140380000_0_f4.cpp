// src/f4staging/f4blk_140380000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1403800f0
namespace f4m_1403800f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// The memory context of the current thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct Unknown1403800f0ContextScope {
    explicit Unknown1403800f0ContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~Unknown1403800f0ContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1403800f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;
class BGSLocationRefType;

// The base of every form.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (GetFile)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A position in a BSTArray<BGSLocationRefType*>.
class Unknown1403800f0Iterator {
public:
    explicit Unknown1403800f0Iterator(BGSLocationRefType* const* item) : item(item) {}
    BGSLocationRefType* const*& Get() { return item; }
    BGSLocationRefType* const& operator*() const { return *item; }
    Unknown1403800f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1403800f0Iterator& other) const { return item != other.item; }

    BGSLocationRefType* const* item;
};

// A BSTArray<BGSLocationRefType*> on the heap allocator.
class Unknown1403800f0RefTypeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1403800f0Iterator begin() const
    {
        BGSLocationRefType* const* first = nullptr;
        if (size) {
            first = static_cast<BGSLocationRefType* const*>(data);
        }
        return Unknown1403800f0Iterator(first);
    }
    Unknown1403800f0Iterator end() const
    {
        BGSLocationRefType* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSLocationRefType* const*>(data) + size;
        }
        return Unknown1403800f0Iterator(last);
    }
};

// A reference.  src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    bool HasLocationRefType(BGSLocationRefType* apType) const;
    BGSLocationRefType* GetBaseLocationRefType() const;
};

// TESObjectREFR::GetLocRefTypeArray.  src: f4decomp_symbols.json
const Unknown1403800f0RefTypeArray* FUN_140480d80(const TESObjectREFR* apRef);

// Whether a file is a master file.  src: f4decomp_symbols.json (folded)
bool FUN_140131f50(TESFile* apFile);

// Where an unloaded reference is.  src: PC_PDB_2019 UnloadedRefData
struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}

    uint32_t iRefID;
    uint32_t iParentSpaceID;
    uint32_t uiCellKey;
};

// A special reference of a location.  src: PC_PDB_2019 SpecialRefData
struct SpecialRefData {
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

// Matches the special references of one reference.
struct Unknown1403800f0IsRef {
    TESObjectREFR** ppRef;
};

// A BSTArray<SpecialRefData> on the heap allocator.
class Unknown1403800f0SpecialRefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Push(const SpecialRefData& arData)
    {
        Unknown1403800f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SpecialRefData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            SpecialRefData* slot = static_cast<SpecialRefData*>(data) + index;
            if (slot) {
                *slot = arData;
            }
        }
    }
};

// The special references of a location.  src: f4decomp_symbols.json (SpecialRefDataArray::Add)
class SpecialRefDataArray : public Unknown1403800f0SpecialRefArray {
public:
    uint32_t Add(const SpecialRefData& arData);
};

// BSTArray<SpecialRefData>::ConditionalRemove.  src: PC_PDB_2019 0x140383e10
void FUN_140383e10(SpecialRefDataArray* apArray, const Unknown1403800f0IsRef& arPredicate, bool abAll);

// A location.  src: PC_PDB_2019 BGSLocation
class BGSLocation {
public:
    static void FillUnloadedRefDataForRef(TESObjectREFR* apRef, UnloadedRefData& arData);
    void AddSpecialRef(TESObjectREFR* apRef);

    void* vtable;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* pFullNameVtable;
    void* sFullName;
    void* pKeywordFormVtable;
    void* pKeywordFormBaseVtable;
    void* pKeywords;
    uint32_t uiNumKeywords;
    BGSLocation* pParentLoc;
    void* pUnreportedCrimeFaction;
    void* pMusicType;
    void* pZone;
    uint32_t hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    uint32_t hHorseLocMarker;
    SpecialRefDataArray SpecialRefsA;
};

// Adds the special references of a reference to the location, first dropping the ones it had.
// src: PC_PDB_2019 0x1403800f0
void BGSLocation::AddSpecialRef(TESObjectREFR* apRef)
{
    Unknown1403800f0ContextScope context(0x68);
    if (apRef) {
        if (apRef->GetFile(0) && FUN_140131f50(apRef->GetFile(0))) {
            Unknown1403800f0IsRef isRef = { &apRef };
            FUN_140383e10(&SpecialRefsA, isRef, true);
        }
        if (!apRef->IsDeleted() && apRef->HasLocationRefType(nullptr)) {
            const Unknown1403800f0RefTypeArray* pTypes = FUN_140480d80(apRef);
            if (pTypes) {
                for (auto pType : *pTypes) {
                    SpecialRefData refdata;
                    refdata.pType = pType;
                    FillUnloadedRefDataForRef(apRef, refdata.RefData);
                    SpecialRefsA.Push(refdata);
                }
            } else if (apRef->GetBaseLocationRefType()) {
                SpecialRefData refdata;
                refdata.pType = apRef->GetBaseLocationRefType();
                FillUnloadedRefDataForRef(apRef, refdata.RefData);
                SpecialRefsA.Add(refdata);
            }
        }
    }
}
}   // namespace f4m_1403800f0

// @f4 0x140380600
namespace f4m_140380600 {
class BSReadWriteLock;
extern BSReadWriteLock DAT_1459d6538;
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
struct Handle {
  unsigned id;
  Handle() : id(0) {}
};
struct ParentData {
  Handle parent;
  bool opposite;
  ParentData &operator=(const ParentData &value) {
    parent = value.parent;
    opposite = value.opposite;
    return *this;
  }
};
class TESObjectREFR {
public:
  char formHeader[0x10];
  unsigned flags;
  char formTail[12];
  struct HandleRef {
    virtual ~HandleRef();
    virtual void DeleteThis();
    long count;
    void release() {
      if (!(_InterlockedDecrement(&count) & 0x3ff))
        DeleteThis();
    }
  } handle;
};
struct RefrPtr {
  TESObjectREFR *ptr;
  RefrPtr() : ptr(0) {}
  ~RefrPtr() {
    if (ptr)
      ptr->handle.release();
  }
};
extern bool FUN_14000ab60(Handle &, RefrPtr &);
template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  Slot<T> *find(unsigned key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};
struct RefFlags {
  unsigned flags, referenceState;
};
extern Table<ParentData> DAT_1436e8cb8;
extern Table<RefFlags> DAT_1436e8d48;
extern Table<bool> DAT_1436e8d18;
class BGSLocation {
public:
  static bool IsRefDisabled(unsigned);
};
// src: PC_PDB_2019 0x140380600
bool BGSLocation::IsRefDisabled(unsigned auiRefID) {
  bool disabled = false;
  ParentData parentdata;
  if (DAT_1436e8cb8.get(auiRefID, parentdata)) {
    RefrPtr spparent;
    FUN_14000ab60(parentdata.parent, spparent);
    if (spparent.ptr) {
      disabled = parentdata.opposite ? !((spparent.ptr->flags >> 11) & 1)
                                     : ((spparent.ptr->flags >> 11) & 1) != 0;
    }
  } else {
    FUN_141b10930(&DAT_1459d6538);
    Slot<RefFlags> *entry = DAT_1436e8d48.find(auiRefID);
    bool found = entry != 0;
    unsigned flags = 0;
    if (found)
      flags = entry->value.flags;
    FUN_141b10bf0(&DAT_1459d6538);
    if (found)
      disabled = ((flags >> 1) & 1) != 0;
    else
      DAT_1436e8d18.get(auiRefID, disabled);
  }
  return disabled;
}
}   // namespace f4m_140380600

// @f4 0x140380a10
namespace f4m_140380a10 {
extern "C" __declspec(dllimport) int __cdecl
memcpy_s(void *dst, size_t dstSize, const void *src, size_t count) throw();

extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();

  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) {
    pLock->LockForWrite();
  }
  ~BSAutoWriteLock() throw() {
    if (pLock) {
      pLock->UnlockWrite();
    }
  }

  BSReadWriteLock *pLock;
};

class BGSLocation;
class BGSLocationRefType;

class ExtraDataList {
public:
  BGSLocation *GetLocation() const throw();
};

class TESForm {
public:
  bool IsCreated() const throw();

  void *vtable;
  void *pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
};

class TESObjectREFR : public TESForm {
public:
  char pad018[0x100 - 0x18];
  ExtraDataList *pExtraList;
};

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

// A scatter table keyed by form ID.
template <class T> struct BSTHashMap {
  struct Entry {
    unsigned int key;
    T value;
    Entry *next;
  };
  void *pad00;
  unsigned int pad08;
  unsigned int capacity;
  unsigned int freeCount;
  unsigned int lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline void Remove(unsigned int key) throw() {
    unsigned int hash;
    FUN_141b107a0(hash, key, 0);
    if (!entries)
      return;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
  }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  struct iterator : public BSTArrayIteratorBase {
    iterator(T *apItem) : pItem(apItem) {}
    T *operator->() const { return pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const {
      return pItem != arOther.pItem;
    }
    T *pItem;
  };

  T *GetData() { return static_cast<T *>(data); }
  __forceinline iterator begin() {
    if (!size)
      return iterator(0);
    return iterator(GetData());
  }
  __forceinline iterator end() {
    if (!size)
      return iterator(0);
    return iterator(GetData() + size);
  }
  __forceinline iterator RemoveFast(iterator aWhere) {
    unsigned int index = static_cast<unsigned int>(aWhere.pItem - GetData());
    unsigned int remaining = size - index - 1;
    unsigned int moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(T));
    --size;
    if (!size)
      return iterator(0);
    return iterator(GetData() + index);
  }
};

class BGSLocation {
public:
  static void ClearCreatedRef(TESObjectREFR &arRef);

  char pad000[0xd0];
  BSTArray<BSTTuple<BGSLocationRefType *, unsigned int> > NewSpecialRefsA;
};

extern BSReadWriteLock DAT_1459d6538;
extern BSTHashMap<void *> DAT_1436e8d40;

// src: PC_PDB_2019 0x140380a10
void BGSLocation::ClearCreatedRef(TESObjectREFR &arRef) {
  if (arRef.IsCreated()) {
    BSAutoWriteLock lock(DAT_1459d6538);
    DAT_1436e8d40.Remove(arRef.iFormID);
    BGSLocation *pLocation = arRef.pExtraList->GetLocation();
    if (pLocation) {
      BSTArray<BSTTuple<BGSLocationRefType *, unsigned int> >::iterator it =
          pLocation->NewSpecialRefsA.begin();
      while (pLocation && it != pLocation->NewSpecialRefsA.end()) {
        if (it->second == arRef.iFormID) {
          it = pLocation->NewSpecialRefsA.RemoveFast(it);
        } else {
          ++it;
        }
      }
    }
  }
}
}   // namespace f4m_140380a10

// @f4 0x140380be0
namespace f4m_140380be0 {
class BSReadWriteLock
{
public:
    __declspec(noalias) void LockForWrite();
    __declspec(noalias) void UnlockWrite();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

struct BSWriteLockGuard
{
    BSReadWriteLock* pLock;
    BSWriteLockGuard(BSReadWriteLock* p) : pLock(p) { pLock->LockForWrite(); }
    ~BSWriteLockGuard() { pLock->UnlockWrite(); }
};

struct MemoryContextGuard
{
    uint32_t uiPrev;
    MemoryContextGuard(uint32_t c) : uiPrev(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = uiPrev; }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct SpecialRefMetaData
{
    unsigned int uiFlags;
    unsigned int uiLastSeenTime;
};

struct NoOpPreviousValueFunctor {};
struct SpecialRefMetaEntry;

bool FUN_140386a20(void* pTable, SpecialRefMetaEntry* pEntries, unsigned int uiHash, const unsigned int& arKey, const SpecialRefMetaData& arValue, NoOpPreviousValueFunctor& arFunctor);
void FUN_14038b550(void* pTable);

extern unsigned char DAT_1436e8d48[];
extern SpecialRefMetaEntry* DAT_1436e8d68;
extern BSReadWriteLock DAT_1459d6538;

class BGSLocation
{
public:
    static void SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arData);
};

// src: PC_PDB_2019 0x140380be0
void BGSLocation::SetRefMetaData(unsigned int auiRefID, const SpecialRefMetaData& arData)
{
    MemoryContextGuard context(0x68);
    BSWriteLockGuard locker(&DAT_1459d6538);
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiRefID, 0);
    const unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!FUN_140386a20(DAT_1436e8d48, DAT_1436e8d68, hash, auiRefID, arData, functor))
        FUN_14038b550(DAT_1436e8d48);
}
}   // namespace f4m_140380be0
