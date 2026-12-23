#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"

enum LandChunk {
  CHUNK_ATXT = 0x54585441,
  CHUNK_BTXT = 0x54585442,
  CHUNK_DATA = 0x41544144,
  CHUNK_MPCD = 0x4443504d,
  CHUNK_VCLR = 0x524c4356,
  CHUNK_VHGT = 0x54474856,
  CHUNK_VNML = 0x4c4d4e56,
  CHUNK_VTXT = 0x54585456
};
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_LAND = 5 };

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f8;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESFile {
public:
  char fileState[0x2b8];
  unsigned uiChunkSize;
};
extern ENUM_FORM_ID FUN_1401312a0(TESFile *self);
extern bool FUN_1401320c0(const TESFile *self);
extern CHUNK_ID FUN_1401316e0(TESFile *self);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
extern bool FUN_140131730(TESFile *self);
extern bool FUN_1403be920();
extern void *FUN_1400030d0(unsigned __int64 aSize);

extern void FUN_140154520(TESForm *self, TESFile *apFile);
extern void FUN_1401549f0(unsigned int &aiID, TESFile *apFile);
extern TESForm *FUN_140152c90(unsigned int aiSearchID);
extern void FUN_140153d70(TESForm *self, bool abInit);

class QueuedFile {
public:
  void IncRefCount();
  void DecRefCount();
  QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abFlag);
  static void *operator new(size_t size) { return FUN_1400030d0(size); }
  char data[0x60];
};
extern NiPointer<QueuedFile>& FUN_1400d4500(NiPointer<QueuedFile> *self,
                                            QueuedFile *apObject);

class TESLandTexture : public TESForm {
public:
  bool IsQueueable() const { return (iFormFlags >> 3) & 1; }
};
extern void FUN_1403ab460(TESLandTexture *self, IO_TASK_PRIORITY aePriority,
                          QueuedFile *apParent);
extern TESLandTexture *DAT_1459d6b78;

class hknpShape;
template <class T> class hkRefPtr;
typedef BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> HfCollisionArray;
extern void FUN_14005cb90(TESFile &arFile, HfCollisionArray &arLoadHfDataA);

struct LandColor {
  unsigned char r, g, b;
};
struct LandNormal {
  unsigned char x, y, z;
};
struct HeightExtents {
  float fMin, fMax;
};
class TESObjectCELL;
class TESChildCell {
public:
  void *cellVTable;
};

struct OBJ_LAND {
  unsigned iFlags;
  bool TestFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
struct VHGT_DATA {
  float fOffset;
  signed char cData[33 * 33];
  char unused[3];
};
union TEX_DATA {
  struct {
    unsigned uiFormID;
    unsigned char cQuadrant;
    unsigned char cPad;
    unsigned short sLayer;
  } fields;
  uint64_t packed;
};
struct VTXT_DATA {
  unsigned short sVertex;
  unsigned short sPad;
  float fPercent;
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
  struct LoadedLandData;
  OBJ_LAND Data;
  TESObjectCELL *pParentCell;
  NiPointer<QueuedFile> spQueuedTextures;
  LoadedLandData *pLoadedData;

