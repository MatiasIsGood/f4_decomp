// src/f4staging/f4blk_140190000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140191160
namespace f4m_140191160 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool DAT_14384e520;
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern void FUN_141b0f450(char *, unsigned *);
class MemoryManager;
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(void *);
extern bool FUN_141b10f40(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern unsigned FUN_141b10d80(BSTArrayBase *, void *, unsigned, unsigned);
struct GrassAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T> struct GrassArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline GrassArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(&size);
  }
  __forceinline void reserve(unsigned requested) {
    unsigned current = capacity;
    if (requested > current) {
      GrassAllocatorFunctor f = {DAT_142c4a948, this};
      FUN_141b10f40(this, &f, current, requested, sizeof(T));
    }
  }
  __forceinline void push_back(const T &value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {DAT_142c4a948, this};
    unsigned index = FUN_141b10d80(this, &f, current, sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u) {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
  __forceinline void appendGroup(T value) {
    unsigned current = capacity;
    GrassAllocatorFunctor f = {DAT_142c4a948, this};
    unsigned index = FUN_141b10d80(this, &f, current, sizeof(T));
    f.vtable = DAT_142c496c8;
    {
      new (static_cast<T *>(data) + index) T(value);
    }
  }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};
class BSInstanceTriShape {
public:
  struct Methods {
    void *destructor;
    void (*deleteThis)(BSInstanceTriShape *);
  } *methods;
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer &operator=(T *next) {
    T *old = ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old) {
        long remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
          old->methods->deleteThis(old);
      }
    }
    return *this;
  }
};
struct CellGrassData {
  unsigned __int64 uiGrassTypeKey;
  BSFixedString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  GrassArray<unsigned> HandleA;
  __forceinline CellGrassData() {}
};
class ExtraDataList;
class TESWorldSpace {
public:
  struct Methods {
    void *formMethods[58];
    const char *(*editorID)(TESWorldSpace *);
  } *methods;
};
class TESObjectCELL {
public:
  char form[0x40];
  unsigned char cellFlags;
  ExtraDataList *extraList;
  char cellData[0x78];
  TESWorldSpace *worldSpace;
  TESWorldSpace *world() const { return cellFlags & 1 ? 0 : worldSpace; }
};
extern void FUN_1403b1080(const TESObjectCELL *, int &, int &);
extern GrassArray<CellGrassData *> *FUN_140099210(ExtraDataList *, bool);
extern CellGrassData *FUN_1403c3010(TESObjectCELL *, BSInstanceTriShape *);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
class BSIOStreamTraits {
public:
  void *spStream;
  bool bValid;
  BSFixedString FileName;
  unsigned Read(void *, unsigned) throw();
};
namespace BSResource {
class Location;
}
class BSIStream {
public:
  BSIOStreamTraits traits;
  BSIStream(const char *, BSResource::Location *, bool) throw();
  virtual ~BSIStream() throw();
};
class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange,
      fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam() throw();
};
class BGSGrassManager {
public:
  bool AddCellGrassFromFile(TESObjectCELL &arCell) throw();
};
extern BSInstanceTriShape *FUN_140192910(BGSGrassManager *, GrassParam *, int,
                                         int, unsigned __int64 &,
                                         BSFixedString &);
extern void FUN_141cc4270(BSInstanceTriShape *, BSIStream *,
                          GrassArray<unsigned> *);
extern unsigned FUN_141cc3bc0(BSInstanceTriShape *, BSIStream *);

// src: PC_PDB_2019 0x140191160
bool BGSGrassManager::AddCellGrassFromFile(TESObjectCELL &arCell) throw() {
  int icellx = 0;
  int icelly = 0;
  FUN_1403b1080(&arCell, icellx, icelly);
  const int grassX = icellx / 12, grassY = icelly / 12;
  GrassArray<CellGrassData *> *records = FUN_140099210(arCell.extraList, true);
  bool loaded = false;
  char pfilename[260];
  TESWorldSpace *world = arCell.world();
  FUN_1400431d0(pfilename, sizeof(pfilename), "Grass\\%sx%04dy%04d.gid",
                world->methods->editorID(world), icellx, icelly);
  BSIStream is(pfilename, 0, false);
  if (is.traits.bValid) {
    loaded = true;
    unsigned uinumdata;
    is.traits.Read(&uinumdata, sizeof(uinumdata));
    records->reserve(records->size + uinumdata);
    for (unsigned i = 0; i < uinumdata; ++i) {
      char modelfilename[260];
      unsigned uimodelfilenamelen;
      is.traits.Read(&uimodelfilenamelen, sizeof(uimodelfilenamelen));
      is.traits.Read(modelfilename, uimodelfilenamelen);
      GrassParam gp;
      gp.pcGeomFilename = modelfilename;
      is.traits.Read(&gp.fWavePeriod, 4);
      is.traits.Read(&gp.iGrassID, 4);
      is.traits.Read(&gp.bFitToSlope, 1);
      is.traits.Read(&gp.bUniformScaing, 1);
      is.traits.Read(&gp.bVertexLighting, 1);
      unsigned uinumgroups;
      is.traits.Read(&uinumgroups, 4);
      BSFixedString grassName;
      unsigned __int64 uitypekey;
      BSInstanceTriShape *shape =
          FUN_140192910(this, &gp, grassX, grassY, uitypekey, grassName);
      if (shape) {
        CellGrassData *record = FUN_1403c3010(&arCell, shape);
        if (!record) {
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
          record = new (
              FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                            sizeof(CellGrassData), 0, false)) CellGrassData;
          record->pTriShape = shape;
          record->uiGrassTypeKey = uitypekey;
          record->GrassModelKey = grassName;
          records->push_back(record);
        }
        for (unsigned group = 0; group < uinumgroups; ++group) {
          if (DAT_14384e520)
            FUN_141cc4270(shape, &is, &record->HandleA);
          else
            record->HandleA.appendGroup(FUN_141cc3bc0(shape, &is));
        }
      } else {
        i = uinumdata;
      }
    }
  }
  return loaded;
}
}   // namespace f4m_140191160

