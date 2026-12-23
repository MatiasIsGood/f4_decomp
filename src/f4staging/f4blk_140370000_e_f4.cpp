// src/f4staging/f4blk_140370000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14037eb30
namespace f4m_14037eb30 {
class TESFile;
class TESObjectREFR;
class BGSLocationRefType;
class ExtraDataList {
public:
  bool HasLocationRefType(const BGSLocationRefType *) const;
};
class BGSLocation;
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
  static TESForm *GetFormByNumericID(unsigned);
  bool HasFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
  TESObjectREFR *AsReference() {
    struct FormTable {
      void *slots[51];
      TESObjectREFR *(*AsReference)(TESForm *);
    };
    return (*reinterpret_cast<FormTable **>(this))->AsReference(this);
  }
};
class BGSMusicType : public TESForm {};
class TESFaction : public TESForm {};
class BGSLocationRefType : public TESForm {};
class TESNPC : public TESForm {};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned n = _InterlockedDecrement(&refCount);
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
  ExtraDataList *extraList;
  bool HasLocationRefType(BGSLocationRefType *) const;
};
struct RefPointer {
  TESObjectREFR *ptr;
  explicit RefPointer(TESObjectREFR *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~RefPointer() {
    if (ptr)
      ptr->Release();
  }
};
extern unsigned *FUN_14000a8a0(unsigned *, TESObjectREFR *);
extern unsigned DAT_1438cce04;
extern void FUN_140153d70(TESForm *, bool);
struct LocRefFunctor {
  TESObjectREFR *&pref;
  bool &bremove;
  unsigned &lrtid;
};
extern void FUN_140385570(TESObjectREFR *, LocRefFunctor *);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x68; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) {
    T *elements = static_cast<T *>(data);
    return elements[index];
  }
  void Remove(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
};
struct SpecialRefData {
  BGSLocationRefType *type;
  unsigned refID, parentSpaceID, cellKey;
};
struct UniqueNPCData {
  TESNPC *npc;
  unsigned refID;
  BGSLocation *editorLoc;
};
class BGSLocation : public TESForm {
public:
  char components[0x30];
  BGSLocation *pParentLoc;
  TESFaction *pUnreportedCrimeFaction;
  BGSMusicType *pMusicType;
  class BGSEncounterZone *pZone;
  unsigned hWorldLocMarker;
  float fWorldLocRadius, fActorFadeMult;
  unsigned hHorseLocMarker;
  LocationArray<SpecialRefData> SpecialRefsA;
  LocationArray<UniqueNPCData> UniqueNPCsA;
  virtual void InitItemImpl();
};
// src: PC_PDB_2019 0x14037eb30
void BGSLocation::InitItemImpl() {
  MemoryContext context;
  if (HasFlag(3))
    return;
  TESFile *file = GetFile(-1);
  unsigned uitempID;
  uitempID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pParentLoc));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pParentLoc = dynamic_cast<BGSLocation *>(GetFormByNumericID(uitempID));
  }
  uitempID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pMusicType));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pMusicType = dynamic_cast<BGSMusicType *>(GetFormByNumericID(uitempID));
  }
  uitempID = static_cast<unsigned>(
      reinterpret_cast<uintptr_t>(pUnreportedCrimeFaction));
  if (uitempID) {
    AddCompileIndex(uitempID, GetFile(-1));
    pUnreportedCrimeFaction =
        dynamic_cast<TESFaction *>(GetFormByNumericID(uitempID));
  }
  if (hWorldLocMarker != DAT_1438cce04) {
    unsigned id = hWorldLocMarker;
    AddCompileIndex(id, file);
    TESForm *form = GetFormByNumericID(id);
    TESObjectREFR *ref = form ? form->AsReference() : 0;
    if (ref) {
      RefPointer hold(ref);
      unsigned handle;
      hWorldLocMarker = *FUN_14000a8a0(&handle, ref);
    } else
      hWorldLocMarker = DAT_1438cce04;
  }
  if (hHorseLocMarker != DAT_1438cce04) {
    unsigned id = hHorseLocMarker;
    AddCompileIndex(id, file);
    TESForm *form = GetFormByNumericID(id);
    TESObjectREFR *ref = form ? form->AsReference() : 0;
    if (ref) {
      RefPointer hold(ref);
      unsigned handle;
      hHorseLocMarker = *FUN_14000a8a0(&handle, ref);
    } else
      hWorldLocMarker = DAT_1438cce04;
  }
  for (unsigned i = 0, count = UniqueNPCsA.size; i < count; ++i) {
    if (!UniqueNPCsA[i].npc || UniqueNPCsA[i].npc->HasFlag(5)) {
      UniqueNPCsA.Remove(i);
      --i;
      --count;
    } else if (UniqueNPCsA[i].editorLoc) {
      unsigned uitempint = static_cast<unsigned>(
          reinterpret_cast<uintptr_t>(UniqueNPCsA[i].editorLoc));
      AddCompileIndex(uitempint, file);
      TESForm *form = GetFormByNumericID(uitempint);
      auto &npcs = UniqueNPCsA;
      if (form && form->formType == 0x6b)
        npcs[i].editorLoc = static_cast<BGSLocation *>(form);
      else
        npcs[i].editorLoc = 0;
    }
  }
  for (unsigned i = 0, count = SpecialRefsA.size; i < count; ++i) {
    bool bremove = false;
    if (!SpecialRefsA[i].type || SpecialRefsA[i].type->HasFlag(5))
      bremove = true;
    else {
      TESForm *form = GetFormByNumericID(SpecialRefsA[i].refID);
      if (form) {
        TESObjectREFR *pref = form->AsReference();
        if (!pref || pref->HasFlag(5))
          bremove = true;
        else if (!pref->HasFlag(3) && pref->extraList->HasLocationRefType(0)) {
          unsigned lrtid = SpecialRefsA[i].type->formID;
          bremove = true;
          LocRefFunctor checker = {pref, bremove, lrtid};
          FUN_140385570(pref, &checker);
        } else
          bremove = !pref->HasLocationRefType(SpecialRefsA[i].type);
      }
    }
    if (bremove) {
      SpecialRefsA.Remove(i);
      --i;
      --count;
    }
  }
  FUN_140153d70(this, true);
}
}   // namespace f4m_14037eb30
