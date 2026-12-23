#include "CHUNK_ID.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
class TESFile {
public:
  char fileState[0x2b8];
  unsigned m_actualChunkSize;
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  bool NextChunk();
};
extern void FUN_140154520(TESForm *, TESFile *);
extern void FUN_140153d70(TESForm *, bool);
extern void FUN_140154230(const TESForm *, TESFile *);
extern void FUN_1401544d0(TESForm *, TESFile *);
extern void FUN_140051400(BGSMod::Template::Items *, TESFile *);
extern void FUN_1402da920(void *);
class BGSSoundCategory;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct FormMemoryScope {
  unsigned previous;
  FormMemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
  ~FormMemoryScope() { DAT_146a8c9c0 = previous; }
};
__forceinline unsigned HashKey(BGSSoundCategory *const &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
  return crc;
}

struct CategoryTable {
  struct Entry {
    BGSSoundCategory *key;
    float value;
    Entry *next;
    Entry(BGSSoundCategory *const &k, float v, Entry *n)
        : key(k), value(v), next(n) {}
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  __forceinline bool Insert(Entry *cells, unsigned h,
                            BGSSoundCategory *const &key, const float &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = bucket(h);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key == key) {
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
  __forceinline void SetAt(BGSSoundCategory *const &key, const float &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      FUN_1402da920(this);
  }
};

class BGSSoundCategorySnapshot : public TESForm {
  struct CategoryMap {
    void *policy;
    CategoryTable table;
  } CategoryMultM;
  unsigned char ucPriority;

public:
  struct CategoryMapTESFileHelper {
    unsigned formID;
    float multiplier;
  };
  virtual bool Load(TESFile *);
};
extern bool FUN_1402d98d0(TESFile *,
                          BGSSoundCategorySnapshot::CategoryMapTESFileHelper &);
// src: PC_PDB_2019 0x1402d8f70
bool BGSSoundCategorySnapshot::Load(TESFile *apFile) {
  FUN_140154520(this, apFile);
  FUN_140153d70(this, false);
  while (int chunk = apFile->GetTESChunk()) {
    switch (chunk) {
    case 'DAMV':
      FUN_140154230(this, apFile);
      break;
    case 'DIDE': {
      FormMemoryScope scope;
      MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
      char *id = static_cast<char *>(buffer.pPtr);
      apFile->GetChunkData(id, apFile->m_actualChunkSize);
      SetFormEditorID(id);
      break;
    }
    case 'DNBO':
      LoadObjectBound(apFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (BGSMod::Template::Items *items = GetObjectTemplate())
        FUN_140051400(items, apFile);
      break;
    case 'MANC': {
      CategoryMapTESFileHelper helper = {0, 1.0f};
      FUN_1402d98d0(apFile, helper);
      CategoryMultM.table.SetAt(reinterpret_cast<BGSSoundCategory *>(
                                    static_cast<size_t>(helper.formID)),
                                helper.multiplier);
      break;
    }
    case 'MANP': {
      unsigned short uitemp = 0;
      apFile->GetChunkData(&uitemp, sizeof(uitemp));
      ucPriority = static_cast<unsigned char>(uitemp);
      break;
    }
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'PCTS':
      FUN_1401544d0(this, apFile);
      break;
    }
    if (!apFile->NextChunk())
      break;
  }
  return true;
}
