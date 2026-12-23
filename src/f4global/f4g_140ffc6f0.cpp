#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "NiMatrix3.h"
#include "TESObjectREFR.h"

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_143724d88, DAT_143724da0;
extern unsigned char DAT_145a5cfb4, DAT_145a5cfcc;
namespace CombatMathUtilities {
struct Shape {
  unsigned short usID;
  unsigned char ucType, Flags;
  Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};

struct Sphere : Shape {
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &p, float radius) : Shape(DAT_145a5cfb4), Center(p), fRadius(radius) {}
};

struct Box : Shape {
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
  Box(const NiMatrix3 &orientation, const NiPoint3 &center, float x, float y, float z)
      : Shape(DAT_145a5cfcc), Orientation(orientation), Center(center), HalfExtents(x, y, z) {}
};

struct GenericShape {
  unsigned char pBuffer[160];
  GenericShape() { pBuffer[offsetof(Shape, ucType)] = 255; }
  template <class S> void set(const S &shape) { memcpy_s(pBuffer, sizeof(pBuffer), &shape, sizeof(shape)); }
};
} // namespace CombatMathUtilities

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
extern const Handle DAT_1438cce04;
class BGSPrimitive {
public:
  virtual ~BGSPrimitive();
  enum PRIMITIVE_TYPE { kBox = 1, kSphere = 2 };
  PRIMITIVE_TYPE eType;
  NiPoint3 Radii;
};
class ExtraDataList {
public:
  BGSPrimitive *GetPrimitive() const;
};
// GetHandle takes this before the handle return buffer. The shared base omits the member.
class AreaReference : public TESObjectREFR {
public:
  Handle FUN_140411410();
};
// The reference is the first argument for both member calls.
extern NiMatrix3 &FUN_140408790(const TESObjectREFR *, NiMatrix3 &);
extern TESForm *FUN_14040f1d0(const TESObjectREFR *);
// CreateHandle takes the reference after the hidden result pointer.
extern Handle FUN_14000a8a0(TESObjectREFR *);
template <class T> class NiPointer {
public:
  T *m_pObject;

  explicit NiPointer(const Handle &ref);
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *obj) {
    if (m_pObject != obj) {
      T *old = m_pObject;
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// The handle entry stores the base pointer of the reference that supplies GetHandle.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &aHandle, NiPointer<AreaReference> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<AreaReference *>(entry.object);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

template <class T> NiPointer<T>::NiPointer(const Handle &ref) : m_pObject(0) { FUN_14000ac90(ref, *this); }
static inline Handle handleFor(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return DAT_1438cce04;
  return FUN_14000a8a0(ref);
}
struct WorldLocation {
  NiPoint3 position;
  TESForm *space;
  WorldLocation() : position(DAT_145c08da0), space(0) {}
};
class IAIWorldLocation {
public:
  struct Methods {
    void *locationMethods[11];
    float (*radius)(const IAIWorldLocation *);
    void *targetMethods[4];
    bool (*worldLocation)(const IAIWorldLocation *, WorldLocation &);
    void *update;
    Handle (IAIWorldLocation::*reference)() const;
  };
  Methods *methods;
};
struct CombatAreaHoldPosition {
  struct Area {
    CombatMathUtilities::GenericShape Shape;
    TESForm *pSpace;
    Handle hRef;
    Area(const IAIWorldLocation *apWorldLocation);
  };
};
static inline float minimumExtent(float value, float minimum) { return value > minimum ? value : minimum; }
// src: PC_PDB_2019 0x140ffc6f0
CombatAreaHoldPosition::Area::Area(const IAIWorldLocation *apWorldLocation) : pSpace(0) {
  if (!apWorldLocation)
    return;
  WorldLocation worldLoc;

  NiPointer<AreaReference> spref((apWorldLocation->*apWorldLocation->methods->reference)());
  BGSPrimitive *primitive = spref ? spref->spExtraList.pPtr->GetPrimitive() : 0;
  if (primitive) {
    switch (primitive->eType) {
    case BGSPrimitive::kBox: {
      NiMatrix3 orientation;
      Shape.set(CombatMathUtilities::Box(FUN_140408790(spref, orientation), spref->data.Location,
                                         minimumExtent(primitive->Radii.x, DAT_143724d88),
                                         minimumExtent(primitive->Radii.y, DAT_143724d88),
                                         minimumExtent(primitive->Radii.z, DAT_143724da0)));
      break;
    }
    case BGSPrimitive::kSphere:
      Shape.set(CombatMathUtilities::Sphere(spref->data.Location,
                                            minimumExtent(primitive->Radii.x, DAT_143724d88)));
      break;
    }
    pSpace = FUN_14040f1d0(spref);
    hRef = spref->FUN_140411410();
  } else if (apWorldLocation->methods->worldLocation(apWorldLocation, worldLoc)) {
    Shape.set(CombatMathUtilities::Sphere(
        worldLoc.position, minimumExtent(apWorldLocation->methods->radius(apWorldLocation), DAT_143724d88)));
    pSpace = worldLoc.space;
    hRef = handleFor(spref);
  }
}
