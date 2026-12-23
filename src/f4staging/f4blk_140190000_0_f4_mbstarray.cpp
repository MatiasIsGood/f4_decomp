// src/f4staging/f4blk_140190000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x140190b70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140190b70 {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool DAT_14384e520;
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern BSFixedString &FUN_141b41ed0(BSFixedString *, const BSFixedString &);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void reserve(unsigned requested) {
    unsigned current = capacity;
    if (requested > current)
      SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), current,
                   requested, sizeof(T));
  }
  void push_back(const T &item) {
    unsigned current = capacity;
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                      current, sizeof(T));
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(item);
  }
  void append(T item) {
    unsigned current = capacity;
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                      current, sizeof(T));
    new (static_cast<T *>(data) + index) T(item);
  }
};
class BSInstanceTriShape : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *next) {
    T *old = m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class GrassModelKeyString : public BSFixedString {
public:
  GrassModelKeyString() { FUN_141b41ca0(this); }
  ~GrassModelKeyString() { FUN_141b41e60(this); }
};
struct CellGrassData {
  uint64_t uiGrassTypeKey;
  GrassModelKeyString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  BSTArray<unsigned> HandleA;
  CellGrassData() {}
};
class ExtraDataList;
class TESObjectCELL {
public:
  char cellData[0x48];
  ExtraDataList *spExtraList;
  bool LoadGrassData();
  void GetDataXandY(int &, int &) const;
  CellGrassData *GetGrassData(BSInstanceTriShape *);
};
class ExtraDataList {
public:
  bool GetGIDBuffer(unsigned char *&, unsigned &);
  BSTArray<CellGrassData *> *GetGrassHandleArray(bool);
  void FreeGIDBuffer();
};
class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange,
      fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam();
};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
  struct GroupHeader {
    char bounds[0x1c];
    unsigned uiNumInstances, uiInstanceSize;
  };
  void AddGroupQueued(const GroupHeader &, unsigned short *,
                      BSTArray<unsigned> &);
  unsigned AddGroup(const GroupHeader &, unsigned short *);
};
class BGSGrassManager {
public:
  bool AddCellGrassFromBuffer(TESObjectCELL &arCell);

private:
  BSInstanceTriShape *LoadGrassType(GrassParam *, int, int, uint64_t &,
                                    BSFixedString &);
};

class GrassBuffer {
public:
  unsigned char *cursor;
  unsigned char *end;
  void Read(void *output, unsigned size) {
    if (cursor < end) {
      unsigned count =
          cursor + size <= end ? size : static_cast<unsigned>(end - cursor);
      memcpy_s(output, size, cursor, count);
      cursor += count;
    }
  }
};

// src: PC_PDB_2019 0x140190b70
bool BGSGrassManager::AddCellGrassFromBuffer(TESObjectCELL &arCell) {
  unsigned char *pbuffer = 0;
  unsigned uibuffersize = 0;
  if (!arCell.LoadGrassData() ||
      !arCell.spExtraList->GetGIDBuffer(pbuffer, uibuffersize))
    return false;
  int icellx = 0, icelly = 0;
  arCell.GetDataXandY(icellx, icelly);
  int grassX = icellx / 12, grassY = icelly / 12;
  BSTArray<CellGrassData *> *records =
      arCell.spExtraList->GetGrassHandleArray(true);
  GrassBuffer buffer = {pbuffer, pbuffer + uibuffersize};
  unsigned uinumdata = 0;
  buffer.Read(&uinumdata, 4);
  records->reserve(records->size + uinumdata);
  for (unsigned i = 0; i < uinumdata; ++i) {
    char modelfilename[260];
    unsigned uimodelfilenamelen = 0;
    buffer.Read(&uimodelfilenamelen, 4);
    buffer.Read(modelfilename, uimodelfilenamelen);
    GrassParam gp;
    gp.pcGeomFilename = modelfilename;
    buffer.Read(&gp.fWavePeriod, 4);
    buffer.Read(&gp.iGrassID, 4);
    buffer.Read(&gp.bFitToSlope, 1);
    buffer.Read(&gp.bUniformScaing, 1);
    buffer.Read(&gp.bVertexLighting, 1);
    unsigned uinumgroups = 0;
    buffer.Read(&uinumgroups, 4);
    GrassModelKeyString grassName;
    uint64_t uitypekey;
    BSInstanceTriShape *shape =
        LoadGrassType(&gp, grassX, grassY, uitypekey, grassName);
    if (shape) {
      CellGrassData *record = arCell.GetGrassData(shape);
      if (!record) {
        record = new (MemoryManager::Instance().Allocate(
            sizeof(CellGrassData), 0, false)) CellGrassData;
        record->pTriShape = shape;
        record->uiGrassTypeKey = uitypekey;
        FUN_141b41ed0(&record->GrassModelKey, grassName);
        records->push_back(record);
      }
      for (unsigned group = 0; group < uinumgroups; ++group) {
        BSMultiStreamInstanceTriShape::GroupHeader gh;
        buffer.Read(&gh, sizeof(gh));
        unsigned short *instances =
            reinterpret_cast<unsigned short *>(buffer.cursor);
        buffer.cursor +=
            gh.uiNumInstances * gh.uiInstanceSize * sizeof(unsigned short);
        BSMultiStreamInstanceTriShape *multi =
            static_cast<BSMultiStreamInstanceTriShape *>(shape);
        if (DAT_14384e520)
          multi->AddGroupQueued(gh, instances, record->HandleA);
        else
          record->HandleA.append(multi->AddGroup(gh, instances));
      }
    } else
      i = uinumdata;
  }
  arCell.spExtraList->FreeGIDBuffer();
  return true;
}
}   // namespace f4m_140190b70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
