// src/f4staging/f4blk_140c80000_c_f4_mbsscraparray-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140c8c6b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140c8c6b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual bool CanPlay(float afDistance) const;
};

class BGSSoundDescriptorForm {
public:
  char formHeader[0x14];
  unsigned formID;
  char formTail[8];
  BSISoundDescriptor descriptor;
  unsigned GetFormID() const { return formID; }
};

struct TESRegionSound {
  BGSSoundDescriptorForm *sound;
  unsigned flags;
  float chance;
};

class BSSoundHandle {
public:
  unsigned soundID;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
  void *operator new(size_t size);
};

class BSAudioManager {
public:
  char pad[0x20c];
  unsigned char flags;
};

class TESRegionData;
class TESRegionDataList;
class TESRegion {
public:
  char pad[0x20];
  TESRegionDataList *dataList;
};
class BGSAcousticSpace {
public:
  char pad[0x70];
  TESRegion *region;
  TESRegion *QRegion() const { return region; }
};
class TESWeather {
public:
  char pad[0xa77];
  unsigned char flags;
};
class Sky {
public:
  char pad[0x48];
  TESWeather *currentWeather;
};
class TES {
public:
  char pad[0x98];
  Sky *sky;
};
class PlayerRegionState;

template <class T> class RegionSoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~RegionSoundArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *begin() { return static_cast<T *>(data); }
  T *end() { return static_cast<T *>(data) + size; }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~ScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  class iterator : public BSTArrayIteratorBase {
  public:
    T *cur;
    iterator(T *p) : cur(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    iterator &operator++() {
      ++cur;
      return *this;
    }
    T &operator*() const { return *cur; }
  };
  __forceinline iterator begin() {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return iterator(p);
  }
  __forceinline iterator end() {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return iterator(p);
  }
};

class BSAudio : public BSAudioManager {};
extern BSAudio &FUN_141ac9a70();
extern unsigned int FUN_141acd610();
extern void FUN_140c8d260(BGSAcousticSpace &arSpace);
enum REGION_DATA_ID { kRegionSound = 7 };
extern TESRegionData *FUN_14028da80(TESRegionDataList *self, REGION_DATA_ID aFind);
// The output array uses the heap allocator followed by the element count.
extern void FUN_140f01c20(PlayerRegionState *self, RegionSoundArray<TESRegionSound *> &arOutSounds);
extern unsigned int FUN_14028f6f0(TESRegionSound const *self);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern void FUN_140003110(void *apPtr);
extern bool FUN_141aca5d0(BSAudioManager *self, BSSoundHandle &arHandle, BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData *apData);
extern void FUN_141ac8ae0(BSSoundHandle *self, unsigned char aiPriority);
extern unsigned short FUN_141aedee0(float afSeconds);
extern bool FUN_141ac89f0(BSSoundHandle *self, unsigned short ausMilliseconds);
extern bool FUN_141ac8150(BSSoundHandle const *self);
extern bool FUN_141ac8a60(BSSoundHandle *self, unsigned short ausMilliseconds);
extern float FUN_141b12ec0();
extern NiPoint3 const &FUN_141acceb0(BSAudioManager const *self);
extern void FUN_140c8f4b0(NiPoint3 &arPosition, float afMinAxisOffset, float afMaxAxisOffset);
extern float FUN_141accf10(BSAudioManager const *self, NiPoint3 const &arEmitterPosition);
extern bool FUN_141ac8680(BSSoundHandle *self, NiPoint3 const &arPos);
extern bool FUN_141ac8040(BSSoundHandle *self);
__forceinline void *BSSoundHandle::operator new(size_t size) { return FUN_1400030d0(size); }

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 47; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

enum ForEachResult { kStop, kContinue };

struct SoundHandleEntry {
  unsigned key;
  BSSoundHandle *value;
  SoundHandleEntry *next;
};

// The table calls pass the map address and an opaque previous-value handler.
extern bool FUN_140c95500(void *self, SoundHandleEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          BSSoundHandle *const &aValue, void *arPreviousValueHandler);
extern void FUN_140c9d7f0(void *self);

struct CopyValueFunctor {
  BSSoundHandle *&out;
  CopyValueFunctor(BSSoundHandle *&o) : out(o) {}
  void operator()(BSSoundHandle *const &v) const { out = v; }
};

