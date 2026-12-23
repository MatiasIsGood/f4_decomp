// src/f4staging/f4blk_140280000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14028c9c0
namespace f4m_14028c9c0 {
class TESRegionGrassObjectList {
public:
  void Clear();
  TESRegionGrassObjectList *Copy(TESRegionGrassObjectList *apCopyInto);
  void MergeLists(float afPriority, TESRegionGrassObjectList *apOtherList, float afOtherPriority);
};
class TESRegionData;
extern bool FUN_14028c520(TESRegionData *, unsigned char);
class TESRegionData {
public:
  virtual ~TESRegionData();
  virtual bool LoadRegionData(void *);
  virtual void Initialize(void *);
  virtual unsigned GetID() const;
  virtual TESRegionData *Copy() const;
  virtual TESRegionData *Blend(const TESRegionData *) const;
  virtual void BlendInto(const TESRegionData *, unsigned);
  virtual bool Validate() const;
  virtual bool LoadRegionDataOld(void *);
  virtual TESRegionGrassObjectList *GetGrassObjects() const;
  bool bOverride, bIgnore;
  unsigned char cPriority;
};
class TESRegionDataGrass : public TESRegionData {
public:
  TESRegionGrassObjectList *pObjects;
  void BlendInto(TESRegionData const *, unsigned);
};

// src: PC_PDB_2019 0x14028c9c0
void TESRegionDataGrass::BlendInto(TESRegionData const *apRegionData,
                                   unsigned aiTotalBlending) {
  if (!apRegionData || apRegionData->GetID() != 6 || !aiTotalBlending)
    return;
  if (bIgnore) {
    bOverride = apRegionData->bOverride;
    FUN_14028c520(this, apRegionData->cPriority);
    GetGrassObjects()->Clear();
    apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
  } else if (!apRegionData->bIgnore) {
    if (bOverride) {
      if (apRegionData->bOverride && apRegionData->cPriority > cPriority) {
        bOverride = apRegionData->bOverride;
        FUN_14028c520(this, apRegionData->cPriority);
        GetGrassObjects()->Clear();
        apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
      }
    } else if (apRegionData->bOverride) {
      bOverride = apRegionData->bOverride;
      FUN_14028c520(this, apRegionData->cPriority);
      GetGrassObjects()->Clear();
      apRegionData->GetGrassObjects()->Copy(GetGrassObjects());
    } else {
      unsigned char cOther = apRegionData->cPriority, cOwn = cPriority;
      GetGrassObjects()->MergeLists(cOwn, apRegionData->GetGrassObjects(), cOther);
      int own = cPriority, other = apRegionData->cPriority;
      float ownWeight = float(own * own) + float((100 - own) * other);
      float otherWeight = float((100 - other) * own + other * other);
      FUN_14028c520(this, static_cast<unsigned char>(
                              floorf((ownWeight + otherWeight) * 0.005f)));
    }
  }
}
}   // namespace f4m_14028c9c0
