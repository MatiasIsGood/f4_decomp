// src/f4staging/f4blk_1401c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiPoint4.h"

// @f4 0x1401c15b0
namespace f4m_1401c15b0 {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_1401c1650 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401c1650 {
    char pad00[0x20];
    BSHandleRefObject_1401c1650 handleRef;
};

template <class T>
struct NiPointer_1401c1650 {
    T* m_pObject;

    ~NiPointer_1401c1650() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401c1650* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct TESForm_1401c1650 {
    char pad00[0x1a];
    uint8_t cFormType;
};

struct BIPOBJECT_1401c1650 {
    TESForm_1401c1650* parent;
    char pad08[0x50];
};

struct BipedAnim_1401c1650 {
    char pad00[0x10];
    BIPOBJECT_1401c1650 object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t actorRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_1401c1650*& out) throw();
// TESObjectREFR::GetBodyObject
int FUN_1403f5f00(TESObjectREFR_1401c1650* ref) throw();

BIPOBJECT_1401c1650* FUN_1401c15b0(BipedAnim_1401c1650* self) {
    BIPOBJECT_1401c1650* result = 0;
    TESObjectREFR_1401c1650* pRef = 0;
    FUN_14000ab60(self->actorRef, pRef);
    NiPointer_1401c1650<TESObjectREFR_1401c1650> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? FUN_1403f5f00(spactorRef.m_pObject) : -1;
    BIPOBJECT_1401c1650* body = index != -1 ? &self->object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1401c15b0

// @f4 0x1401c1650
namespace f4m_1401c1650 {
// addr: 0x1401c1650
// src: Fallout 4 PC_PDB_2019 0x1401c1650 (BipedAnim::GetBodyObject); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_1401c1650 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401c1650 {
    char pad00[0x20];
    BSHandleRefObject_1401c1650 handleRef;
};

template <class T>
struct NiPointer_1401c1650 {
    T* m_pObject;

    ~NiPointer_1401c1650() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401c1650* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct TESForm_1401c1650 {
    char pad00[0x1a];
    uint8_t cFormType;
};

struct BIPOBJECT_1401c1650 {
    TESForm_1401c1650* parent;
    char pad08[0x50];
};

struct BipedAnim_1401c1650 {
    char pad00[0x10];
    BIPOBJECT_1401c1650 object[44];
    char pad1e50[0x1e50 - 0x10 - 44 * 0x58];
    uint32_t actorRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_1401c1650*& out) throw();
// TESObjectREFR::GetBodyObject
int FUN_1403f5f60(TESObjectREFR_1401c1650* ref) throw();

BIPOBJECT_1401c1650* FUN_1401c1650(BipedAnim_1401c1650* self) {
    BIPOBJECT_1401c1650* result = 0;
    TESObjectREFR_1401c1650* pRef = 0;
    FUN_14000ab60(self->actorRef, pRef);
    NiPointer_1401c1650<TESObjectREFR_1401c1650> spactorRef;
    spactorRef.m_pObject = pRef;
    int index = spactorRef.m_pObject ? FUN_1403f5f60(spactorRef.m_pObject) : -1;
    BIPOBJECT_1401c1650* body = index != -1 ? &self->object[index] : 0;
    if (index == -1 || (body->parent && body->parent->cFormType == 0x1d)) {
        result = body;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1401c1650

// @f4 0x1401c1720
namespace f4m_1401c1720 {
class NiNode : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset(T* ptr) {
        if (m_pObject != ptr) {
            T* old = m_pObject;
            if (ptr) ptr->IncRefCount();
            m_pObject = ptr;
            if (old) old->DecRefCount();
        }
    }
};
class TESModel {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel() throw();
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *) throw();
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *) throw();

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() throw() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(3), priority(0) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int FUN_141c8df60(const char *, void *, void *) throw();


extern BSSpinLock DAT_1458d4b30;
extern const char DAT_142c4bb83[];
class TESObjectARMA;
struct ModelHandleList { ModelHandle* head; };
struct BIPOBJECT {
    char parentAndInstanceData[0x18];
    TESObjectARMA* armorAddon;
    TESModel* part;
    void* skinTexture;
    NiNode* partClone;
    ModelHandleList modelHandles;
    char bufferedState[0x18];
};
enum BIPED_OBJECT : int;
class BipedAnim {
public:
    unsigned refCount;
    NiNode* pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
    void LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw();
};
struct ModelPath {
    char buffer[260];
    char* text;
    unsigned short length, capacity;
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut.reset(static_cast<T *>(rEntry.pObject));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut.reset(0);
    }
  } else {
    spSmartPointerOut.reset(0);
  }
  return spSmartPointerOut.m_pObject != 0;
}



extern int FUN_140d74610(Actor const*) throw();
extern TESModel* FUN_14032f190(TESObjectARMA*, int) throw();
extern bool FUN_14003b0a0(void*, const char*, size_t) throw();
extern void* FUN_1400395c0(void*, const char*) throw();
extern void* FUN_1401c7940(void*, void*) throw();
extern void FUN_1401c81a0(void*, void*) throw();

// src: PC_PDB_2019 0x1401c1720
void BipedAnim::LoadFaceBonesModel(BIPED_OBJECT aBipedObject, NiPointer<NiNode>& aspModel) throw() {
    aspModel.reset(0);
    BSAutoLock<BSSpinLock> lock(DAT_1458d4b30);
    BIPOBJECT& part = object[aBipedObject];
    TESObjectARMA* addon = part.armorAddon;
    if (addon) {
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (spactorRef.m_pObject) {
            Actor* actor = spactorRef.m_pObject->cFormType == 65 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (actor) {
                TESModel* model = FUN_14032f190(addon, FUN_140d74610(actor));
                if (model) {
                    ModelPath fullFaceBonesPath;
                    fullFaceBonesPath.text = 0;
                    fullFaceBonesPath.length = fullFaceBonesPath.capacity = 0;
                    FUN_14003b0a0(&fullFaceBonesPath, "Meshes\\", 0);
                    FUN_1400395c0(&fullFaceBonesPath, model->GetModel());
                    ModelHandle hres;
                    ModelArgs args;
                    if (!FUN_141c8df60(fullFaceBonesPath.text ? fullFaceBonesPath.text : DAT_142c4bb83, &hres, &args)) {
                        FUN_1401c7940(&aspModel, &hres.entry->model);
                        FUN_1401c81a0(&part.modelHandles, &hres);
                    }
                }
            }
        }
    }

}
}   // namespace f4m_1401c1720

// @f4 0x1401c1980
namespace f4m_1401c1980 {
struct Target1401c1980;
// Apply (argument, flags) to the slot's target.
bool FUN_14081d3f0(Target1401c1980* target, void* argument, uint32_t flags);

// One 0x58-byte slot; its target at +0x40.
struct Slot1401c1980 {
    char pad00[0x40];
    Target1401c1980* target;  // 40
    char pad48[0x10];
};

struct Slots1401c1980 {
    char pad00[0x10];
    Slot1401c1980 slots[1];  // 10

