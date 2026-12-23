#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"

// Scene graph

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();

  inline void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  inline void DecRefCount() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (count == 0)
      DeleteThis();
  }

  uint32_t m_uiRefCount;
};

class NiCloningProcess;
class NiObject : public NiRefObject {
public:
  NiObject *Clone();
  NiObject *Clone(NiCloningProcess &kCloning);
};



struct MatrixRow {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  MatrixRow &operator=(const MatrixRow &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
  MatrixRow rows[3];
};
extern void FUN_141b90da0(NiMatrix3 *self, float fXAngle, float fYAngle,
                          float fZAngle);

class NiAVObject : public NiObject {
public:
  char reserved10[0x20];
  NiMatrix3 m_rotate;
  NiPoint3 m_translate;
  float m_fScale;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    T *incoming = other.m_pObject;
    if (incoming)
      incoming->IncRefCount();
    m_pObject = incoming;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *p) {
    if (m_pObject != p) {
      T *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

extern void FUN_141b97810(NiAVObject *self, struct BSFixedString &&amName);

// Strings

extern const char DAT_142c4bb83[];

struct BSFixedString {
  BSFixedString(const char *s);
  ~BSFixedString();
  const char *data;
};
extern void FUN_141b41d40(BSFixedString *self, const char *s);
extern void FUN_141b41e60(BSFixedString *self);
inline BSFixedString::BSFixedString(const char *s) { FUN_141b41d40(this, s); }
inline BSFixedString::~BSFixedString() { FUN_141b41e60(this); }

extern bool FUN_14003b0a0(void *self, const char *apString,
                          unsigned __int64 auiMaxLen);
extern void *FUN_1400395c0(void *self, const char *apString);

struct BSStringT260 {
  char m_buffer[260];
  char *m_data;
  unsigned short m_len;
  unsigned short m_maxLen;

  BSStringT260(const char *s) : m_data(0), m_len(0), m_maxLen(0) {
    FUN_14003b0a0(this, s, 0);
  }
  ~BSStringT260() {
    if (m_data)
      m_data = 0;
  }
  inline unsigned length() const {
    if (m_len == 0xffff) {
      size_t n = (size_t)-1;
      do {
        ++n;
      } while (m_data[n] != 0);
      return (unsigned)n;
    }
    return m_len;
  }
  inline void Truncate(size_t auiLength) {
    // Q14: the local copy keeps the buffer pointer as the base of the store
    size_t index = auiLength;
    if (m_data && index < length()) {
      m_data[index] = 0;
      m_len = (unsigned short)(auiLength <= 0xffff ? auiLength : 0xffff);
    }
  }
  BSStringT260 &operator+=(const char *s) {
    FUN_1400395c0(this, s);
    return *this;
  }
  const char *c_str() const { return m_data ? m_data : DAT_142c4bb83; }
};

// Model database

struct ModelEntry {
  char entryState[0x20];
  NiAVObject *model;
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
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ModelHandle(ModelHandle &&other) : entry(other.entry) { other.entry = 0; }
  ~ModelHandle() {
    ModelEntry *current = entry;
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
  ModelArgs() : eLODFadeMult(static_cast<ENUM_LOD_MULT>(0)), uiLoadLevel(0) {
    bPrepareAfterLoad = 1;
    bFaceGenModel = 0;
    bUseErrorMarker = 1;
    bPerformProcess = 1;
    bCreateFadeNode = 0;
    bLoadTextures = 1;
  }
};
extern int FUN_141c8df60(const char *, ModelHandle &, const ModelArgs &);

// Cloning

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
struct NiUpdateData {
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
  float fTime;
  void *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
};
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);

// Callees

class BSMeshCombiner;
extern unsigned FUN_14283b650(BSMeshCombiner *self, NiAVObject *apObject,
                              bool abPreserveMarkers);

class TESBoundObject {
public:
  virtual ~TESBoundObject();
};
class BGSModelMaterialSwap {
public:
  virtual ~BGSModelMaterialSwap();
};
extern bool FUN_140325830(TESBoundObject *self, bool abWarn);
extern const char *FUN_1401605e0(TESBoundObject *apObj);
extern void FUN_140052fc0(BGSModelMaterialSwap *self, NiAVObject *ap3D);

struct VisitCaptures {
  bool *combine;
  void *cap30;
  void *cap38;
  void *cap40;
};
extern void FUN_140301690(NiAVObject *obj, VisitCaptures *captures);

class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    NiPoint3 Location, Angle;
    float fScale;
  };
};
typedef BSSimpleList<BGSStaticCollection::REF_COL_DATA> RefList;

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(ModelHandle &&handle) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(ModelHandle));
    new (static_cast<ModelHandle *>(data) + index)
        ModelHandle(static_cast<ModelHandle &&>(handle));
  }
};
struct HandleArrayHolder {
  void *unk00;
  HandleArray handles;
};

