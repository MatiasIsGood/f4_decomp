// src/f4staging/f4blk_140280000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <math.h>
#include <new>

// @f4 0x14028f280
namespace f4m_14028f280 {
class TESRegionObject;
class TESRegionObjectList : public BSSimpleList<TESRegionObject *> {
public:
  virtual ~TESRegionObjectList();
  bool bOwnsTESRegionObjectMemory;
  unsigned iCount;
  TESRegionObjectList(bool);
  void Clear();
  TESRegionObjectList *Copy(TESRegionObjectList *apCopyInto);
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
  virtual bool LoadRegionDataObjectsOld(void *);
  virtual bool LoadRegionDataObjects(void *);
  virtual TESRegionObjectList *GetObjects() const;
  bool bOverride, bIgnore;
  unsigned char cPriority;
};
class TESRegionDataObjects : public TESRegionData {
public:
  TESRegionObjectList *pObjects;
  bool bGeneratedObjects;
  void BlendInto(TESRegionData const *, unsigned);
};

// src: PC_PDB_2019 0x14028f280
void TESRegionDataObjects::BlendInto(TESRegionData const *apRegionData,
                                     unsigned aiTotalBlending) {
  if (!apRegionData || apRegionData->GetID() != 2 || !aiTotalBlending)
    return;
  if (bIgnore) {
    bOverride = apRegionData->bOverride;
    FUN_14028c520(this, apRegionData->cPriority);
    GetObjects()->Clear();
    apRegionData->GetObjects()->Copy(GetObjects());
  } else if (!apRegionData->bIgnore) {
    if (bOverride) {
      if (apRegionData->bOverride && apRegionData->cPriority > cPriority) {
        bOverride = apRegionData->bOverride;
        FUN_14028c520(this, apRegionData->cPriority);
        GetObjects()->Clear();
        apRegionData->GetObjects()->Copy(GetObjects());
      }
    } else if (apRegionData->bOverride) {
      bOverride = apRegionData->bOverride;
      FUN_14028c520(this, apRegionData->cPriority);
      GetObjects()->Clear();
      apRegionData->GetObjects()->Copy(GetObjects());
    } else {
      TESRegionObjectList *combined = new TESRegionObjectList(true);
      int own = cPriority, other = apRegionData->cPriority;
      float ownWeight = float(own * own) + float((100 - own) * other);
      float otherWeight = float((100 - other) * own + other * other);
      FUN_14028c520(this, static_cast<unsigned char>(
                              floorf((ownWeight + otherWeight) * 0.005f)));
      if (cPriority >= apRegionData->cPriority) {
        GetObjects()->Copy(combined);
        apRegionData->GetObjects()->Copy(combined);
      } else {
        apRegionData->GetObjects()->Copy(combined);
        GetObjects()->Copy(combined);
      }
      GetObjects()->Clear();
      combined->Copy(GetObjects());
      combined->Clear();
      delete combined;
    }
  }
}
}   // namespace f4m_14028f280