    bool FUN_1401c1980(int32_t index, void* argument, uint32_t flags);
};

// Forward to slot `index`'s target, or false when it has none.
bool Slots1401c1980::FUN_1401c1980(int32_t index, void* argument, uint32_t flags)
{
    Slot1401c1980* slot = &slots[index];
    if (slot != NULL && slot->target != NULL)
    {
        return FUN_14081d3f0(slot->target, argument, flags);
    }
    return false;
}
}   // namespace f4m_1401c1980

// @f4 0x1401c19b0
namespace f4m_1401c19b0 {
// An 0x58-byte entry with a target at +0x40.
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* target;
    uint64_t unk48;
    uint64_t unk50;
};

struct EntryTable {
    uint64_t unk00;
    uint64_t unk08;
    Entry entries[1];
};

bool FUN_14081d410(void* target, void* argument, float value);

// FUN_1401c19b0: forwards to the target of an indexed entry, or fails when there is none.  src: reasoned name (placeholder kept)
bool FUN_1401c19b0(EntryTable* table, int index, void* argument, float value)
{
    Entry* entry = &table->entries[index];
    if (entry && entry->target)
        return FUN_14081d410(entry->target, argument, value);
    return false;
}
}   // namespace f4m_1401c19b0

// @f4 0x1401c19e0
namespace f4m_1401c19e0 {
class NiNode;
class NiAVObject;
class BSGeometry;
struct NiRTTI {
  const char *pName;
  const NiRTTI *pBaseRTTI;
};
extern const NiRTTI DAT_146721a10;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  __forceinline bool IsKindOf(const NiRTTI *apRTTI) const {
    for (const NiRTTI *pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI) {
      if (pRTTI == apRTTI)
        return true;
    }
    return false;
  }
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0)
      DeleteThis();
  }
  virtual void ObjectSlot003();
  virtual NiNode *AsNode();
  virtual void ObjectSlot005();
  virtual void ObjectSlot006();
  virtual void ObjectSlot007();
  virtual BSGeometry *AsGeometry();
  virtual void ObjectSlot009();
  virtual void ObjectSlot010();
  virtual void ObjectSlot011();
  virtual void ObjectSlot012();
  virtual void ObjectSlot013();
  virtual void ObjectSlot014();
  virtual void ObjectSlot015();
  virtual void ObjectSlot016();
  virtual void ObjectSlot017();
  virtual void ObjectSlot018();
  virtual void ObjectSlot019();
  virtual void ObjectSlot020();
  virtual void ObjectSlot021();
  virtual void ObjectSlot022();
  virtual void ObjectSlot023();
  virtual void ObjectSlot024();
  virtual void ObjectSlot025();
  virtual void ObjectSlot026();
  virtual void ObjectSlot027();
  virtual void ObjectSlot028();
  virtual void ObjectSlot029();
  virtual void ObjectSlot030();
  virtual void ObjectSlot031();
  virtual void ObjectSlot032();
  virtual void ObjectSlot033();
  virtual void ObjectSlot034();
  virtual void ObjectSlot035();
  virtual void ObjectSlot036();
  virtual void ObjectSlot037();
  virtual void ObjectSlot038();
  virtual void ObjectSlot039();
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  bool operator!=(const NiPointer &aRhs) const {
    return m_pObject != aRhs.m_pObject;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiObjectNET : public NiObject {
public:
  char netData[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void AVObjectSlot040();
  virtual void AVObjectSlot041();
  virtual void AVObjectSlot042();
  virtual void AVObjectSlot043();
  virtual void AVObjectSlot044();
  virtual void SetAppCulled(bool abCulled);
  virtual void AVObjectSlot046();
  virtual void AVObjectSlot047();
  virtual void AVObjectSlot048();
  virtual void AVObjectSlot049();
  virtual void AVObjectSlot050();
  virtual void AVObjectSlot051();
  virtual void AVObjectSlot052();
  virtual void AVObjectSlot053();
  virtual void AVObjectSlot054();
  virtual void AVObjectSlot055();
  virtual void AVObjectSlot056();
  virtual void AVObjectSlot057();
  NiNode *GetParent() const { return m_pParent; }
  NiNode *m_pParent;
  char transform[0x6c - 0x30];
  float fLocalScale;
  char avData[0x120 - 0x70];
};
template <class T> class NiTNewInterface {};
template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  void UpdateSize() {
    while (m_usSize > 0) {
      if (m_pBase[m_usSize - 1] != T(0))
        break;
      m_usSize--;
    }
  }
  T &GetAt(size_t i) { return m_pBase[i]; }
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  virtual void NodeSlot059();
  virtual void NodeSlot060();
  virtual void DetachChild(NiAVObject *apChild);
  NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>
      children;
};

struct SkinInstance {
  void *dispatch;
  void *referenceData;
  NiAVObject **bones;
  unsigned capacity;
  unsigned used;
  unsigned count;
  char skinState[0x48 - 0x24];
  NiNode *rootParent;
  bool empty() const { return count == 0; }
  NiAVObject **begin() const { return empty() ? 0 : bones; }
  NiAVObject **end() const { return empty() ? 0 : bones + count; }
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x20];
  SkinInstance *skinInstance;
};
struct BoneVisitor {
  NiNode *&skeleton;
  SkinInstance *&skin;
  unsigned &index;
};
extern int FUN_1401c51e0(BoneVisitor *, NiAVObject **);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void FUN_141b114b0(BSScrapArrayAllocator *);
struct ScratchBones : BSScrapArrayAllocator, BSTArrayBase {};
struct Functor {
  const void *dispatch;
  BSScrapArrayAllocator *allocator;
};
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
class BipedAnim {
public:
  static void AttachToSkeleton(NiNode *, NiAVObject *, NiNode *, bool);
};
// src: PC_PDB_2019 0x1401c19e0
void BipedAnim::AttachToSkeleton(NiNode *apSkeleton, NiAVObject *apSkin,
                                 NiNode *apParentNode, bool abShowWarnings) {
  if (!apSkin)
    return;
  NiNode *node = apSkin->AsNode();
  if (apSkin->AsGeometry()) {
    SkinInstance *pskin = static_cast<BSGeometry *>(apSkin)->skinInstance;
    if (pskin) {
      unsigned m = 0;
      BoneVisitor visitor = {apSkeleton, pskin, m};
      NiAVObject **first = pskin->begin();
      NiAVObject **end = pskin->end();
      for (; first != end; ++first)
        if (FUN_1401c51e0(&visitor, first) != 1)
          break;
      if (apParentNode) {
        pskin->rootParent = apParentNode;
        if (!apSkin->m_pParent)
          apParentNode->AttachChild(apSkin, true);
      }
    }
  }
  bool warned = false;
  if (!node)
    return;
  node->children.Compact();
  node->children.UpdateSize();
  unsigned count = node->children.m_usSize;
  ScratchBones TempBoneArray;
  TempBoneArray.heap = 0;
  TempBoneArray.data = 0;
  TempBoneArray.capacity = 0;
  FUN_141b10d00(&TempBoneArray);
  {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(&TempBoneArray);
    FUN_141b10d50(&TempBoneArray, alloc, count, sizeof(NiPointer<NiAVObject>));
  }
  for (unsigned i = 0; i < node->children.m_usSize; ++i) {
    NiAVObject *child = node->children.GetAt(i);
    if (!child)
      continue;
    NiNode *childNode = child->AsNode();
    if (node->IsKindOf(&DAT_146721a10) && childNode) {
      AttachToSkeleton(apSkeleton, child, apParentNode, true);
      continue;
    }
    if (!child->AsGeometry()) {
      if (!warned && childNode && static_cast<NiNode *>(child)->children.m_usESize)
        warned = true;
      Functor alloc = {DAT_142c49db8, &TempBoneArray};
      unsigned slot = TempBoneArray.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(alloc),
          TempBoneArray.capacity, sizeof(NiPointer<NiAVObject>));
      alloc.dispatch = DAT_142c496c8;
      if (slot != -1)
        new (static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data) + slot)
            NiPointer<NiAVObject>(child);
      node->DetachChild(child);
    } else
      AttachToSkeleton(apSkeleton, child, apParentNode, abShowWarnings);
  }
  node->children.Compact();
  node->children.UpdateSize();
  if (TempBoneArray.data) {
    NiPointer<NiAVObject> *p =
        static_cast<NiPointer<NiAVObject> *>(TempBoneArray.data);
    unsigned boneCount = TempBoneArray.size;
    if (boneCount != 0) {
      for (size_t n = boneCount; n; --n, ++p)
        p->~NiPointer();
    }
    FUN_141b114b0(&TempBoneArray);
    TempBoneArray.size = 0;
  }
  FUN_141b10fc0(&TempBoneArray);
}
}   // namespace f4m_1401c19e0