struct SoundHandleMap {
  typedef SoundHandleEntry Entry;
  struct NoOpPreviousValueFunctor {};
  struct iterator {
    Entry *cur;
    Entry *last;
    iterator(Entry *e) : cur(e), last(e) {}
    bool IsFree() const { return cur < last && !cur->next; }
    void Skip() {
      while (IsFree())
        ++cur;
    }
    iterator &operator++() {
      do
        ++cur;
      while (cur < last && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    Entry *operator->() const { return cur; }
  };

  unsigned pad;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;
  void *allocator;
  Entry *pTable;

  __forceinline iterator begin() {
    Entry *table = pTable;
    iterator it(0);
    if (table) {
      it.cur = table;
      it.last = table + uiSize;
      it.Skip();
    }
    return it;
  }
  __forceinline iterator end() {
    return iterator(pTable ? pTable + uiSize : 0);
  }

  __forceinline const Entry *GetAt(const Entry *table, unsigned hash, const unsigned &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != pTerminator);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const unsigned &key, BSSoundHandle *&value) const {
    unsigned raw;
    FUN_141b107a0(raw, key, 0);
    const Entry *found = GetAt(pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void SetAt(const unsigned &key, BSSoundHandle *const &value) {
    NoOpPreviousValueFunctor previous;
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    unsigned hash = crc;
    while (!FUN_140c95500(this, pTable, hash, key, value, &previous))
      FUN_140c9d7f0(this);
  }
  __forceinline bool RemoveAt(const unsigned &key) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  __forceinline bool RemoveAt(const unsigned &key, BSSoundHandle *&value) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    if (pTable) {
      Entry *entry = pTable + ((uiSize - 1) & size_t(hash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            CopyValueFunctor functor(value);
            functor(entry->value);
            if (next == pTerminator) {
              if (previous)
                previous->next = pTerminator;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != pTerminator);
      }
    }
    return false;
  }
  template <class Functor> __forceinline void ForEach(Functor &f) {
    iterator it = begin();
    iterator last = end();
    ForEachResult result = kContinue;
    for (; it != last && result == kContinue; ++it)
      result = f(it->key, it->value);
  }
  __forceinline void ReleaseAll() {
    if (uiSize != uiFree) {
      if (pTable) {
        Entry *entry = pTable;
        for (unsigned i = uiSize; i; ++entry) {
          --i;
          if (entry->next) {
            BSSoundHandle *handle = entry->value;
            if (handle) {
              FUN_141ac8a60(handle, 300);
              MemoryManager::Instance().Deallocate(handle, false);
            }
            entry->next = 0;
          }
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiSize;
      uiLastFree = uiSize;
    }
  }
};

struct NotInRegionFinder {
  ScrapArray<unsigned> ids;
  RegionSoundArray<TESRegionSound *> *lookup;
  NotInRegionFinder(RegionSoundArray<TESRegionSound *> *l) : lookup(l) {}
  __forceinline ForEachResult operator()(unsigned auiID, BSSoundHandle *apValue);
};

extern ForEachResult FUN_140c99620(NotInRegionFinder *self, unsigned int auiID, BSSoundHandle *apValue);
__forceinline ForEachResult NotInRegionFinder::operator()(unsigned auiID, BSSoundHandle *apValue) {
  return FUN_140c99620(this, auiID, apValue);
}

struct RegionSoundData {
  char pad[0x18];
  RegionSoundArray<TESRegionSound *> sounds;
};

extern bool DAT_143787cc8;
extern int DAT_145a6b0d4;
extern PlayerRegionState *DAT_1458d3300;
extern BSSpinLock DAT_145a6b110;
extern BGSAcousticSpace *DAT_145a6b0b0;
extern BGSAcousticSpace *DAT_145a6b0b8;
extern unsigned __int64 DAT_145a6b0a8;
extern int DAT_143787d28;
extern TES *DAT_145aa4288;
extern float DAT_143787ce0;
extern float DAT_143787cf8;
extern float DAT_143787d10;
extern float DAT_143787da0;
extern float DAT_143787db8;
extern float DAT_145a6b108;
extern SoundHandleMap DAT_143787c98;

static inline TESRegion *GetCurrentRegion() {
  if (!DAT_145a6b0b0 && DAT_145a6b0b8)
    FUN_140c8d260(*DAT_145a6b0b8);
  return DAT_145a6b0b0 ? DAT_145a6b0b0->QRegion() : 0;
}

struct SoundIter {
  TESRegionSound **p;
  SoundIter(TESRegionSound **q) : p(q) {}
};

namespace TESAudio {
void UpdateRegionSounds();
}

// src: PC_PDB_2019 0x140c8c6b0
void TESAudio::UpdateRegionSounds() {
  MemoryContext context;
  if ((FUN_141ac9a70().flags & 1) && DAT_143787cc8 && DAT_145a6b0d4 <= 0 && !FUN_141acd610() && DAT_1458d3300) {
    BSSoundHandle *phndle = 0;
    RegionSoundArray<TESRegionSound *> *plookup = 0;
    BSAutoLock<BSSpinLock> lock(DAT_145a6b110);
    TESRegion *region = GetCurrentRegion();
    if (region) {
      TESRegionData *data = FUN_14028da80(region->dataList, kRegionSound);
      if (data)
        plookup = &reinterpret_cast<RegionSoundData *>(data)->sounds;
    }
    RegionSoundArray<TESRegionSound *> playerRegionSounds;
    if (!plookup) {
      FUN_140f01c20(DAT_1458d3300, playerRegionSounds);
      plookup = &playerRegionSounds;
    }
    unsigned __int64 now = GetTickCount64();
    if (now - DAT_145a6b0a8 > 500 && plookup->size) {
      int count = DAT_143787d28;
      NiPoint3 loc(NiPoint3::ZERO);
      BSSoundHandle hndle;
      Sky *sky = DAT_145aa4288->sky;
      TESRegionSound **last = plookup->end();
      for (SoundIter it = plookup->begin(); it.p != last; ++it.p) {
        TESRegionSound *regionSound = *it.p;
        if (regionSound && regionSound->sound) {
          BGSSoundDescriptorForm *sound = regionSound->sound;
          bool canPlay = sound->descriptor.CanPlay(DAT_143787ce0);
          bool looping = !(regionSound->chance < 1.0f);
          if (canPlay && sky && sky->currentWeather) {
            unsigned weather = sky->currentWeather->flags;
            if (!(weather & FUN_14028f6f0(regionSound)))
              canPlay = weather ? false : canPlay;
          }
          bool found = DAT_143787c98.GetAt(sound->GetFormID(), phndle);
          if (looping && !found && canPlay) {
            if (count) {
              BSSoundHandle *pnew = new BSSoundHandle;
              BSSoundHandle *created = pnew;
              BSAudioManager *manager = &FUN_141ac9a70();
              FUN_141aca5d0(manager, *created, sound->descriptor, DAT_143787ce0, 0x80, 0);
              created->assumeSuccess = true;
              DAT_143787c98.SetAt(sound->GetFormID(), pnew);
              FUN_141ac8ae0(created, 0xc0);
              FUN_141ac89f0(created, FUN_141aedee0(DAT_143787da0));
              --count;
            }
          } else if (looping && found && !canPlay && FUN_141ac8150(phndle)) {
            FUN_141ac8a60(phndle, FUN_141aedee0(DAT_143787db8));
            DAT_143787c98.RemoveAt(sound->GetFormID());
            FUN_140003110(phndle);
          } else if (count && !looping && canPlay) {
            float chance = DAT_145a6b108 * regionSound->chance;
            if (!(FUN_141b12ec0() > chance)) {
              loc = FUN_141acceb0(&FUN_141ac9a70());
              FUN_140c8f4b0(loc, DAT_143787ce0, DAT_143787cf8);
              loc.z += DAT_143787d10;
              float distance = FUN_141accf10(&FUN_141ac9a70(), loc);
              FUN_141aca5d0(&FUN_141ac9a70(), hndle, sound->descriptor, distance, 0x90, 0);
              FUN_141ac8ae0(&hndle, 0xc0);
              FUN_141ac8680(&hndle, loc);
              FUN_141ac8040(&hndle);
              --count;
            }
          }
        }
      }
      NotInRegionFinder finder(plookup);
      DAT_143787c98.ForEach(finder);
      for (unsigned key : finder.ids) {
        if (DAT_143787c98.RemoveAt(key, phndle))
          FUN_140003110(phndle);
      }
      DAT_145a6b0a8 = now;
    } else if (!plookup || !plookup->size) {
      DAT_143787c98.ReleaseAll();
    }
  }
}
}   // namespace f4m_140c8c6b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
