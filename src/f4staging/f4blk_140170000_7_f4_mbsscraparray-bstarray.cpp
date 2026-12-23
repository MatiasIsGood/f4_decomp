// src/f4staging/f4blk_140170000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <new>

// @f4 0x140177e50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140177e50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

struct FORM {
  unsigned int form;
  unsigned int length;
  unsigned int flags; // a group header keeps its label here
  unsigned int iFormID; // a group header keeps its group type here
  unsigned int iVersionControl; // an optimized file keeps a child offset here
  unsigned short sFormVersion;
  unsigned short sVCVersion;
};

class TESFile {
public:
  char fileState[0x29c];
  FORM m_currentform;
  CHUNK_ID m_currentchunkID;
  unsigned int m_actualChunkSize;
  unsigned int m_filesize;
  unsigned int m_fileoffset;
  void TESRewind(bool getform);
  void TESRewindChunk();
  bool NextForm(bool abSkipIgnored);
  bool NextGroup();
  bool GetOptimizedFile() const;
  CHUNK_ID GetTESChunk();
  bool NextChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool SetOffset(unsigned int newoffset);
};

class TESDataHandler {
public:
  bool ConstructObject(TESFile *pFile, bool abNoExistingForms,
                       TESForm *apOldForm, bool abIgnoreMissingLastLoadedCell);
};

// File record signatures by form type (the form-type table's id column).
extern unsigned int DAT_1436d67f8; // file header
extern unsigned int DAT_1436d6810; // group
extern unsigned int DAT_1436d6dc8; // cell
extern unsigned int DAT_1436d6ed0; // world space
extern unsigned int DAT_1436d7038; // temporary offset marker
extern TESDataHandler *DAT_1458cf080;
// The world space and cell the forms under construction belong to.
extern TESForm *DAT_1458d3078;
extern TESForm *DAT_1458d3070;

extern TESForm *FUN_140152c90(unsigned int aiSearchID);
extern void FUN_1401549f0(unsigned int &aiID, TESFile *apFile);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned int auiReserve) {
    size = 0;
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                   auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void Add(const T &arValue) {
    unsigned int i;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      i = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(arValue);
  }
};

template <class T>
inline void Add(BSTArray<T, BSTArrayHeapAllocator> &arArray, const T &arValue) {
  unsigned int i;
  {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray);
    i = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
  }
  if (i != ~0u)
    new (static_cast<T *>(arArray.data) + i) T(arValue);
}

// The scatter table behind the hash maps of this unit.
template <class V> class ConstructMap {
public:
  struct Entry {
    unsigned int key;
    V value;
    Entry *next;
  };
  void *pPolicy;
  unsigned int uiTraits;
  unsigned int uiCapacity;
  unsigned int uiFreeCount;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;

  // __forceinline: the game expands the bucket walk at every lookup site;
  // without it the walk stays a call and the extent falls short.
  __forceinline Entry *Find(const unsigned int &arKey) const {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, arKey, 0);
    Entry *found = 0;
    if (pEntries) {
      Entry *e = &pEntries[hash & (uiCapacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == arKey) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != pSentinel);
      }
    }
    return found;
  }
  // __forceinline: the game expands every lookup in place; without it the
  // compiler keeps an out-of-line copy for most of the seven sites.
  __forceinline bool GetAt(const unsigned int &arKey, V &arValue) const {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, arKey, 0);
    Entry *found = 0;
    if (pEntries) {
      Entry *e = &pEntries[hash & (uiCapacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == arKey) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != pSentinel);
      }
    }
    bool bfound = found != 0;
    if (bfound)
      arValue = found->value;
    return bfound;
  }
};

// Bit flags of a form map; the listing reads them with shifts, as bit-fields.
struct ConstructFormFlags {
  unsigned int bConstruct : 1;
  unsigned int bPersistent : 1;
  unsigned int bTemporary : 1;
  unsigned int bVisited : 1;
};

struct ConstructFormData {
  TESForm *pForm;
  ConstructFormFlags Flags;
};

class BGSConstructFormsMap : public ConstructMap<ConstructFormData> {
public:
  ConstructFormFlags Flags;
};
class BGSConstructCellsMap : public ConstructMap<BGSConstructFormsMap *> {};
class BGSConstructCellSubBlocksMap
    : public ConstructMap<BGSConstructCellsMap *> {};
class BGSConstructCellBlocksMap
    : public ConstructMap<BGSConstructCellSubBlocksMap *> {
public:
  BGSConstructFormsMap *pPersistentCellForms;
  bool bExterior;
  bool GetFormMapFlag(unsigned int aiFlags) const;
};
class BGSConstructWorldSpacesMap
    : public ConstructMap<BGSConstructCellBlocksMap *> {};

class BGSConstructedForms {
public:
  BSTArray<ConstructFormData, BSTArrayHeapAllocator> Forms;
  BSTArray<ConstructFormData, BSTArrayHeapAllocator> Cells;
  BSTArray<ConstructFormData, BSTArrayHeapAllocator> References;
  // __forceinline: the game expands the routing at both construction sites.
  __forceinline void AddForm(const ConstructFormData &arFormData) {
    if (arFormData.pForm->IsReference())
      Add(References, arFormData);
    else if (arFormData.pForm->cFormType == 0x3f ||
             arFormData.pForm->cFormType == 0x4a)
      Add(Cells, arFormData);
    else
      Add(Forms, arFormData);
  }
};

