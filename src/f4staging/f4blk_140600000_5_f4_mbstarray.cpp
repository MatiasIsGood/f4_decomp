// src/f4staging/f4blk_140600000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>

// @f4 0x140605ad0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140605ad0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Json {
enum ValueType { nullValue };
// The 40-byte JsonCpp value.
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType type = nullValue);
  ~Value();
  unsigned size() const;
  Value &operator[](unsigned index);
  const Value &operator[](unsigned index) const;
  const Value &operator[](const char *key) const;
  bool isMember(const char *key) const;
  unsigned asUInt() const;
  const char *asCString() const;
  float asFloat() const;
};
} // namespace Json

extern bool ReadJSONFile(const char *apFilename, Json::Value &arkData);
extern int FormatTextBuffer(char *apDest, size_t auiSize, const char *apFormat, ...);
extern const char *GetFaceTintCategoryName(int aSlot);

class BSFixedString {
public:
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(const char *apString);
  const char *pData;
};

class BGSLocalizedString {
public:
  void SetString(const char *apData);
  BSFixedString *pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BGSHeadPart {
public:
  enum HeadPartType { HEAD_PART_TYPE_COUNT = 10 };
  static const char *QHeadPartTypeName(HeadPartType aeType);
};

enum SEX { SEX_MALE, SEX_FEMALE, SEX_COUNT };

template <class T> static inline T *AllocateObject() {
  return static_cast<T *>(MemoryManager::Instance().Allocate(sizeof(T), 0, false));
}

static inline void DeallocateObject(void *apObject) { MemoryManager::Instance().Deallocate(apObject, false); }

template <class T> struct ArrayIterator {
  T *pItem;
  ArrayIterator(T *apItem) : pItem(apItem) {}
  bool operator!=(const ArrayIterator &arOther) const { return pItem != arOther.pItem; }
  void operator++() { ++pItem; }
  T &operator*() const { return *pItem; }
};

template <class T> __forceinline T *ArrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data);
}

template <class T> __forceinline T *ArrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data) + array.size;
}

template <class T> __forceinline unsigned ArrayAdd(BSTArray<T, BSTArrayHeapAllocator> &array, const T &item) {
  unsigned uiCapacity = array.capacity;
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), uiCapacity,
                                          sizeof(T));
  if (index != 0xffffffff)
    new (&static_cast<T *>(array.data)[index]) T(item);
  return index;
}

namespace BGSCharacterMorph {
struct Transform {
  NiPoint3 Position;
  NiPoint3 Rotation;
  NiPoint3 Scale;
};

struct TransformMinMax {
  Transform Minima;
  Transform Maxima;
};

struct BoneEntry {
  BSFixedString key;
  TransformMinMax *value;
  BoneEntry *next;
};

// The scatter table of a BSTHashMap<BSFixedString, TransformMinMax *>.
struct BoneTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;

  __forceinline BoneEntry *FindEntry(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
    BoneEntry *match = 0;
    if (entries) {
      BoneEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key.pData == key.pData) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(const BSFixedString &key, TransformMinMax *&out) const {
    BoneEntry *found = FindEntry(key);
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};

class FacialBoneRegion {
public:
  void RemoveAllBones();
  void AddBone(const BSFixedString &arcBone);

  Transform DefaultTransform;                              // 0x00
  BGSLocalizedString Name;                                 // 0x28
  BSFixedString AssociatedMorphGroup;                      // 0x30
  int AssociatedTintGroup;                                 // 0x38
  int AssociatedHeadPartType;                              // 0x3c
  BoneTable BoneMinMaxMap;                                 // 0x40
  BSTArray<unsigned, BSTArrayHeapAllocator> MorphSliders;  // 0x70
  unsigned uiID;                                           // 0x88
};
} // namespace BGSCharacterMorph

struct MorphTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  bool Empty() const { return capacity - freeCount == 0; }
};

extern const char *DAT_1437152b0[];

class TESRace : public TESForm {
public:
  struct FaceRelatedData {
    FaceRelatedData();
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    void *pHeadPartsA;
    void *pMorphGroupsA;
    BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pFacialBoneRegionsA;
    BGSCharacterMorph::FacialBoneRegion *pNeckFatFacialBoneRegion;
    NiPoint3 kNeckFatAdjustmentScales;
    BSFixedString WrinkleMapPath;
  };
  struct BodyMorphData {
    ~BodyMorphData();
    MorphTable BoneBaseScales;
    MorphTable BoneModifiers;
  };

  bool ReadFacialBoneRegions(SEX aeSex);
  BGSCharacterMorph::FacialBoneRegion *CreateFacialBoneRegion(SEX aeSex, unsigned auiID);

