// src/f4staging/f4blk_1401f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1401f4250
namespace f4m_1401f4250 {
class ExtraDataList;
class NiAVObject;
class TaskQueueInterface;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    NiPoint3 v = {x + rhs.x, y + rhs.y, z + rhs.z};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  NiPoint3 operator*(float s) const {
    NiPoint3 v = {x * s, y * s, z * s};
    return v;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
extern unsigned DAT_1438cce04;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();

  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }

  uint32_t uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0];
  ExtraDataList *extraList;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
    if (m_pObject) {
      m_pObject->IncRefCount();
    }
  }
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }

  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }

  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}

  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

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
};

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
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    SplineHandle;
struct SplineLinks {
  SplineHandle &endpoint1;
  unsigned &linkType1;
  SplineHandle &endpoint2;
  unsigned &linkType2;
};
extern unsigned DAT_1438cce04;
extern TaskQueueInterface *DAT_145ac64f0;
extern void FUN_140227a60(ExtraDataList *, SplineLinks &);
extern void FUN_140d5f120(TaskQueueInterface *, TESObjectREFR &, bool,
                          NiAVObject *);
extern bool FUN_14009a740(ExtraDataList const *self, float *apfThickness,
                          float *apfSlack, class NiPoint3 *apHalfExtents,
                          bool *apDetachedEnd);

extern void FUN_140200080(class TESObjectREFR const &arRefr,
                          unsigned int aLinkType,
                          class NiPoint3 &arSnapLocationWS);
extern void FUN_14040c060(TESObjectREFR *self, class NiPoint3 const &arPoint);
extern float FUN_1401fff50(float afLengthSquared);
extern void FUN_14009a800(ExtraDataList *self, float const *apThickness,
                          float const *apSlack,
                          class NiPoint3 const *apHalfExtents,
                          bool const *apDetachedEnd);
namespace Workshop {
void HandleLoad3DForSpline(TESObjectREFR &, NiAVObject *);
}
// src: PC_PDB_2019 0x1401f4250
void Workshop::HandleLoad3DForSpline(TESObjectREFR &arSpline,
                                     NiAVObject *ap3D) {
  bool hasInfo = FUN_14009a740(arSpline.extraList, 0, 0, 0, 0);
  if (!hasInfo) {
    SplineHandle hendpoint2, hendpoint1;
    unsigned linkType1 = 0, linkType2 = 0;
    SplineLinks links = {hendpoint1, linkType1, hendpoint2, linkType2};
    FUN_140227a60(arSpline.extraList, links);
    NiPointer<TESObjectREFR> spendPoint1;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint1, spendPoint1);
    NiPointer<TESObjectREFR> spendPoint2;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hendpoint2, spendPoint2);
    if (spendPoint1.m_pObject && spendPoint2.m_pObject) {
      NiPoint3 endPos0, endPos1;
      FUN_140200080(*spendPoint1.m_pObject, linkType1, endPos0);
      FUN_140200080(*spendPoint2.m_pObject, linkType2, endPos1);
      NiPoint3 splineLoc = (endPos1 + endPos0) * 0.5f;
      FUN_14040c060(&arSpline, splineLoc);
      NiPoint3 halfExtents3 = (endPos1 - endPos0) * 0.5f;
      float fslack = FUN_1401fff50((endPos1 - endPos0).SqrLength());
      float fthickness = 1.5f;
      FUN_14009a800(arSpline.extraList, &fthickness, &fslack, &halfExtents3, 0);
      hasInfo = true;
    }
  }
  if (hasInfo)
    FUN_140d5f120(DAT_145ac64f0, arSpline, true, ap3D);
}
}   // namespace f4m_1401f4250

// @f4 0x1401f47c0
namespace f4m_1401f47c0 {
class BGSKeyword;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class ExtraDataList {
public:
    template <class Visitor> void ForEachLinkedRefChild(Visitor&, BGSKeyword*);
};

class TESForm {
public:
    virtual ~TESForm();
private:
    char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
private:
    char referenceData[0xa0];
public:
    NiPoint3 position;
private:
    char loadedData[0x24];
public:
    ExtraDataList* extraList;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { uint32_t bits; };
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    ~NiPointer() { if (pointer) pointer->DecRefCount(); }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

class BGSLocation : public TESForm {
private:
    char locationData[0x50];
public:
    ObjectRefHandle worldLocationMarker;
    float worldLocationRadius;
};

extern BGSKeyword* DAT_1458e0218;
extern float DAT_1436dbf60;

namespace Workshop {
struct IsLocationValidPrimitiveVisitor {
    NiPoint3 position;
    uint32_t primitiveCount;
    bool valid;
};

const BGSLocation* FindLocation();

// src: PC_PDB_2019 0x1401f47c0
bool IsLocationWithinBuildableArea(const TESObjectREFR& workshop, const NiPoint3& location)
{
    bool valid = false;
    if (DAT_1458e0218) {
        IsLocationValidPrimitiveVisitor visitor = {{location.x, location.y, location.z + 3.0f}, 0, valid};
        workshop.extraList->ForEachLinkedRefChild(visitor, DAT_1458e0218);
        valid = visitor.valid;
        if (valid || visitor.primitiveCount != 0)
            return valid;
    }

    NiPoint3 center = workshop.position;
    float radius = DAT_1436dbf60;
    if (const BGSLocation* area = FindLocation()) {
        radius = area->worldLocationRadius;
        const ObjectRefHandle markerHandle = area->worldLocationMarker;
        NiPointer<TESObjectREFR> marker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(markerHandle, marker);
        if (marker.get())
            center = marker->position;
    }

    const float x = center.x - location.x;
    const float y = center.y - location.y;
    const float z = center.z - location.z;
    if (radius * radius >= y * y + x * x + z * z)
        valid = true;
    return valid;
}
}
}   // namespace f4m_1401f47c0

// @f4 0x1401f4d50
namespace f4m_1401f4d50 {
// addr: 0x1401f4d50
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_1401f4d50 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1401f4d50 {
    char pad00[0x20];
    BSHandleRefObject_1401f4d50 handleRef;
};

template <class T>
struct NiPointer_1401f4d50 {
    T* m_pObject;

    ~NiPointer_1401f4d50() throw() {
        if (m_pObject) {
            BSHandleRefObject_1401f4d50* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

extern uint32_t DAT_1458df96c;

bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_1401f4d50*& out);
bool FUN_140213720(TESObjectREFR_1401f4d50& ref);

bool FUN_1401f4d50() {
    TESObjectREFR_1401f4d50* raw = 0;
    FUN_14000ab60(DAT_1458df96c, raw);
    NiPointer_1401f4d50<TESObjectREFR_1401f4d50> spItem;
    spItem.m_pObject = raw;
    return spItem.m_pObject && FUN_140213720(*spItem.m_pObject);
}
}   // namespace f4m_1401f4d50
