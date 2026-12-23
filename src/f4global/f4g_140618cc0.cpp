#include "f4_common.h"
#include "MemoryManager.h"

void *__cdecl operator new[](size_t);

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion, formVersionFlags;
  unsigned currentChunk;
  unsigned uiChunkSize;
  unsigned unk2bc;
  unsigned uiFileOffset;
};
class TESForm;
class TESTopic;
extern void FUN_140153d70(TESForm *self, bool abInit) throw();
extern unsigned char FUN_1401312a0(TESFile *self) throw();
extern void FUN_140154520(TESForm *self, class TESFile *apFile) throw();
extern int FUN_1401316e0(TESFile *self) throw();
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void FUN_140154230(TESForm const *self, class TESFile *apFile) throw();
extern void FUN_140051400(void *self, class TESFile *apFile) throw();
extern void FUN_1401544d0(TESForm *self, class TESFile *apFile) throw();
extern bool FUN_140131730(TESFile *self) throw();
extern void FUN_140159870(void *apName, TESFile *apFile) throw();
extern unsigned short FUN_1406195b0(unsigned int auiID) throw();
extern TESFile *FUN_140153690(TESForm *self, int aiIndex) throw();
extern void FUN_1401549f0(unsigned int &auiFormID, TESFile *apFile) throw();
extern TESForm *FUN_140152c90(unsigned int auiFormID) throw();

class TESForm {
public:
  virtual ~TESForm() throw();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData() throw();
  virtual bool Load(TESFile *) throw();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *) throw();
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *) throw();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *) throw();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate() throw();
  char formData[0x18];
};

class TESQuest : public TESForm {};
class BGSDialogueBranch;
class BGSKeyword;
class TESTopicInfo;

struct DIALOGUE_DATA {
  unsigned char cFlags;
  unsigned char cType;
  unsigned short sSubtype;
};
struct TopicTypeInfo_140618cc0 {
  unsigned char cType;
  char pad[39];
};
extern TopicTypeInfo_140618cc0 DAT_143716438[];

class TESTopic : public TESForm {
public:
  virtual bool Load(TESFile *pFile) throw();
  void FUN_1406195e0(float afPriority) throw();
  __forceinline void SetJournalIndex(unsigned short asIndex) { uiJournalIndex = asIndex; }
  void *pFullNameVtbl;
  const char *pFullName;
  DIALOGUE_DATA m_Data;
  unsigned uiJournalIndex : 24;
  unsigned uiPriority : 8;
  BGSDialogueBranch *pOwnerBranch;
  TESQuest *pOwnerQuest;
  BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned uiNumTopicInfos;
  unsigned uiTopicInfoAllocSize;
  unsigned uiFirstFileOffset;
  const char *cFormEditorID;
};
extern TESTopic *DAT_1459db480;

extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  FUN_141b10830(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NoOpPreviousValueFunctor {};
struct QuestTopicTable {
  char header[32];
  void *entries;
  bool FUN_14061cd10(void *, unsigned, TESTopic *const &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void FUN_14061e670() throw();
  __forceinline void Insert(TESTopic *const &key, const unsigned &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!FUN_14061cd10(entries, hash, key, value, previous))
      FUN_14061e670();
  }
  __forceinline void SetAt(TESTopic *const &key, const unsigned &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern QuestTopicTable DAT_1437178c8;

// src: PC_PDB_2019 0x140618cc0
bool TESTopic::Load(TESFile *pFile) throw() {
  if (FUN_1401312a0(pFile) != 0x4e)
    return false;
  if (uiFirstFileOffset == 0)
    uiFirstFileOffset = pFile->uiFileOffset;
  FUN_140154520(this, pFile);
  union {
    unsigned uinumInfos;
    unsigned uiID;
    NoOpPreviousValueFunctor previous;
  } temp;
  int chunk;
  while ((chunk = FUN_1401316e0(pFile)) != 0) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(pFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      FUN_1401317f0(pFile, buffer, pFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      FUN_140154230(this, pFile);
      break;
    case 'CFIT':
      if (uiNumTopicInfos == 0) {
        temp.uinumInfos = 0;
        FUN_1401317f0(pFile, &temp.uinumInfos, 4);
        if (temp.uinumInfos) {
          pTopicInfosA = new TESTopicInfo *[temp.uinumInfos];
          for (unsigned i = 0; i < temp.uinumInfos; ++i)
            pTopicInfosA[i] = 0;
        }
        uiTopicInfoAllocSize = temp.uinumInfos;
        uiNumTopicInfos = temp.uinumInfos;
      }
      break;
    case 'ATAD':
      FUN_1401317f0(pFile, &m_Data, 4);
      break;
    case 'DNBO':
      LoadBoundObjectData(pFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        FUN_140051400(items, pFile);
      break;
    case 'LLUF':
      FUN_140159870(&pFullNameVtbl, pFile);
      break;
    case 'MANB': {
      unsigned iid;
      FUN_1401317f0(pFile, &iid, 4);
      pOwnerBranch = reinterpret_cast<BGSDialogueBranch *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'MANS': {
      temp.uiID = 0;
      FUN_1401317f0(pFile, &temp.uiID, 4);
      m_Data.sSubtype = FUN_1406195b0(temp.uiID);
      if (m_Data.sSubtype == 0x7d)
        m_Data.sSubtype = 0;
      m_Data.cType = DAT_143716438[m_Data.sSubtype].cType;
      break;
    }
    case 'MANQ': {
      unsigned uiid;
      FUN_1401317f0(pFile, &uiid, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<uintptr_t>(uiid));
      uiid = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pOwnerQuest));
      if (uiid) {
        FUN_1401549f0(uiid, FUN_140153690(this, -1));
        pOwnerQuest = dynamic_cast<TESQuest *>(FUN_140152c90(uiid));
        if (!pOwnerQuest)
          DAT_1437178c8.SetAt(this, uiid, temp.previous);
      }
      break;
    }
    case 'MANP': {
      float fpriority = 0.0f;
      FUN_1401317f0(pFile, &fpriority, 4);
      FUN_1406195e0(fpriority);
      break;
    }
    case 'MANK': {
      unsigned iid;
      FUN_1401317f0(pFile, &iid, 4);
      pSubtypeKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'NRTP':
      LoadPreviewTransform(pFile);
      break;
    case 'XDIX': {
      int ijournalIndex;
      FUN_1401317f0(pFile, &ijournalIndex, 4);
      SetJournalIndex(static_cast<unsigned short>(ijournalIndex));
      break;
    }
    case 'PCTS':
      FUN_1401544d0(this, pFile);
      break;
    }
    if (!FUN_140131730(pFile))
      break;
  }
  FUN_140153d70(this, false);
  DAT_1459db480 = this;
  return true;
}
