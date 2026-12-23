// src/f4staging/f4blk_140cd0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140cdc280
namespace f4m_140cdc280 {
class BGSChangeFlags {
public:
  unsigned flags;
};
class BGSLoadFormBuffer;
class TESForm;
class TESObjectREFR;
struct FormMethods {
  void *beforeInit[19];
  void (*InitLoadGame)(TESForm *, BGSLoadFormBuffer *);
  void (*FinishLoadGame)(TESForm *, BGSLoadFormBuffer *);
  void *referenceMethods[30];
  TESObjectREFR *(*AsReference)(TESForm *);
};
class TESForm {
public:
  FormMethods *methods;
  void *sourceFiles;
  unsigned flags, formID;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESObjectCELL;
struct ReferenceHandle {
  unsigned bits;
  ReferenceHandle(const ReferenceHandle &rhs) : bits(rhs.bits) {}
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xa0];
  TESObjectCELL *parentCell;
  ReferenceHandle FUN_140411410();
};
class BGSLoadGameBuffer {
public:
  BGSLoadGameBuffer();
  virtual ~BGSLoadGameBuffer();
  char Buffer[24];
  unsigned iBufferSize, iBufferPosition;
};
class BGSLoadFormData {
public:
  BGSLoadFormData();
  unsigned iFormID, uiDataSize, uiUncompressedSize;
  TESForm *pForm;
  BGSChangeFlags iChangeFlags, iOldChangeFlags;
  bool HasFlag(unsigned bit) const { return ((usFlags >> bit) & 1) != 0; }
  unsigned short usFlags;
  unsigned char FormInfo, cVersion;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
public:
  void SetData(BGSLoadFormData const &data) {
    static_cast<BGSLoadFormData &>(*this) = data;
    iBufferPosition = 0;
  }
};
class BGSSaveLoadGame;
class BGSSaveLoadChangesMap;
class BGSSaveLoadQueuedSubBufferMap {
  char mapStorage[144];
};
class TES;
class TESDataHandler;
class MemoryManager;
class IOManager {
public:
  char queueData[0x1424];
  int forcedPriority;
};
extern IOManager *DAT_145fff088;
extern TES *DAT_145aa4288;
extern TESDataHandler *DAT_1458cf080;
extern long DAT_145a73390;
extern __declspec(thread) unsigned DAT_146a8c8bc;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern "C" __declspec(dllimport) void __stdcall
Sleep(unsigned long milliseconds);
extern class TESForm *FUN_140d06430(BGSLoadFormData *self);
extern void FUN_1400fcf40(TES *self);
extern void FUN_141ca4100(IOManager *self);
extern void FUN_141ca3a10(IOManager *self, int aePriority);
extern void FUN_1400fec00(TES *self);
extern void FUN_140d07cf0(BGSSaveLoadQueuedSubBufferMap *self);
extern bool FUN_140d3b7d0();
extern class TESObjectREFR *FUN_140d06470(BGSLoadFormData *self);
extern bool FUN_14011b060(TESDataHandler *self, unsigned int aiFormID);
extern bool FUN_1403f4da0(TESObjectREFR const *self);
extern void FUN_140cd8430(BGSSaveLoadChangesMap *self, unsigned int aiFormID,
                          class BGSChangeFlags aiChangeFlags);
extern void FUN_140cdc9d0(BGSSaveLoadGame *self, class TESForm *apForm,
                          bool abUnloadWhileLoadingSaveGame);
extern void FUN_1403b6420(TESObjectCELL *self, class TESObjectREFR *apRef);
extern void FUN_140d241c0(const ReferenceHandle &ahRef);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern void FUN_140ce0480(BGSSaveLoadGame *self);
extern void FUN_1400362b0(unsigned int const &arg0, unsigned int const &arg1);
struct FormDataArrayType : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  BGSLoadFormData *operator[](unsigned index) const {
    return static_cast<BGSLoadFormData **>(data)[index];
  }
};
struct FormIDMap {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, freeCount, freeOffset;
  char tableStorage[16];
  Entry *entries;
  void Clear() {
    if (entries) {
      Entry *entry = entries;
      unsigned remaining = capacity;
      while (remaining--) {
        if (entry->next) {
          FUN_1400362b0(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else {
      capacity = 0;
    }
    freeOffset = freeCount = capacity;
  }
};
class BGSSaveLoadGame {
  char savedFilesAndReferences[376];
  FormIDMap ChangedFormIDMap;
  char ReconstructForms[128];
  BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
  char formMapAndHistory[128];
  FormDataArrayType FormDataArray;
  BGSSaveLoadChangesMap *pChangesMap, *pOldChangesMap;
  unsigned iGlobalFlags;

public:
  void InitForms(bool abLoadModels);
};
class FormInitLock {
public:
  FormInitLock() {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&DAT_145a73390, 1, 0) != 0) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
  }
  ~FormInitLock() {
    _mm_mfence();
    _InterlockedExchange(&DAT_145a73390, 0);
  }
};

// src: PC_PDB_2019 0x140cdc280
void BGSSaveLoadGame::InitForms(bool abLoadModels) {
  FormInitLock lock;
  bool wasIniting = ((DAT_146a8c8bc >> 3) & 1) != 0;
  DAT_146a8c8bc |= 8;
  iGlobalFlags |= 8;
  if (abLoadModels)
    DAT_145fff088->forcedPriority = 5;
  BGSLoadFormBuffer lfb;
  for (unsigned i = 0; i < FormDataArray.size; ++i) {
    BGSLoadFormData *data = FormDataArray[i];
    if (data) {
      TESForm *form = FUN_140d06430(data);
      if (form) {
        lfb.SetData(*data);
        form->methods->InitLoadGame(form, &lfb);
      }
    }
  }
  if (abLoadModels) {
    FUN_1400fcf40(DAT_145aa4288);
    FUN_141ca4100(DAT_145fff088);
    FUN_141ca3a10(DAT_145fff088, 5);
    FUN_1400fec00(DAT_145aa4288);
  }
  FUN_140d07cf0(&QueuedSubBuffersMap);
  if (!FUN_140d3b7d0()) {
    for (unsigned i = 0; i < FormDataArray.size; ++i) {
      BGSLoadFormData *data = FormDataArray[i];
      if (!data)
        continue;
      TESForm *form = FUN_140d06430(data);
      if (form) {
        lfb.SetData(*data);
        form->methods->FinishLoadGame(form, &lfb);
        if (lfb.HasFlag(4)) {
          TESObjectREFR *ref = FUN_140d06470(&lfb);
          if (!ref->HasFlag(14) && ref->formID) {
            bool addChange = true;
            if (ref->HasFlag(5) && FUN_14011b060(DAT_1458cf080, ref->formID)) {
              TESObjectREFR *reference = ref->methods->AsReference(ref);
              addChange = reference && FUN_1403f4da0(reference);
            }
            if (addChange) {
              BGSChangeFlags changes = {8};
              FUN_140cd8430(pChangesMap, ref->formID, changes);
            }
          }
          FUN_140cdc9d0(this, ref, true);
          if (ref->parentCell)
            FUN_1403b6420(ref->parentCell, ref);
          ref->flags &= ~0x200000u;
          FUN_140d241c0(ref->FUN_140411410());
        } else {
          form->flags &= ~0x200000u;
        }
      }
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), data,
                    false);
    }
    FUN_140ce0480(this);
  }
  FormDataArray.Clear();
  ChangedFormIDMap.Clear();
  iGlobalFlags &= ~8u;
  if (wasIniting)
    DAT_146a8c8bc |= 8;
  else
    DAT_146a8c8bc &= ~8u;
}
}   // namespace f4m_140cdc280

