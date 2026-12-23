// src/f4staging/f4blk_140600000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140604040
namespace f4m_140604040 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Constructors of the shared array types (not declared in BSTArray.h yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// The engine's dynamic array over the shared base types.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

// src: PC_PDB_2019
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

namespace BGSCharacterTint {
namespace Template {

// A named set of template entries.  src: PC_PDB_2019 (class name)
class Group;

// All tint groups of a race.  src: PC_PDB_2019 (class name)
class Groups {
public:
    // src: PC_PDB_2019 0x1402a5c40
    Group* AddGroup(const char* name);

    BSTArray<Group*, BSTArrayHeapAllocator> groups;
};

}  // namespace Template
}  // namespace BGSCharacterTint

// src: PC_PDB_2019 (class name)
class TESRace {
public:
    // The face data of one sex.  src: PC_PDB_2019 (class name)
    struct FaceRelatedData {
        // src: PC_PDB_2019 0x14060c450
        FaceRelatedData();

        BGSCharacterTint::Template::Groups* tintingTemplate;  // src: reasoned name
        uint64_t unk08;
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
    };

    BGSCharacterTint::Template::Group* AddTintGroup(SEX sex, const char* name);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    FaceRelatedData* faceRelatedData[2];  // src: reasoned name
};

// src: PC_PDB_2019 0x140604040
BGSCharacterTint::Template::Group* TESRace::AddTintGroup(SEX sex, const char* name)
{
    if (!faceRelatedData[sex]) {
        faceRelatedData[sex] = new (MemoryManager::Instance().Allocate(sizeof(FaceRelatedData), 0, false)) FaceRelatedData();
    }
    if (!faceRelatedData[sex]->tintingTemplate) {
        faceRelatedData[sex]->tintingTemplate = new (MemoryManager::Instance().Allocate(sizeof(BGSCharacterTint::Template::Groups), 0, false)) BGSCharacterTint::Template::Groups();
    }
    return faceRelatedData[sex]->tintingTemplate->AddGroup(name);
}
}   // namespace f4m_140604040

// @f4 0x140604b60
namespace f4m_140604b60 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSFacialBoneRegion: its id at 0x88; name assumed)
class BGSFacialBoneRegion
{
public:
    char cData00[0x88];
    unsigned int uiID;   // 0x88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData: the facial bone regions at 0x40)
struct FaceRelatedData
{
    char cData00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;   // 0x40
};

// src: PC_PDB_2019 (TESRace: the face data of each sex at 0x698)
class TESRace
{
public:
    bool RemoveFacialBoneRegion(unsigned int auiID);

    char cData00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 0x698
};

// Removes the facial bone region with the id from the first sex that has it; whether one was removed.
// src: PC_PDB_2019 0x140604b60
bool TESRace::RemoveFacialBoneRegion(unsigned int auiID)
{
    bool bRemoved = false;
    for (unsigned int uiSex = 0; !bRemoved && uiSex < 2; ++uiSex)
    {
        FaceRelatedData* pData = pFaceRelatedData[uiSex];
        if (pData && pData->pFacialBoneRegions)
        {
            BSTArray<BGSFacialBoneRegion*>& rRegions = *pData->pFacialBoneRegions;
            BSTArrayIterator<BGSFacialBoneRegion*> it = rRegions.begin();
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            while (it != rRegions.end() && eResult == BSContainer::Continue)
            {
                bRemoved = (*it)->uiID == auiID;
                eResult = bRemoved ? BSContainer::Stop : BSContainer::Continue;
                if (bRemoved)
                    it = rRegions.RemoveAt(it);
                else
                    ++it;
            }
        }
    }
    return bRemoved;
}
}   // namespace f4m_140604b60

