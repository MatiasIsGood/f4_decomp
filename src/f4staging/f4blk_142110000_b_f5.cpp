// src/f4staging/f4blk_142110000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14211b2f0
namespace f4m_14211b2f0 {
class NiColorA {
public:
  float r, g, b, a;
};
struct DrawText {
  virtual void Destroy();
  virtual void AddRef();
  virtual void Release();
  virtual void SetText(const char *, size_t);
};
struct DebugTextData {
  float fX, fY;
  int iJustify;
  void *spNode;
  char pText[16];
  float fDie;
  NiColorA Color;
  DrawText *pDrawText;
  DebugTextData();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryManager;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_14211bee0(DrawText &, float, float, int);
extern bool FUN_140044040(void *, const char *, size_t);
extern DrawText *FUN_14211c040(const char *, float, float, int);
static inline void *allocate(size_t size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                       0, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = next;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class IDebugText {
public:
  virtual ~IDebugText();
};
class DebugText : public IDebugText {
  struct sPrintData {
    DebugTextData *pTextData;
    int eType, iIndex, iLineNumber;
    float fDie;
    int iFont;
  };
  char xFloatingTextList[24];
  struct PrintArray : BSTArrayHeapAllocator, BSTArrayBase {
    sPrintData *operator[](unsigned i) const {
      return static_cast<sPrintData **>(data)[i];
    }
    void push_back(sPrintData *const &record) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(record));
      if (index != ~0u)
        new (&static_cast<sPrintData **>(data)[index]) sPrintData *(record);
    }
  } xPrintData;
  BSSpinLock PrintLock;
  int iFontHeight, iHeight[3], iXLocation[3];

public:
  static void SetColor(DebugTextData &, const NiColorA *);
  int Print(const char *, float, float, int, int, float, int, const NiColorA *);
};
// src: PC_PDB_2019 0x14211b2f0
int DebugText::Print(const char *apText, float afX, float afY, int aiJustify,
                     int aiLine_num, float afDie, int aiFont,
                     const NiColorA *apColor) {
  bool found = false;
  MemoryContext context(7);
  {
    BSAutoLock<BSSpinLock> guard(PrintLock);

    for (unsigned i = 0; !found && i < xPrintData.size; ++i) {
      if (xPrintData[i]->pTextData->fX == afX &&
          xPrintData[i]->pTextData->fY == afY &&
          xPrintData[i]->pTextData->iJustify == aiJustify) {
        xPrintData[i]->pTextData->pDrawText->SetText(apText, ~size_t(0));
        FUN_14211bee0(*xPrintData[i]->pTextData->pDrawText, afX, afY,
                      aiJustify);
        FUN_140044040(xPrintData[i]->pTextData->pText, apText, 0);
        xPrintData[i]->eType = 1;
        xPrintData[i]->iLineNumber = aiLine_num;
        xPrintData[i]->fDie = afDie;
        xPrintData[i]->iFont = aiFont;
        SetColor(*xPrintData[i]->pTextData, apColor);
        found = true;
      }
    }
    if (!found) {
      DebugTextData *data = new (allocate(sizeof(DebugTextData))) DebugTextData;
      FUN_140044040(data->pText, apText, 0);
      data->fX = afX;
      data->fY = afY;
      data->iJustify = aiJustify;
      data->pDrawText = FUN_14211c040(apText, afX, afY, aiJustify);
      SetColor(*data, apColor);
      sPrintData *record =
          static_cast<sPrintData *>(allocate(sizeof(sPrintData)));
      record->pTextData = data;
      record->eType = 1;
      record->iLineNumber = aiLine_num;
      record->fDie = afDie;
      record->iFont = aiFont;
      xPrintData.push_back(record);
    }
  }
  return 0;
}
}   // namespace f4m_14211b2f0
