// src/f4staging/f4blk_140710000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140719180
#pragma push_macro("HEAP_DELETE")
#pragma push_macro("HEAP_NEW")
namespace f4m_140719180 {
enum CHUNK_ID {
  CHUNK_PLD2 = 0x32444c50,
  CHUNK_PTD2 = 0x32445450,
  CHUNK_PKE2 = 0x32454b50,
  CHUNK_PKW3 = 0x33574b50,
  CHUNK_PT2A = 0x41325450,
  CHUNK_POBA = 0x41424f50,
  CHUNK_POCA = 0x41434f50,
  CHUNK_CTDA = 0x41445443,
  CHUNK_PTDA = 0x41445450,
  CHUNK_POEA = 0x41454f50,
  CHUNK_IDLA = 0x414c4449,
  CHUNK_IDLB = 0x424c4449,
  CHUNK_IDLC = 0x434c4449,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_PKDD = 0x44444b50,
  CHUNK_PKFD = 0x44464b50,
  CHUNK_EDID = 0x44494445,
  CHUNK_OBND = 0x444e424f,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_IDLF = 0x464c4449,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_CNAM = 0x4d414e43,
  CHUNK_QNAM = 0x4d414e51,
  CHUNK_IDLN = 0x4e4c4449,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_STCP = 0x50435453,
  CHUNK_PKDT = 0x54444b50,
  CHUNK_PLDT = 0x54444c50,
  CHUNK_PSDT = 0x54445350,
  CHUNK_PTDT = 0x54445450,
  CHUNK_OBLT = 0x544c424f,
  CHUNK_IDLT = 0x544c4449,
  CHUNK_PKPT = 0x54504b50,
  CHUNK_PKCU = 0x55434b50,
};
enum ENUM_FORM_ID : unsigned char { kPackage = 0x52 };
enum PTYPE : int {};

extern __declspec(thread) unsigned DAT_146a8c9c0; // thread memory context
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// The engine's two allocation forms, as the listing shows them: classes with the heap macro allocate inline through
// the memory manager, the others go through the global operator new (0x1400030d0).
#define HEAP_NEW void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
#define HEAP_DELETE void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

class TESFile {
public:
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
  char pad0[0x2b0];
  unsigned short usFormVersion;
  char pad2b2[6];
  unsigned uiChunkSize;
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
} // namespace Template
} // namespace BGSMod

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
  virtual bool Load(TESFile *apFile);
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
  virtual void LoadBoundObjectData(TESFile *apFile);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *apFile);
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
  virtual bool SetFormEditorID(const char *apEditorID);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x18];
  void LoadForm(TESFile *apFile);
  void LoadVMData(TESFile *apFile) const;
  void LoadSoundTagComponent(TESFile *apFile);
};
class TESCondition {
public:
  void *pHead;
  void Load(TESFile *apFile);
};
class BGSIdleCollection {
public:
  HEAP_NEW
  BGSIdleCollection();
  void Load(TESFile *apFile);
  char state[0x20];
};
class PackageEventAction {
public:
  void Load(TESFile *apFile);
  char state[0x18];
};

// The chunk-file records are byte-packed: they are read straight from the plugin file.
#pragma pack(push, 1)
struct PACK_LOC_FILE {
  int eLocType;
  unsigned int uiLocData;
  int iRad;
  unsigned int uiCollectionIndex;
};
struct PACK_TARG_FILE {
  int eTargType;
  unsigned int uiTargData;
  int iValue;
  float fRadius;
};
struct PACK_TARG_FILE_ALT {
  int eTargType;
  unsigned int uiTargData;
  int iValue;
};
struct PACK_USE_WEAPON_DATA_PKW3 {
  int data[6];
};
struct PACK_DIALOGUE_DATA {
  int data[6];
};
#pragma pack(pop)
struct PACK_SCHED_DATA {
  char cMonth;
  char rest[11];
};
struct PACK_ESCORT_DATA {
  int data;
};
struct PACK_FOLLOW_DATA {
  int data;
};
struct PACK_PATROL_DATA {
  short data;
};
struct PACK_CUSTOM_DATA {
  int data[3];
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType;
  unsigned char cInterruptOverrideType;
  unsigned char cPreferredSpeed;
  unsigned short iInterruptFlags;
  unsigned short iPad;
};
struct PACKAGE_DATA_OLD {
  unsigned iPackFlags;
  char cPackType;
  unsigned char cInterruptOverrideType;
  unsigned short iInterruptFlags;
  unsigned short iPad;
};

