// src/f4staging/f4blk_140410000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14041a500
namespace f4m_14041a500 {
class BGSSoundDescriptorForm;
namespace RefrAudioUtils {
struct RefrLoopingSoundEntry {
  long refCount;
  const BGSSoundDescriptorForm *pSound;
  float MaxDistSq;
  bool Active;
  static void operator delete(void *value) { MemoryManager::Instance().Deallocate(value, false); }
};
}
using RefrAudioUtils::RefrLoopingSoundEntry;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > SoundHandle;
struct Entry {
  SoundHandle key;
  RefrLoopingSoundEntry *value;
  Entry *next;
};
extern bool FUN_14000ab60(SoundHandle &, TESObjectREFR *&);
class BSAudioManager { public: float GetListenerDistanceSq(const NiPoint3 &) const; };
class BSAudio : public BSAudioManager {};
extern BSAudio &FUN_141ac9a70();
extern void FUN_140416d10(TESObjectREFR &, unsigned short);
extern void FUN_140416b50(TESObjectREFR &, unsigned short);
extern unsigned short DAT_1436ea1a0;
namespace BSCRC32 { void GenerateCRC(unsigned &, unsigned, unsigned); }
extern Entry &FUN_1404272c0(Entry *, const Entry &);

struct ReferenceOwner {
  TESObjectREFR *ptr;
  explicit ReferenceOwner(TESObjectREFR *ref) : ptr(ref) {}
  ~ReferenceOwner() { if (ptr) ptr->DecRefCount(); }
  TESObjectREFR *operator->() const { return ptr; }
  TESObjectREFR &operator*() const { return *ptr; }
  operator bool() const { return ptr != 0; }
};
class lambda_95acb38feef556d7018db3c4fdc1d21f {
public:
  __forceinline bool operator()(SoundHandle key, RefrLoopingSoundEntry *const &sound) const {
    TESObjectREFR *ref = 0;
    FUN_14000ab60(key, ref);
    ReferenceOwner object(ref);
    if (!object) return true;
    float distanceSq = FUN_141ac9a70().GetListenerDistanceSq(object->data.Location);
    if (sound->Active && distanceSq > sound->MaxDistSq) {
      FUN_140416d10(*object, DAT_1436ea1a0);
      sound->Active = false;
    } else if (!sound->Active && distanceSq <= sound->MaxDistSq) {
      FUN_140416b50(*object, 0);
      sound->Active = true;
    }
    return false;
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<SoundHandle, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<SoundHandle, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SoundHandle>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14041a500
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const lambda_95acb38feef556d7018db3c4fdc1d21f &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, curr->key.iBits, 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
          ++following;
        } else {
          FUN_1404272c0(curr, *next);
          removed = next;
          if (next < curr)
            ++following;
        }
        removed->next = 0;
        RefrLoopingSoundEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->refCount)) {
            delete entry;
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_14041a500