// @f4 0x1401919f0
namespace f4m_1401919f0 {
struct Slot {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
    uint8_t active;
};

struct SlotTable {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    Slot** slots;
};

struct Entry {
    uint64_t key;
    SlotTable** binding;
    Entry* next;
};

struct IndexIterator {
    IndexIterator(uint32_t* p) : ptr(p) {}
    uint32_t operator*() const { return *ptr; }
    IndexIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const IndexIterator& other) const { return ptr != other.ptr; }
    uint32_t* ptr;
};

struct IndexArray {
    IndexIterator begin() { return IndexIterator(size == 0 ? 0 : data); }
    IndexIterator end() { return IndexIterator(size == 0 ? 0 : data + size); }
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Item {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    IndexArray indices;
};

struct ItemArray {
    Item** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

struct Source {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* owner;
};

class Registry {
public:
    void FUN_1401919f0(Source* source, bool flag);
    bool Lookup(const Item* item, uint32_t hash, SlotTable**& binding);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    Entry* sentinel;
    uint64_t unk28;
    Entry* entries;
};

ItemArray* FUN_140099210(void* owner, uint32_t arg);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

bool Registry::Lookup(const Item* item, uint32_t hash, SlotTable**& binding)
{
    Entry* found = 0;
    Entry* entry = 0;
    if (entries)
        entry = (Entry*)((uint8_t*)entries + (size_t)((capacity - 1) & hash) * 0x18);
    if (entry && entry->next) {
        do {
            if (entry->key == item->key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    bool ok = found != 0;
    if (ok)
        binding = found->binding;
    return ok;
}

void Registry::FUN_1401919f0(Source* source, bool flag)
{
    ItemArray* array = FUN_140099210(source->owner, 0);
    if (!array)
        return;
    for (uint32_t i = 0; i < array->size; ++i) {
        Item* item = array->data[i];
        uint32_t hash;
        FUN_141b10830(&hash, item->key, 0);
        SlotTable** binding;
        if (Lookup(item, hash, binding)) {
            SlotTable* table = *binding;
            if (table) {
                IndexIterator it = item->indices.begin();
                IndexIterator end = item->indices.end();
                for (; it != end; ++it) {
                    Slot* slot = table->slots[*it];
                    if (slot)
                        slot->active = (flag == 0);
                }
            }
        }
    }
}
}   // namespace f4m_1401919f0

// @f4 0x140191d20
namespace f4m_140191d20 {
extern "C" uint8_t DAT_1436d8af0;
extern "C" float DAT_1436d8b08;
extern "C" float DAT_1436d8b68;
extern "C" float DAT_142c4b1a0;

extern "C" void FUN_140191d20(void* self, uint8_t flag)
{
    if (flag != 0 && DAT_1436d8af0 != 0) {
        float threshold = DAT_142c4b1a0 + DAT_1436d8b08;
        if (DAT_1436d8b68 >= threshold) {
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x80) = 1;
            return;
        }
    }
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x80) = 0;
}
}   // namespace f4m_140191d20

// @f4 0x140191d60
namespace f4m_140191d60 {
class BSGrassShaderProperty { public: static void SetFadeParameters(float, float, float, float); };

class BGSGrassManager {
public:
    char pad[0x58];
    float fGrassRadius;
    void UpdateGrassRadius();
};

extern float DAT_1436d8b50;
extern float DAT_1436d8b68;
extern uint32_t DAT_1436d9b50;

// src: PC_PDB_2019 0x140191d60
void BGSGrassManager::UpdateGrassRadius() {
    fGrassRadius = DAT_1436d8b68 + DAT_1436d8b50;
    float limit = (float)(int64_t)(uint32_t)(DAT_1436d9b50 << 12);
    if (fGrassRadius > limit) fGrassRadius = limit;
    float nearFade = DAT_1436d8b68;
    if (nearFade > fGrassRadius) nearFade = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, nearFade, fGrassRadius);
}
}   // namespace f4m_140191d60

// @f4 0x140191dc0
namespace f4m_140191dc0 {
struct ResourceId
{
    uint32_t fileHash;
    uint32_t extension;
    uint32_t directoryHash;
};

struct FileNameHash
{
    uint32_t nameHash;
    uint32_t extension;
};

extern ResourceId DAT_1458d4720;

ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
FileNameHash* FUN_141b6efc0(FileNameHash* hash, const char* name);
void FUN_141b721a0(const ResourceId* path, const ResourceId* replacement, bool matchExtension, uint32_t extension);

void FUN_140191dc0()
{
    ResourceId grassDirectory;
    FUN_141b6f0e0(&grassDirectory, "meshes\\landscape\\grass\\");

    FileNameHash nifName;
    const FileNameHash* nif = FUN_141b6efc0(&nifName, ".nif");
    FUN_141b721a0(&grassDirectory, &DAT_1458d4720, true, nif->extension);
}
}   // namespace f4m_140191dc0