class PackageLocation {
public:
  PackageLocation(PACK_LOC_FILE *apData);
  virtual ~PackageLocation();
  char state[0x18];
};
class PackageTarget {
public:
  HEAP_DELETE
  PackageTarget(PACK_TARG_FILE *apData);
  PackageTarget(PACK_TARG_FILE_ALT *apData);
  ~PackageTarget();
  char state[0x18];
};
class PackageSchedule {
public:
  PackageSchedule(PACK_SCHED_DATA *apData);
  ~PackageSchedule();
  void Copy(PackageSchedule *apCopy);
  char state[0xc];
};
class TESPackageData {
public:
  virtual ~TESPackageData();
};
class TESAmbushPackageData : public TESPackageData { // the stand-in for the type-15/16/28 data: target and two locations
public:
  PackageTarget *pTarget;
  PackageLocation *pLocation;
  PackageLocation *pSecondLocation;
};
class TESUseWeaponPackageData : public TESPackageData {
public:
  TESUseWeaponPackageData(PACK_USE_WEAPON_DATA_PKW3 aData);
  char state[0x30];
};
class TESEscortPackageData : public TESPackageData {
public:
  TESEscortPackageData(PACK_ESCORT_DATA &arData);
  char state[0x10];
};
class TESFollowPackageData : public TESPackageData {
public:
  TESFollowPackageData(PACK_FOLLOW_DATA aData);
  char state[0x10];
};
class TESDialoguePackageData : public TESPackageData {
public:
  HEAP_NEW
  TESDialoguePackageData(PACK_DIALOGUE_DATA aData);
  char state[0x28];
};
class TESPatrolPackageData : public TESPackageData {
public:
  HEAP_NEW
  TESPatrolPackageData(PACK_PATROL_DATA aData);
  char state[0x8];
};
class TESCustomPackageData : public TESPackageData {
public:
  TESCustomPackageData(TESFile *apFile, PACK_CUSTOM_DATA aData);
  char state[0x38];
};
class TESCombatStyle;
class TESQuest;

class TESPackage : public TESForm {
public:
  PACKAGE_DATA PackData;
  TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  PackageTarget *pPackTarg;
  BGSIdleCollection *pIdleCollection;
  PackageSchedule packSched;
  TESCondition packConditions;
  TESCombatStyle *pCombatStyle;
  TESQuest *pOwnerQuest;
  PackageEventAction OnBegin;
  PackageEventAction OnEnd;
  PackageEventAction OnChange;
  int ePROCEDURE_TYPE;
  unsigned int uiRefCount;

  virtual bool Load(TESFile *apFile);
  void SetPackType(PTYPE aeType);
  void SetPackageLocation(const PackageLocation *apPackLoc);
  void SetPackageSecondLocation(PackageLocation *apPackLoc);
  void SetPackageTarget(PackageTarget *apPackTarg);
};

