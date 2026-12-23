#include "MemoryManager.h"
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>

class BGSSaveGameBuffer {
public:
  void SaveString(const char *, unsigned);
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class IAnimationStreamWrite {
public:
  virtual ~IAnimationStreamWrite();
  virtual void WriteSubgraph();
  virtual void WriteTransform();
  virtual void WriteQuaternion();
  virtual void WriteRotation();
  virtual void WriteResource();
  virtual void WriteFloat();
  virtual bool WriteBool(const bool &) = 0;
  void Write(bool value) { WriteBool(value); }
};
class AnimationStreamSaveGame : public IAnimationStreamWrite {
public:
  AnimationStreamSaveGame(BGSSaveGameBuffer *buffer)
      : apSaveGameBuffer(buffer) {}
  virtual ~AnimationStreamSaveGame();
  virtual bool WriteBool(const bool &);
  BGSSaveGameBuffer *apSaveGameBuffer;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
  virtual ~BSAnimationGraphManager();
};
template <class T> class GraphPointer {
public:
  T *p;
  GraphPointer() : p(0) {}
  ~GraphPointer() {
    T *object = p;
    if (object && !object->DecRef())
      delete object;
  }
};
// The graph holder returns the manager through an output pointer in slot 4.
struct GraphHolderMethods {
  void *beforeGetManager[4];
  bool (*GetAnimationGraphManager)(IAnimationGraphManagerHolder *, GraphPointer<BSAnimationGraphManager> &);
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiControllerManager;
class NiNode;
class ExtraDataList;
enum BIPED_OBJECT { kFirst, kLast = 43 };
struct BIPOBJECT {
  char equipment[0x40];
  IAnimationGraphManagerHolder *spObjectGraphManager;
  void *spHitEffect;
  bool bSkinned;
};
// The second argument is the address of the single owning graph pointer.
extern bool FUN_14081d0a0(IAnimationStreamWrite &,
                          const GraphPointer<BSAnimationGraphManager> &, bool);
struct SaveBipedObjectsFunctor {
  IAnimationStreamWrite &stream;
  bool operator()(const BIPED_OBJECT &, const BIPOBJECT &object) const {
    GraphPointer<BSAnimationGraphManager> graph;
    if (IAnimationGraphManagerHolder *holder = object.spObjectGraphManager) {
      const GraphHolderMethods *methods = *reinterpret_cast<const GraphHolderMethods *const *>(holder);
      methods->GetAnimationGraphManager(holder, graph);
    }
    FUN_14081d0a0(stream, graph, true);
    return true;
  }
};

// The first traversal is inline. The first-person traversal calls ForEachBipedObject.
extern void FUN_140432c70(const BipedAnim *, const SaveBipedObjectsFunctor &);

class BipedAnim : public BSIntrusiveRefCounted {
public:
  NiNode *pRoot;
  BIPOBJECT object[44];
  ~BipedAnim();
  void Release() {
    if (DecRef() == 0) {
      this->~BipedAnim();
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
class BipedRef {
public:
  explicit BipedRef(const BipedPointer &rhs) : ptr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pPtr->uiRefCount));
  }
  BipedAnim *Get() const { return ptr; }
  ~BipedRef() {
    if (ptr)
      ptr->Release();
  }
  operator BipedAnim *() const { return ptr; }

private:
  BipedAnim *ptr;
};
struct ReferenceMethods {
  void *beforeGetBiped[161];
  const BipedPointer &(*GetBiped)(const TESObjectREFR *, bool);
};
static inline const BipedPointer &GetBiped(const TESObjectREFR *ref, bool firstPerson) {
  return (*reinterpret_cast<const ReferenceMethods *const *>(ref))->GetBiped(ref, firstPerson);
}
struct BGSSaveLoadGame {
  char state[0x360];
  unsigned flags;
};
extern const float DAT_142c4b1f0;
extern BGSSaveLoadGame *DAT_145a73360;
extern bool FUN_14081d000(const IAnimationGraphManagerHolder *,
                          IAnimationStreamWrite &, bool);
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
extern NiControllerManager *FUN_141c0f840(const NiObjectNET *);
extern const char *FUN_14008b890(const ExtraDataList *);
extern void FUN_1403f2e80(NiControllerManager *, BGSSaveGameBuffer *, float);

// The graph save is a direct base call. The holder follows the three event sinks.
struct ReferenceInterfaces {
  TESForm form;
  BSHandleRefObject handle;
  BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraph;
  BSTEventSink<BSAnimationGraphEvent> animationGraph;
  BSTEventSink<BGSInventoryListEvent::Event> inventory;
  IAnimationGraphManagerHolder graphHolder;
};

// TESObjectREFR::SaveAnimation takes the reference first. Its shared declaration omits this method.
// src: PC_PDB_2019 0x14042fde0
bool SaveAnimation(const TESObjectREFR &ref, BGSSaveFormBuffer *apSaveGameBuffer) {
  if (apSaveGameBuffer) {
    AnimationStreamSaveGame saveStream(apSaveGameBuffer);
    const ReferenceInterfaces &interfaces = reinterpret_cast<const ReferenceInterfaces &>(ref);
    if (!FUN_14081d000(&interfaces.graphHolder, saveStream,
                       (DAT_145a73360->flags & 4) != 0)) {
      NiControllerManager *manager = FUN_141c0f840(FUN_140405e50(&ref));
      apSaveGameBuffer->SaveString(FUN_14008b890(ref.spExtraList.pPtr), 0);
      FUN_1403f2e80(manager, apSaveGameBuffer, DAT_142c4b1f0);
    }

    const BipedPointer &owner = GetBiped(&ref, false);
    BipedAnim *biped = owner.pPtr;
    if (owner.pPtr)
      _InterlockedIncrement(reinterpret_cast<long*>(&biped->uiRefCount));
    {
      SaveBipedObjectsFunctor saveObjectsFunctor = {saveStream};
      if (biped) {
        const SaveBipedObjectsFunctor visit = saveObjectsFunctor;
        saveStream.Write(true);
        bool keepGoing = true;
        for (unsigned index = 0; index < 44 && keepGoing; ++index)
          keepGoing = visit(BIPED_OBJECT(index), biped->object[index]);
      } else {
        saveStream.Write(false);
      }

      BipedRef firstPerson(GetBiped(&ref, true));
      if (firstPerson && firstPerson != biped) {
        saveStream.Write(true);
        FUN_140432c70(firstPerson.Get(), saveObjectsFunctor);
      } else {
        saveStream.Write(false);
      }
    }
    if (biped)
      biped->Release();
  }
  return true;
}
