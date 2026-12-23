// src/f4staging/f4blk_140670000_9_f4_mbsfixedstring-bsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x1406795c0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1406795c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[7];
  unsigned char priority;
  char queueLinks[0x20];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      delete this;
  }
};
template <class T> struct BSTSmartPointerGamebryoRefCount;
template <class T, template <class> class Policy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *value = 0) : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  operator T *() const { return ptr; }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
  void Set(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT };
extern void FUN_141ca7d50(QueuedFile *self);
extern __declspec(thread) unsigned DAT_146a8c6d4;
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
  char handles[0xd0 - sizeof(QueuedFile)];

public:
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile *parent)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      FUN_141ca7d50(spCollection.ptr);
  }
  // The inline request uses the held pointer directly after lazy allocation.
  T *operator->() {
    if (!spCollection.ptr)
      spCollection.Set(new T(ePriority, pParent));
    return spCollection.ptr;
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {};
} // namespace TESModelDB
namespace BSFaceGenDB {
namespace TRI {
class QueuedHandles : public QueuedFile {};
} // namespace TRI
} // namespace BSFaceGenDB

struct TESModel {
  void *vtable;
  BSFixedString model;
  char modelData[0x20];
};
struct TESModelTri : TESModel {};
struct BSTextureSet {
  struct Dispatch {
    void *inherited[40];
    const BSFixedString &(*GetTextureFilename)(const BSTextureSet *, int);
  } *vtable;
  const BSFixedString &GetTextureFilename(int slot) const {
    return vtable->GetTextureFilename(this, slot);
  }
};
class TESBoundObject : public TESForm {
  char boundObject[0x48];
};
struct BGSTextureSet : TESBoundObject, BSTextureSet {};
struct BGSHeadPart : TESForm {
  char fullName[16];
  TESModel model;
  char materialSwap[16];
  signed char cFlags;
  bool TestFlag(unsigned bit) const {
    return (static_cast<unsigned>(cFlags) >> bit) & 1;
  }
  int eType;
  char extraParts[24];
  BGSTextureSet *pTextureSet;
  TESModel ChargenModel;
  TESModelTri MorphsA[3];
};
struct FaceRelatedData {
  char morphData[0x60];
  BSFixedString WrinkleMapPath;
};
struct TESRace {
  char raceData[0x698];
  FaceRelatedData *faceRelatedData[2];
};
struct HeadRelatedData {
  void *hairColor, *facialHairColor;
  BGSTextureSet *faceDetails;
};
class TESActorBase : public TESForm {
  char actorBase[0x198];
};
class TESNPC : public TESActorBase {
public:
  TESRace *race;
  char appearance[0x88];
  HeadRelatedData *headRelatedData;
  char combatStyleAndData[0x20];
  TESNPC *faceNPC;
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
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits {
  struct ArgsType {
    BSFixedString WrinkleMapPath;
    unsigned uiBaseVertexCount;
    bool bHair, bOverrideBaseVertexCount;
    bool bHasWrinkleData;
  };
};
} // namespace TRI
} // namespace BSFaceGenDB
typedef BSFaceGenDB::TRI::DBTraits::ArgsType TRIArgs;
extern bool FUN_140679b20(TESNPC *);
extern void FUN_1404c3d90(const BGSTextureSet *, IO_TASK_PRIORITY, QueuedFile *,
                          bool);
extern void FUN_1405b9050(const TESNPC *, BSScrapArray<BGSHeadPart *> &);
extern void
FUN_140160c40(const TESModel *,
              BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> &,
              unsigned);
extern const BSTSmartPointer<TESModelDB::TESQueuedHandles> &
FUN_140106db0(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> *);
namespace BSModelDB { struct DBTraits { struct ArgsType; }; }
extern void FUN_1401376b0(TESModelDB::TESQueuedHandles *, TESModel *,
                          const BSModelDB::DBTraits::ArgsType &);
extern BGSTextureSet *FUN_1405b5bb0(const TESNPC *);
extern const BSTSmartPointer<BSTextureDB::QueuedHandles> &
FUN_1400eb450(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> *);
extern void FUN_141c97ef0(BSTextureDB::QueuedHandles *, const char *, bool,
                          bool, unsigned, bool, bool, bool);