// @f4 0x140cdc9d0
namespace f4m_140cdc9d0 {
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class AIProcess;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class BGSPreviewTransform;
class BGSSoundTagComponent;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(
        bool abCreateEditorID,
        BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FormSlot15(BGSSaveFormBuffer* apBuffer) const;
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    bool IsPermanent() const
    {
        return ((iFormFlags >> 13) & 1) != 0;
    }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aFormAlignment[5];
};

class TESWorldSpace : public TESForm
{
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const
    {
        return (cCellFlags & 1) != 0;
    }

    uint8_t aCellHeaderData[0x20];
    uint16_t cCellFlags;
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t aRefBaseData[0x98];
    TESObjectCELL* pParentCell;
    uint8_t aRefTransformHead[0x10];
    NiPoint3 kLocation;
};

class Actor : public TESObjectREFR
{
public:
    bool MovetoLow(bool abUnloading);

    uint8_t aActorHeaderData[0x220];
    AIProcess* pCurrentProcess;
};

class BGSChangeFlags
{
public:
    BGSChangeFlags() : uiChangeFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : uiChangeFlags(auiFlags) {}

    BGSChangeFlags operator~() const
    {
        return BGSChangeFlags(~uiChangeFlags);
    }

    BGSChangeFlags operator&(BGSChangeFlags aOther) const
    {
        return BGSChangeFlags(uiChangeFlags & aOther.uiChangeFlags);
    }

