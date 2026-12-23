#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer_NiTexture.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
};
class NiNode;
struct BIPOBJECT {
  char parentData[0x20];
  TESModel *pPart;
  char partData[0x30];
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
  NiNode *pRoot;
  BIPOBJECT object[44];
  ~BipedAnim();
  void LoadBipedParts();
  void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
class BipedPointer : public BipedPtr {
public:
  BipedPointer(const BipedPtr &other) {
    pPtr = other.pPtr;
    if (other.pPtr)
      _InterlockedIncrement((long*)&other.pPtr->uiRefCount);
  }
  BipedPointer &operator=(const BipedPtr &other) {
    BipedAnim *value = other.pPtr, *old = pPtr;
    if (value != old) {
      if (value)
        _InterlockedIncrement((long*)&value->uiRefCount);
      pPtr = value;
      if (old && !_InterlockedDecrement((long*)&old->uiRefCount))
        delete old;
    }
    return *this;
  }
  ~BipedPointer() {
    BipedAnim *old = pPtr;
    if (old && !_InterlockedDecrement((long*)&old->uiRefCount))
      delete old;
  }
};
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0x100), RenderObjects(0), FadeNodeDepth(0) {}
};
class NiAVObject {
public:
  void Update(NiUpdateData &arData);
  struct Methods {
    void *sceneMethods[51];
    void (*UpdateWorldBound)(NiAVObject *);
  } *methods;
};
// The reference exposes both biped overloads through its primary virtual table.
struct ReferenceMethods {
  void *formAndReference[139];
  NiAVObject *(*Get3D)(TESObjectREFR *, bool);
  void *scene[2];
  bool (*IsThirdPerson)(const TESObjectREFR *);
  void *animation[18];
  const BipedPtr &(*GetBipedForView)(TESObjectREFR *, bool);
  const BipedPtr &(*GetBiped)(TESObjectREFR *);
  static const ReferenceMethods &For(const TESObjectREFR *ref) {
    return **reinterpret_cast<const ReferenceMethods *const *>(ref);
  }
};
class ReferenceView {
public:
  TESObjectREFR *ref;
  explicit ReferenceView(TESObjectREFR *r) : ref(r) {}
  const BipedPtr &GetBipedForView() const {
    const ReferenceMethods& methods = ReferenceMethods::For(ref);
    return methods.GetBipedForView(ref, methods.IsThirdPerson(ref));
  }
  NiAVObject *Get3D(bool firstPerson) const {
    return ReferenceMethods::For(ref).Get3D(ref, firstPerson);
  }
};
class ProcessLists {
public:
  void SuspendReferenceTempEffects(TESObjectREFR *apReference);
};
extern ProcessLists *DAT_1458cee98;
extern Actor *DAT_145aa4388;
// The initial scene query calls the reference implementation directly.
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
// The process tests the reset flag as a 32-bit mask.
enum RESET_3D_FLAGS : int;
extern bool FUN_140e74980(const AIProcess *, RESET_3D_FLAGS);
// Restore dismemberment on the actor after rebuilding its biped.
extern void FUN_140d9d510(Actor *);
struct BSSafeSleep {
  unsigned uiCounter;
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

template<class LockType> struct ModelLockPolicy {
  static void Lock(LockType& lock) {
    BSSafeSleep spin;
    while (_InterlockedCompareExchange((long*)&lock.uiLock, 1, 0) != 0) {
      spin.Sleep();
    }
    _mm_mfence();
  }
  static void Unlock(LockType& lock) {
    _mm_mfence();
    _InterlockedExchange((long*)&lock.uiLock, 0);
  }
};

enum ENUM_LOD_MULT : int;
namespace BSModelDB {
struct DBTraits {
  struct ArgsType {
    ENUM_LOD_MULT eLODFadeMult;
    unsigned uiLoadLevel;
    bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
        bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;

