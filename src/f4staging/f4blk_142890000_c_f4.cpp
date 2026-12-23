// src/f4staging/f4blk_142890000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14289c2b0
namespace f4m_14289c2b0 {
extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_1438cbdc0[];
extern unsigned char DAT_1467330a0;
extern unsigned char DAT_1467330b0[];
extern void* DAT_1459d96a0;
extern void* DAT_145c08f08;
void FUN_141c9cbf0();
void FUN_1427acf10();
void FUN_1427d1f80();
void FUN_14281a8f0();
void FUN_1428273a0();
void FUN_14283ae00();
void* FUN_14285fa50(void*);
void FUN_14287d620();
void FUN_142884fd0();
void FUN_14289c640();
void FUN_1428c4b50();
void FUN_1428c5210();
void FUN_1428c5880();
void FUN_1428c5f40();
void FUN_1428c6560();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = val;
    }
    ~ScopedTracker() {
        DAT_146a8c9c0 = old;
    }
};

void FUN_14289c2b0()
{
    ScopedTracker tracker(0x18);
    if (DAT_1467330a0 == 0)
    {
        FUN_1427d1f80();
        FUN_14281a8f0();
        FUN_1428c4b50();
        FUN_1428c5210();
        FUN_1428c5880();
        FUN_1428c5f40();
        FUN_1428c6560();
        FUN_14287d620();
        if (DAT_1459d96a0 == 0)
        {
            DAT_1459d96a0 = FUN_14285fa50(DAT_1467330b0);
        }
        DAT_1467330a0 = 1;
        FUN_14283ae00();
        FUN_142884fd0();
        FUN_1428273a0();
        DAT_145c08f08 = DAT_1438cbdc0;
        FUN_141c9cbf0();
        FUN_1427acf10();
        FUN_14289c640();
    }
}
}   // namespace f4m_14289c2b0

// @f4 0x14289c640
namespace f4m_14289c640 {
class MemoryManager;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);  // MemoryManager::UpdateInitState
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

struct HeapArray {
  static void *operator new[](size_t aSize) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
  }
};

struct EnvmapSlot : HeapArray {
  void *pFirst;
  unsigned int a, b;
  EnvmapSlot() : pFirst(0), a(0), b(0) {}
};
struct EnvmapCounter : HeapArray {
  unsigned int uiValue;
  EnvmapCounter() : uiValue(0) {}
};
struct EnvmapValue : HeapArray {
  unsigned int uiValue;
};

extern unsigned int DAT_1438cad90;
extern EnvmapSlot *DAT_1467330d8;
extern EnvmapCounter *DAT_1467330e0;
extern EnvmapValue *DAT_1467330e8;

namespace BSDFCompositeShaderEnvmapAccumulator {
// src: PC_PDB_2019 0x14289c640
void Init() {
  unsigned int uiCount = DAT_1438cad90;
  DAT_1467330d8 = new EnvmapSlot[uiCount];
  DAT_1467330e0 = new EnvmapCounter[uiCount];
  DAT_1467330e8 = new EnvmapValue[uiCount];
  for (unsigned int i = 0; i < uiCount; ++i) {
    DAT_1467330e0[i].uiValue = 0;
    DAT_1467330e8[i].uiValue = 0;
  }
}
}  // namespace BSDFCompositeShaderEnvmapAccumulator
}   // namespace f4m_14289c640
