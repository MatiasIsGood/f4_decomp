// src/f4staging/f4blk_1403b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1403bd370
namespace f4m_1403bd370 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore() const { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class TESObjectCELL;
class TESBoundObject;
class TESObjectREFR;

struct TESObjectREFRVTable {
    void (*precedingMethods[0xaa])();
    void (*SetObjectReference)(TESObjectREFR*, TESBoundObject*);
};

class TESObjectREFR {
public:
    TESObjectREFR();
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 16, true);
    }

    static void operator delete(void* memory) throw()
    {
        MemoryManager::GetSingleton()->Deallocate(memory, true);
    }

    void SetLocationOnReference(const NiPoint3& location);

    void SetObjectReference(TESBoundObject* baseObject)
    {
        methods->SetObjectReference(this, baseObject);
    }

    TESObjectCELL* GetParentCell() const { return parentCell; }
    const NiPoint3& GetPosition() const { return location; }

private:
    const TESObjectREFRVTable* methods;
    char precedingParentCell[0xb0];
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t placementFlags;
    NiPoint3 location;
    char followingLocation[0x34];
};

class TESObjectCELL {
public:
    TESObjectREFR* CreateLootBagAtRef(TESObjectREFR* reference);
    void DetermineCOCPlacement(NiPoint3& location, NiPoint3& rotation);
    void FillLootBag(TESObjectREFR* reference);
    void AddReference(TESObjectREFR* reference, bool persistent);
};

extern TESBoundObject* DAT_1458d3068;

// src: PC_PDB_2019 0x1403bd370
TESObjectREFR* TESObjectCELL::CreateLootBagAtRef(TESObjectREFR* reference)
{
    MemoryContext memoryContext(0x67);
    NiPoint3 location;
    if (reference && reference->GetParentCell() == this) {
        const NiPoint3& position = reference->GetPosition();
        location.x = position.x;
        location.y = position.y;
        location.z = position.z;
    } else {
        NiPoint3 rotation;
        DetermineCOCPlacement(location, rotation);
    }

    TESObjectREFR* lootBag = new TESObjectREFR;
    lootBag->SetLocationOnReference(location);
    lootBag->SetObjectReference(DAT_1458d3068);
    FillLootBag(lootBag);
    AddReference(lootBag, false);
    memoryContext.Restore();
    return lootBag;
}
}   // namespace f4m_1403bd370

// @f4 0x1403bd6a0
namespace f4m_1403bd6a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
class BGSEncounterZone;
class BGSLargeRefData;
class BGSLocation;
class BSReadWriteLock;
class BaseExtraList;
class ExtraDataList;
class IOManager;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
extern class TESFile *FUN_140153690(TESForm const *self, int aiIndex);
extern bool FUN_140131f50(TESFile const *self);
extern void FUN_141ca40a0(IOManager *self);
extern class TESFile *FUN_1401322b0(TESFile *self, unsigned int auiBufferSize);
extern bool FUN_140132000(TESFile const *self);
extern unsigned int FUN_1403bb8f0(TESObjectCELL *self, class TESFile *apFile);
extern bool FUN_140131330(TESFile *self, unsigned int newoffset);
extern bool FUN_140130a20(TESFile *self, class TESForm *apForm);
extern bool FUN_1403bd910(TESObjectCELL *self, class TESFile *apFile);
extern void FUN_140152bc0(TESForm *self);
extern void FUN_1403bbb30(TESObjectCELL *self);
extern void FUN_141ca4100(IOManager *self);
extern void FUN_1403b3600(TESObjectCELL *self);
extern void FUN_141b109b0(BSReadWriteLock *self);
extern bool FUN_1400804c0(BaseExtraList *self, unsigned char acType);
extern void FUN_141b10c00(BSReadWriteLock *self);
extern class BGSEncounterZone *FUN_1403b3420(TESObjectCELL const *self);
extern class BGSLocation *FUN_140090360(ExtraDataList const *self);
extern class BGSLocation *FUN_140493890(TESWorldSpace const *self);
extern void FUN_14037f750(BGSLocation *self);
extern void FUN_1403754a0(BGSLargeRefData *self, class TESObjectCELL *apCell);

