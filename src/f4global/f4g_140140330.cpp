#include "f4_common.h"
void *operator new[](size_t);
void operator delete[](void *);

enum IdleChunk {
  IDLA = 'ALDI',
  IDLB = 'BLDI',
  IDLC = 'CLDI',
  IDLF = 'FLDI',
  IDLN = 'NLDI',
  IDLT = 'TLDI'
};
class TESIdleForm;
class TESFile {
public:
  char fileState[0x2b8];
  unsigned iChunkSize;
};
extern int FUN_1401316e0(TESFile *self);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned auiMaxSize);
extern void FUN_140140ab0(TESFile *apFile, unsigned char count,
                          TESIdleForm **&array);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void Load(TESFile *apFile);
  static bool IsIdleChunk(int chunk) {
    switch (chunk) {
    case IDLA:
    case IDLB:
    case IDLC:
    case IDLF:
    case IDLN:
    case IDLT:
      return true;
    default:
      return false;
    }
  }
};

// src: PC_PDB_2019 0x140140330
void BGSIdleCollection::Load(TESFile *apFile) {
  int chunk = FUN_1401316e0(apFile);
  if (IsIdleChunk(chunk)) {
    switch (chunk) {
    case IDLF:
      FUN_1401317f0(apFile, &cIdleFlags, sizeof(cIdleFlags));
      break;
    case IDLC: {
      MemoryContext context(0x62);
      if (apFile->iChunkSize == 1) {
        FUN_1401317f0(apFile, &cIdleCount, sizeof(cIdleCount));
      } else {
        unsigned icount = 0;
        FUN_1401317f0(apFile, &icount, sizeof(icount));
        cIdleCount = static_cast<unsigned char>(icount);
      }
      if (cIdleCount) {
        if (pIdleArray)
          delete[] pIdleArray;
        pIdleArray = new TESIdleForm *[cIdleCount];
        memset(pIdleArray, 0, cIdleCount * sizeof(*pIdleArray));
      }
      break;
    }
    case IDLA:
      FUN_140140ab0(apFile, cIdleCount, pIdleArray);
      break;
    case IDLT:
      FUN_1401317f0(apFile, &fTimerCheckForIdle, sizeof(fTimerCheckForIdle));
      break;
    }
  }
}
