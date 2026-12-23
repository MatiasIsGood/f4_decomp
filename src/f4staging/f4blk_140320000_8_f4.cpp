// src/f4staging/f4blk_140320000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140328160
namespace f4m_140328160 {
enum CHUNK_ID {
  CHUNK_ATTX = 0x58545441,
  CHUNK_CITC = 0x43544943,
  CHUNK_DAMC = 0x434d4144,
  CHUNK_DEST = 0x54534544,
  CHUNK_DSTD = 0x44545344,
  CHUNK_EDID = 0x44494445,
  CHUNK_FNAM = 0x4d414e46,
  CHUNK_FTYP = 0x50595446,
  CHUNK_FULL = 0x4c4c5546,
  CHUNK_KSIZ = 0x5a49534b,
  CHUNK_MODC = 0x43444f4d,
  CHUNK_MODD = 0x44444f4d,
  CHUNK_MODL = 0x4c444f4d,
  CHUNK_MODS = 0x53444f4d,
  CHUNK_MODT = 0x54444f4d,
  CHUNK_MOSD = 0x44534f4d,
  CHUNK_NTRM = 0x4d52544e,
  CHUNK_OBLT = 0x544c424f,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_OBND = 0x444e424f,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_PRPS = 0x53505250,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_RADR = 0x52444152,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_SNAM = 0x4d414e53,
  CHUNK_STCP = 0x50435453,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_VNAM = 0x4d414e56,
  CHUNK_WNAM = 0x4d414e57
};

extern void *AllocateDefaultAlignedBytes(unsigned __int64);
namespace TESObjectACTIDefs {
struct RadioReceiverData {
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
  void *pSound;
  unsigned uiSettings;
  float fFrequency;
  bool bEnabled;
  bool bFlag;
  RadioReceiverData()
      : pSound(0), uiSettings(0), fFrequency(1.0f), bEnabled(true), bFlag(false) {}
};
}

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

class TESFile;
class TESObjectACTI;
class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString();
  void LoadChunk(TESFile &);
};
class TESCondition {
public:
  void *pHead;
  TESCondition();
  void LoadCompact(TESFile *);
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
}
}

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  template <class T> bool GetChunkDataStructStream(T &);
  char pad0[0x2b8];
  unsigned uiChunkSize;
};

struct NoOpPreviousValueFunctor {};

inline unsigned HashKey(const unsigned &key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}

struct ConditionTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool FUN_14032aa30(void *, unsigned, const unsigned &, TESCondition *const &, NoOpPreviousValueFunctor &);
  void FUN_14032c980();
  __forceinline void SetAt(const unsigned &key, TESCondition *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!FUN_14032aa30(pEntries, hash, key, value, handler))
      FUN_14032c980();
  }
};
struct TextTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool FUN_14032aba0(void *, unsigned, const unsigned &, const BGSLocalizedString &, NoOpPreviousValueFunctor &);
  void FUN_14032ca90();
  __forceinline void SetAt(const unsigned &key, const BGSLocalizedString &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!FUN_14032aba0(pEntries, hash, key, value, handler))
      FUN_14032ca90();
  }
};
struct RadioTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool FUN_14032a8c0(void *, unsigned, const unsigned &, TESObjectACTIDefs::RadioReceiverData *const &, NoOpPreviousValueFunctor &);
  void FUN_14032c870();
  __forceinline void SetAt(const unsigned &key, TESObjectACTIDefs::RadioReceiverData *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!FUN_14032a8c0(pEntries, hash, key, value, handler))
      FUN_14032c870();
  }
};
extern ConditionTable DAT_1436e3e40;
extern TextTable DAT_1436e3db0;
extern RadioTable DAT_1436e3e10;