struct SourceFiles {
  TESFile **files;
  unsigned count;
};
class TESForm {
public:
  void *vtable;
  SourceFiles *sourceFiles;
  unsigned formFlags;
  char formData[12];
  bool GetFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class IOManager {
public:
  char queues[0x1420];
  unsigned ioThread;
};
extern IOManager *DAT_145fff088;
extern bool DAT_1436e9c18;
class BSReadWriteLock {
  unsigned state[2];
};
class BaseExtraList {
  char nodes[0x18];
};
class ExtraDataList {
public:
  void *base;
  BaseExtraList list;
  BSReadWriteLock lock;
};
class BGSEncounterZone {
public:
  char formAndOwner[0x28];
  BGSLocation *location;
};
extern BGSEncounterZone *DAT_1459d6470;
class TESWorldSpace {
public:
  char worldData[0x258];
  char largeRefs;
};
struct LoadedCellData {
  char objects[0x1f0];
  BGSEncounterZone *zone;
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *l) : lock(l) { FUN_141b109b0(l); }
  ~WriteGuard() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class TESObjectCELL : public TESForm {
  char componentState[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  char cellState[6];
  ExtraDataList *spExtraList;
  char references[0xc8 - 0x50];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  char visibility[0xec - 0xd8];
  unsigned short usVisCalcDate, usPreCombineDate;

public:
  bool LoadAllTempData();
};
// src: PC_PDB_2019 0x1403bd6a0
bool TESObjectCELL::LoadAllTempData() {
  if (sCellFlags & 0x10)
    return true;
  bool success = true;
  bool rebuild = FUN_140153690(this, -1) &&
                 !FUN_140131f50(FUN_140153690(this, -1)) && !usPreCombineDate;
  IOManager *io = DAT_145fff088;
  bool paused;
  if (GetCurrentThreadId() != io->ioThread) {
    FUN_141ca40a0(io);
    paused = true;
  } else
    paused = false;
  unsigned count = sourceFiles ? sourceFiles->count : 0;
  for (unsigned i = 0; i < count; i++) {
    TESFile *file = FUN_1401322b0(FUN_140153690(this, i), 0x4000);
    if (file && FUN_140131f50(file)) {
      unsigned offset = FUN_140132000(file) ? FUN_1403bb8f0(this, file) : 0;
      bool found =
          offset ? FUN_140131330(file, offset) : FUN_140130a20(file, this);
      if (found) {
        if (!FUN_1403bd910(this, file))
          success = false;
      } else
        success = false;
    }
  }
  sCellFlags |= 0x10;
  FUN_140152bc0(this);
  FUN_1403bbb30(this);
  if (paused)
    FUN_141ca4100(DAT_145fff088);
  if (rebuild && DAT_1436e9c18) {
    FUN_1403b3600(this);
    {
      ExtraDataList *extra = spExtraList;
      WriteGuard guard(&extra->lock);
      FUN_1400804c0(&extra->list, 0xc5);
    }
    usVisCalcDate = usPreCombineDate = 0;
  }
  if (!GetFlag(13)) {
    BGSEncounterZone *zone =
        pLoadedData ? pLoadedData->zone : FUN_1403b3420(this);
    BGSLocation *location = zone && zone != DAT_1459d6470 ? zone->location : 0;
    if (!location) {
      location = FUN_140090360(spExtraList);
      if (!location && !(sCellFlags & 1) && pWorldSpace)
        location = FUN_140493890(pWorldSpace);
    }
    if (location)
      FUN_14037f750(location);
    if (!(sCellFlags & 1) && pWorldSpace)
      FUN_1403754a0(
          reinterpret_cast<BGSLargeRefData *>(&pWorldSpace->largeRefs), this);
  }
  return success;
}
}   // namespace f4m_1403bd6a0