  __forceinline BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned auiID) {
    BGSCharacterMorph::FacialBoneRegion *pregion = 0;
    unsigned i = 0;
    FaceRelatedData **ppdata = pFaceRelatedData;
    for (; !pregion && i < SEX_COUNT; ++i, ++ppdata) {
      FaceRelatedData *pdata = *ppdata;
      if (pdata && pdata->pFacialBoneRegionsA) {
        BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pregions = pdata->pFacialBoneRegionsA;
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> it(ArrayBegin(*pregions));
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> end(ArrayEnd(*pregions));
        for (; it != end; ++it) {
          if ((*it)->uiID == auiID)
            pregion = *it;
          if (pregion)
            break;
        }
      }
    }
    return pregion;
  }

  char raceData[0x698 - sizeof(TESForm)];
  FaceRelatedData *pFaceRelatedData[2];  // 0x698
  BodyMorphData *pBodyMorphData[2];      // 0x6a8
};

static __forceinline void ReadPoint(const Json::Value &arkPoint, NiPoint3 &arPoint) {
  arPoint.x = arkPoint["x"].asFloat();
  arPoint.y = arkPoint["y"].asFloat();
  arPoint.z = arkPoint["z"].asFloat();
}

static __forceinline void ReadTransform(const Json::Value &arkTransform, BGSCharacterMorph::Transform &arTransform) {
  ReadPoint(arkTransform["Position"], arTransform.Position);
  ReadPoint(arkTransform["Rotation"], arTransform.Rotation);
  ReadPoint(arkTransform["Scale"], arTransform.Scale);
}

// src: PC_PDB_2019 0x140605ad0
bool TESRace::ReadFacialBoneRegions(SEX aeSex) {
  bool bresult = false;
  char cfile[260];
  FormatTextBuffer(cfile, sizeof(cfile), "Meshes\\Actors\\Character\\CharacterAssets\\%sFacialBoneRegions%s.txt",
                   GetFormEditorID(), DAT_1437152b0[aeSex]);
  Json::Value kdata;
  if (ReadJSONFile(cfile, kdata)) {
    if (!pFaceRelatedData[aeSex])
      pFaceRelatedData[aeSex] = new (AllocateObject<FaceRelatedData>()) FaceRelatedData;
    if (!pFaceRelatedData[aeSex]->pFacialBoneRegionsA)
      pFaceRelatedData[aeSex]->pFacialBoneRegionsA =
          new (AllocateObject<BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> >())
              BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      const Json::Value &kregion = kdata[i];
      const Json::Value &kname = kregion["Name"];
      const Json::Value &kid = kregion["ID"];
      BGSCharacterMorph::FacialBoneRegion *pregion = GetFacialBoneRegion(kid.asUInt());
      if (pregion) {
        pregion->RemoveAllBones();
      } else {
        pregion = CreateFacialBoneRegion(aeSex, kid.asUInt());
        pregion->Name.SetString(kname.asCString());
      }
      const Json::Value &kbones = kregion["BonesA"];
      for (unsigned j = 0; j < kbones.size(); ++j) {
        BGSCharacterMorph::TransformMinMax *pminMax = 0;
        const Json::Value &kbone = kbones[j];
        BSFixedString cbone(kbone["Bone"].asCString());
        pregion->AddBone(cbone);
        pregion->BoneMinMaxMap.Get(cbone, pminMax);
        ReadTransform(kbone["Minima"], pminMax->Minima);
        ReadTransform(kbone["Maxima"], pminMax->Maxima);
      }
      ReadTransform(kregion["Defaults"], pregion->DefaultTransform);
      if (kregion.isMember("AssociatedMorphGroup"))
        pregion->AssociatedMorphGroup = kregion["AssociatedMorphGroup"].asCString();
      if (kregion.isMember("AssociatedTintGroup")) {
        const char *pgroup = kregion["AssociatedTintGroup"].asCString();
        for (unsigned k = 0; k < 26; ++k) {
          if (_stricmp(pgroup, GetFaceTintCategoryName(k)) == 0) {
            pregion->AssociatedTintGroup = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedHeadPartType")) {
        const char *ptype = kregion["AssociatedHeadPartType"].asCString();
        for (unsigned k = 0; k < BGSHeadPart::HEAD_PART_TYPE_COUNT; ++k) {
          if (_stricmp(ptype, BGSHeadPart::QHeadPartTypeName(static_cast<BGSHeadPart::HeadPartType>(k))) == 0) {
            pregion->AssociatedHeadPartType = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedMorphSliders")) {
        const Json::Value &ksliders = kregion["AssociatedMorphSliders"];
        for (unsigned k = 0; k < ksliders.size(); ++k) {
          unsigned uislider = ksliders[k].asUInt();
          ArrayAdd(pregion->MorphSliders, uislider);
        }
      }
      if (kregion.isMember("IsNeckRegion"))
        pFaceRelatedData[aeSex]->pNeckFatFacialBoneRegion = pregion;
    }
    bresult = true;
  } else {
    BodyMorphData *pdata = pBodyMorphData[aeSex];
    if (pdata && pdata->BoneModifiers.Empty() && pdata->BoneBaseScales.Empty()) {
      pdata->~BodyMorphData();
      DeallocateObject(pdata);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return bresult;
}
}   // namespace f4m_140605ad0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