struct NodeOwner {
  char reserved[0x1c0];
  HandleArrayHolder *holder;
};

struct BSTObjectArenaScrapAlloc {};
template <class T, class Alloc, unsigned Count> class BSTObjectArena {
  void *Reserve();

public:
  template <class U> void Add(const U &value) {
    void *slot = Reserve();
    if (slot)
      new (slot) T(value);
  }
};
struct lambda_f59c794cfdc9024edeac6cb1065b3371 {
  bool *useLOD;
  void *unk08;
  BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> *arena;
  bool *combine;
  BSMeshCombiner *combiner;
  NodeOwner **node;
  void *cap30;
  void *cap38;
  void *cap40;

  int operator()(TESBoundObject *apObj, RefList *apList) const;
};

typedef void (*AttachChildFn)(void *self, NiAVObject *child, bool firstAvail);
typedef const char *(*GetNameFn)(TESBoundObject *self);
typedef const char *(*GetModelFn)(BGSModelMaterialSwap *self);

// src: PC_PDB_2019 0x1402feba0
int lambda_f59c794cfdc9024edeac6cb1065b3371::operator()(TESBoundObject *apObj,
                                                        RefList *apList) const {
  ModelHandle hmodel;
  if (apList) {
    NiPointer<NiAVObject> pModel;
    BGSModelMaterialSwap *swap = 0;
    if (!*useLOD) {
      swap = dynamic_cast<BGSModelMaterialSwap *>(apObj);
      if (!swap)
        return 1;
      BSStringT260 fileName("data\\meshes\\");
      fileName += (*(GetModelFn **)swap)[7](swap);
      FUN_141c8df60(fileName.c_str(), hmodel, ModelArgs());
      pModel = hmodel.entry->model;
      if (pModel) {
        pModel = static_cast<NiAVObject *>(pModel->Clone());
        FUN_140052fc0(swap, pModel);
      }
    } else {
      if (!FUN_140325830(apObj, false))
        return 1;
      BSStringT260 lodFileName(FUN_1401605e0(apObj));
      if (lodFileName.length() > 4) {
        lodFileName.Truncate((size_t)lodFileName.length() - 4);
        lodFileName += "_lod.NIF";
        FUN_141c8df60(lodFileName.c_str(), hmodel, ModelArgs());
        pModel = hmodel.entry->model;
      }
    }
    if (pModel) {
      BSFixedString namestr((*(GetNameFn **)apObj)[58](apObj));
      FUN_141b97810(pModel, static_cast<BSFixedString &&>(namestr));
      do {
        NiUpdateData ud;
        NiCloningProcess process(apList->m_item.fScale);
        NiAVObject *copy = static_cast<NiAVObject *>(pModel->Clone(process));
        NiPointer<NiAVObject> clone(copy);
        arena->Add(clone);
        copy->m_translate = apList->m_item.Location;
        NiMatrix3 mat;
        FUN_141b90da0(&mat, apList->m_item.Angle.x, apList->m_item.Angle.y,
                      apList->m_item.Angle.z);
        copy->m_rotate = mat;
        float scale = apList->m_item.fScale;
        copy->m_fScale = scale < 0.0f ? -scale : scale;
        FUN_141ba3be0(copy, ud);
        if (*combine)
          FUN_14283b650(combiner, copy, false);
        else
          (*(AttachChildFn **)*node)[58]((void *)*node, copy, true);
        VisitCaptures captures = {combine, cap30, cap38, cap40};
        FUN_140301690(copy, &captures);
        apList = apList->m_pkNext;
      } while (apList);
      (*node)->holder->handles.Push(static_cast<ModelHandle &&>(hmodel));
    }
  }
  return 1;
}
