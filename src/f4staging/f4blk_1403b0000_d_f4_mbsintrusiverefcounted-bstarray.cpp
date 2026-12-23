// src/f4staging/f4blk_1403b0000_d_f4_mbsintrusiverefcounted-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>

// @f4 0x1403bd910
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403bd910 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


struct FORM {
  unsigned type, size, flags, formID, revision, version;
};

class TESFile {
public:
  char fileState[0x29c];
  FORM m_currentform;
  bool GetMaster() const;
  bool NextForm(bool);
  bool NextGroup();
  static bool GetTempIDCanLoadFromFile(unsigned, TESFile *);
  __forceinline FORM *NextRecord() {
    return NextForm(true) ? &m_currentform : 0;
  }
};
extern unsigned DAT_1436d6dc8, DAT_1436d6810;
extern __declspec(thread) unsigned DAT_146a8c9c0, DAT_146a8c8bc;
extern __declspec(thread) bool DAT_146a8c6f9, DAT_146a8c709;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};
extern TESForm *FUN_140152c90(unsigned);
static inline bool HasFormFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}
// The form type comes back as an integer. The dispatch uses its low byte.
extern int FUN_1401537f0(unsigned aiFormString);

class NavMeshForm : public TESForm {
public:
  void *pChildCell, *pNavmeshVtbl;
};

class NavMesh : public NavMeshForm, public BSIntrusiveRefCounted {
public:
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void Release() { if (DecRef() == 0) delete this; }
};

template<> class BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> {
public:
  NavMesh *pPtr;
  BSTSmartPointer(NavMesh *mesh = 0) : pPtr(mesh) { TryAttach(); }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) { TryAttach(); }
  ~BSTSmartPointer() { TryDetach(); }
  NavMesh *operator->() const { return pPtr; }
private:
  void TryAttach() { if (pPtr) pPtr->IncRef(); }
  void TryDetach() {
    if (pPtr) {
      pPtr->Release();
      pPtr = 0;
    }
  }
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;
extern void *FUN_1400030d0(size_t);

class NavMeshArray : public BSTArray<NavMeshPtr, BSTArrayHeapAllocator> {
public:
  __forceinline NavMeshArray() {}
  const NavMeshPtr &operator[](unsigned i) const {
    return static_cast<const NavMeshPtr *>(data)[i];
  }
  // The caller checks for a null allocation before constructing either array base.
  static void *operator new(size_t n) throw() { return FUN_1400030d0(n); }
  static void operator delete(void *);
};
extern unsigned FUN_140126bf0(NavMeshArray *self, NavMeshPtr apNavMesh, bool abUpdateCellView);
extern BSReadWriteLock DAT_145a05fd0;

class BGSSaveLoadGame {
public:
  char saveState[0x360];
  unsigned iGlobalFlags;
  bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
  bool HasReferenceChangedCells(unsigned);
  bool SetThreadAllowChanges(bool);
};
extern BGSSaveLoadGame *DAT_145a73360;

class TESDataHandler {
public:
  bool ConstructObject(TESFile *, bool, TESForm *, bool);
};
extern TESDataHandler *DAT_1458cf080;

class TESObjectCELL : public TESForm {
public:
  char fullName[0x10];
  BSSpinLock GrassCreateLock, GrassTaskLock;
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  void *pCellData;
  class TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  bool LoadTempDataFromFile(TESFile *);
  static bool IsFormCellChild(FORM *);
  void SetNavMeshArray(NavMeshArray *);
};
extern TESObjectCELL *DAT_1458d3070;

struct NavMeshReadLock {
  NavMeshReadLock() { DAT_145a05fd0.LockForRead(); }
  ~NavMeshReadLock() { DAT_145a05fd0.UnlockRead(); }
};

struct NavMeshRelease {
  NavMesh *&mesh;
  ~NavMeshRelease() {
    if (mesh)
      mesh->Release();
  }
};

static __forceinline void FindNavMesh(NavMesh *&found, NavMeshArray *meshes, unsigned id) {
  NavMeshReadLock guard;
  for (unsigned i = 0; i < meshes->size; ++i) {
    if ((*meshes)[i]->iFormID == id) {
      found = (*meshes)[i].pPtr;
      if (found)
        found->IncRef();
      return;
    }
  }
  found = 0;
}

// src: PC_PDB_2019 0x1403bd910
bool TESObjectCELL::LoadTempDataFromFile(TESFile *apFile) {
  AutoMemContext context(103);
  if (!apFile)
    return false;
  if (!apFile->GetMaster())
    return true;
  FORM *record = &apFile->m_currentform;
  if (apFile->m_currentform.type == DAT_1436d6dc8) {
    if (apFile->m_currentform.formID != iFormID)
      return false;
    apFile->NextForm(true);
    record = &apFile->m_currentform;
    if (!IsFormCellChild(&apFile->m_currentform))
      return true;
    if (record->type != DAT_1436d6810 || record->formID != 6)
      return false;
    apFile->NextForm(true);
    if (record->type != DAT_1436d6810)
      return false;
    if (record->formID == 8) {
      apFile->NextGroup();
      record = &apFile->m_currentform;
      if (!IsFormCellChild(&apFile->m_currentform))
        return true;
    }
  }
  if (record->type != DAT_1436d6810)
    return false;
  if (record->formID != 9)
    return false;

  record = apFile->NextRecord();
  DAT_1458d3070 = this;
  DAT_146a8c6f9 = true;
  if (record && record->type == DAT_1436d6810 && record->formID == 9)
    record = apFile->NextRecord();

  bool ok = true;
  bool *loading = &DAT_146a8c709;
  bool allowChanges = !(DAT_146a8c8bc & 1);
  DAT_146a8c8bc |= 1;
  *loading = true;
  cCellState = 2;

  while (record) {
    unsigned char type = static_cast<unsigned char>(FUN_1401537f0(record->type));
    switch (type) {
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 75:
    case 76:
      break;
    default:
      // Unsupported records leave the loop through the shared state cleanup.
      goto recordsDone;
    }
    unsigned id = apFile->m_currentform.formID;
    if (TESFile::GetTempIDCanLoadFromFile(id, apFile)) {
      TESForm *form = FUN_140152c90(id);
      bool moved = false;
      if (!DAT_145a73360->GetFlag(1))
        moved = DAT_145a73360->HasReferenceChangedCells(id);
      if (!form) {
        if (!moved && !DAT_1458cf080->ConstructObject(apFile, false, 0, false))
          ok = false;
      } else if (form->cFormType == 76 && !HasFormFlag(form, 5)) {
        NavMeshArray *meshes = pNavMeshes;
        if (!meshes) {
          meshes = new NavMeshArray;
          SetNavMeshArray(meshes);
        }
        bool missing;
        {
          NavMesh *match;
          FindNavMesh(match, meshes, form->iFormID);
          // Drop the search reference after unlocking and before adding a mesh.
          NavMeshRelease release = { match };
          missing = !match;
        }
        if (missing)
          FUN_140126bf0(meshes, static_cast<NavMesh *>(form), false);
      }
    }
    record = apFile->NextRecord();
    if (record && record->type == DAT_1436d6810 && record->formID == 9 &&
        record->flags == iFormID)
      record = apFile->NextRecord();
  }
recordsDone:
  *loading = false;
  DAT_145a73360->SetThreadAllowChanges(allowChanges);
  DAT_146a8c6f9 = false;
  DAT_1458d3070 = 0;
  return ok;
}
}   // namespace f4m_1403bd910
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
