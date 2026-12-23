// src/f4staging/f4blk_1401e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"

// @f4 0x1401e4420
namespace f4m_1401e4420 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1
    };
}

class BShkbAnimationGraph;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace RagdollSystemUtils {
    struct HasRagdollFunctor {
        bool bSuccess;
        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph);
    };
}

struct GraphSmallArray {
    uint32_t capacity;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>* heapData;
    BSTArrayBase count;

    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>* GetData() {
        return (capacity & 0x80000000)
            ? reinterpret_cast<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>*>(&heapData)
            : heapData;
    }
};

class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    void* unk00;
    void* unk08;
    void* unk10[3];
    void* unk28[3];
    GraphSmallArray spGraphA;
    void* unk58[13];
    uint32_t unkC0;
    uint32_t unkC4;
    BSSpinLock slUpdateLock;
};

struct TagScope {
    uint32_t saved;
    TagScope(uint32_t val) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = val; }
    ~TagScope() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x1401e4420
template <>
void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>(RagdollSystemUtils::HasRagdollFunctor& arFunctor)
{
    TagScope tag(0x73);
    BSAutoLock<BSSpinLock> guard(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t index = 0; index < spGraphA.count.size && result == BSContainer::kContinue; ++index) {
        result = arFunctor(spGraphA.GetData()[index]);
    }
}
}   // namespace f4m_1401e4420

// @f4 0x1401e4550
namespace f4m_1401e4550 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408211c0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_1401e4550(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408211c0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_1401e4550

// @f4 0x1401e4680
namespace f4m_1401e4680 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408026b0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_1401e4680(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408026b0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_1401e4680

// @f4 0x1401e4af0
namespace f4m_1401e4af0 {
class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};



extern char DAT_1458def68[];
void FUN_141b41fc0(void*, const BSFixedString&);

void FUN_1401e4af0()
{
	FUN_141b41fc0(DAT_1458def68, BSFixedString((const char*)0));
}
}   // namespace f4m_1401e4af0

// @f4 0x1401e4b30
namespace f4m_1401e4b30 {
extern BSFixedString DAT_1458def68;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *get() const { return m_pObject; }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
  }
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  NiPointer(T *p) : m_pObject(p) { Acquire(p); }
  ~NiPointer() { Release(m_pObject); }
};
class NiExtraData : public NiRefObject {
public:
  BSFixedString name;
};
struct SplatterData {
  float elapsed, duration, alpha;
  unsigned count;
};
class BSSplatterExtraData : public NiExtraData {
public:
  SplatterData data;
};
class NiObjectNET : public NiRefObject {
public:
  NiExtraData *GetExtraData(const BSFixedString &) const;
};
class NiUpdateData;
class NiAVObject : public NiObjectNET {
public:
  void Update(NiUpdateData &);
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : time(t), camera(0), flags(f), renderObjects(0), fadeNodeDepth(0) {}
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x120 - 0x10];
  struct Children {
    void *vtable;
    NiPointer<NiAVObject> *base;
    unsigned short maxSize, size;
    NiPointer<NiAVObject> const &GetAt(unsigned i) const { return base[i]; }
  } children;
  void DetachChildAt(unsigned i) {
    struct Dispatch {
      void *earlierSlots[63];
      void (*detachChildAt)(NiNode *, unsigned);
    };
    (*reinterpret_cast<Dispatch **>(this))->detachChildAt(this, i);
  }
};
class ScreenSplatterTextureManager {
public:
  void Update();
};
class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &);
};
extern bool DAT_1458def50;
extern unsigned DAT_1458def54;
extern NiPointer<NiNode> DAT_1458def90;
extern float DAT_145b5b6d0, DAT_1437280e8, DAT_1467230ac, DAT_1437281a8, DAT_1438c82f4,
    DAT_1437281d8, DAT_1438c82f8;
class ScreenSplatter {
public:
  static void Update();
};
// src: PC_PDB_2019 0x1401e4b30
void ScreenSplatter::Update() {
  if (DAT_1458def50) {
    const float delta = DAT_145b5b6d0;
    const unsigned count = DAT_1458def90->children.size;
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().Update();
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = DAT_1458def90->children.GetAt(i);
      if (child) {
        BSSplatterExtraData *extra =
            static_cast<BSSplatterExtraData *>(child->GetExtraData(DAT_1458def68));
        extra->data.elapsed += delta;
        if (extra->data.elapsed >= extra->data.duration) {
          DAT_1458def54 -= extra->data.count;
          NiPointer<NiRefObject> sp(DAT_1458def90->children.GetAt(i).get());
          DAT_1458def90->DetachChildAt(i);
          NiObjectGarbage::Add(sp);
        } else {
          if (extra->data.elapsed / extra->data.duration >= DAT_1437280e8) {
            float fadeStart = extra->data.duration * DAT_1437280e8;
            extra->data.alpha =
                1.0f - (extra->data.elapsed - fadeStart) / (extra->data.duration - fadeStart);
          }
          NiUpdateData UpdateData(extra->data.elapsed, 1);
          child->Update(UpdateData);
        }
      }
    }
    DAT_1467230ac = DAT_1437281a8;
    DAT_1438c82f4 = DAT_1437281d8;
    float fade = DAT_1438c82f8;
    if (!(fade >= 1.0f)) {
      fade += delta * 2.5f;
      if (fade > 1.0f)
        fade = 1.0f;
      DAT_1438c82f8 = fade;
    }
  }
}
}   // namespace f4m_1401e4b30