// src: PC_PDB_2019 0x140719180
bool TESPackage::Load(TESFile *apFile) {
  if (apFile->GetTESForm() != kPackage)
    return false;
  LoadForm(apFile);
  for (;;) {
    switch (static_cast<int>(apFile->GetTESChunk())) {
    case CHUNK_EDID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer buffer(apFile->uiChunkSize, 8);
      char *pBuffer = static_cast<char *>(buffer.pPtr);
      apFile->GetChunkData(pBuffer, apFile->uiChunkSize);
      SetFormEditorID(pBuffer);
      break;
    }
    case CHUNK_OBND:
      LoadBoundObjectData(apFile);
      break;
    case CHUNK_PTRN:
      LoadPreviewTransform(apFile);
      break;
    case CHUNK_STCP:
      LoadSoundTagComponent(apFile);
      break;
    case CHUNK_OBTE:
    case CHUNK_OBML:
    case CHUNK_OBLT: {
      BGSMod::Template::Items *pItems = GetObjectTemplate();
      if (pItems)
        pItems->Load(apFile);
      break;
    }
    case CHUNK_VMAD:
      LoadVMData(apFile);
      break;
    case CHUNK_PKDT:
      if (apFile->usFormVersion < 0x15) {
        PACKAGE_DATA_OLD oldData = {};
        apFile->GetChunkData(&oldData, sizeof(oldData));
        PackData.cInterruptOverrideType = oldData.cInterruptOverrideType;
        PackData.cPackType = oldData.cPackType;
        PackData.cPreferredSpeed = 2;
        PackData.iInterruptFlags = oldData.iInterruptFlags;
        PackData.iPad = oldData.iPad;
        PackData.iPackFlags = oldData.iPackFlags;
      } else {
        memset(&PackData, 0, sizeof(PackData));
        apFile->GetChunkData(&PackData, sizeof(PackData));
      }
      SetPackType(static_cast<PTYPE>(PackData.cPackType));
      break;
    case CHUNK_PLDT: {
      PACK_LOC_FILE PLData;
      memset(&PLData, 0, sizeof(PLData));
      apFile->GetChunkData(&PLData, sizeof(PLData));
      PackageLocation packLocation(&PLData);
      SetPackageLocation(&packLocation);
      break;
    }
    case CHUNK_PLD2: {
      PACK_LOC_FILE PLData;
      memset(&PLData, 0, sizeof(PLData));
      apFile->GetChunkData(&PLData, sizeof(PLData));
      switch (PackData.cPackType) {
      case 16: {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        pData->pLocation = new PackageLocation(&PLData);
        break;
      }
      case 15:
      case 28: {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        pData->pSecondLocation = new PackageLocation(&PLData);
        break;
      }
      default: {
        PackageLocation loc(&PLData);
        SetPackageSecondLocation(&loc);
        break;
      }
      }
      break;
    }
    case CHUNK_PKW3: {
      PACK_USE_WEAPON_DATA_PKW3 useWeaponData;
      memset(&useWeaponData, 0, sizeof(useWeaponData));
      apFile->GetChunkData(&useWeaponData, sizeof(useWeaponData));
      delete pPackData;
      pPackData = new TESUseWeaponPackageData(useWeaponData);
      break;
    }
    case CHUNK_PKE2: {
      PACK_ESCORT_DATA PEData = {};
      apFile->GetChunkData(&PEData, sizeof(PEData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESEscortPackageData(PEData);
      break;
    }
    case CHUNK_PKFD: {
      PACK_FOLLOW_DATA PEData = {};
      apFile->GetChunkData(&PEData, sizeof(PEData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESFollowPackageData(PEData);
      break;
    }
    case CHUNK_PKPT: {
      PACK_PATROL_DATA patrolData = {};
      apFile->GetChunkData(&patrolData, sizeof(patrolData));
      delete pPackData;
      pPackData = new TESPatrolPackageData(patrolData);
      break;
    }
    case CHUNK_PKCU: {
      PACK_CUSTOM_DATA PCData = {};
      apFile->GetChunkData(&PCData, sizeof(PCData));
      apFile->NextChunk();
      delete pPackData;
      pPackData = 0;
      pPackData = new TESCustomPackageData(apFile, PCData);
      continue;
    }
    case CHUNK_PKDD: {
      PACK_DIALOGUE_DATA PCData;
      memset(&PCData, 0, sizeof(PCData));
      apFile->GetChunkData(&PCData, sizeof(PCData));
      delete pPackData;
      pPackData = 0;
      pPackData = new TESDialoguePackageData(PCData);
      break;
    }
    case CHUNK_PTDA: {
      PACK_TARG_FILE_ALT PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      PackageTarget packTarget(&PTData);
      SetPackageTarget(&packTarget);
      break;
    }
    case CHUNK_PTDT: {
      PACK_TARG_FILE PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      PackageTarget packTarget(&PTData);
      SetPackageTarget(&packTarget);
      break;
    }
    case CHUNK_PTD2: {
      PACK_TARG_FILE PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      if (PackData.cPackType == 16) {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        delete pData->pTarget;
        pData->pTarget = new PackageTarget(&PTData);
      }
      break;
    }
    case CHUNK_PT2A: {
      PACK_TARG_FILE_ALT PTData;
      memset(&PTData, 0, sizeof(PTData));
      apFile->GetChunkData(&PTData, sizeof(PTData));
      if (PackData.cPackType == 16) {
        TESAmbushPackageData *pData = static_cast<TESAmbushPackageData *>(pPackData);
        delete pData->pTarget;
        pData->pTarget = new PackageTarget(&PTData);
      }
      break;
    }
    case CHUNK_PSDT: {
      PACK_SCHED_DATA PSData = {};
      apFile->GetChunkData(&PSData, sizeof(PSData));
      if (apFile->usFormVersion < 0x7a)
        ++PSData.cMonth;
      PackageSchedule packSchedule(&PSData);
      packSched.Copy(&packSchedule);
      break;
    }
    case CHUNK_CTDA:
      packConditions.Load(apFile);
      break;
    case CHUNK_IDLF:
    case CHUNK_IDLA:
    case CHUNK_IDLB:
    case CHUNK_IDLC:
    case CHUNK_IDLT:
    case CHUNK_IDLN:
      if (!pIdleCollection)
        pIdleCollection = new BGSIdleCollection();
      pIdleCollection->Load(apFile);
      break;
    case CHUNK_CNAM: {
      unsigned int uitempInt = 0;
      apFile->GetChunkData(&uitempInt, 4);
      pCombatStyle = reinterpret_cast<TESCombatStyle *>(static_cast<unsigned __int64>(uitempInt));
      break;
    }
    case CHUNK_QNAM: {
      unsigned int uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<unsigned __int64>(uitempint));
      break;
    }
    case CHUNK_POBA:
      apFile->NextChunk();
      OnBegin.Load(apFile);
      break;
    case CHUNK_POEA:
      apFile->NextChunk();
      OnEnd.Load(apFile);
      break;
    case CHUNK_POCA:
      apFile->NextChunk();
      OnChange.Load(apFile);
      break;
    }
    if (!apFile->NextChunk())
      break;
  }
  return true;
}
}   // namespace f4m_140719180
#pragma pop_macro("HEAP_DELETE")
#pragma pop_macro("HEAP_NEW")
