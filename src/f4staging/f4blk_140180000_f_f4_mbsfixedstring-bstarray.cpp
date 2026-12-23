// src/f4staging/f4blk_140180000_f_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x14018ff20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD16")
#pragma push_macro("VPAD2")
#pragma push_macro("VPAD32")
#pragma push_macro("VPAD4")
#pragma push_macro("VPAD64")
#pragma push_macro("VPAD8")
namespace f4m_14018ff20 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct BSMemoryContextScope {
  explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~BSMemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
  unsigned uiPrevious;
};

extern bool DAT_14384e520;     // grass groups are queued instead of added at once
extern bool DAT_1436d8c28;     // setting: load grass from the cell's saved data
extern bool DAT_1436d8c10;     // setting: generate grass
extern unsigned DAT_1436d8ad0; // floats per grass instance

extern int FUN_1400431d0(char *, size_t, const char *, ...);                 // BSsprintf

template <class T> static inline unsigned GetSize(const BSTArray<T, BSTArrayHeapAllocator> &items) { return items.size; }
template <class T> static inline T &At(BSTArray<T, BSTArrayHeapAllocator> &items, unsigned index) { return static_cast<T *>(items.data)[index]; }
template <class T> static inline void Append(BSTArray<T, BSTArrayHeapAllocator> &items, const T &item) {
  unsigned current = items.capacity;
  unsigned index = items.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&items), current, sizeof(T));
  if (index != ~0u)
    new (static_cast<T *>(items.data) + index) T(item);
}

// Unnamed vtable slots: only the slot numbers matter here.
#define VPAD1(p) virtual void p();
#define VPAD2(p) VPAD1(p##a) VPAD1(p##b)
#define VPAD4(p) VPAD2(p##a) VPAD2(p##b)
#define VPAD8(p) VPAD4(p##a) VPAD4(p##b)
#define VPAD16(p) VPAD8(p##a) VPAD8(p##b)
#define VPAD32(p) VPAD16(p##a) VPAD16(p##b)
#define VPAD64(p) VPAD32(p##a) VPAD32(p##b)

class BSShaderProperty {
public:
  char pad00[0x30];
  unsigned __int64 ulFlags; // 0x30
  char pad38[0xbc];
  float fWavePeriod; // 0xf4
};

class BSOStream;
class BSInstanceTriShape : public NiRefObject {
public:
  VPAD64(Slot2)                                                          // slots 2 to 65
  virtual void BeginQueue(unsigned auiFloatsPerInstance);                // slot 66 (+0x210)
  virtual void UpdateInstance(unsigned auiHandle, unsigned short *apData); // slot 67 (+0x218)
  virtual void FlushQueue(BSTArray<unsigned, BSTArrayHeapAllocator> &arHandles);                // slot 68 (+0x220)
  virtual bool IsQueued();                                               // slot 69 (+0x228)
  char pad10[0x128];
  BSShaderProperty *spShaderProperty; // 0x138
};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
  void SaveGroup(unsigned auiIndex, BSOStream *apOStream, unsigned auiFloatsPerInstance, bool abEndianSwap);
};