class BGSConstructFormsInFileMap : public ConstructMap<BGSConstructFormsMap *> {
public:
  struct OffsetData {
    unsigned int iOffset;
    BGSConstructFormsMap *pForms;
    OffsetData() : iOffset(0), pForms(0) {}
    OffsetData(unsigned int aiOffset, BGSConstructFormsMap *apForms)
        : iOffset(aiOffset), pForms(apForms) {}
  };
  // On-disk record layout, byte packed like the other file records; the
  // listing's slot for it sorts with the byte-aligned locals.
#pragma pack(push, 1)
  struct CellCoordData {
    int iX;
    int iY;
    unsigned int iFlags;
  };
#pragma pack(pop)
  BGSConstructCellBlocksMap *pInteriorCells;
  BGSConstructWorldSpacesMap *pWorldSpaces;
  unsigned int iCount;
  void ConstructForms(TESFile *apFile,
                      BGSConstructedForms *apConstructedForms);
};

// src: PC_PDB_2019 0x140177e50
void BGSConstructFormsInFileMap::ConstructForms(
    TESFile *apFile, BGSConstructedForms *apConstructedForms) {
  if (iCount == 0)
    return;
  apFile->TESRewind(true);
  while (apFile->m_currentform.form == DAT_1436d67f8)
    apFile->NextForm(true);
  BGSConstructCellBlocksMap *pcellBlocks = 0;
  BGSConstructCellSubBlocksMap *psubBlocks = 0;
  BGSConstructCellsMap *pcells = 0;
  BGSConstructFormsMap *pforms = 0;
  unsigned int icurrentWorldID = 0;
  unsigned int icurrentCellID = 0;
  DAT_1458d3078 = 0;
  DAT_1458d3070 = 0;
  bool boptimized = apFile->GetOptimizedFile();
  unsigned int iconstructed = 0;
  BSScrapArray<OffsetData> offsetArray(32);
  unsigned int ioffsetIndex = 0;
  unsigned int iendOffset = 0;
  while (apFile->m_currentform.form != 0 && iconstructed < iCount) {
    OffsetData currentOffsetData;
    if (apFile->m_currentform.form == DAT_1436d6810) {
      unsigned int ilabel = apFile->m_currentform.flags;
      if (ilabel != DAT_1436d6dc8 && ilabel != DAT_1436d6ed0) {
        if (apFile->m_currentform.iFormID != 0) {
          switch (apFile->m_currentform.iFormID) {
          case 1: {
            unsigned int iworldSpaceID = ilabel;
            FUN_1401549f0(iworldSpaceID, apFile);
            if (pWorldSpaces->GetAt(iworldSpaceID, pcellBlocks)) {
              if (boptimized && pcellBlocks->GetFormMapFlag(5))
                offsetArray.Add(
                    OffsetData(apFile->m_currentform.iVersionControl, 0));
              apFile->NextForm(true);
            } else
              apFile->NextGroup();
            psubBlocks = 0;
            pcells = 0;
            pforms = 0;
            break;
          }
          case 2:
          case 4:
            if (pcellBlocks->GetAt(apFile->m_currentform.flags, psubBlocks))
              apFile->NextForm(true);
            else
              apFile->NextGroup();
            pcells = 0;
            pforms = 0;
            break;
          case 3:
          case 5:
            if (psubBlocks->GetAt(apFile->m_currentform.flags, pcells))
              apFile->NextForm(true);
            else
              apFile->NextGroup();
            pforms = 0;
            break;
          case 6:
            if (pforms) {
              bool bpersistent = pforms->Flags.bPersistent;
              bool btemporary = pforms->Flags.bTemporary;
              if (boptimized && icurrentWorldID == 0 && btemporary &&
                  apFile->m_currentform.iVersionControl != 0) {
                offsetArray.Add(
                    OffsetData(apFile->m_currentform.iVersionControl, pforms));
                btemporary = false;
              }
              if (bpersistent || btemporary)
                apFile->NextForm(true);
              else
                apFile->NextGroup();
            } else
              apFile->NextGroup();
            break;
          case 8:
            // The cast keeps the listing's shift-and-test read of the bit.
            if (static_cast<bool>(pforms->Flags.bPersistent))
              apFile->NextForm(true);
            else
              apFile->NextGroup();
            break;
          case 9:
            if (static_cast<bool>(pforms->Flags.bTemporary))
              apFile->NextForm(true);
            else
              apFile->NextGroup();
            break;
          default:
            apFile->NextGroup();
            break;
          }
        } else {
          if (GetAt(apFile->m_currentform.flags, pforms))
            apFile->NextForm(true);
          else
            apFile->NextGroup();
        }
      } else {
        pcellBlocks = 0;
        if (ilabel == DAT_1436d6ed0) {
          if (pWorldSpaces)
            apFile->NextForm(true);
          else
            apFile->NextGroup();
        } else {
          if (pInteriorCells) {
            pcellBlocks = pInteriorCells;
            apFile->NextForm(true);
          } else
            apFile->NextGroup();
        }
        psubBlocks = 0;
        pcells = 0;
        pforms = 0;
      }
    } else if (apFile->m_currentform.form == DAT_1436d6ed0) {
      icurrentWorldID = apFile->m_currentform.iFormID;
      apFile->NextForm(true);
    } else if (apFile->m_currentform.form == DAT_1436d6dc8) {
      if (pcells) {
        icurrentCellID = apFile->m_currentform.iFormID;
        unsigned int icellKey = icurrentCellID;
        if (pcellBlocks && pcellBlocks->bExterior) {
          CellCoordData coorddata;
          memset(&coorddata, 0, sizeof(coorddata));
          for (CHUNK_ID chunk = apFile->GetTESChunk(); chunk;
               chunk = apFile->GetTESChunk()) {
            if (chunk == 'CLCX') {
              apFile->GetChunkData(&coorddata, sizeof(coorddata));
              break;
            }
            if (!apFile->NextChunk())
              break;
          }
          apFile->TESRewindChunk();
          icellKey = (static_cast<short>(coorddata.iX) << 16) |
                     static_cast<unsigned short>(coorddata.iY);
        }
        DAT_1458d3070 = 0;
        if (pcells->GetAt(icellKey, pforms)) {
          pforms->Flags.bVisited = true;
          if (pforms->Flags.bConstruct) {
            DAT_1458cf080->ConstructObject(apFile, false, 0, false);
            apFile->NextForm(true);
            ConstructFormData formData;
            formData.pForm = FUN_140152c90(icurrentCellID);
            if (formData.pForm) {
              formData.Flags = pforms->Flags;
              apConstructedForms->AddForm(formData);
            }
            ++iconstructed;
          } else
            apFile->NextForm(true);
        } else
          apFile->NextForm(true);
      } else {
        pforms = pcellBlocks->pPersistentCellForms;
        if (pforms)
          pforms->Flags.bVisited = true;
        icurrentCellID = apFile->m_currentform.iFormID;
        DAT_1458d3070 = 0;
        apFile->NextForm(true);
      }
    } else if (apFile->m_currentform.form == DAT_1436d7038) {
      if (static_cast<int>(apFile->m_currentform.iFormID) == -2 ||
          static_cast<int>(apFile->m_currentform.iFormID) == -1) {
        if (offsetArray.size != 0)
          currentOffsetData = offsetArray[ioffsetIndex++];
        else
          apFile->m_currentform.form = 0;
      } else
        apFile->NextForm(true);
    } else {
      unsigned int iformID = apFile->m_currentform.iFormID;
      ConstructFormData formData;
      if (pforms->GetAt(iformID, formData)) {
        if (icurrentWorldID != 0 &&
            (!DAT_1458d3078 || DAT_1458d3078->iFormID != icurrentWorldID))
          DAT_1458d3078 = FUN_140152c90(icurrentWorldID);
        if (icurrentCellID != 0 &&
            (!DAT_1458d3070 || DAT_1458d3070->iFormID != icurrentCellID))
          DAT_1458d3070 = FUN_140152c90(icurrentCellID);
        DAT_1458cf080->ConstructObject(apFile, false, formData.pForm, true);
        apFile->NextForm(true);
        if (!formData.pForm)
          formData.pForm = FUN_140152c90(iformID);
        if (formData.pForm)
          apConstructedForms->AddForm(formData);
        ++iconstructed;
      } else
        apFile->NextForm(true);
    }
    if (iendOffset != 0 && iendOffset <= apFile->m_fileoffset) {
      if (offsetArray.size > ioffsetIndex)
        currentOffsetData = offsetArray[ioffsetIndex++];
      else
        apFile->m_currentform.form = 0;
    }
    if (currentOffsetData.iOffset != 0) {
      apFile->SetOffset(currentOffsetData.iOffset);
      unsigned int ilength = apFile->m_currentform.length;
      unsigned int inewWorldID = 0;
      if (apFile->m_currentform.iFormID == 1) {
        inewWorldID = apFile->m_currentform.flags;
        apFile->NextForm(true);
      }
      psubBlocks = 0;
      icurrentCellID = 0;
      icurrentWorldID = 0;
      iendOffset = apFile->m_fileoffset + ilength;
      pcellBlocks = 0;
      pcells = 0;
      pforms = 0;
      if (inewWorldID != 0) {
        icurrentWorldID = inewWorldID;
        BGSConstructWorldSpacesMap::Entry *pentry =
            pWorldSpaces->Find(inewWorldID);
        if (pentry)
          pcellBlocks = pentry->value;
        if (apFile->m_currentform.iFormID == 9)
          apFile->NextGroup();
      } else {
        icurrentCellID = apFile->m_currentform.flags;
        pforms = currentOffsetData.pForms;
      }
    }
  }
  DAT_1458d3078 = 0;
  DAT_1458d3070 = 0;
}
}   // namespace f4m_140177e50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
