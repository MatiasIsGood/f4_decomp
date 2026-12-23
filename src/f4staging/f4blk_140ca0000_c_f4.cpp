// src/f4staging/f4blk_140ca0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140cac870
namespace f4m_140cac870 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
extern int FUN_140cb4020(void *, void *);

class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  void *entry;
  ~BSFixedStringCS();
};
struct Preset {
  BSFixedStringCS name;
  BSFixedString displayName;
  unsigned __int64 values[2];
};
template <class T>
class MetadataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *items() { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : items(); }
  T *end() { return empty() ? 0 : items() + size; }
  void clear() {
    if (data) {
      T *entry = items();
      if (size) {
        size_t n = size;
        do {
          entry->~T();
          ++entry;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  ~MetadataArray() {
    clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  static void operator delete(void *mem) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), mem, false);
  }
};
struct TintEntry {
  virtual ~TintEntry();
};
struct PresetTable {
  struct Slot {
    void *key;
    MetadataArray<Preset> *value;
    Slot *next;
  };
  unsigned control[3], capacity, freeCount, freeOffset;
  Slot *sentinel;
  void *allocator;
  Slot *entries;
};
class BGSChargenUtils {
public:
  char customization[752];
  PresetTable MorphPresets;
  MetadataArray<void *> FacePartCustomizationGroupsA;
  MetadataArray<MetadataArray<TintEntry *> *>
      FacePartCustomizationGroupEntriesA;
  void *pSkinToneCustomizationPalette;
  MetadataArray<void *> FaceExtraGroupsA;
  MetadataArray<MetadataArray<TintEntry *> *> FaceExtraEntriesA;
  void ClearMetadata();
};
struct GroupIterator { MetadataArray<TintEntry *> **p; };
// src: PC_PDB_2019 0x140cac870
void BGSChargenUtils::ClearMetadata() {
  FacePartCustomizationGroupsA.clear();
  FaceExtraGroupsA.clear();
  struct ArrayElementDeleter {
  } deleter;
  FUN_140cb4020(&FacePartCustomizationGroupEntriesA, &deleter);
  FacePartCustomizationGroupEntriesA.clear();
  for (unsigned i = 0; i < FaceExtraEntriesA.size; ++i) {
    MetadataArray<TintEntry *> *group = FaceExtraEntriesA.items()[i];
    for (TintEntry *item : *group)
      delete item;
    group->clear();
  }
  GroupIterator it = { FaceExtraEntriesA.begin() };
  MetadataArray<TintEntry *> **end = FaceExtraEntriesA.end();
  for (; it.p != end; ++it.p)
    delete *it.p;
  FaceExtraEntriesA.clear();
  if (MorphPresets.entries) {
    PresetTable::Slot *slot = MorphPresets.entries;
    for (unsigned n = MorphPresets.capacity; n--; ++slot) {
      if (slot->next) {
        delete slot->value;
        slot->next = 0;
      }
    }
  } else
    MorphPresets.capacity = 0;
  MorphPresets.freeOffset = MorphPresets.freeCount = MorphPresets.capacity;
}
}   // namespace f4m_140cac870

// @f4 0x140cacb10
namespace f4m_140cacb10 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

class BGSHeadPart;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() throw()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSTArrayBase base;          // 0x18
};

struct TESActorBaseData
{
    void SetFlag(uint32_t bit, bool value, bool unk) throw();
    char data[0x1c];
};

class TESObjectREFR;

class TESNPC
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void MarkChanged(uint32_t flags) throw();           // 0x68
    virtual void MarkUnchanged(uint32_t flags) throw();         // 0x70

    SEX GetSex() throw();
    void ClearHeadParts() throw();
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const throw();
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& parts) throw();
    void ReplaceInvalidFacePresets(bool b) throw();

    char pad08[0x60];
    TESActorBaseData actorData;                                 // 0x68
    uint32_t formFlags;                                         // 0x84
};

class BGSChargenUtils
{
public:
    enum EditMode { EDIT_MODE_0 = 0, EDIT_MODE_1 = 1 };

    void ChangeSex(SEX aeSex);
    void Initialize(TESObjectREFR* ref, EditMode mode) throw();

    char pad00[0x60];
    TESNPC* pTargetNPC;                                         // 0x60
    char pad68[0x518 - 0x68];
    bool bNeedsFullUpdate;                                      // 0x518
};

// src: PC_PDB_2019 0x140cacb10
void BGSChargenUtils::ChangeSex(SEX aeSex)
{
    if (aeSex != pTargetNPC->GetSex())
    {
        pTargetNPC->actorData.SetFlag(1, aeSex == SEX_FEMALE, true);
        pTargetNPC->ClearHeadParts();
        BSScrapArray<BGSHeadPart*> defaultPartsA;
        pTargetNPC->GenerateFlattenedHeadPartArray(defaultPartsA);
        pTargetNPC->CopyHeadPartsFrom(defaultPartsA);
        pTargetNPC->ReplaceInvalidFacePresets(false);
        bNeedsFullUpdate = true;
        Initialize(0, EDIT_MODE_1);
        pTargetNPC->MarkChanged(0x800);
        pTargetNPC->MarkChanged(0x4000);
        if (pTargetNPC->formFlags & 0x1000000)
            pTargetNPC->MarkUnchanged(0x1000000);
        else
            pTargetNPC->MarkChanged(0x1000000);
    }
}
}   // namespace f4m_140cacb10
