// src/f4staging/f4blk_1405f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fe3f0
namespace f4m_1405fe3f0 {
class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* pData;
};

class TESModel
{
public:
    virtual void Slot00();
    BSFixedString name;             // 0x08
    char pad10[0x30 - 0x10];
};

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESRace
{
public:
    unsigned int GetModelLength(SEX aeSex) const;

    char pad00[0xc0];
    TESModel pSkeletonModel[2];     // 0xc0
};

// src: PC_PDB_2019 0x1405fe3f0
unsigned int TESRace::GetModelLength(SEX aeSex) const
{
    const TESModel* model = &pSkeletonModel[aeSex];
    if (model->name.QLength() == 0)
        model = &pSkeletonModel[0];
    if (model)
        return model->name.QLength();
    return 0;
}
}   // namespace f4m_1405fe3f0

// @f4 0x1405fe450
namespace f4m_1405fe450 {
struct Entry_1405fe450
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int Apply();
    uint8_t pad08[0x28];
};

int FUN_141b42170(void* text);

struct Table_1405fe450
{
    Entry_1405fe450 entries[8];

    int FUN_1405fe450(int index, bool alt);
};

int Table_1405fe450::FUN_1405fe450(int index, bool alt)
{
    int64_t i = index;
    if (alt)
        i += 6;
    else
        i += 4;
    Entry_1405fe450* entry = &entries[i];
    if (!FUN_141b42170((char*)entry + 8))
        entry = &entries[4];
    if (entry)
        return entry->Apply();
    return 0;
}
}   // namespace f4m_1405fe450

// @f4 0x1405fe910
namespace f4m_1405fe910 {
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void CopyComponent();
  virtual void ClearData();
  char modelData[40];
};
struct EquipSlotData {
  void *equipSlot;
  BSFixedString name;
};
template <class T>
class RaceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
class MemoryManager;
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
class RaceHeapObject {
public:
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(&DAT_1438cc980), p, false);
  }
};
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton *DAT_1458ced70;
extern void FUN_140030600(BGSAnimationSubGraphDataSingleton *, unsigned);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
class TESRace;
struct RaceEntry {
  TESRace *key;
  void *value;
  RaceEntry *next;
};
extern RaceEntry *DAT_143715fe8;
extern RaceEntry *DAT_143715fd8;
extern unsigned DAT_143715fcc, DAT_143715fd0;
class TESRace {
public:
  struct BodyMorphData : RaceHeapObject {
    ~BodyMorphData();
  };
  struct FaceRelatedData : RaceHeapObject {
    ~FaceRelatedData();
  };
  virtual void ClearData();
  char formHeader[8];
  unsigned formFlags, formID;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
  char components[168];
  TESModel pSkeletonModel[2], pSkeletonChargenModel[2];
  char Data[256];
  float fClampFaceGeoValue, fClampFaceGeoValue2;
  TESModel pBodyTextureModels[2], pBehaviorGraph[2];
  char graphAndVoiceData[64];
  struct AttachArray {
    virtual ~AttachArray();
    virtual void InitializeData();
    virtual void CopyComponent();
    virtual void ClearData();
    char data[16];
  } AttachParents;
  BSFixedString cFormEditorID;
  void *pBloodImpactMaterial, *pDismemberBlood, *pMeatCapTextureSet,
      *pMeatCollarTextureSet;
  void *pCorpseOpenSound, *pCorpseCloseSound;
  BSFixedString cBipedObjectNameA[32];
  void *pBipedObjectConditionA[32];
  RaceArray<EquipSlotData> EquipSlotArray;
  unsigned uiValidEquipTypes;
  void *pUnarmedWeapon;
  TESRace *pMorphRace, *pArmorParentRace;
  void *pDialogueQuest;
  RaceArray<unsigned> SpeedOverrideA;
  RaceArray<BSFixedString> pPhonemeTargetsA;
  char MorphSliders[48];
  void *pBaseMoveTypesA[4];
  FaceRelatedData *pFaceRelatedData[2];
  BodyMorphData *pBodyMorphData[2];
};

// src: PC_PDB_2019 0x1405fe910
void TESRace::ClearData() {
  EquipSlotArray.Clear();
  for (int sex = 0; sex < 2; ++sex) {
    pSkeletonModel[sex].ClearData();
    pSkeletonChargenModel[sex].ClearData();
    pBodyTextureModels[sex].ClearData();
    pBehaviorGraph[sex].ClearData();
    if (pBodyMorphData[sex]) {
      delete pBodyMorphData[sex];
      pBodyMorphData[sex] = 0;
    }
  }
  SpeedOverrideA.Clear();
  pPhonemeTargetsA.Clear();
  pMeatCapTextureSet = 0;
  pMeatCollarTextureSet = 0;
  delete pFaceRelatedData[0];
  pFaceRelatedData[0] = 0;
  delete pFaceRelatedData[1];
  pFaceRelatedData[1] = 0;
  pMorphRace = 0;
  if (!IsTemporary())
    FUN_140030600(DAT_1458ced70, formID);
  AttachParents.ClearData();
  unsigned hash;
  FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(this), 0);
  if (!DAT_143715fe8)
    return;
  RaceEntry *entry = DAT_143715fe8 + (hash & (DAT_143715fcc - 1));
  if (!entry->next)
    return;
  RaceEntry *prev = 0;
  do {
    if (entry->key == this) {
      RaceEntry *next = entry->next;
      if (next == DAT_143715fd8) {
        if (prev)
          prev->next = DAT_143715fd8;
        entry->next = 0;
      } else {
        entry->next = 0;
        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
        next->next = 0;
      }
      ++DAT_143715fd0;
      break;
    }
    prev = entry;
    entry = entry->next;
  } while (entry != DAT_143715fd8);
}
}   // namespace f4m_1405fe910