// @f4 0x1401c1d50
namespace f4m_1401c1d50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;
class BSGeometry;
class NiRTTI;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiProperty;
class NiAVObject;

// Stand-in for NiAVObject (inherits NiRefObject -> NiObject -> NiObjectNET; PC_PDB_2019 size 0x120).
class NiAVObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)
    virtual const NiNode* IsNodeConst() const;      // +0x18 (slot 3)
    virtual NiNode* IsNode();                       // +0x20 (slot 4)
    virtual void* IsSwitchNode();                   // +0x28 (slot 5)
    virtual void* IsFadeNode();                     // +0x30 (slot 6)
    virtual void* IsMultiBoundNode();               // +0x38 (slot 7)
    virtual BSGeometry* IsGeometry();               // +0x40 (slot 8)

    BSFixedString m_kName;                          // +0x10 (NiObjectNET)
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    NiNode* m_pkParent;                             // +0x28 (NiAVObject)
    NiTransform m_kLocal;                           // +0x30
    NiTransform m_kWorld;                           // +0x70
    NiPoint4 m_kWorldBound;                         // +0xb0
    NiTransform m_kPreviousWorld;                   // +0xc0
    NiCollisionObject* m_spCollisionObject;         // +0x100
    uint64_t m_uFlags;                              // +0x108
    uint64_t uiUserData;                            // +0x110
    float fFadeAmount;                              // +0x118
    uint8_t eMultType;                              // +0x11c
    uint8_t cMeshLODFadingLevel;                    // +0x11d
    uint8_t ucCurrentMeshLODLevel;                  // +0x11e
    uint8_t ucPreviousMeshLODLevel;                 // +0x11f
};

