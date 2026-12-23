// src/f4staging/f4blk_140f50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140f501a0
namespace f4m_140f501a0 {
class Actor;
class Crime;
class ExtraDataList;
class ProcessLists;
class TESFaction;
class TESObjectREFR;
class TESBoundObject;
class TESForm;

class StopActorsRespondingToCrimeVisitor {
public:
    StopActorsRespondingToCrimeVisitor(Crime *apCrime) throw() : pCrime(apCrime) {}
    Crime *pCrime;
};

extern void FUN_140f51a80(ProcessLists const *self, StopActorsRespondingToCrimeVisitor &aVisitor) throw();
extern void FUN_140f505c0(Crime *self) throw();
extern void FUN_140f0abb0(ProcessLists *self, Crime *apCrime) throw();
extern bool FUN_140f0af10(ProcessLists *self, TESFaction *apFaction, Crime *apCrime) throw();
extern void FUN_1405a55c0(TESFaction *self, bool abVal, bool abClearCrime) throw();
extern void FUN_1405a60d0(TESFaction *self) throw();
extern bool FUN_14000ab60(void *aHandle, void *spSmartPointerOut) throw();
extern BSSimpleList<Crime *> *FUN_14008b7d0(ExtraDataList *self) throw();
extern void FUN_140e6d710(BSSimpleList<Crime *> *self, Crime *const &item, void *apDeallocateFn, void *apArg) throw();
extern void FUN_140d87870(Actor *self, bool abFlag) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *self) throw();

struct TESDataHandler {
    char pad[0x100d];
    bool bClearingData;
};
extern TESDataHandler *DAT_1458cf080;
extern ProcessLists *DAT_1458cee98;

struct PlayerCharacter {
    char pad[0xcf8];
    Crime *pResistArrestCrime;
    char pad2[0xdff - 0xd00];
    unsigned char flags;
};
extern PlayerCharacter *DAT_145aa4388;

struct BSHandleRefObject {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    void DecRefCount() throw() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject refs;
    char pad30[0x100 - 0x30];
    ExtraDataList *extraList;
};

template <class T> struct NiHolder {
    T *ptr;
    ~NiHolder() throw() {
        if (ptr)
            ptr->refs.DecRefCount();
    }
};

struct ObjectRefHandle {
    unsigned value;
};
struct ActorHandle {
    unsigned value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~BSTArray() throw() {
        Clear();
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class Crime {
public:
    ~Crime();
    void ClearActorKnowList() { FUN_140f505c0(this); }

    unsigned iRefCount;
    int ecrime;
    ObjectRefHandle hCrimetarget;
    ActorHandle hCriminal;
    bool breported;
    TESBoundObject *pObjectStolen;
    unsigned iNumberstolen;
    BSTArray<ActorHandle> pActorsknowofCrime;
    TESForm *pOwnership;
    unsigned iCrimeNumber;
    bool bguardrespond;
    unsigned iCrimeStamp;
    float fCrimeTimeStamp;
    unsigned iCrimeGoldAdded;
    TESFaction *pCrimeFaction;
};

// src: PC_PDB_2019 0x140f501a0
Crime::~Crime() {
    if (DAT_1458cf080 && !DAT_1458cf080->bClearingData) {
        StopActorsRespondingToCrimeVisitor StopActors(this);
        FUN_140f51a80(DAT_1458cee98, StopActors);
        ClearActorKnowList();
        FUN_140f0abb0(DAT_1458cee98, this);
        if (pCrimeFaction && !FUN_140f0af10(DAT_1458cee98, pCrimeFaction, this)) {
            FUN_1405a55c0(pCrimeFaction, false, false);
            FUN_1405a60d0(pCrimeFaction);
        }
        TESObjectREFR *pTarget = 0;
        FUN_14000ab60(&hCrimetarget, &pTarget);
        NiHolder<TESObjectREFR> spcrimetarget = { pTarget };
        if (spcrimetarget.ptr) {
            BSSimpleList<Crime *> *list = FUN_14008b7d0(spcrimetarget.ptr->extraList);
            if (list)
                FUN_140e6d710(list, this, 0, 0);
            Actor *actor = spcrimetarget.ptr->formType == 0x41 ? reinterpret_cast<Actor *>(spcrimetarget.ptr) : 0;
            if (actor) {
                FUN_140d87870(actor, false);
                list = FUN_14008b7d0(reinterpret_cast<TESObjectREFR *>(actor)->extraList);
                if (list)
                    FUN_140e6d710(list, this, 0, 0);
            }
        }
        if (this == DAT_145aa4388->pResistArrestCrime) {
            DAT_145aa4388->pResistArrestCrime = 0;
            DAT_145aa4388->flags &= ~4;
        }
        hCrimetarget.value = 0;
        hCriminal.value = 0;
    }
}
}   // namespace f4m_140f501a0

// @f4 0x140f50380
namespace f4m_140f50380 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() { if (lock) lock->UnlockRead(); }
};

