// src/f4staging/f4blk_140310000_4_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "CHUNK_ID.h"
#include "BSTArray_inst.h"

// @f4 0x140314640
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140314640 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS


enum {
  CHUNK_APPR = 0x52505041,
  CHUNK_APGD = 0x44475041,
  CHUNK_COCT = 0x54434f43,
  CHUNK_CNTO = 0x4f544e43,
  CHUNK_COED = 0x44454f43,
  CHUNK_ENAM = 0x4d414e45,
  CHUNK_FNAM = 0x4d414e46,
  CHUNK_FNMK = 0x4b4d4e46,
  CHUNK_KNAM = 0x4d414e4b,
  CHUNK_MNAM = 0x4d414e4d,
  CHUNK_NAM0 = 0x304d414e,
  CHUNK_NAM1 = 0x314d414e,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_SNAM = 0x4d414e53,
  CHUNK_WBDT = 0x54444257
};

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern void *AllocateDefaultAlignedBytes(size_t);

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned auiMaxSize);
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize;
};

class ContainerItemExtra {
public:
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
  ContainerItemExtra();
  bool Load(TESFile *apFile);
  char data[0x18];
};

class ContainerObject {
public:
  int count;
  void *pObject;
  ContainerItemExtra *pItemExtra;
};

struct CONTAINER_OBJECT_FILE {
  int iCount;
  unsigned uiFormID;
};

extern ContainerObject *DAT_1458e36b0;

class TESContainer {
public:
  void AllocateNewContainerArray(unsigned auiCount);
  ContainerObject *AddObject(CONTAINER_OBJECT_FILE *apCOFile);
  static bool IsContainerChunk(CHUNK_ID aeChunk) {
    int id = static_cast<int>(aeChunk);
    return id == CHUNK_COED || id == CHUNK_CNTO || id == CHUNK_COCT;
  }
  __forceinline void LoadContainerChunk(TESFile *apFile) {
    MemoryContext context(0x62);
    switch (static_cast<int>(apFile->GetTESChunk())) {
    case CHUNK_COCT: {
      unsigned uicount = 0;
      apFile->GetChunkData(&uicount, 4);
      if (uicount)
        AllocateNewContainerArray(uicount);
      break;
    }
    case CHUNK_CNTO: {
      CONTAINER_OBJECT_FILE cfile = {};
      apFile->GetChunkData(&cfile, 8);
      DAT_1458e36b0 = AddObject(&cfile);
      break;
    }
    case CHUNK_COED:
      if (DAT_1458e36b0) {
        ContainerItemExtra *pExtra = new ContainerItemExtra();
        DAT_1458e36b0->pItemExtra = pExtra;
        pExtra->Load(apFile);
        DAT_1458e36b0 = 0;
      }
      break;
    }
  }
};

class BGSAttachParentArray {
public:
  void Load(TESFile *apFile, TESForm *apOwner);
  char data[0x18];
};

struct WorkbenchData {
  unsigned char eBenchType;
  unsigned char eUsesSkill;
};

class BGSKeyword;

class BSFurnitureMarker {
public:
  NiPoint3 offset;
  unsigned pad0c;
  BGSKeyword *pKeyword;
  float fHeading;
  unsigned uiEntryProperties;
};

struct OldMarkerData {
  NiPoint3 offset;
  float fHeading;
  unsigned uiKeyword;
};

struct NewMarkerData {
  NiPoint3 offset;
  float fHeading;
  unsigned uiKeyword;
  unsigned uiEntryProperties;
};

// SetSize receives the marker array itself in the first argument register.
extern bool FUN_14031a6a0(BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> *self, unsigned aiNewSize);