struct CellGrassData {
  unsigned __int64 uiGrassTypeKey;
  BSFixedString GrassModelKey;
  NiPointer<BSInstanceTriShape> pTriShape;
  // The cell updates both reference counts inline when it changes the shape.
  __forceinline void SetTriShape(BSInstanceTriShape *shape) { pTriShape = shape; }
  BSTArray<unsigned, BSTArrayHeapAllocator> HandleA;
  // Cell creation inlines the allocation, memory manager lookup and initialization.
  __forceinline CellGrassData() {}
  __forceinline void *operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

class GrassParam {
public:
  const char *pcGeomFilename;
  unsigned iGrassID;
  float fPositionRange, fHeightRange, fColorRange, fWaveOffsetRange, fWavePeriod;
  bool bVertexLighting, bUniformScaing, bFitToSlope, bWind;
  GrassParam();
};
struct GrassAreaData {
  char data[0x28];
};
class TESGrassAreaParam : public GrassParam {
public:
  GrassAreaData Area; // 0x28
};

class BSGeometry;
class TESObjectLAND {
public:
  bool ShouldQuadBeCulled(unsigned auiQuad, bool abAllowAttaching) const;
  BSGeometry *GetGeometry(unsigned auiBlock);
  void GetVertexLocation(unsigned aiBlock, unsigned aiVertIndex, int *apCellX, int *apCellY, NiPoint3 &arReturn) const;
  int GetGrassParameters(int aiBlock, int aiVertIndex, TESGrassAreaParam *apParam, unsigned auiSize) const;
};

class TESWorldSpace {
public:
  VPAD32(SlotA) VPAD16(SlotB) VPAD8(SlotC) VPAD2(SlotD) // slots 0 to 57
  virtual const char *GetFormEditorID();                // slot 58 (+0x1d0)
};

class TESGrass {
public:
  struct Virtuals {
    void *formMethods[105];
    unsigned char (*GetMinSlope)(const TESGrass *);
    void *setMinSlope;
    unsigned char (*GetMaxSlope)(const TESGrass *);
    void *slopeMethods[3];
    unsigned short (*GetDistanceFromWaterLevel)(const TESGrass *);
    void *setWaterDistance;
    int (*GetUnderwaterState)(const TESGrass *);
  } *vtable;
};
// The form lookup is used only for grass here. The four calls dispatch through grass slots 105 through 113.
extern TESGrass *FUN_140152c90(unsigned);

class ExtraDataList {
public:
  BSTArray<CellGrassData *, BSTArrayHeapAllocator> *GetGrassHandleArray(bool abMustExist);
};
class AddCellGrassTask;
class TESObjectCELL {
public:
  char pad00[0x30];
  BSSpinLock GrassCreateLock; // 0x30
  BSSpinLock GrassTaskLock;   // 0x38
  unsigned char cellFlags;    // 0x40
  ExtraDataList *spExtraList; // 0x48
  char pad50[0x78];
  TESWorldSpace *pWorldSpace; // 0xc8
  TESWorldSpace *GetWorldSpace() const { return cellFlags & 1 ? 0 : pWorldSpace; }
  void GetDataXandY(int &arX, int &arY) const;
  TESObjectLAND *GetLand();
  CellGrassData *GetGrassData(BSInstanceTriShape *apTriShape);
  float GetExteriorWaterHeight();
  void SetAddGrassTask(AddCellGrassTask *apAddGrassTask);
};

namespace BSResource {
enum ErrorCode : int;
class Location {
public:
  Location() : bMounted(false) {}
  virtual ~Location() {
    if (bMounted)
      Unmount();
  }
  void Unmount() { DoUnmount(); }
  virtual void DoMount() = 0;
  virtual void DoUnmount() = 0;
  bool bMounted; // 0x8
};
class LooseFileLocation : public Location {
public:
  LooseFileLocation(const char *apPrefix) : Prefix(apPrefix), uiMinimumAsyncPacketSize(0x10000), bAsyncSupported(false) {}
  virtual ~LooseFileLocation() {}
  virtual void DoMount();
  virtual void DoUnmount();
  ErrorCode DeleteFileA(const char *apSourcePath);
  BSFixedString Prefix;                // 0x10
  unsigned uiMinimumAsyncPacketSize; // 0x18
  bool bAsyncSupported;              // 0x1c
};
} // namespace BSResource

class BSIOStreamTraits {
public:
  void *spStream;
  bool bValid;
  BSFixedString FileName;
  unsigned Write(const void *apSource, unsigned auiBytes);
};
class BSOStream {
public:
  BSOStream(const char *apFileName, BSResource::Location *apLocation);
  virtual ~BSOStream();
  template <class T> void Put(const T &aValue) { traits.Write(&aValue, sizeof(T)); }
  BSIOStreamTraits traits; // 0x8
};

struct CreateGrassParams {
  int iCellX;                   // 0x00
  int iCellY;                   // 0x04
  unsigned uiQuad;              // 0x08
  TESObjectLAND *pLand;         // 0x10
  NiPoint3 *pCenter;            // 0x18
  GrassParam *pParam;           // 0x20
  GrassAreaData *pArea;         // 0x28
  float fWaterRange;               // 0x30
  int iWaterState;                // 0x34
  float fWaterLevel;           // 0x38
  unsigned uiMinSlope;    // 0x3c
  unsigned uiMaxSlope;    // 0x40
  int iSeed;                    // 0x44
};

class NiNode;
class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
  void AddCellGrass(TESObjectCELL &arCell, volatile bool *abCancel);
  bool AddCellGrassFromBuffer(TESObjectCELL &arCell);
  bool AddCellGrassFromFile(TESObjectCELL &arCell);

private:
  BSInstanceTriShape *LoadGrassType(GrassParam *apParam, int aiGrassX, int aiGrassY, unsigned __int64 &auiKey,
                                    BSFixedString &aGrassName);
  unsigned CreateGrass(const CreateGrassParams &arParams);

public:
  bool bSavingData;                // 0x01
  void *GrassTypeMap[6];          // 0x08
  BSNonReentrantSpinLock GrassTypeMapLock;       // 0x38
  BSNonReentrantSpinLock AttachQueueLock;        // 0x3c
  BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;           // 0x40
  float fGrassRadius;              // 0x58
  NiPointer<NiNode> spGrassNode;               // 0x60
  int iGrassEvalRadius;            // 0x68
  int iGrassEvalSquared;           // 0x6c
  unsigned uiEvalChunkRadius;      // 0x70
  unsigned short *pInstanceData;   // 0x78
  bool bEnabled;                   // 0x80
};