enum SEX { SEX_MALE, SEX_FEMALE };
extern SEX FUN_1405a2560(const TESActorBase *);
extern const BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles> &
FUN_14067d4d0(BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles> *);
extern void FUN_14066bcb0(BSFaceGenDB::TRI::QueuedHandles *, TESModelTri *,
                          const TRIArgs &);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern bool DAT_143733ce0;
extern const BSModelDB::DBTraits::ArgsType DAT_143733e60;
extern const char *DAT_143733e70, *DAT_143733e78[];
class BSFaceGenManager {
public:
  void QueueHeadParts(TESNPC *, IO_TASK_PRIORITY, QueuedFile *);
};

// src: PC_PDB_2019 0x1406795c0
void BSFaceGenManager::QueueHeadParts(TESNPC *apNPC,
                                      IO_TASK_PRIORITY aePriority,
                                      QueuedFile *apParent) {
  MemoryContext context(0x4d);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedModels(
      aePriority, apParent);
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedTextures(
      aePriority, apParent);
  BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles> queuedTRI(
      aePriority, apParent);
  unsigned loadLevel = DAT_146a8c6d4;
  bool queueMeshes = !DAT_143733ce0 || !FUN_140679b20(apNPC);
  if (apNPC->headRelatedData && apNPC->headRelatedData->faceDetails)
    FUN_1404c3d90(apNPC->headRelatedData->faceDetails, aePriority, apParent,
                  true);
  BSScrapArray<BGSHeadPart *> headparts;
  FUN_1405b9050(apNPC, headparts);
  for (unsigned i = 0; i < headparts.size; ++i) {
    BGSHeadPart *part = headparts[i];
    if (!part || !part->model.model.QLength())
      continue;
    FUN_140160c40(&part->model, queuedTextures, loadLevel);
    if (queueMeshes)
      FUN_1401376b0(FUN_140106db0(&queuedModels), &part->model, DAT_143733e60);
    BGSTextureSet *set = part->pTextureSet;
    if (part->TestFlag(5))
      set = FUN_1405b5bb0(apNPC);
    if (!set)
      continue;
    const BSFixedString *filename = &set->GetTextureFilename(0);
    if (filename->QLength()) {
      unsigned level = DAT_146a8c6d4;
      BSTextureDB::QueuedHandles *textures = FUN_1400eb450(&queuedTextures);
      FUN_141c97ef0(textures, filename->QString(), true, false, level,
                    false, true, true);
      filename = &set->GetTextureFilename(1);
      if (filename->QLength()) {
        level = DAT_146a8c6d4;
        textures = FUN_1400eb450(&queuedTextures);
        FUN_141c97ef0(textures, filename->QString(), true, false, level,
                      false, false, true);
      }
    }
    TRIArgs md;
    // Q14: Read the texture dispatch table before initializing the request fields.
    const BSTextureSet::Dispatch *dispatch = set->vtable;
    md.uiBaseVertexCount = 0;
    md.bHair = false;
    md.bOverrideBaseVertexCount = false;
    md.bHasWrinkleData = false;
    if (dispatch->GetTextureFilename(set, 5).QLength() && part->eType == 1) {
      md.bHasWrinkleData = true;
      TESRace *race = apNPC->race;
      if (race) {
        FaceRelatedData *face = race->faceRelatedData[FUN_1405a2560(apNPC)];
        md.WrinkleMapPath = face ? face->WrinkleMapPath.QString() : 0;
      }
    }
    FUN_14066bcb0(FUN_14067d4d0(&queuedTRI), &part->MorphsA[1], md);
  }
  if (!queueMeshes) {
    TESNPC *faceNPC = apNPC;
    for (TESNPC *next = faceNPC->faceNPC; next; next = next->faceNPC)
      faceNPC = next;
    for (unsigned i = 0; i < 3; ++i) {
      char path[260];
      FUN_1400431d0(path, sizeof(path), "%s\\%08X%s", DAT_143733e70,
                    faceNPC->iFormID, DAT_143733e78[i]);
      unsigned level = DAT_146a8c6d4;
      FUN_141c97ef0(queuedTextures.operator->(), path, false, false, level,
                    false, i == 0, true);
    }
  }
}
}   // namespace f4m_1406795c0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
