#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// Chunk identifiers this function switches on (stored as four-character codes).
enum {
  DATA_ID = 0x41544144,
  EDID_ID = 0x44494445,
  MNAM_ID = 0x4d414e4d,
  NAME_ID = 0x454d414e,
  OBLT_ID = 0x544c424f,
  OBML_ID = 0x4c4d424f,
  OBND_ID = 0x444e424f,
  OBTE_ID = 0x4554424f,
  ONAM_ID = 0x4d414e4f,
  PTRN_ID = 0x4e525450,
  RCLR_ID = 0x524c4352,
  RNAM_ID = 0x4d414e52,
  STCP_ID = 0x50435453,
  VMAD_ID = 0x44414d56,
  XACR_ID = 0x52434158,
  XACT_ID = 0x54434158,
  XALP_ID = 0x504c4158,
  XAMC_ID = 0x434d4158,
  XAMT_ID = 0x544d4158,
  XAPD_ID = 0x44504158,
  XAPR_ID = 0x52504158,
  XASP_ID = 0x50534158,
  XATP_ID = 0x50544158,
  XATR_ID = 0x52544158,
  XBSD_ID = 0x44534258,
  XCAS_ID = 0x53414358,
  XCCM_ID = 0x4d434358,
  XCET_ID = 0x54454358,
  XCGD_ID = 0x44474358,
  XCHG_ID = 0x47484358,
  XCIM_ID = 0x4d494358,
  XCLP_ID = 0x504c4358,
  XCLR_ID = 0x524c4358,
  XCMO_ID = 0x4f4d4358,
  XCNT_ID = 0x544e4358,
  XCRI_ID = 0x49524358,
  XCVL_ID = 0x4c564358,
  XCVR_ID = 0x52564358,
  XCWT_ID = 0x54574358,
  XCZA_ID = 0x415a4358,
  XCZC_ID = 0x435a4358,
  XCZR_ID = 0x525a4358,
  XDCR_ID = 0x52434458,
  XEDL_ID = 0x4c444558,
  XEMI_ID = 0x494d4558,
  XENC_ID = 0x434e4558,
  XESP_ID = 0x50534558,
  XEZN_ID = 0x4e5a4558,
  XFVC_ID = 0x43564658,
  XGDR_ID = 0x52444758,
  XGLB_ID = 0x424c4758,
  XHLP_ID = 0x504c4858,
  XHLT_ID = 0x544c4858,
  XHOR_ID = 0x524f4858,
  XHRS_ID = 0x53524858,
  XHTW_ID = 0x57544858,
  XIBS_ID = 0x53424958,
  XILL_ID = 0x4c4c4958,
  XILW_ID = 0x574c4958,
  XIS2_ID = 0x32534958,
  XIVG_ID = 0x47564958,
  XLCM_ID = 0x4d434c58,
  XLCN_ID = 0x4e434c58,
  XLIB_ID = 0x42494c58,
  XLIG_ID = 0x47494c58,
  XLKR_ID = 0x524b4c58,
  XLKT_ID = 0x544b4c58,
  XLMB_ID = 0x424d4c58,
  XLOC_ID = 0x434f4c58,
  XLOD_ID = 0x444f4c58,
  XLRL_ID = 0x4c524c58,
  XLRT_ID = 0x54524c58,
  XLTW_ID = 0x57544c58,
  XLYR_ID = 0x52594c58,
  XMBO_ID = 0x4f424d58,
  XMBP_ID = 0x50424d58,
  XMBR_ID = 0x52424d58,
  XMRC_ID = 0x43524d58,
  XMRK_ID = 0x4b524d58,
  XMSP_ID = 0x50534d58,
  XNDP_ID = 0x50444e58,
  XNVP_ID = 0x50564e58,
  XOCP_ID = 0x50434f58,
  XORD_ID = 0x44524f58,
  XOWN_ID = 0x4e574f58,
  XPCI_ID = 0x49435058,
  XPDD_ID = 0x44445058,
  XPLK_ID = 0x4b4c5058,
  XPOD_ID = 0x444f5058,
  XPPA_ID = 0x41505058,
  XPRD_ID = 0x44525058,
  XPRI_ID = 0x49525058,
  XPRM_ID = 0x4d525058,
  XPSL_ID = 0x4c535058,
  XPSN_ID = 0x4e535058,
  XPTL_ID = 0x4c545058,
  XPWR_ID = 0x52575058,
  XRAD_ID = 0x44415258,
  XRDO_ID = 0x4f445258,
  XRDS_ID = 0x53445258,
  XRFG_ID = 0x47465258,
  XRGB_ID = 0x42475258,
  XRGD_ID = 0x44475258,
  XRMR_ID = 0x524d5258,
  XRNK_ID = 0x4b4e5258,
  XROO_ID = 0x4f4f5258,
  XRTM_ID = 0x4d545258,
  XSCL_ID = 0x4c435358,
  XSED_ID = 0x44455358,
  XSOL_ID = 0x4c4f5358,
  XSPC_ID = 0x43505358,
  XTEL_ID = 0x4c455458,
  XTIM_ID = 0x4d495458,
  XTNM_ID = 0x4d4e5458,
  XTRI_ID = 0x49525458,
  XUSE_ID = 0x45535558,
  XWCN_ID = 0x4e435758,
  XWCS_ID = 0x53435758,
  XWCU_ID = 0x55435758,
  XWEM_ID = 0x4d455758,
  XWLT_ID = 0x544c5758,
  XWNT_ID = 0x544e5758,
  XWPG_ID = 0x47505758,
  XWPN_ID = 0x4e505758,
  XWSD_ID = 0x44535758
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool NextChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool GetMaster() const;
  char fileState[0x2b8];
  unsigned int m_actualChunkSize;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};

