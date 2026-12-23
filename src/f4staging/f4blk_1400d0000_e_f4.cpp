// src/f4staging/f4blk_1400d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x1400de9f0
namespace f4m_1400de9f0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BGSLocalizedString {
public:
    // BGSLocalizedString::SetString(char*)  // src: modding community (Buffout 4 PDB)
    void FUN_1401b2e60(char* value);
};

// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetLocationName(char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetLocationName(char* value)
{
    MemoryContextScope context(98);
    bGSLocalizedString.FUN_1401b2e60(value);
}
}   // namespace f4m_1400de9f0

// @f4 0x1400deec0
namespace f4m_1400deec0 {
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
};
struct NiMatrix3 {
  NiPoint4 m_pEntry[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.m_pEntry[i];
      m_pEntry[i].Set(source.x, source.y, source.z, source.w);
    }
    return *this;
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct AutoMemContext {
  unsigned previous;
  explicit AutoMemContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

extern NiMatrix3 DAT_143848810;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BSMultiBoundShape : public NiRefObject {
public:
  unsigned kCullResult;
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void SetCenter(const NiPoint3A &);
  virtual bool MoveToWorld(const NiTransform &);
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
  NiPoint3A Center, HalfExtents;
  static void *operator new(size_t);
  BSMultiBoundAABB();
};
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
  NiMatrix3 Axis;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  BSMultiBoundOBB();
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T &shape) {
    T *old = m_pObject;
    if (old != &shape) {
      shape.IncRefCount();
      m_pObject = &shape;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class BSMultiBound : public NiRefObject {
public:
  unsigned int iLastRenderPassState;
  NiPointer<BSMultiBoundShape> spShape;
  BSMultiBound();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refState[0xc0 - 0x30];
  OBJ_REFR data;
  const NiPoint3 &GetMultiBoundHalfExtent();
  void GetTransform(NiTransform &) const;
};
extern const unsigned DAT_1438cce04;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
static inline float Absolute(float v) { return v < 0.0f ? -v : v; }
class MultiBoundMarkerData {
public:
  static BSMultiBound *CreateMultiBoundForRef(RefHandle);
  NiPoint3 HalfExtents;
};
// src: PC_PDB_2019 0x1400deec0
BSMultiBound *MultiBoundMarkerData::CreateMultiBoundForRef(RefHandle ahRef) {
  AutoMemContext context(0x68);
  NiPointer<TESObjectREFR> spref;
  RefManager::GetSmartPointer(ahRef, spref);
  BSMultiBound *bound = 0;
  if (spref.m_pObject) {
    BSMultiBoundShape *shape;
    const NiPoint3 &angle = spref.m_pObject->data.Angle;
    if (!(Absolute(angle.x) >= 0.01f || Absolute(angle.y) >= 0.01f ||
          Absolute(angle.z) >= 0.01f)) {
      BSMultiBoundAABB *aabb = new BSMultiBoundAABB;
      aabb->HalfExtents = spref.m_pObject->GetMultiBoundHalfExtent();
      aabb->SetCenter(spref.m_pObject->data.Location);
      shape = aabb;
    } else {
      BSMultiBoundOBB *obb = new BSMultiBoundOBB;
      obb->HalfExtents = spref.m_pObject->GetMultiBoundHalfExtent();
      obb->Axis = DAT_143848810;
      NiTransform ktransf;
      spref.m_pObject->GetTransform(ktransf);
      obb->MoveToWorld(ktransf);
      shape = obb;
    }
    bound = new BSMultiBound;
    bound->spShape = *shape;
  }
  return bound;
}
}   // namespace f4m_1400deec0