// @f4 0x1401e4d30
namespace f4m_1401e4d30 {
class MemoryManager;
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};
extern BSFixedString DAT_1458def68;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
class NiExtraData {
public:
    virtual ~NiExtraData();
    long refCount;
    const char* name;
    NiExtraData(const BSFixedString&);
};
struct SplatterData {
    float elapsed, duration, alpha;
    unsigned count;
};
class BSSplatterExtraData : public NiExtraData {
public:
    SplatterData data;
    virtual ~BSSplatterExtraData();
    BSSplatterExtraData(const SplatterData& value) : NiExtraData(DAT_1458def68), data(value) {}
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {
public:
    struct Dispatch {
        void* otherMethods[58];
        void (*Attach)(NiNode*, NiAVObject*, bool);
    };
    Dispatch* methods;
};
class NiUpdateData {
public:
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
extern NiNode* FUN_1401e5280(unsigned short);
extern bool FUN_141b978c0(NiObjectNET*, NiExtraData*);
extern void FUN_141b97820(NiObjectNET*, BSFixedString&&);
extern void FUN_1428329b0(NiAVObject*, float*);
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern bool DAT_1458def50;
extern unsigned DAT_1437281f0, DAT_1458def54;
extern float DAT_1437280d0;
extern NiNode* DAT_1458def90;
enum ScreenSplatterType { Blood };
class ScreenSplatter {
public:
    static void Activate(unsigned, float, ScreenSplatterType);
};

// src: PC_PDB_2019 0x1401e4d30
void ScreenSplatter::Activate(unsigned auiCount, float afDuration, ScreenSplatterType) {
    if (DAT_1458def50) {
        unsigned remaining = DAT_1437281f0 - DAT_1458def54;
        unsigned short count = static_cast<unsigned short>(auiCount < remaining ? auiCount : remaining);
        if (count) {
            NiNode* node = FUN_1401e5280(count);
            DAT_1458def54 += count;
            SplatterData splatterData;
            splatterData.alpha = 1.0f;
            splatterData.elapsed = 0.0f;
            splatterData.duration = afDuration > 0.0f ? afDuration : DAT_1437280d0;
            splatterData.count = count;
            BSSplatterExtraData* extra = new BSSplatterExtraData(splatterData);
            FUN_141b978c0(node, extra);
            FUN_141b97820(node, BSFixedString("ScreenSplatterRoot"));
            DAT_1458def90->methods->Attach(DAT_1458def90, node, true);
            FUN_1428329b0(node, &extra->data.alpha);
            NiUpdateData UpdateData;
            FUN_141ba3be0(DAT_1458def90, UpdateData);
        }
    }
}
}   // namespace f4m_1401e4d30

// @f4 0x1401e4f10
namespace f4m_1401e4f10 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct AutoMemContext {
    unsigned previous;
    AutoMemContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
    unsigned char objectState[0x60 - 12];
    NiPoint3 translate;
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 16, true);
    }
};
class NiCamera : public NiAVObject {
public:
    unsigned char cameraState[0x1a0 - 0x70];
    NiCamera();
};
class NiNode : public NiAVObject {
public:
    unsigned char nodeState[0x140 - 0x70];
    NiNode(unsigned);
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(T* value) {
        if (ptr != value) {
            T* previous = ptr;
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (previous) {
                unsigned newRefCount = _InterlockedDecrement(&previous->refCount);
                if (!newRefCount) previous->DeleteThis();
            }
        }
    }
};
struct NiUpdateData {
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
};
class ScreenSplatterTextureManager;
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern bool FUN_141bac740(NiCamera*, const NiPoint3&, const NiPoint3&);
extern void FUN_141bae200(NiFrustum*, bool);
extern void FUN_141bac520(NiCamera*, const NiFrustum&);
extern ScreenSplatterTextureManager& FUN_1401e6770();
extern void FUN_1401e6540(ScreenSplatterTextureManager*);
extern NiPointer<NiCamera> DAT_1458def88;
extern NiPointer<NiNode> DAT_1458def90;
extern bool DAT_1436da750, DAT_1458def50;
extern unsigned DAT_146541f68, DAT_146541f6c, DAT_1458def54;
extern float DAT_1436da740, DAT_1436da744;
extern const NiPoint3 DAT_145c08da0, DAT_1438487b0;
class ScreenSplatter { public: static void Init(); };

// src: PC_PDB_2019 0x1401e4f10
void ScreenSplatter::Init() {
    AutoMemContext context(92);
    DAT_1458def50 = DAT_1436da750;
    if (DAT_1458def50) {
        float aspect = float(DAT_146541f68) / float(DAT_146541f6c);
        DAT_1458def88 = new NiCamera;
        NiPoint3& position = DAT_1458def88.ptr->translate;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 1.00001f;
        NiUpdateData UpdateData1;
        FUN_141ba3be0(DAT_1458def88.ptr, UpdateData1);
        FUN_141bac740(DAT_1458def88.ptr, DAT_145c08da0, DAT_1438487b0);
        NiFrustum frustum;
        FUN_141bae200(&frustum, false);
        frustum.ortho = false;
        frustum.top = 0.5f;
        frustum.bottom = -0.5f;
        frustum.left = aspect * -0.5f;
        frustum.right = aspect * 0.5f;
        frustum.farPlane = 10000.0f;
        frustum.nearPlane = 1.0f;
        FUN_141bac520(DAT_1458def88.ptr, frustum);
        NiUpdateData UpdateData2;
        FUN_141ba3be0(DAT_1458def88.ptr, UpdateData2);
        DAT_1436da740 = frustum.right;
        DAT_1436da744 = frustum.top;
        DAT_1458def90 = new NiNode(0);
        DAT_1458def54 = 0;
        FUN_1401e6540(&FUN_1401e6770());
    }
}
}   // namespace f4m_1401e4f10
