// src/f4staging/f4blk_140730000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14073b180
namespace f4m_14073b180 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESForm {
public:
    template <class T>
    T* As()
    {
        return formType == T::kFormType ? static_cast<T*>(this) : nullptr;
    }

protected:
    virtual ~TESForm();

private:
    uint8_t precedingFormData[0x12];
    uint8_t formType;
    uint8_t followingFormData[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MovementInterfaceID;
extern "C" const MovementInterfaceID DAT_145ad3bc0;

class MovementNodeFollowing {
public:
    virtual ~MovementNodeFollowing();
    virtual void SetFollowNode(const NiPointer<NiAVObject>& node);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual MovementNodeFollowing* QueryInterface(const MovementInterfaceID& id);

    void SetNodeFollowing();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* const& pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
    {
        T* pointer = other.object;
        RefCountPolicy::Acquire(other.object);
        object = pointer;
    }

    ~BSTSmartPointer()
    {
        T* previous = object;
        if (previous && !_InterlockedDecrement(&previous->refCount))
            delete previous;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

enum PROCESS_TYPE { kHighProcess = 0 };

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };

    PROCESS_TYPE GetCurrentProcessType() const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class BSTerrainEffect {
public:
    void SetFollowNode(NiAVObject* apFollowNode);

private:
    uint8_t precedingTarget[0x9c];
    BSPointerHandle<TESObjectREFR> hTarget;
    uint8_t precedingFollowNode[0x10];
    NiPointer<NiAVObject> spFollowNode;
};

// src: PC_PDB_2019 0x14073b180
void BSTerrainEffect::SetFollowNode(NiAVObject* apFollowNode)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    spFollowNode = apFollowNode;

    if (sptarget.get() && sptarget->As<Actor>() && spFollowNode.get()) {
        Actor* actor = sptarget->As<Actor>();
        if (actor->GetCurrentProcessType() == kHighProcess) {
            BSTSmartPointer<MovementControllerNPC> spController(actor->QMovementControllerNPC());
            if (spController.get()) {
                spController->SetNodeFollowing();
                MovementNodeFollowing* following = spController->QueryInterface(DAT_145ad3bc0);
                if (following)
                    following->SetFollowNode(spFollowNode);
            }
        }
    }
}
}   // namespace f4m_14073b180

// @f4 0x14073b670
namespace f4m_14073b670 {
// src: PC_PDB_2019 0x14073b670
class BGSLoadGameBuffer{public:void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06bc0(unsigned*);void FUN_140d06c40(char*);};void FUN_140009f10(BGSLoadGameBuffer*,unsigned*);
class TESForm{public:virtual~TESForm();};class TESObjectCELL:public TESForm{};TESForm*FUN_140152c90(unsigned);
class NiAVObject{public:virtual void slot0();virtual void DeleteThis();long refs;};class NiNode:public NiAVObject{};
template<class T>class NiPointer{public:T*p;void Assign(T*value){T*old=p;if(old!=value){if(value)_InterlockedIncrement(&value->refs);p=value;if(old&&_InterlockedDecrement(&old->refs)==0)old->DeleteThis();}}};
class BSFixedString{public:const char*data;BSFixedString(const char*);~BSFixedString();};NiAVObject*FUN_141c93980(NiNode*,const BSFixedString&,bool,bool);
struct ArrayStorage:BSTArrayHeapAllocator,BSTArrayBase{};
class BSTempEffect{public:virtual void LoadGame(BGSLoadGameBuffer*);void*f8;void*f10;TESObjectCELL*pCell;void*f20;void*f28;};
class BSTerrainEffect:public BSTempEffect{public:void*eventSink;struct Quaternion{float x,y,z,w;}Orientation;struct Point{float x,y,z;}Position;unsigned field54;ArrayStorage TerrainAdjustmentsA,DynamicAdjustmentsA;NiPointer<NiNode>spModel;struct ID{unsigned a,b,c;}ModelID;unsigned hTarget;void*spPhysWorld;unsigned uiPhysGroup,fieldac;NiPointer<NiAVObject>spFollowNode;virtual void LoadGame(BGSLoadGameBuffer*);bool FUN_14073bb00(bool);void FUN_14073aee0();void FUN_14073b180(NiAVObject*);};
void BSTerrainEffect::LoadGame(BGSLoadGameBuffer*b){BSTempEffect::LoadGame(b);b->FUN_140d06e20(&Orientation,16,4);b->FUN_140d06e20(&Position,12,4);b->FUN_140d06e20(&ModelID,12,1);char name[260];b->FUN_140d06c40(name);FUN_140009f10(b,&hTarget);unsigned id=0;b->FUN_140d06bc0(&id);TESObjectCELL*cell=dynamic_cast<TESObjectCELL*>(FUN_140152c90(id));b->FUN_140d06e20(&uiPhysGroup,4,4);pCell=cell;if(FUN_14073bb00(false)){FUN_14073aee0();NiNode*model=spModel.p;spFollowNode.Assign(FUN_141c93980(model,BSFixedString(name),true,true));FUN_14073b180(spFollowNode.p);}}
}   // namespace f4m_14073b670

// @f4 0x14073bb00
namespace f4m_14073bb00 {
class NiCloningProcess;
class NiObject : public NiRefObject {
public:
  virtual const void *GetRTTI() const;
  NiObject *Clone(NiCloningProcess &);
};
struct ModelEntry;
class NiAVObject : public NiObject {
public:
};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &other) {
    m_pObject = other.m_pObject;
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.m_pObject;
    T *previous = m_pObject;
    if (next != previous) {
      m_pObject = next;
      if (next)
        next->IncRefCount();
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

struct FileID {
  unsigned uiFile, uiExt;
};
struct ResourceID : FileID {
  unsigned uiDir;
};
struct ResourceStream;
struct ModelEntry {
  ResourceID NameID;
  volatile unsigned Ctrl;
  ResourceStream *pStream;
  ModelEntry *pNext;
  NiPointer<NiNode> Data;
  unsigned UserFlags;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head;
  ModelEntry **tail;
};
extern void FUN_14000e6f0(void *, void *);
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
struct ModelHandle;
struct ModelArgs;
struct ModelDBUtil {
  char base[0x80];
  struct EntryCache {
    char state[0x80];
    static void FUN_140197380(const ModelEntry &);
    ModelEntry *FUN_1401936c0(const ResourceID &, void (&)(const ModelEntry &));
  } ECache;
  char EStreamer[0x88500];
  __forceinline int DemandEntry(const char *, ModelEntry *, ModelHandle &,
                                const ModelArgs &, bool);
  __forceinline int Demand(const char *, const ResourceID &, ModelHandle &,
                           const ModelArgs &, bool);
};
struct IEntryDB {
  char interfaces[0x100];
};
struct ModelDatabase : IEntryDB, ModelDBUtil {
  __forceinline int Demand(const ResourceID &id, ModelHandle &arResult,
                           bool abCreateIfNotExist, const ModelArgs &args) {
    return ModelDBUtil::Demand(0, id, arResult, args, abCreateIfNotExist);
  }
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *pEntry;
  ModelHandle() : pEntry(0) {}
  ModelHandle &operator=(ModelEntry *entry) {
    if (entry != pEntry) {
      ModelEntry *previous = pEntry;
      pEntry = entry;
      if (previous) {
        ModelDatabase *db = DAT_1458cd0a0;
        if (FUN_141b6e100(previous))
          db->queue.Push(previous, 511);
      }
    }
    return *this;
  }
  ~ModelHandle() {
    ModelEntry *current = pEntry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
};
enum ENUM_LOD_MULT : int;
struct ModelArgs {
  ENUM_LOD_MULT eLODFadeMult;
  unsigned uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ModelArgs(ENUM_LOD_MULT mult = static_cast<ENUM_LOD_MULT>(0))
      : eLODFadeMult(mult), uiLoadLevel(0) {
    bPrepareAfterLoad = 1;
    bFaceGenModel = 0;
    bUseErrorMarker = 1;
    bPerformProcess = 1;
    bCreateFadeNode = 0;
    bLoadTextures = 1;
  }
};
extern int FUN_141c8df60(const char *, ModelHandle &, const ModelArgs &);

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned DAT_145c08ea0;
extern unsigned char DAT_1438488fc;
extern void FUN_1401952f0(void *table);
extern void FUN_140195230(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  FUN_140195230(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  FUN_1401952f0(this);
}

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(DAT_1436d8ca8), m_kProcessMap(DAT_1436d8cac),
        m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

struct ResourceInfo;
struct StreamHandle;
class BSEventFlag;
enum ResourceError : int;
enum SeekMode : int;
struct ResourceStream {
  virtual ~ResourceStream();
  virtual ResourceError DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual unsigned __int64 DoGetKey() const;
  virtual ResourceError DoGetInfo(ResourceInfo &);
  virtual void DoClone(StreamHandle &) const = 0;
  virtual ResourceError DoRead(void *, unsigned __int64,
                               unsigned __int64 &) const = 0;
  virtual ResourceError DoReadAt(void *, unsigned __int64, unsigned __int64,
                                 unsigned __int64 &) const;
  virtual ResourceError DoWrite(const void *, unsigned __int64,
                                unsigned __int64 &) const = 0;
  virtual ResourceError DoSeek(__int64, SeekMode, unsigned __int64 &) const = 0;
  virtual ResourceError DoSetEndOfStream();
  virtual ResourceError DoPrefetchAt(unsigned __int64, unsigned __int64,
                                     unsigned) const;
  virtual ResourceError DoStartTaggedPrioritizedRead(void *, unsigned __int64,
                                                     unsigned __int64, unsigned,
                                                     volatile unsigned *,
                                                     unsigned &,
                                                     BSEventFlag *) const;
  virtual ResourceError DoWaitTags(volatile unsigned *, unsigned,
                                   BSEventFlag *) const;
  virtual ResourceError DoPrefetchAll(unsigned) const;
  virtual bool DoGetName(BSFixedString &) const;
  unsigned totalSize;
  volatile long flags;
  unsigned DecRef() {
    long observed = flags;
    long previous, next;
    do {
      previous = observed;
      next = previous - 0x1000;
      observed = _InterlockedCompareExchange(&flags, next, previous);
    } while (observed != previous);
    return static_cast<unsigned>(next) >> 12;
  }
};
struct StreamHandle {
  ResourceStream *ptr;
  StreamHandle() : ptr(0) {}
  ~StreamHandle() {
    ResourceStream *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
extern void FUN_141b715e0(void *);
struct Reader {
  void *cursor;
  ~Reader() { FUN_141b715e0(cursor); }
};
extern ModelEntry *FUN_140196000(void *, const ResourceID &);
extern Reader FUN_141b71700();
extern bool FUN_141b72000(void *, const ResourceID &);
extern ModelEntry *FUN_14073c1e0(void *, const ResourceID &, Reader **);
enum RequestAction { NoAction, Create };
extern int FUN_141b6da10(ModelDBUtil *, const char *, ModelEntry *,
                         StreamHandle &, RequestAction &, bool);
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern const char *FUN_141b41fe0(const BSFixedString *);
extern void FUN_141c8d700(StreamHandle &, const char *, const ModelArgs &,
                          NiPointer<NiNode> &, unsigned &);
extern void FUN_141b6dca0(ModelEntry *);
class ScopedFixedString : public BSFixedString {
public:
  ScopedFixedString() { FUN_141b41ca0(this); }
  ~ScopedFixedString() { FUN_141b41e60(this); }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct BoneAdjustment;
typedef BSTArray<BoneAdjustment> AdjustmentArray;
struct EffectBoneFunctor {
  AdjustmentArray &terrain, &dynamic;
};
extern int FUN_14073c9d0(NiAVObject *, EffectBoneFunctor &);
class BSTerrainEffect {
  char effectState[0x38];
  float Orientation[4];
  NiPoint3 Position;
  AdjustmentArray TerrainAdjustmentsA, DynamicAdjustmentsA;
  NiPointer<NiNode> spModel;
  ResourceID ModelID;
  bool InitializeModel(const char *apModelName);
};

inline int ModelDBUtil::DemandEntry(const char *apNameText, ModelEntry *entry,
                                    ModelHandle &modelHandle,
                                    const ModelArgs &args,
                                    bool abSearchIfNoStream) {
  StreamHandle stream;
  RequestAction action = NoAction;
  int result = FUN_141b6da10(this, apNameText, entry, stream, action,
                             abSearchIfNoStream);
  modelHandle = entry;
  if (action == Create) {
    const char *name = apNameText;
    ScopedFixedString streamName;

    if ((!name || !*name) && stream.ptr->DoGetName(streamName))
      name = FUN_141b41fe0(&streamName);
    FUN_141c8d700(stream, name, args, entry->Data, entry->UserFlags);
    FUN_141b6dca0(entry);
  }

  return result;
}
inline int ModelDBUtil::Demand(const char *apNameText, const ResourceID &id,
                               ModelHandle &modelHandle, const ModelArgs &args,
                               bool abSearchIfNoStream) {
  int error = 1;
  ModelEntry *entry;
  if (abSearchIfNoStream)
    entry = ECache.FUN_1401936c0(id, EntryCache::FUN_140197380);
  else {
    entry = FUN_140196000(&ECache, id);
    if (!entry) {
      Reader reader = FUN_141b71700();
      if (FUN_141b72000(reader.cursor, id)) {
        Reader *source = &reader;
        entry = FUN_14073c1e0(&ECache, id, &source);
      }
    }
  }
  if (entry) {
    if (modelHandle.pEntry == entry)
      modelHandle = nullptr;
    error =
        DemandEntry(apNameText, entry, modelHandle, args, abSearchIfNoStream);
  }
  return error;
}

// src: PC_PDB_2019 0x14073bb00
bool BSTerrainEffect::InitializeModel(const char *apModelName) {
  bool success = false;
  NiPointer<NiNode> model;
  ModelHandle modelHandle;
  int error;
  if (apModelName)
    error = FUN_141c8df60(apModelName, modelHandle, ModelArgs());
  else
    error = DAT_1458cd0a0->Demand(ModelID, modelHandle, false, ModelArgs());
  const ResourceID &id = modelHandle.pEntry->NameID;
  ModelID.uiDir = id.uiDir;
  unsigned __int64 fileID =
      id.uiFile | (static_cast<unsigned __int64>(id.uiExt) << 32);
  ModelID.uiFile = static_cast<unsigned>(fileID);
  ModelID.uiExt = static_cast<unsigned>(fileID >> 32);
  model = modelHandle.pEntry->Data;
  if (!error && model) {
    NiCloningProcess cloneProcess(1.0f);
    spModel = static_cast<NiNode *>(model->Clone(cloneProcess));
    if (spModel) {
      success = true;
      EffectBoneFunctor boneSorter = {TerrainAdjustmentsA, DynamicAdjustmentsA};
      FUN_14073c9d0(spModel, boneSorter);
    }
  }
  return success;
}
}   // namespace f4m_14073bb00
