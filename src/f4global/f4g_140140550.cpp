#include <string.h>

struct MemoryManager {
  void *Allocate(unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
  void Deallocate(void *apMem, bool abAlignmentRequired);
};
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

inline void *operator new[](size_t aSize) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(apMem, false);
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESIdleForm;

class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex);
};

// src: PC_PDB_2019 0x140140550
void BGSIdleCollection::InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex) {
  MemoryContext context(0x62);
  if (apIdle) {
    if (!cIdleCount) {
      cIdleCount = 1;
      pIdleArray = new TESIdleForm *[1];
      pIdleArray[0] = apIdle;
    } else {
      ++cIdleCount;
      if (aiIndex > static_cast<unsigned>(cIdleCount - 1))
        aiIndex = cIdleCount - 1;
      TESIdleForm **newArray = new TESIdleForm *[cIdleCount];
      if (aiIndex)
        memcpy(newArray, pIdleArray, aiIndex * sizeof(TESIdleForm *));
      newArray[aiIndex] = apIdle;
      unsigned remaining = cIdleCount - aiIndex - 1;
      if (remaining)
        memcpy(&newArray[aiIndex + 1], &pIdleArray[aiIndex], remaining * sizeof(TESIdleForm *));
      delete[] pIdleArray;
      pIdleArray = newArray;
    }
  }
}
