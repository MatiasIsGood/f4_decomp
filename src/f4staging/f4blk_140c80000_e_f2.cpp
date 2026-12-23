// src/f4staging/f4blk_140c80000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140c8e510
namespace f4m_140c8e510 {
class BGSSoundDescriptorForm;
class TESSound : public TESForm {
public:
  char boundAnimObjectFields[0x48];
  BGSSoundDescriptorForm *pDescriptor;
  struct {
    float MinDelay, MaxDelay;
    bool Stackable;
  } RepeatData;
};
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0xa0];
  struct {
    char transform[0x20];
    TESForm *pObjectReference;
  } data;
  RefHandle GetHandle() throw(); // Q14: no unwind from this call
};

class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
  bool
  FadeOutAndRelease(unsigned short) throw(); // Q14: no unwind from this call
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned,
                 unsigned) throw(); // Q14: no unwind from this call
}
namespace BSRandom {
float Float(float, float) throw(); // Q14: no unwind from this call
}
extern void *FUN_1400030d0(size_t) throw(); // Q14: no unwind from this call
namespace TESAudio {
namespace {
struct RepeaterData {
  volatile long refCount;
  BSSoundHandle soundHandle;
  TESSound *sound;
  float delay;
  RepeaterData(TESSound *marker, float interval) throw()
      : refCount(0), sound(marker), delay(interval) {}
  ~RepeaterData() throw() {
    if (soundHandle.iSoundID != ~0u)
      soundHandle.FadeOutAndRelease(500);
  }
  static void *operator new(size_t size) throw() { return FUN_1400030d0(size); }
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
} // namespace
} // namespace TESAudio
using namespace TESAudio;
extern void *FUN_140c99010(void *,
                           void *) throw(); // Q14: no unwind from this call
struct RepeaterPtr {
  RepeaterData *ptr;
  RepeaterPtr() throw() : ptr(0) {}
  ~RepeaterPtr() throw() {
    if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
      RepeaterData *data = ptr;
      data->~RepeaterData();
      RepeaterData::operator delete(data);
    }
  }
};
struct RepeaterEntry {
  unsigned key;
  RepeaterData *value;
  RepeaterEntry *next;
};
struct RepeaterTable {
  unsigned flags, capacity, freeCount, lastFree;
  RepeaterEntry *sentinel;
  void *allocator;
  RepeaterEntry *entries;
  RepeaterEntry *Find(unsigned hash, const unsigned &key) throw() {
    RepeaterEntry *found = 0;
    if (entries) {
      RepeaterEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(unsigned hash, const unsigned &key, RepeaterData *&data) throw() {
    RepeaterEntry *entry = Find(hash, key);
    bool valid = entry != 0;
    if (valid)
      data = entry->value;
    return valid;
  }
};
extern RepeaterTable DAT_1437881c8;
extern bool FUN_140c95dd0(void *, void *, unsigned, void *, void *,
                          void *) throw(); // Q14: no unwind from this call
extern void FUN_140c9de10(void *) throw(); // Q14: no unwind from this call
namespace TESAudio {
// src: PC_PDB_2019 0x140c8e510
void RegisterRepeaterRef(TESObjectREFR &arMarkerRef) {
  TESSound *sound = static_cast<TESSound *>(arMarkerRef.data.pObjectReference);
  if (!sound || sound->cFormType != 0x12 ||
      (sound->RepeatData.MinDelay == 0 && sound->RepeatData.MaxDelay == 0) ||
      !sound->pDescriptor)
    return;
  RefHandle markerHndl = arMarkerRef.GetHandle();
  RepeaterPtr spdata;
  unsigned hash;
  BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
  RepeaterData *data;
  if (DAT_1437881c8.GetAt(hash, markerHndl.value, data)) {
    RepeaterData *value = data;
    if (value) {
      _InterlockedIncrement(&value->refCount);
      spdata.ptr = value;
      return;
    }
  }
  float delay =
      BSRandom::Float(sound->RepeatData.MinDelay, sound->RepeatData.MaxDelay);
  FUN_140c99010(&spdata, new RepeaterData(sound, delay));
  unsigned insertHash;
  BSCRC32::GenerateCRC(insertHash, markerHndl.value, 0);
  const unsigned hashValue = insertHash;
  struct NoOpPreviousValueFunctor {
  } handler;
  while (!FUN_140c95dd0(&DAT_1437881c8, DAT_1437881c8.entries, hashValue,
                        &markerHndl, &spdata, &handler))
    FUN_140c9de10(&DAT_1437881c8);
}
} // namespace TESAudio
}   // namespace f4m_140c8e510