    BGSChangeFlags& operator&=(BGSChangeFlags aOther)
    {
        uiChangeFlags &= aOther.uiChangeFlags;
        return *this;
    }

    bool QHasFlags() const
    {
        return uiChangeFlags != 0;
    }

    uint32_t uiChangeFlags;
};

class BGSUnloadedFormBuffer
{
public:
    BGSUnloadedFormBuffer() : pBuffer(0) {}

    void Initialize(BGSSaveFormBuffer* apSaveFormBuffer);

    char* pBuffer;
};

class BGSFormChanges
{
public:
    BGSFormChanges()
        : ChangeFlags()
        , Buffer()
    {
    }

    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer Buffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;
};

#pragma pack(push, 1)
struct BGSSaveFormHeader
{
    uint8_t aNumericID[3];
    BGSChangeFlags ChangeFlags;
    uint8_t cFormInfo;
    uint8_t cMinorVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveFormBuffer();

    void SetHeader(
        uint32_t auiFormID,
        BGSChangeFlags aChangeFlags,
        ENUM_FORM_ID aeFormType,
        uint8_t acMinorVersion);

    BGSSaveFormHeader Header;
    uint8_t aHeaderAlignment[7];
    TESForm* pForm;
};

enum INITIAL_DATA_TYPE
{
    kInitialData_None = 0,
    kInitialData_Created = 5,
    kInitialData_Moved = 6
};

class BGSSaveLoadInitialData
{
public:
    static INITIAL_DATA_TYPE SaveInitialData(
        BGSSaveFormBuffer* apSaveFormBuffer,
        TESForm* apForm,
        BGSChangeFlags aChangeFlags);
};

class BGSSaveLoadChangesMap
{
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& arChanges);
    void SetChanges(uint32_t auiFormID, const BGSFormChanges& arChanges);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aChangeFlags);
};

class BGSSaveLoadReferencesMap
{
public:
    void AddReference(uint32_t auiCellFormID, uint32_t auiRefFormID);
    void AddReference(uint32_t auiWorldFormID, uint32_t auiRefFormID, const NiPoint3& arLocation);
    void AddMovedReference(uint32_t auiRefFormID);

    uint8_t aReferencesMapData[0x98];
};

class BGSSaveLoadManager
{
public:
    uint8_t GetMinorVersion();
};

class TESDataHandler
{
public:
    uint8_t aHandlerHeader[0x100d];
    bool bClearingData;
};