// Stand-in for NiTObjectArray<NiPointer<NiAVObject>> (PC_PDB_2019 size 0x18).
class NiAVObjectChildArray {
public:
    virtual ~NiAVObjectChildArray();
    NiAVObject** m_pBase;                           // +0x08 (+0x128 in NiNode)
    uint16_t m_usMaxSize;                           // +0x10 (+0x130 in NiNode)
    uint16_t m_usSize;                              // +0x12 (+0x132 in NiNode)
    uint16_t m_usESize;                             // +0x14 (+0x134 in NiNode)
    uint16_t m_usGrowBy;                            // +0x16 (+0x136 in NiNode)

    uint32_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

// Stand-in for NiNode (PC_PDB_2019 size 0x140).
class NiNode : public NiAVObject {
public:
    NiAVObjectChildArray m_kChildren;               // +0x120
    uint32_t DirtyState;                            // +0x138
    float fMeshLODFadeAmount;                       // +0x13c

    template <class TFunctor>
    BSContainer::ForEachResult ForEachChild(const TFunctor& arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; eResult == BSContainer::kContinue && i < m_kChildren.GetSize(); ++i) {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild) {
                eResult = arFunctor(pChild);
            }
        }
        return eResult;
    }
};

// Const iterator wrapper over BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
struct BSTArrayBoneConstIterator {
    const T* pItem;
    explicit BSTArrayBoneConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayBoneConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayBoneConstIterator& operator++() { ++pItem; return *this; }
    const T& operator*() const { return *pItem; }
};

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayBegin(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data));
}

