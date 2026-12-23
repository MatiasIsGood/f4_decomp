#include "BSSimpleList.h"
class MemoryManager;
void *operator new[](unsigned __int64 aSize);
class NiPoint2 {
public:
  float x;
  float y;
};
class TESRegionPoint {
public:
  float x;
  float y;
};
class TESFile {
public:
  char pad0[0x2b8];
  unsigned int uiActualChunkSize;
  int GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
};
extern int FUN_1401316e0(TESFile *self);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
extern TESRegionPoint *FUN_1402967b0(void *self, const NiPoint2 *aPoint);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline int TESFile::GetTESChunk() { return FUN_1401316e0(this); }
inline bool TESFile::GetChunkData(void *apData, unsigned int auiMaxSize) { return FUN_1401317f0(this, apData, auiMaxSize); }

typedef BSSimpleList<TESRegionPoint *> PointNode;

class TESRegionPointList : public BSSimpleList<TESRegionPoint *> {
public:
  void *pLastScaleResult;
  bool bOwnsPointMemory;
  NiPoint2 Minimums;
  NiPoint2 Maximums;
  unsigned int iDistanceInsideAtMax;
  unsigned int iCount;
  bool LoadPoints(TESFile *apFile);
};

// src: PC_PDB_2019 0x1402970b0
bool TESRegionPointList::LoadPoints(TESFile *apFile) {
  if (!apFile || apFile->GetTESChunk() != 'DLPR')
    return false;
  unsigned int uiSize = apFile->uiActualChunkSize;
  unsigned int uiPoints = uiSize >> 3;
  if ((uiSize & 7) || !uiSize || !uiPoints)
    return false;
  NiPoint2 *pPoints = new NiPoint2[uiPoints];
  apFile->GetChunkData(pPoints, uiSize);
  iCount = 0;
  for (unsigned int i = 0; i < uiPoints; ++i) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
    void *mem = FUN_141b0efd0(&DAT_1438cc980, 8, 0, false);
    TESRegionPoint *pPoint;
    if (mem)
      pPoint = FUN_1402967b0(mem, &pPoints[i]);
    else
      pPoint = 0;
    if (!(pPoint->x >= Minimums.x)) Minimums.x = pPoint->x;
    if (!(pPoint->y >= Minimums.y)) Minimums.y = pPoint->y;
    if (pPoint->x > Maximums.x) Maximums.x = pPoint->x;
    if (pPoint->y > Maximums.y) Maximums.y = pPoint->y;
    if (m_item) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
      PointNode *node = (PointNode *)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
      PointNode *n;
      if (node) {
        TESRegionPoint *item = m_item;
        node->m_pkNext = 0;
        node->m_item = item;
        n = node;
      } else
        n = 0;
      n->m_pkNext = m_pkNext;
      m_pkNext = n;
    }
    ++iCount;
    m_item = pPoint;
  }
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, pPoints, false);
  return true;
}