class BSExtraData;
class BaseExtraList {
public:
  void RemoveAll(bool abDelete);
  BSExtraData *pHead;
  BSExtraData **ppTail;
  unsigned char *pFlags;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }

private:
  BSReadWriteLock *pLock;
};

enum OBJECT_ACTION : int;

class ExtraDataList {
public:
  TESObjectCELL *GetPersistentCell() const;
  void SetPersistentCell(TESObjectCELL *apCell);
  void SetAction(OBJECT_ACTION aeType);
  void Load(TESFile *apFile, TESForm *apOwner);
  void RemoveAll(bool abDelete) {
    BSAutoWriteLock lock(&ExtraRWLock);
    ExtraData.RemoveAll(abDelete);
  }
  unsigned int uiRefCount;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
}
}

class TESDataHandler {
public:
  bool IsFormIDCreated(unsigned int aiFormID);
};
extern TESDataHandler *DAT_1458cf080;

namespace BSCoreMessage {
void Command(const char *apMessage, unsigned __int64 aParam0, unsigned __int64 aParam1, unsigned __int64 aParam2);
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryContext {
  unsigned int previous;
  explicit MemoryContext(unsigned int id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct ThreadFlags {
  unsigned int flags;
  bool TestFlag(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};
extern __declspec(thread) ThreadFlags DAT_146a8c8bc;

// Form operations.
extern void FUN_140153d70(TESForm *self, bool abInit);                         // TESForm::SetInitialized
extern void FUN_140154520(TESForm *self, TESFile *apFile);                     // TESForm::LoadForm
extern void FUN_1401547a0(TESForm *self, unsigned short ausFlags, bool abBool); // TESForm::SetInGameFormFlags
extern void FUN_1401549f0(unsigned int &aiID, TESFile *apFile);                // TESForm::AddCompileIndex
extern TESForm *FUN_140152c90(unsigned int aiSearchID);                        // TESForm::GetFormByNumericID
extern void FUN_140154230(const TESForm *self, TESFile *apFile);               // TESForm::LoadVMData
extern void FUN_1401544d0(TESForm *self, TESFile *apFile);                     // TESForm::LoadSoundTagComponent
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
extern ObjectRefHandle FUN_14000a8a0(TESObjectREFR *apPtr);
// GetHandle receives the reference first and the return object by address second.
extern ObjectRefHandle *FUN_140411410(TESObjectREFR *self, ObjectRefHandle *result);
// BGSLocation::SetPluginLocData takes the handle by value; the listing passes the address GetHandle
// returned straight on, which with the spelled-out GetHandle above needs a reference here.
extern void FUN_140380f20(const ObjectRefHandle &ahRef, unsigned int auiLocID);

static inline bool TestFormFlag(const TESForm *apForm, unsigned int auiBit) {
  return (apForm->iFormFlags >> auiBit) & 1;
}

struct REFR_POS_ROT {
  NiPoint3 pos;
  NiPoint3 rot;
};

// TESObjectREFR::Load takes the reference first and the file second.
// The class has no declaration for the override, so pass the receiver explicitly.
// src: PC_PDB_2019 0x1403ec620
bool TESObjectREFR_Load(TESObjectREFR *self, TESFile *apFile) {
  FUN_140153d70(self, false);
  self->iFormFlags |= 0x200000;
  bool bmissingBase = false;
  unsigned int uirefID = 0;
  FUN_140154520(self, apFile);
  FUN_140153d70(self, false);
  FUN_1401547a0(self, 0x40, TestFormFlag(self, 10));
  if (self->m_uiRefCount & 0x3ff)
    FUN_14000a8a0(self);
  if (TestFormFlag(self, 5)) {
    TESObjectCELL *pcell = self->spExtraList.pPtr->GetPersistentCell();
    self->spExtraList.pPtr->RemoveAll(true);
    if (pcell)
      self->spExtraList.pPtr->SetPersistentCell(pcell);
    FUN_1401547a0(self, 0x80, true);
    if (!self->data.pObjectReference) {
      do {
        CHUNK_ID id = apFile->GetTESChunk();
        if (id == NAME_ID) {
          unsigned int iRefID = 0;
          apFile->GetChunkData(&iRefID, 4);
          FUN_1401549f0(iRefID, apFile);
          TESForm *pform = FUN_140152c90(iRefID);
          if (pform && pform->IsBoundObject())
            self->data.pObjectReference = static_cast<TESBoundObject *>(pform);
          break;
        }
        if (id == 0)
          break;
      } while (apFile->NextChunk());
    }
    return self->data.pObjectReference != 0;
  }
  do {
    CHUNK_ID id = apFile->GetTESChunk();
    if (id == 0)
      break;
    switch (id) {
    case DATA_ID:
      if (!bmissingBase) {
        self->SetDelete(false);
        REFR_POS_ROT refposrot;
        apFile->GetChunkData(&refposrot, sizeof(refposrot));
        self->data.Location.x = refposrot.pos.x;
        self->data.Location.y = refposrot.pos.y;
        self->data.Location.z = refposrot.pos.z;
        self->data.Angle.x = refposrot.rot.x;
        self->data.Angle.y = refposrot.rot.y;
        self->data.Angle.z = refposrot.rot.z;
      }
      break;
    case VMAD_ID:
      FUN_140154230(self, apFile);
      break;
    case OBND_ID:
      self->LoadObjectBound(apFile);
      break;
    case EDID_ID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->m_actualChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      apFile->GetChunkData(buffer, apFile->m_actualChunkSize);
      self->SetFormEditorID(buffer);
      break;
    }
    case NAME_ID: {
      apFile->GetChunkData(&uirefID, 4);
      FUN_1401549f0(uirefID, apFile);
      TESBoundObject *pbase = dynamic_cast<TESBoundObject *>(FUN_140152c90(uirefID));
      if (!self->data.pObjectReference || !DAT_146a8c8bc.TestFlag(2) ||
          !DAT_1458cf080->IsFormIDCreated(self->data.pObjectReference->GetFormID())) {
        self->data.pObjectReference = pbase;
        if (!pbase) {
          if (!apFile->GetMaster())
            BSCoreMessage::Command("ShowNext", 0, 0, 0);
          bmissingBase = true;
        }
      }
      break;
    }
    case XSCL_ID: {
      float frefScale = 0.0f;
      apFile->GetChunkData(&frefScale, 4);
      float fscaled = frefScale * 100.0f;
      int iscaled = static_cast<int>(fscaled);
      self->usRefScale = static_cast<unsigned short>(iscaled + (fscaled - static_cast<float>(iscaled) >= 0.5f ? 1 : 0));
      break;
    }
    case XLRL_ID: {
      unsigned int uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      FUN_1401549f0(uitempint, apFile);
      ObjectRefHandle hself;
      FUN_140380f20(*FUN_140411410(self, &hself), uitempint);
      break;
    }
    case MNAM_ID:
    case RCLR_ID:
      continue;
    case ONAM_ID:
      self->spExtraList.pPtr->SetAction(static_cast<OBJECT_ACTION>(8));
      break;
    case PTRN_ID:
      self->LoadPreviewTransform(apFile);
      break;
    case STCP_ID:
      FUN_1401544d0(self, apFile);
      break;
    case OBTE_ID:
    case OBML_ID:
    case OBLT_ID: {
      BGSMod::Template::Items *pitems = self->GetObjectTemplate();
      if (pitems)
        pitems->Load(apFile);
      break;
    }
    case RNAM_ID:
    case XACR_ID:
    case XACT_ID:
    case XALP_ID:
    case XAMC_ID:
    case XAMT_ID:
    case XAPD_ID:
    case XAPR_ID:
    case XASP_ID:
    case XATP_ID:
    case XATR_ID:
    case XBSD_ID:
    case XCAS_ID:
    case XCCM_ID:
    case XCET_ID:
    case XCGD_ID:
    case XCHG_ID:
    case XCIM_ID:
    case XCLP_ID:
    case XCLR_ID:
    case XCMO_ID:
    case XCNT_ID:
    case XCRI_ID:
    case XCVL_ID:
    case XCVR_ID:
    case XCWT_ID:
    case XCZA_ID:
    case XCZC_ID:
    case XCZR_ID:
    case XDCR_ID:
    case XEDL_ID:
    case XEMI_ID:
    case XENC_ID:
    case XESP_ID:
    case XEZN_ID:
    case XFVC_ID:
    case XGDR_ID:
    case XGLB_ID:
    case XHLP_ID:
    case XHLT_ID:
    case XHOR_ID:
    case XHRS_ID:
    case XHTW_ID:
    case XIBS_ID:
    case XILL_ID:
    case XILW_ID:
    case XIS2_ID:
    case XIVG_ID:
    case XLCM_ID:
    case XLCN_ID:
    case XLIB_ID:
    case XLIG_ID:
    case XLKR_ID:
    case XLKT_ID:
    case XLMB_ID:
    case XLOC_ID:
    case XLOD_ID:
    case XLRT_ID:
    case XLTW_ID:
    case XLYR_ID:
    case XMBO_ID:
    case XMBP_ID:
    case XMBR_ID:
    case XMRC_ID:
    case XMRK_ID:
    case XMSP_ID:
    case XNDP_ID:
    case XNVP_ID:
    case XOCP_ID:
    case XORD_ID:
    case XOWN_ID:
    case XPCI_ID:
    case XPDD_ID:
    case XPLK_ID:
    case XPOD_ID:
    case XPPA_ID:
    case XPRD_ID:
    case XPRI_ID:
    case XPRM_ID:
    case XPSL_ID:
    case XPSN_ID:
    case XPTL_ID:
    case XPWR_ID:
    case XRAD_ID:
    case XRDO_ID:
    case XRDS_ID:
    case XRFG_ID:
    case XRGB_ID:
    case XRGD_ID:
    case XRMR_ID:
    case XRNK_ID:
    case XROO_ID:
    case XRTM_ID:
    case XSED_ID:
    case XSOL_ID:
    case XSPC_ID:
    case XTEL_ID:
    case XTIM_ID:
    case XTNM_ID:
    case XTRI_ID:
    case XUSE_ID:
    case XWCN_ID:
    case XWCS_ID:
    case XWCU_ID:
    case XWEM_ID:
    case XWLT_ID:
    case XWNT_ID:
    case XWPG_ID:
    case XWPN_ID:
    case XWSD_ID:
      self->spExtraList.pPtr->Load(apFile, self);
      break;
    }
  } while (apFile->NextChunk());
  return self->data.pObjectReference != 0;
}