    void Init(bool firstPerson) {
      eLODFadeMult = static_cast<ENUM_LOD_MULT>(0);
      uiLoadLevel = firstPerson ? 7 : 3;
      bPrepareAfterLoad = true;
      bFaceGenModel = false;
      bUseErrorMarker = false;
      bPerformProcess = true;
      bCreateFadeNode = false;
      bLoadTextures = true;
    }
  };
};
}

namespace BSResource {
enum ErrorCode : int;
struct EntryBase {
  char NameID[12];
  unsigned Ctrl;
  void *pStream;
};
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
template<class Traits> class EntryDB;
template<class Traits, class Database> struct EntryDBTraits {
  struct CArgs;
};
template<class T, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
};
template<class T> struct EntryQueue {
  BSNonReentrantSpinLock Lock;
  T *pHead, **ppTail;
  void Push(T *apEntry) {
    BSAutoLock<BSNonReentrantSpinLock, ModelLockPolicy> guard(Lock);
    *ppTail = apEntry;
    ppTail = &apEntry->pNext;
  }
};
template<class T, unsigned N> struct EntryBucketQueue {
  EntryQueue<T> Buckets[N];
  volatile unsigned uiStep;
  EntryQueue<T> &Bucket(unsigned delay) {
    delay += uiStep;
    delay &= N - 1;
    return Buckets[delay];
  }
};
typedef EntryDB<BSModelDB::DBTraits> ModelDatabase;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDatabase>::CArgs> ModelEntry;
template<> class EntryDB<BSModelDB::DBTraits> {
public:
  char cacheAndStreamer[0x88700];
  EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
};
}

extern BSResource::ModelDatabase *DAT_1458cd0a0;
// Clearing an empty slot calls the queue insertion out of line.
extern void FUN_14000e6f0(BSResource::EntryQueue<BSResource::ModelEntry> *, BSResource::ModelEntry *);

namespace BSResource {
template<class T, class Database> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  void Clear() {
    T *old = pEntry;
    if (old) {
      pEntry = 0;
      Database *db = DAT_1458cd0a0;
      if (EntryDBBaseUtil::ReleaseEntryAction(old))
        FUN_14000e6f0(&db->ReleaseQueue.Bucket(511), old);
    }
  }
  ~RHandleType() {
    T *old = pEntry;
    if (old) {
      Database *db = DAT_1458cd0a0;
      if (EntryDBBaseUtil::ReleaseEntryAction(old))
        db->ReleaseQueue.Bucket(511).Push(old);
    }
  }
};
}

namespace BSModelDB {
typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDatabase> ModelHandle;
BSResource::ErrorCode Request(const char *apNameText, ModelHandle &arResult,
                              const DBTraits::ArgsType &arArgs, unsigned auiPriority);
}

class TESNPC {
public:
  void ReplaceRefModel(TESObjectREFR *);
  void InitParts(TESObjectREFR *apRef, const BipedPtr &aspBipedAnim, bool abForceInitDefaultWorn);
};

// src: PC_PDB_2019 0x1405b93f0
void TESNPC::ReplaceRefModel(TESObjectREFR *apRef) {
  DAT_1458cee98->SuspendReferenceTempEffects(apRef);
  BipedPointer pbiped(ReferenceMethods::For(apRef).GetBiped(apRef));
  NiAVObject *root = FUN_140405e50(apRef);
  Actor *actor = apRef->cFormType == 65 ? static_cast<Actor *>(apRef) : 0;
  int remaining = 1;
  if (apRef == DAT_145aa4388)
    remaining = 2;
  do {
    bool firstPerson = false;
    ReferenceView player(DAT_145aa4388);
    if (apRef == player.ref && remaining == 1) {
      pbiped = player.GetBipedForView();
      root = ReferenceView(DAT_145aa4388).Get3D(true);
      firstPerson = true;
    }
    BSModelDB::ModelHandle hpart[12];
    BSModelDB::DBTraits::ArgsType args;
    for (int slot = 0; static_cast<unsigned>(slot) < 12u; ++slot) {
      TESModel *part = pbiped.pPtr->object[32 + slot].pPart;
      if (part) {
        args.Init(firstPerson);
        BSModelDB::Request(part->GetModel(), hpart[static_cast<unsigned>(slot)], args, 1);
      } else {
        hpart[static_cast<unsigned>(slot)].Clear();
      }
    }
    bool force = false;
    if (actor && actor->pCurrentProcess)
      force = FUN_140e74980(actor->pCurrentProcess, static_cast<RESET_3D_FLAGS>(64));
    InitParts(apRef, pbiped, force);
    pbiped.pPtr->LoadBipedParts();
    if (root) {
      if (apRef->eModelState != 1 && actor)
        FUN_140d9d510(actor);
      root->methods->UpdateWorldBound(root);
      NiUpdateData UpdateData;
      root->Update(UpdateData);
    }
    --remaining;
  } while (remaining);
}