class Main
{
public:
    uint8_t aMainHeader[0x25];
    bool bQuitGame;
};

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadGame
{
public:
    bool ShouldUnloadForm(TESForm* apForm);
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);

    bool GetGlobalFlag(uint32_t auiFlagBit) const
    {
        return ((iGlobalFlags >> auiFlagBit) & 1) != 0;
    }

    uint8_t aPreReferencesData[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    uint8_t aMidSaveGameData[0x1d8];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

struct ScopedSaveLoadMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedSaveLoadMemContext(uint32_t auiContext)
        : uiPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~ScopedSaveLoadMemContext()
    {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

extern TESDataHandler* DAT_1458cf080;
extern BGSSaveLoadManager* DAT_145a735c8;
extern Main* DAT_145aa4278;

static const uint32_t kMemContext_SaveLoad = 0x58;
static const uint8_t kFormType_Actor = 0x41;

// src: PC_PDB_2019 0x140cdc9d0
void BGSSaveLoadGame::UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame)
{
    ScopedSaveLoadMemContext kMemContext(kMemContext_SaveLoad);

    if (GetGlobalFlag(1) && !abUnloadWhileLoadingSaveGame)
    {
        return;
    }

    if (DAT_1458cf080->bClearingData)
    {
        return;
    }

    if (DAT_145aa4278->bQuitGame)
    {
        return;
    }

    if (!ShouldUnloadForm(apForm))
    {
        return;
    }

    uint32_t uiFormID = apForm->iFormID;
    BGSFormChanges changes;
    if (!pChangesMap->GetChanges(uiFormID, changes))
    {
        return;
    }

    if (changes.Buffer.pBuffer)
    {
        SaveGameWarning(
            "FORMS: Form '%s' (%08X) is unloading, but it already has a buffer.  This unload will be skipped.",
            apForm->GetFormEditorID(),
            uiFormID);
    }
    else
    {
        Actor* pActor = (apForm->cFormType == kFormType_Actor) ? static_cast<Actor*>(apForm) : 0;
        if (pActor && pActor->pCurrentProcess)
        {
            pActor->MovetoLow(true);
        }

        BGSSaveFormBuffer saveFormBuffer;
        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
        saveFormBuffer.SetHeader(
            uiFormID,
            changes.ChangeFlags,
            eFormType,
            DAT_145a735c8->GetMinorVersion());
        saveFormBuffer.pForm = apForm;

        if (!apForm->CheckSaveGame(&saveFormBuffer))
        {
            pChangesMap->RemoveChanges(uiFormID);
            return;
        }

        BGSChangeFlags kRemovedFlags = changes.ChangeFlags & ~saveFormBuffer.Header.ChangeFlags;
        if (kRemovedFlags.QHasFlags())
        {
            changes.ChangeFlags &= ~kRemovedFlags;
            if (pChangesMap->RemoveChangeFlags(uiFormID, kRemovedFlags))
            {
                return;
            }
        }

        INITIAL_DATA_TYPE eInitialDataType =
            BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changes.ChangeFlags);
        apForm->SaveGame(&saveFormBuffer);
        changes.Buffer.Initialize(&saveFormBuffer);
        pChangesMap->SetChanges(uiFormID, changes);

        if (eInitialDataType == kInitialData_Created || eInitialDataType == kInitialData_Moved)
        {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(apForm);
            TESObjectCELL* pCell = pRef->pParentCell;
            TESWorldSpace* pWorldSpace = pRef->GetWorldspace();

            if (pCell && (pCell->IsInterior() || pCell->IsPermanent()))
            {
                ReferencesMap.AddReference(pCell->iFormID, uiFormID);
            }
            else if (pWorldSpace)
            {
                ReferencesMap.AddReference(pWorldSpace->iFormID, uiFormID, pRef->kLocation);
            }
            else
            {
                SaveGameWarning(
                    "FORMS: No Worldspace or Cell could not be found while unloading reference '%s' (%08X)",
                    apForm->GetFormEditorID(),
                    uiFormID);
            }

            if (eInitialDataType == kInitialData_Moved)
            {
                ReferencesMap.AddMovedReference(uiFormID);
            }
        }
    }
}
}   // namespace f4m_140cdc9d0