// @f4 0x140604f90
namespace f4m_140604f90 {
namespace Json {
enum ValueType { nullValue };
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType = nullValue) throw();
  Value(const Value &) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  Value &operator[](const char *) throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
extern bool ReadJSONFile(const char *, Json::Value &) throw();
extern int FormatTextBuffer(char *, size_t, const char *, ...) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *) throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool) throw();
extern void FUN_141b0f2e0(MemoryManager *, void *, bool) throw();
static inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
template <class T> static inline T *Allocate() {
  return static_cast<T *>(
      FUN_141b0efd0(GetMemoryManager(), sizeof(T), 0, false));
}
namespace BGSCharacterMorph {
struct BONE_MODIFIER_MIN_MAX {
  float minY, minZ, maxY, maxZ;
  BONE_MODIFIER_MIN_MAX(float y0, float z0, float y1, float z1)
      : minY(y0), minZ(z0), maxY(y1), maxZ(z1) {}
};
} // namespace BGSCharacterMorph
typedef BGSCharacterMorph::BONE_MODIFIER_MIN_MAX Modifier;
struct BoneEntry {
  BSFixedString key;
  Modifier *value;
  BoneEntry *next;
  BoneEntry(const BSFixedString &k, Modifier *v, BoneEntry *n)
      : key(k), value(v), next(n) {}
};
struct BoneTable;
extern void FUN_140610160(BoneTable *) throw();
extern void FUN_141b10830(unsigned &, size_t, unsigned) throw();
struct BoneTable {
  unsigned policy, capacity, freeCount, lastFree;
  bool Empty() const { return capacity - freeCount == 0; }
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;
  explicit BoneTable(void *s)
      : capacity(0), freeCount(0), lastFree(0),
        sentinel(static_cast<BoneEntry *>(s)), entries(0) {}
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<size_t>(key.data), 0);
    return hash;
  }
  __forceinline bool Insert(BoneEntry *table, unsigned hash,
                            const BSFixedString &key, Modifier *value) {
    if (!table)
      return false;
    unsigned mask = capacity - 1;
    BoneEntry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      new (target) BoneEntry(key, value, sentinel);
      --freeCount;
      return true;
    }
    BoneEntry *slot = target;
    do {
      if (slot->key.data == key.data) {
        slot->value = value;
        return true;
      }
      slot = slot->next;
    } while (slot != sentinel);
    BoneEntry *fresh = 0;
    unsigned available = freeCount;
    if (!available)
      return false;
    while (!fresh) {
      lastFree = (lastFree - 1) & size_t(mask);
      if (!table[lastFree].next)
        fresh = &table[lastFree];
    }
    freeCount = available - 1;
    BoneEntry *home = &table[Hash(target->key) & (capacity - 1)];
    if (target == home) {
      new (fresh) BoneEntry(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      new (target) BoneEntry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void Set(const BSFixedString &key, Modifier *value) {
    unsigned hash = Hash(key);
    while (!Insert(entries, hash, key, value))
      FUN_140610160(this);
  }
};
struct MorphMap {
  void *traits;
  BoneTable table;
  explicit MorphMap(void *end) : table(end) {}
};
extern char DAT_143716088, DAT_14371608c;
enum SEX { male, female };
class TESRace;
struct ClearMap {
  TESRace *race;
  SEX &sex;
};
extern void FUN_1406083e0(const ClearMap *) throw();
extern const char *DAT_1437152b0[];
class TESRace {
public:
  struct BodyMorphData {
    MorphMap morphs, modifiers;
    BodyMorphData() : morphs(&DAT_143716088), modifiers(&DAT_14371608c) {}
    ~BodyMorphData() throw();
  };
  struct Methods {
    void *formMethods[58];
    const char *(*GetEditorID)(const TESRace *);
  };
  Methods *methods;
  char formAndRaceData[0x6a0];
  BodyMorphData *pBodyMorphData[2];
  bool ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound);
};

static __forceinline Json::Value ReadBoneModifiers(TESRace *race, SEX &aeSex,
                                                   bool aClearIfNotFound,
                                                   bool &read, bool &imported) {
  ClearMap fnClearMap = {race, aeSex};
  if (aClearIfNotFound)
    FUN_1406083e0(&fnClearMap);
  imported = false;
  char cfile[260];
  FormatTextBuffer(
      cfile, sizeof(cfile),
      "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
      race->methods->GetEditorID(race), DAT_1437152b0[aeSex]);
  Json::Value kdata;
  read = ReadJSONFile(cfile, kdata);
  if (read)
    FUN_1406083e0(&fnClearMap);
  return kdata;
}

// src: PC_PDB_2019 0x140604f90
bool TESRace::ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound) {
  bool imported, read;
  Json::Value kdata =
      ReadBoneModifiers(this, aeSex, aClearIfNotFound, read, imported);
  if (read) {
    if (!pBodyMorphData[aeSex])
      pBodyMorphData[aeSex] = new (Allocate<BodyMorphData>()) BodyMorphData;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      Json::Value &entry = kdata[i];
      float minY = entry["miny"].asFloat();
      float minZ = entry["minz"].asFloat();
      float maxY = entry["maxy"].asFloat();
      float maxZ = entry["maxz"].asFloat();
      BSFixedString cbone(entry["bone"].asCString());
      Modifier *modifier =
          new (Allocate<Modifier>()) Modifier(minY, minZ, maxY, maxZ);
      pBodyMorphData[aeSex]->modifiers.table.Set(cbone, modifier);
    }
    imported = true;
  } else {
    BodyMorphData *data = pBodyMorphData[aeSex];
    if (data && data->morphs.table.Empty()) {
      data->~BodyMorphData();
      FUN_141b0f2e0(GetMemoryManager(), data, false);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return imported;
}
}   // namespace f4m_140604f90