// src: PC_PDB_2019 0x14018ff20
void BGSGrassManager::AddCellGrass(TESObjectCELL &arCell, volatile bool *abCancel) {
  BSMemoryContextScope context(0x20);
  if (!*abCancel) {
    BSAutoLock<BSSpinLock> createLock(arCell.GrassCreateLock);
    if (!*abCancel) {
      bool bloaded = false;
      if (bEnabled && DAT_1436d8c28) {
        bloaded = AddCellGrassFromBuffer(arCell);
        if (!bloaded)
          bloaded = AddCellGrassFromFile(arCell);
      }
      if (bEnabled && !bloaded && DAT_1436d8c10) {
        int icellx = 0;
        int icelly = 0;
        arCell.GetDataXandY(icellx, icelly);
        const int igrassx = icellx / 12;
        const int igrassy = icelly / 12;
        const int istep = iGrassEvalRadius * 2;
        TESObjectLAND *pland = arCell.GetLand();
        BSTArray<CellGrassData *, BSTArrayHeapAllocator> *pgrassdata = arCell.spExtraList->GetGrassHandleArray(true);
        TESGrassAreaParam pparam[16];
        const int iseed = icellx * icelly;
        for (unsigned uiquad = 0; uiquad < 4; ++uiquad) {
          if (*abCancel)
            break;
          if (arCell.GetLand() && !arCell.GetLand()->ShouldQuadBeCulled(uiquad, true) &&
              arCell.GetLand()->GetGeometry(uiquad)) {
            for (int ix = iGrassEvalRadius; ix < 16; ix += istep) {
              if (*abCancel)
                break;
              for (int iy = iGrassEvalRadius; iy < 16; iy += istep) {
                if (*abCancel)
                  break;
                const int ivert = iy * 17 + ix;
                NiPoint3 centcoord;
                pland->GetVertexLocation(uiquad, ivert, 0, 0, centcoord);
                centcoord.x -= static_cast<float>(uiEvalChunkRadius);
                centcoord.y -= static_cast<float>(uiEvalChunkRadius);
                centcoord.z = 0.0f;
                const int icount = pland->GetGrassParameters(uiquad, ivert, pparam, 16);
                for (int i = 0; i < icount; ++i) {
                  BSFixedString grassName;
                  unsigned __int64 uitypekey;
                  BSInstanceTriShape *pshape = LoadGrassType(&pparam[i], igrassx, igrassy, uitypekey, grassName);
                  if (pshape) {
                    if (!pshape->IsQueued())
                      pshape->BeginQueue(DAT_1436d8ad0);
                    CellGrassData *pdata = arCell.GetGrassData(pshape);
                    if (!pdata) {
                      pdata = new CellGrassData;
                      pdata->SetTriShape(pshape);
                      pdata->uiGrassTypeKey = uitypekey;
                      pdata->GrassModelKey = grassName;
                      Append(*pgrassdata, pdata);
                    }
                    CreateGrassParams params;
                    params.iCellX = icellx;
                    params.iCellY = icelly;
                    params.uiQuad = uiquad;
                    params.pLand = pland;
                    params.pCenter = &centcoord;
                    params.pParam = &pparam[i];
                    params.pArea = &pparam[i].Area;
                    params.fWaterRange = 0.0f;
                    params.iWaterState = 8;
                    params.fWaterLevel = arCell.GetExteriorWaterHeight();
                    params.uiMinSlope = 0;
                    params.uiMaxSlope = 0;
                    params.iSeed = iseed;
                    TESGrass *pgrass = FUN_140152c90(pparam[i].iGrassID);
                    if (pgrass) {
                      unsigned short distance = pgrass->vtable->GetDistanceFromWaterLevel(pgrass);
                      const TESGrass::Virtuals *water = pgrass->vtable;
                      params.fWaterRange = static_cast<float>(distance);
                      int state = water->GetUnderwaterState(pgrass);
                      const TESGrass::Virtuals *slope = pgrass->vtable;
                      params.iWaterState = state;
                      params.uiMinSlope = slope->GetMinSlope(pgrass);
                      params.uiMaxSlope = pgrass->vtable->GetMaxSlope(pgrass);
                    }
                    unsigned uihandle = CreateGrass(params);
                    if (uihandle)
                      pshape->UpdateInstance(uihandle, pInstanceData);
                  }
                }
              }
            }
          }
          DAT_14384e520 = bSavingData ? false : DAT_14384e520;
          for (unsigned i = 0; i < pgrassdata->size; ++i) {
            if (At(*pgrassdata, i)->pTriShape->IsQueued())
              At(*pgrassdata, i)->pTriShape->FlushQueue(At(*pgrassdata, i)->HandleA);
          }
        }
        if (bSavingData && pgrassdata->size > 0) {
          {
            char pfilename[260];
            TESWorldSpace *pworld = arCell.GetWorldSpace();
            FUN_1400431d0(pfilename, sizeof(pfilename), "Grass\\%sx%04dy%04d.gid", pworld->GetFormEditorID(),
                          icellx, icelly);
            BSResource::LooseFileLocation location("data\\");
            location.DeleteFileA(pfilename);
            BSOStream os(pfilename, 0);
            if (os.traits.bValid) {
              os.Put<unsigned>(GetSize(*pgrassdata));
              for (unsigned i = 0; i < pgrassdata->size; ++i) {
                const char *pname = At(*pgrassdata, i)->GrassModelKey.QString() + 7;
                unsigned uimodelfilenamelen = static_cast<unsigned>(strlen(pname)) + 1;
                BSMultiStreamInstanceTriShape *pshape =
                    static_cast<BSMultiStreamInstanceTriShape *>(At(*pgrassdata, i)->pTriShape.operator->());
                BSShaderProperty *pproperty = pshape->spShaderProperty;
                os.traits.Write(&uimodelfilenamelen, 4);
                os.traits.Write(pname, uimodelfilenamelen);
                float fwaveperiod = pproperty->fWavePeriod;
                os.traits.Write(&fwaveperiod, 4);
                os.Put<unsigned>(static_cast<unsigned>(At(*pgrassdata, i)->uiGrassTypeKey));
                os.Put<bool>((pproperty->ulFlags & 0x100000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x80000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x40000000000ui64) > 0);
                os.Put<unsigned>(GetSize(At(*pgrassdata, i)->HandleA));
                for (unsigned j = 0; j < At(*pgrassdata, i)->HandleA.size; ++j)
                  pshape->SaveGroup(At(At(*pgrassdata, i)->HandleA, j), &os, DAT_1436d8ad0, false);
              }
            }
          }
          {
            char pfilename[260];
            TESWorldSpace *pworld = arCell.GetWorldSpace();
            FUN_1400431d0(pfilename, sizeof(pfilename), "GrassConsole\\%sx%04dy%04d.gid",
                          pworld->GetFormEditorID(), icellx, icelly);
            BSResource::LooseFileLocation location("data\\");
            location.DeleteFileA(pfilename);
            BSOStream os(pfilename, 0);
            if (os.traits.bValid) {
              unsigned uiendiandata = pgrassdata->size;
              os.traits.Write(&uiendiandata, 4);
              for (unsigned i = 0; i < pgrassdata->size; ++i) {
                const char *pname = At(*pgrassdata, i)->GrassModelKey.QString() + 7;
                unsigned uimodelfilenamelen = static_cast<unsigned>(strlen(pname)) + 1;
                BSMultiStreamInstanceTriShape *pshape =
                    static_cast<BSMultiStreamInstanceTriShape *>(At(*pgrassdata, i)->pTriShape.operator->());
                BSShaderProperty *pproperty = pshape->spShaderProperty;
                uiendiandata = uimodelfilenamelen;
                os.traits.Write(&uiendiandata, 4);
                os.traits.Write(pname, uimodelfilenamelen);
                float fwaveperiod = pproperty->fWavePeriod;
                os.traits.Write(&fwaveperiod, 4);
                uiendiandata = static_cast<unsigned>(At(*pgrassdata, i)->uiGrassTypeKey);
                os.traits.Write(&uiendiandata, 4);
                os.Put<bool>((pproperty->ulFlags & 0x100000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x80000000000ui64) > 0);
                os.Put<bool>((pproperty->ulFlags & 0x40000000000ui64) > 0);
                uiendiandata = At(*pgrassdata, i)->HandleA.size;
                os.traits.Write(&uiendiandata, 4);
                for (unsigned j = 0; j < At(*pgrassdata, i)->HandleA.size; ++j)
                  pshape->SaveGroup(At(At(*pgrassdata, i)->HandleA, j), &os, DAT_1436d8ad0, true);
              }
            }
          }
        }
      }
      BSAutoLock<BSSpinLock> taskLock(arCell.GrassTaskLock);
      arCell.SetAddGrassTask(0);
    }
  }
}
}   // namespace f4m_14018ff20
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD16")
#pragma pop_macro("VPAD2")
#pragma pop_macro("VPAD32")
#pragma pop_macro("VPAD4")
#pragma pop_macro("VPAD64")
#pragma pop_macro("VPAD8")