  bool Load(TESFile *pFile) override;
  bool FUN_1403a61f0();
  void FUN_14039dd40(unsigned char acBlock, unsigned short asVertIndex,
                     unsigned short asTexIndex, float afPercent);
  void FUN_14039ddc0();
  __forceinline void QueueTexture(TESLandTexture *apTexture) {
    if (!spQueuedTextures)
      FUN_1400d4500(&spQueuedTextures,
                    new QueuedFile(IO_TASK_PRIORITY_LAND, 0, true));
    FUN_1403ab460(apTexture, IO_TASK_PRIORITY_LAND, spQueuedTextures);
  }
};

struct TESObjectLAND::LoadedLandData {
  char blockOrigins[0x20];
  float fHeights[4 * 289];
  char vertexData[0x4860 - 0x1230];
  LandColor Colors[4][289];
  LandNormal Normals[4][289];
  HfCollisionArray HfCollision;
  char collisionData[0x40 - sizeof(HfCollisionArray)];
  HeightExtents Extents;
  TESLandTexture *pDefaultTextures[4];
  TESLandTexture *pLayerTextures[4][12];
  char textureData[8];
  float fBaseHeight;
};

struct HeightRowLoader {
  TESObjectLAND *pLand;
  unsigned &uiBlock;
  float &fLastHeight;
  signed char *&pData;
  float &fBlockHeight;
  void FUN_1403a9250(unsigned int auiCount);
};

// The row loader the game keeps out of line (a lambda in the original).
// @f4-second-body 0x1403a9250
void HeightRowLoader::FUN_1403a9250(unsigned int auiCount) {
  float *pheight = &pLand->pLoadedData->fHeights[uiBlock];
  for (unsigned int i = 0; i < auiCount; ++i) {
    fLastHeight += (float)*pData;
    ++pData;
    modff(fLastHeight, &fBlockHeight);
    fBlockHeight *= 8.0f;
    if (fBlockHeight < pLand->pLoadedData->Extents.fMin)
      pLand->pLoadedData->Extents.fMin = fBlockHeight;
    else if (fBlockHeight > pLand->pLoadedData->Extents.fMax)
      pLand->pLoadedData->Extents.fMax = fBlockHeight;
    *pheight++ = fBlockHeight;
  }
}

// src: PC_PDB_2019 0x14039c5b0
bool TESObjectLAND::Load(TESFile *pFile) {
  MemoryContext context(0x69);
  const unsigned char landFormID = 0x4b;
  if (static_cast<unsigned char>(FUN_1401312a0(pFile)) != landFormID)
    return false;
  FUN_140154520(this, pFile);
  int ilayer = -1;
  int iquad = -1;
  bool bcreate = false;
  if (FUN_1401320c0(pFile) || FUN_1403be920()) {
    if (!Data.TestFlag(10))
      bcreate = true;
  }
  if (DAT_146a8c6f8)
    bcreate = true;
  if (bcreate)
    FUN_1403a61f0();
  bool badjust = false;
  int q, v;
  do {
    switch (static_cast<int>(FUN_1401316e0(pFile))) {
    case CHUNK_DATA: {
      bool bold = Data.TestFlag(10);
      FUN_1401317f0(pFile, &Data, sizeof(Data));
      Data.iFlags &= ~8u;
      if (bold)
        Data.iFlags |= 0x400;
      else
        Data.iFlags &= ~0x400u;
      break;
    }
    case CHUNK_VNML:
      if (bcreate && (Data.iFlags & 1)) {
        LandNormal norms[33 * 33];
        FUN_1401317f0(pFile, norms, sizeof(norms));
        for (q = 0; q < 4; ++q) {
          int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (v = 0; v < 289; ++v)
            pLoadedData->Normals[q][v] = norms[v / 17 * 33 + v % 17 + ioffset];
        }
      }
      break;
    case CHUNK_VHGT:
      if (bcreate && (Data.iFlags & 1)) {
        VHGT_DATA hgts;
        if (FUN_1401317f0(pFile, &hgts, sizeof(hgts))) {
          HeightExtents extents = {FLT_MAX, -FLT_MAX};
          pLoadedData->Extents = extents;
          signed char *pdata = hgts.cData;
          float flastHeight = hgts.fOffset;
          unsigned uisecond = 0;
          for (unsigned uirow = 0; uirow < 33; ++uirow) {
            unsigned uicol = uirow % 17;
            unsigned uiblock = uirow / 17 * 578;
            if (uicol == 0 && uirow / 17 != 0) {
              float *prow = &pLoadedData->fHeights[uiblock];
              // Adjacent quadrants share a row of vertices.
              const float *previous = prow - 306;
              memcpy_s(prow, 17 * sizeof(float), previous, 17 * sizeof(float));
              memcpy_s(prow + 289, 17 * sizeof(float), previous + 289,
                       17 * sizeof(float));
              uisecond = 1;
            }
            uiblock += (uicol + uisecond) * 17;
            float fblockHeight;
            HeightRowLoader docols = {this, uiblock, flastHeight, pdata,
                                      fblockHeight};
            float frowHeight = (float)*pdata + flastHeight;
            docols.FUN_1403a9250(17);
            uiblock += 289;
            pLoadedData->fHeights[uiblock] = fblockHeight;
            ++uiblock;
            docols.FUN_1403a9250(16);
            flastHeight = frowHeight;
          }
          pLoadedData->fBaseHeight =
              (pLoadedData->Extents.fMax + pLoadedData->Extents.fMin) * 0.5f;
          for (int i = 0; i < 4 * 289; ++i)
            pLoadedData->fHeights[i] -= pLoadedData->fBaseHeight;
        }
      }
      break;
    case CHUNK_VCLR:
      if (bcreate && (Data.iFlags & 2)) {
        LandColor clrarray[33 * 33];
        FUN_1401317f0(pFile, clrarray, sizeof(clrarray));
        for (q = 0; q < 4; ++q) {
          int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (v = 0; v < 289; ++v) {
            int isrc = ioffset + v / 17 * 33 + v % 17;
            pLoadedData->Colors[q][v].r = clrarray[isrc].r;
            pLoadedData->Colors[q][v].g = clrarray[isrc].g;
            pLoadedData->Colors[q][v].b = clrarray[isrc].b;
          }
        }
      }
      break;
    case CHUNK_BTXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        FUN_1401317f0(pFile, &texdata, sizeof(texdata));
        FUN_1401549f0(texdata.fields.uiFormID, pFile);
        pLoadedData->pDefaultTextures[texdata.fields.cQuadrant] =
            dynamic_cast<TESLandTexture *>(FUN_140152c90(texdata.fields.uiFormID));
        TESLandTexture *ptexture =
            pLoadedData->pDefaultTextures[texdata.fields.cQuadrant];
        if (!ptexture)
          badjust = true;
        else if (ptexture->IsQueueable())
          QueueTexture(ptexture);
      }
      break;
    case CHUNK_ATXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        FUN_1401317f0(pFile, &texdata, sizeof(texdata));
        if (texdata.fields.sLayer > 11) {
          badjust = true;
          texdata.fields.sLayer = 11;
        }
        TESLandTexture *ptexture;
        if (texdata.fields.uiFormID) {
          FUN_1401549f0(texdata.fields.uiFormID, pFile);
          ptexture =
              dynamic_cast<TESLandTexture *>(FUN_140152c90(texdata.fields.uiFormID));
          if (!ptexture)
            badjust = true;
        } else {
          ptexture = DAT_1459d6b78;
        }
        pLoadedData->pLayerTextures[texdata.fields.cQuadrant][texdata.fields.sLayer] =
            ptexture;
        if (ptexture && ptexture->IsQueueable())
          QueueTexture(ptexture);
        iquad = texdata.fields.cQuadrant;
        ilayer = texdata.fields.sLayer;
      }
      break;
    case CHUNK_VTXT:
      if (bcreate) {
        if (iquad >= 0 && ilayer >= 0) {
          unsigned uisize = pFile->uiChunkSize;
          if (!(uisize & 7)) {
            MemoryManager::AutoScrapBuffer buffer(uisize, 8);
            VTXT_DATA *ptex = reinterpret_cast<VTXT_DATA *>(buffer.pPtr);
            FUN_1401317f0(pFile, ptex, uisize);
            unsigned uicount = uisize >> 3;
            for (unsigned i = 0; i < uicount; ++i) {
              if (ptex[i].fPercent > 1.0f)
                ptex[i].fPercent *= 0.01f;
              FUN_14039dd40((unsigned char)iquad, ptex[i].sVertex,
                            (unsigned short)ilayer, ptex[i].fPercent);
            }
          } else {
            badjust = true;
          }
        }
        iquad = -1;
        ilayer = -1;
      }
      break;
    case CHUNK_MPCD: {
      MemoryContext collision(0x32);
      if (bcreate && pLoadedData)
        FUN_14005cb90(*pFile, pLoadedData->HfCollision);
      break;
    }
    }
  } while (FUN_140131730(pFile));
  if (badjust)
    FUN_14039ddc0();
  if (bcreate)
    Data.iFlags |= 8;
  else
    Data.iFlags &= ~8u;
  FUN_140153d70(this, true);
  return true;
}
