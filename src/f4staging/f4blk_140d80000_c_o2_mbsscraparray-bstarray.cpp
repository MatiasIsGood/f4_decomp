// src/f4staging/f4blk_140d80000_c_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140d8ca80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d8ca80 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class TESPackage;
class Calendar;
class PackageList {};
class BSReadWriteLock {
public:
  unsigned writerThread;
  volatile unsigned lockCount;
};
struct BaseExtraList {
  void *head, *tail, *presence;
};
struct ExtraDataList {
  void *handle;
  BaseExtraList list;
  BSReadWriteLock lock;
  bool HasExtra(unsigned char type);
};
class TESObjectREFR;
class Actor;
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage *pPackage;
  } CurrentPackage;
};
struct PackageDating {
  int iHour, iDay, iMonth, iYear;
};
class TESAIForm : public BaseFormComponent {
public:
  char AIData[0x10];
  PackageList AIPackList;
};
struct TESActorBase {
  char formComponents[0xf8];
  TESAIForm aiForm;
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xe0 - sizeof(TESForm)];
  TESActorBase *pObjectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x1f8];
  AIProcess *pCurrentProcess;
  void GetMissedPacks(BSScrapArray<TESPackage *> &arMissedA) const throw();
};
extern Calendar *DAT_1458d0ac0;
extern float FUN_140d1dae0(const Calendar *);
extern int FUN_140e29200(const AIProcess *);
extern int FUN_140e29210(const AIProcess *);
extern int FUN_140e29220(const AIProcess *);
extern signed char FUN_140d1dac0(const Calendar *);
extern int FUN_140d1daa0(const Calendar *);
extern unsigned FUN_140d1d9f0(const Calendar *);
extern bool FUN_14071c7d0(TESPackage *);
extern TESPackage *FUN_14008b6a0(const ExtraDataList *);
extern void FUN_141b10930(BSReadWriteLock *);
extern bool FUN_140080710(const BaseExtraList *, unsigned char);
extern void FUN_141b10bf0(BSReadWriteLock *);
extern void FUN_1400987f0(const ExtraDataList *, void *);
extern void FUN_140725df0(const PackageList *, void *);
extern TESObjectREFR *FUN_140481000(const TESObjectREFR *, void *);
extern int FUN_140d1dbe0(const Calendar *);
extern void FUN_140dba630(const Actor *, BSScrapArray<TESPackage *> &,
                          BSScrapArray<TESPackage *> &, PackageDating,
                          const PackageDating &, int, TESObjectREFR *);
extern TESPackage *FUN_140e2a710(AIProcess *);
extern void FUN_140df1d50(void *, unsigned, unsigned);
extern const void *DAT_142d40a10[], *DAT_142d40a20[];
struct AddPackagesToListFunc {
  const void **vtable;
  BSScrapArray<TESPackage *> *packages;
};
struct AliasAddPackagesToListFunc {
  const void **vtable;
  BSScrapArray<TESPackage *> *packages;
  TESPackage *current;
  bool found;
};

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &lock) : pLock(&lock) { FUN_141b10930(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      FUN_141b10bf0(pLock);
  }
};
__forceinline bool ExtraDataList::HasExtra(unsigned char type) {
  BSAutoReadLock guard(lock);
  return FUN_140080710(&list, type);
}

// src: PC_PDB_2019 0x140d8ca80
void Actor::GetMissedPacks(BSScrapArray<TESPackage *> &arMissedA) const
    throw() {
  int hour = static_cast<int>(FUN_140d1dae0(DAT_1458d0ac0));
  TESAIForm *ai = pObjectReference ? &pObjectReference->aiForm : 0;
  if (!ai)
    return;
  BSScrapArray<TESPackage *> AllA;
  PackageDating startDate, endDate;
  AIProcess *process = pCurrentProcess;
  startDate.iDay = FUN_140e29200(process);
  startDate.iMonth = FUN_140e29210(process);
  startDate.iYear = FUN_140e29220(process);
  startDate.iHour = hour;
  endDate.iDay = FUN_140d1dac0(DAT_1458d0ac0);
  endDate.iHour = static_cast<int>(FUN_140d1dae0(DAT_1458d0ac0));
  endDate.iMonth = FUN_140d1daa0(DAT_1458d0ac0);
  endDate.iYear = FUN_140d1d9f0(DAT_1458d0ac0);
  bool visit = true;
  if (pCurrentProcess) {
    TESPackage *current = pCurrentProcess->CurrentPackage.pPackage;
    if (!current || FUN_14071c7d0(current))
      current = FUN_14008b6a0(spExtraList);
    if (current) {
      bool hasAliases = spExtraList->HasExtra(0x88);
      if (hasAliases) {
        AliasAddPackagesToListFunc aliasFunc = {DAT_142d40a20, &AllA, current,
                                                false};
        FUN_1400987f0(spExtraList, &aliasFunc);
        visit = !aliasFunc.found;
      }
    }
  }
  if (visit) {
    AddPackagesToListFunc func = {DAT_142d40a10, &AllA};
    FUN_140725df0(&ai->AIPackList, &func);
  }
  Calendar *calendar = DAT_1458d0ac0;
  FUN_140dba630(this, AllA, arMissedA, startDate, endDate,
                FUN_140d1dbe0(calendar), FUN_140481000(this, 0));
  TESPackage *running = 0;
  if (pCurrentProcess)
    running = FUN_140e2a710(pCurrentProcess);
  int found = -1;
  for (unsigned i = 0; i < arMissedA.size && found == -1; ++i)
    if (static_cast<TESPackage **>(arMissedA.data)[i] == running)
      found = i;
  if (found != -1)
    FUN_140df1d50(&arMissedA, found, 1);
}
}   // namespace f4m_140d8ca80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
