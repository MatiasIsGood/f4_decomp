#include <stddef.h>

class ScrapHeap;
class TESFile;
class BGSKeyword;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
class MemoryManager;
extern ScrapHeap *FUN_141b0e470(MemoryManager *self) throw();
extern void *FUN_141b13f70(ScrapHeap *self, unsigned __int64 aSize, unsigned __int64 aAlignment) throw();
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap() { return FUN_141b0e470(this); }
  void *AllocateScrap(unsigned __int64 aSize) { return FUN_141b13f70(GetThreadScrapHeap(), aSize, 8); }
};
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern bool FUN_140131730(TESFile *self) throw();
extern void FUN_141b14580(ScrapHeap *self, void *apMem) throw();

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile) throw();
  static TESForm *GetFormByNumericID(unsigned int aiSearchID) throw();
};

inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
enum MemoryManagerAllocation { kMemoryManager };
inline void *operator new[](size_t aSize, MemoryManagerAllocation) {
  return FUN_141b0efd0(GetMemoryManager(), aSize, 0, false);
}
struct MemoryContext {
  unsigned int uiPrevious;
  explicit MemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};
class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
  BGSKeyword **pKeywordsA;
  unsigned int uiNumKeywords;
  void Load(TESFile *apFile);
};

// src: PC_PDB_2019 0x1401410d0
void BGSKeywordForm::Load(TESFile *apFile) {
  MemoryContext context(98);
  if (apFile) {
    FUN_1401317f0(apFile, &uiNumKeywords, 4);
    if (uiNumKeywords)
      pKeywordsA = new (kMemoryManager) BGSKeyword *[uiNumKeywords];
    FUN_140131730(apFile);
    unsigned int uiValid = 0;
    unsigned int kwdBuffer[32];
    unsigned int *kwdA = kwdBuffer;
    if (uiNumKeywords > 32)
      kwdA = static_cast<unsigned int *>(GetMemoryManager()->AllocateScrap(sizeof(unsigned int) * uiNumKeywords));
    FUN_1401317f0(apFile, kwdA, uiNumKeywords * sizeof(unsigned int));
    for (unsigned int i = 0; i < uiNumKeywords; ++i) {
      unsigned int v = kwdA[i];
      TESForm::AddCompileIndex(v, apFile);
      TESForm *pform = TESForm::GetFormByNumericID(v);
      if (pform && pform->formType == 4)
        pKeywordsA[uiValid++] = reinterpret_cast<BGSKeyword *>(pform);
    }
    if (uiNumKeywords > 32)
      FUN_141b14580(GetMemoryManager()->GetThreadScrapHeap(), kwdA);
    uiNumKeywords = uiValid;
  }
}