template <class T>
inline BSTArrayBoneConstIterator<T> BoneArrayEnd(const BSTArray<T, BSTArrayHeapAllocator>& arArray) {
    return BSTArrayBoneConstIterator<T>(!arArray.size ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

template <class T, class TFunctor>
inline BSContainer::ForEachResult ForEachBoneArray(
    const BSTArray<T, BSTArrayHeapAllocator>& arArray,
    const TFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArrayBoneConstIterator<T> it = BoneArrayBegin(arArray), itEnd = BoneArrayEnd(arArray); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

namespace BSSkin {
// Stand-in for BSSkin::Instance (inherits NiObject/NiRefObject; BoneArray at +0x10).
class Instance : public NiRefObject {
public:
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> BoneArray;   // +0x10
};
}

// Stand-in for BSGeometry (spSkinInstance at +0x140).
class BSGeometry : public NiAVObject {
public:
    NiPoint4 kModelBound;                           // +0x120
    NiProperty* spProperty0;                        // +0x130
    NiProperty* spProperty1;                        // +0x138
    BSSkin::Instance* spSkinInstance;               // +0x140
};

struct AddMissingBoneClosure;

// Inner lambda body (0x1401c5350): adds a bone missing from apSkeleton using apParentNode and increments m.
BSContainer::ForEachResult FUN_1401c5350(const AddMissingBoneClosure* apClosure, NiAVObject* const& arBone);

struct AddMissingBoneClosure {
    NiNode*& rpSkeleton;
    NiNode*& rpParentNode;
    uint32_t& rm;

    AddMissingBoneClosure(NiNode*& arpSkeleton, NiNode*& arpParentNode, uint32_t& arm)
        : rpSkeleton(arpSkeleton), rpParentNode(arpParentNode), rm(arm) {}

    BSContainer::ForEachResult operator()(NiAVObject* const& arBone) const {
        return FUN_1401c5350(this, arBone);
    }
};

class BipedAnim {
public:
    static void AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode);
};

// src: PC_PDB_2019 0x1401c1d50
// Walks a skinned scene-graph subtree, adding any skin bones missing from apSkeleton, then recurses into children.
void BipedAnim::AddMissingBones(NiNode* apSkeleton, NiAVObject* apSkin, NiNode* apParentNode)
{
    if (apSkin) {
        NiNode* pNode = apSkin->IsNode();
        BSGeometry* pGeometry = apSkin->IsGeometry();
        if (pGeometry) {
            BSSkin::Instance* pSkin = pGeometry->spSkinInstance;
            if (pSkin) {
                uint32_t m = 0;
                ForEachBoneArray(pSkin->BoneArray, AddMissingBoneClosure(apSkeleton, apParentNode, m));
            }
        }
        if (pNode) {
            pNode->ForEachChild([&](NiAVObject* apChild) -> BSContainer::ForEachResult {
                AddMissingBones(apSkeleton, apChild, apParentNode);
                return BSContainer::kContinue;
            });
        }
    }
}
}   // namespace f4m_1401c1d50