class Actor;
template <int A, int B> class BSUntypedPointerHandle { public: uint32_t handle; BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : handle(r.handle) {} };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class Crime {
public:
    uint8_t unk00[0x28];
    struct HandleArray {
        uint32_t* data;
        uint64_t capacity;
        uint32_t size;
        uint32_t Find(const uint32_t& h) const
        {
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size; ++i)
            {
                if (found != 0xFFFFFFFF) break;
                if (data[i] == h) found = i;
            }
            return found;
        }
    } actors;
    uint8_t unk40[0x7c - 0x40];
    BSReadWriteLock lock;
    bool DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};


// src: PC_PDB_2019 0x140f50380
bool Crime::DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&lock));
    return actors.Find(ahActor.handle) != 0xFFFFFFFF;
}
}   // namespace f4m_140f50380

// @f4 0x140f505c0
namespace f4m_140f505c0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefHandle() throw() { _InterlockedIncrement(&refCount); }
  void DecRefHandle() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class AIProcess;
class ExtraDataList;
class Crime;
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData0[0x100 - 0x30];
  ExtraDataList *extraList;
  char actorData1[0x300 - 0x108];
  AIProcess *currentProcess;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefHandle();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefHandle();
      ptr = apObject;
      if (pOld)
        pOld->DecRefHandle();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned owner;
  unsigned lockCount;
};
class BSAutoWriteLock {
  BSReadWriteLock *lock;

public:
  BSAutoWriteLock(BSReadWriteLock *p) : lock(p) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class AIProcess {
public:
  Crime *GetCrimeReaction() throw();
  void SetCrimeReaction(Crime *apCrime) throw();
};
class ExtraDataList {
public:
  BSSimpleList<Crime *> *GetPlayerCrimeList() throw();
};
template <> class BSSimpleList<Crime *> {
public:
  Crime *m_item;
  BSSimpleList<Crime *> *m_pkNext;
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<Crime *> *, void *), void *apArg) throw();
};
class MemoryManager {
public:
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<Crime *> CrimeList;
static __forceinline void FreeNode(CrimeList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveCrime(CrimeList *head, Crime *ref) {
  if (head->m_pkNext || head->m_item) {
    CrimeList *node = head;
    CrimeList *previous = head;
    do {
      if (node->m_item == ref) {
        if (node == head) {
          CrimeList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}

struct ActorHandleArray {
  ActorHandle *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

class Crime {
public:
  unsigned iRefCount;
  int ecrime;
  unsigned hCrimetarget;
  ActorHandle hCriminal;
  bool breported;
  void *pObjectStolen;
  unsigned iNumberstolen;
  ActorHandleArray pActorsknowofCrime;
  void *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  float fCrimeTimeStamp;
  unsigned iCrimeGoldAdded;
  void *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  BSReadWriteLock Lock;
  void ClearActorKnowList();
};

// src: PC_PDB_2019 0x140f505c0
void Crime::ClearActorKnowList() {
  BSAutoWriteLock lock(&Lock);
  for (unsigned i = 0; i < pActorsknowofCrime.size; ++i) {
    NiPointer<Actor> spact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        pActorsknowofCrime.data[i], spact);
    if (spact) {
      if (spact->currentProcess &&
          spact->currentProcess->GetCrimeReaction() == this)
        spact->currentProcess->SetCrimeReaction(0);
      CrimeList *list = spact->extraList->GetPlayerCrimeList();
      if (list)
        RemoveCrime(list, this);
    }
  }
  iRefCount = 0;
}
}   // namespace f4m_140f505c0

// @f4 0x140f50a50
namespace f4m_140f50a50 {
// Reasoned: 1 when the state at 0x04 is 3 or 4, else 0.
struct FUN_140f50a50_Object
{
    uint32_t FUN_140f50a50() const;

    uint32_t unk00;
    int32_t  state; // 0x04
};

uint32_t FUN_140f50a50_Object::FUN_140f50a50() const
{
    bool result = false;
    int32_t s = state;
    if (s >= 3 && s <= 4)
        result = true;
    return result;
}
}   // namespace f4m_140f50a50

// @f4 0x140f50dd0
namespace f4m_140f50dd0 {
// Loads a saved record from a save-game reader: plain fields, three forms, a counted list of form IDs, and two
// fields that only exist in newer save versions.

// src: RTTI TESBoundObject
class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI TESFaction
class TESFaction : public TESForm
{
public:
    virtual ~TESFaction();
};

// The save-game reader.
class Reader_140f50dd0
{
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();
};

void FUN_140d06e20(Reader_140f50dd0* reader, void* destination, uint32_t size, uint32_t align);
void FUN_140d06bc0(Reader_140f50dd0* reader, uint32_t* value);
uint32_t FUN_140d06dc0(Reader_140f50dd0* reader);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_14001de60(Reader_140f50dd0* reader, uint32_t* formID);
void FUN_140009f10(Reader_140f50dd0* reader, uint32_t* value);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader_140f50dd0* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return FUN_140152c90(formID);
}

// A growable array of form IDs: the shared BSTArray heap block and count.
struct FormIDArray_140f50dd0
{
    BSTArrayHeapAllocator heap; // 00
    BSTArrayBase base;          // 10
};

struct Record_140f50dd0
{
    uint32_t unk00;                 // 00
    uint32_t unk04;                 // 04
    uint32_t unk08;                 // 08
    uint32_t unk0c;                 // 0C
    uint8_t unk10;                  // 10
    TESBoundObject* boundObject;    // 18
    uint32_t unk20;                 // 20
    FormIDArray_140f50dd0 formIDs;  // 28
    TESForm* form;                  // 40
    uint32_t unk48;                 // 48
    uint8_t unk4c;                  // 4C
    uint32_t unk50;                 // 50
    uint32_t unk54;                 // 54
    uint32_t unk58;                 // 58
    TESFaction* faction;            // 60
    uint8_t unk68;                  // 68
    uint16_t unk6a;                 // 6A
    uint32_t unk6c;                 // 6C
    uint32_t unk70;                 // 70
    uint8_t unk74;                  // 74
    uint32_t unk78;                 // 78
};

void FUN_140e8f200(uint32_t* field, Reader_140f50dd0* reader);
void FUN_1400265b0(FormIDArray_140f50dd0* array, uint32_t count);

void FUN_140f50dd0(Record_140f50dd0* record, Reader_140f50dd0* reader)
{
    FUN_140d06e20(reader, &record->unk00, 4, 4);
    FUN_140d06e20(reader, &record->unk04, 4, 4);
    FUN_140d06e20(reader, &record->unk10, 1, 1);
    FUN_140d06e20(reader, &record->unk20, 4, 4);
    FUN_140d06e20(reader, &record->unk48, 4, 4);
    FUN_140d06e20(reader, &record->unk4c, 1, 1);
    FUN_140d06e20(reader, &record->unk50, 4, 4);
    FUN_140e8f200(&record->unk54, reader);
    FUN_140009f10(reader, &record->unk08);
    FUN_14001de60(reader, &record->unk0c);
    record->boundObject = dynamic_cast<TESBoundObject*>(ReadForm(reader));
    record->form = ReadForm(reader);

    uint32_t count = FUN_140d06dc0(reader);
    FUN_1400265b0(&record->formIDs, count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_14001de60(reader, &((uint32_t*)record->formIDs.heap.data)[i]);

    FUN_140d06e20(reader, &record->unk58, 4, 4);
    record->faction = dynamic_cast<TESFaction*>(ReadForm(reader));
    FUN_140d06e20(reader, &record->unk68, 1, 1);
    FUN_140d06e20(reader, &record->unk6a, 2, 2);
    if (reader->GetVersion() >= 0x1B)
        FUN_140d06e20(reader, &record->unk74, 1, 1);
    if (reader->GetVersion() >= 0x22)
        FUN_140d06e20(reader, &record->unk78, 4, 4);
}
}   // namespace f4m_140f50dd0