class BGSSoundDescriptorForm;
class TESWaterForm;
class TESModel {
public:
  virtual ~TESModel();
  char pad0[0x28];
  static void LoadModelChunk(TESModel *, TESFile *);
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pMaterialSwap;
  float fColorRemappingIndex;
  unsigned pad1;
};
class TESFullName {
public:
  virtual ~TESFullName();
  char pad0[8];
  static void LoadFullNameChunk(TESFullName *, TESFile *);
};
class BGSDestructibleObjectForm {
public:
  virtual ~BGSDestructibleObjectForm();
  char pad0[8];
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSOpenCloseForm {
public:
  virtual ~BGSOpenCloseForm();
};
class BGSKeywordForm {
public:
  virtual ~BGSKeywordForm();
  char pad0[0x18];
  void Load(TESFile *);
};
class BGSPropertySheet {
public:
  virtual ~BGSPropertySheet();
  char pad0[8];
  static void Load(BGSPropertySheet *, TESFile *);
};
class BGSForcedLocRefType {
public:
  virtual ~BGSForcedLocRefType();
  void *pForcedType;
};
class BGSNativeTerminalForm {
public:
  virtual ~BGSNativeTerminalForm();
  void *pTerminal;
};
class BGSNavmeshableObject {
public:
  virtual ~BGSNavmeshableObject();
};

class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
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
  virtual void LoadBoundObjectData(TESFile *);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *);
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
  virtual bool SetFormEditorID(const char *);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x0c];
  unsigned formID;
  char pad1[0x68 - 0x18];
  void LoadVMData(TESFile *) const;
  void LoadSoundTagComponent(TESFile *);
};
class TESBoundObject : public TESForm {};
class TESBoundAnimObject : public TESBoundObject {};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject {
public:
  BGSSoundDescriptorForm *pSoundLoop;
  BGSSoundDescriptorForm *pSoundActivate;
  TESWaterForm *pWaterForm;
  unsigned short uiFlags;
  TESCondition *GetConditions();
  void LoadActivatorData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140328160
void TESObjectACTI::LoadActivatorData(TESFile *apFile) {
  unsigned uiid;
  if (apFile) {
  switch (apFile->GetTESChunk()) {
  case CHUNK_CITC: {
    TESCondition *pcond = GetConditions();
    if (!pcond) {
      TESCondition *pnewCond = new TESCondition();
      pcond = pnewCond;
      uiid = formID;
      DAT_1436e3e40.SetAt(uiid, pnewCond);
    }
    pcond->LoadCompact(apFile);
    break;
  }
  case CHUNK_MODC: {
    float fval = 0.0f;
    apFile->GetChunkData(&fval, 4);
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case CHUNK_VMAD:
    LoadVMData(apFile);
    break;
  case CHUNK_OBND:
    LoadBoundObjectData(apFile);
    break;
  case CHUNK_EDID: {
    MemoryContext context(0x62);
    MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
    char *buffer = scrap.pPtr;
    apFile->GetChunkData(buffer, apFile->uiChunkSize);
    SetFormEditorID(buffer);
    break;
  }
  case CHUNK_FULL:
    TESFullName::LoadFullNameChunk(this, apFile);
    break;
  case CHUNK_MOSD:
  case CHUNK_MODD:
  case CHUNK_MODL:
  case CHUNK_MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case CHUNK_OBTE:
  case CHUNK_OBML:
  case CHUNK_OBLT: {
    BGSMod::Template::Items *pItems = GetObjectTemplate();
    if (pItems)
      pItems->Load(apFile);
    break;
  }
  case CHUNK_ATTX:
  case CHUNK_RNAM: {
    BGSLocalizedString text;
    text.LoadChunk(*apFile);
    uiid = formID;
    DAT_1436e3db0.SetAt(uiid, text);
    break;
  }
  case CHUNK_FNAM:
    apFile->GetChunkData(&uiFlags, 2);
    break;
  case CHUNK_SNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundLoop = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_VNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundActivate = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_WNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pWaterForm = (TESWaterForm *)uitempint;
    break;
  }
  case CHUNK_NTRM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pTerminal = (void *)uitempint;
    break;
  }
  case CHUNK_FTYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pForcedType = (void *)uitempint;
    break;
  }
  case CHUNK_MODS: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    static_cast<BGSModelMaterialSwap *>(this)->pMaterialSwap = (void *)uitempint;
    break;
  }
  case CHUNK_PTRN:
    LoadPreviewTransform(apFile);
    break;
  case CHUNK_STCP:
    LoadSoundTagComponent(apFile);
    break;
  case CHUNK_PRPS:
    BGSPropertySheet::Load(this, apFile);
    break;
  case CHUNK_DAMC:
  case CHUNK_DSTD:
  case CHUNK_DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case CHUNK_KSIZ:
    BGSKeywordForm::Load(apFile);
    break;
  case CHUNK_RADR: {
    TESObjectACTIDefs::RadioReceiverData *pnewData = new TESObjectACTIDefs::RadioReceiverData();
    apFile->GetChunkDataStructStream(*pnewData);
    uiid = formID;
    DAT_1436e3e10.SetAt(uiid, pnewData);
    break;
  }
  }
  }
}
}   // namespace f4m_140328160