class MarkerArray : public BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> {
public:
  bool SetSize(unsigned aiNewSize) { return FUN_14031a6a0(this, aiNewSize); }
  BSFurnitureMarker *GetData() { return static_cast<BSFurnitureMarker *>(data); }
  BSFurnitureMarker &operator[](unsigned i) { return GetData()[i]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  __forceinline explicit BSScrapArray(unsigned count) {
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (InitialReserve(functor, count, sizeof(T)))
      size = count ? count : size;
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
};

class TESObjectACTI : public TESForm {
public:
  char pad20[0x128];
  void LoadActivatorData(TESFile *apFile);
};

class TESFurniture : public TESObjectACTI {
public:
  struct EntryPointData;
  BSTArray<EntryPointData, BSTArrayHeapAllocator> EntryPointDataArray;
  BGSAttachParentArray AttachParents;
  WorkbenchData WBData;
  unsigned iFurnFlags;
  TESForm *pAssociatedForm;
  MarkerArray MarkersArray;

protected:
  TESContainer *GetOrAddContainer();

public:
  void SetEntryPointFlags(unsigned auiEntryPoint, unsigned auiFlags);
  void LoadFurnitureData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140314640
void TESFurniture::LoadFurnitureData(TESFile *apFile) {
  unsigned uimarker = (unsigned)-1;
  MemoryContext context(0x62);
  if (apFile) {
    CHUNK_ID eChunk = apFile->GetTESChunk();
    switch (static_cast<int>(eChunk)) {
    case CHUNK_COED:
    case CHUNK_CNTO:
    case CHUNK_COCT: {
      TESContainer *pContainer = GetOrAddContainer();
      if (TESContainer::IsContainerChunk(eChunk))
        pContainer->LoadContainerChunk(apFile);
      break;
    }
    case CHUNK_NAM1: {
      unsigned uitempint = 0;
      apFile->GetChunkData(&uitempint, 4);
      // Form IDs occupy the pointer fields until the file resolves its references.
      pAssociatedForm = reinterpret_cast<TESForm *>(static_cast<uintptr_t>(uitempint));
      break;
    }
    case CHUNK_FNAM:
      if (uimarker == (unsigned)-1) {
        LoadActivatorData(apFile);
        break;
      }
      // Fall through for an entry that already has a marker.
    case CHUNK_NAM0: {
      unsigned uiflags;
      apFile->GetChunkData(&uiflags, 4);
      SetEntryPointFlags(uimarker, uiflags);
      break;
    }
    case CHUNK_ENAM:
      uimarker = uimarker == (unsigned)-1 ? 0 : uimarker;
      apFile->GetChunkData(&uimarker, 4);
      if (uimarker >= MarkersArray.size)
        MarkersArray.SetSize(uimarker + 1);
      break;
    case CHUNK_KNAM:
      if (apFile->formVersion >= 0x25) {
        LoadActivatorData(apFile);
        break;
      }
      // Older files store the keyword in KNAM.
    case CHUNK_FNMK: {
      unsigned uiload;
      apFile->GetChunkData(&uiload, 4);
      if (uimarker == (unsigned)-1)
        uimarker = 0;
      if (uimarker >= MarkersArray.size)
        MarkersArray.SetSize(uimarker + 1);
      MarkersArray[uimarker].pKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(uiload));
      break;
    }
    case CHUNK_MNAM:
      apFile->GetChunkData(&iFurnFlags, 4);
      break;
    case CHUNK_RNAM: {
      if (MarkersArray.size <= 0)
        MarkersArray.SetSize(1);
      float ftemp[4];
      apFile->GetChunkData(ftemp, 16);
      MarkersArray[0].offset = NiPoint3(ftemp[0], ftemp[1], ftemp[2]);
      MarkersArray[0].fHeading = ftemp[3];
      break;
    }
    case CHUNK_SNAM: {
      unsigned uicount = apFile->uiChunkSize / (apFile->formVersion >= 0x7d ? (unsigned)sizeof(NewMarkerData)
                                                                            : (unsigned)sizeof(OldMarkerData));
      MarkersArray.SetSize(uicount);
      if (apFile->formVersion < 0x7d) {
        BSScrapArray<OldMarkerData> oldData(uicount);
        apFile->GetChunkData(oldData.QBuffer(), uicount * sizeof(OldMarkerData));
        for (unsigned i = 0; i < uicount; ++i) {
          MarkersArray[i].offset = oldData[i].offset;
          MarkersArray[i].fHeading = oldData[i].fHeading;
          MarkersArray[i].pKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(oldData[i].uiKeyword));
          MarkersArray[i].uiEntryProperties = (unsigned)-1;
        }
      } else {
        BSScrapArray<NewMarkerData> LoadedMarkerData(uicount);
        apFile->GetChunkData(LoadedMarkerData.QBuffer(), uicount * sizeof(NewMarkerData));
        for (unsigned i = 0; i < uicount; ++i) {
          MarkersArray[i].offset = LoadedMarkerData[i].offset;
          MarkersArray[i].fHeading = LoadedMarkerData[i].fHeading;
          MarkersArray[i].pKeyword =
              reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(LoadedMarkerData[i].uiKeyword));
          MarkersArray[i].uiEntryProperties = LoadedMarkerData[i].uiEntryProperties;
        }
      }
      break;
    }
    case CHUNK_WBDT:
      if (apFile->formVersion < 0x4e) {
        WorkbenchData uitempint = {0, 0};
        apFile->GetChunkData(&uitempint, 2);
        WBData.eBenchType = uitempint.eBenchType;
      } else {
        apFile->GetChunkData(&WBData, 1);
      }
      break;
    case CHUNK_APPR:
    case CHUNK_APGD:
      AttachParents.Load(apFile, this);
      break;
    default:
      LoadActivatorData(apFile);
      break;
    }
  }
}
}   // namespace f4m_140314640
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
