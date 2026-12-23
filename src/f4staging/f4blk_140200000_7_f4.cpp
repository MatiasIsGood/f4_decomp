// src/f4staging/f4blk_140200000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1402077d0
namespace f4m_1402077d0 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class NiAVObject;
class Actor;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    unsigned char pad_000c[4];
    void Set(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
struct OBJ_REFR { NiPoint3A Angle, Location; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* beforeGet3D[140];
        NiAVObject* (*Get3D)(TESObjectREFR*);
        void* beforeIsDead[51];
        bool (*IsDead)(Actor*,bool);
    };
    const Methods* methods() const { return *reinterpret_cast<const Methods* const*>(this); }
    NiAVObject* Get3D() { return methods()->Get3D(this); }
    char referenceComponents[0x90];
    OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
    bool IsDead(bool abNotEssential) { return methods()->IsDead(this,abNotEssential); }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
extern ObjectHandle DAT_1458df96c, DAT_1458dfdbc;
extern NiPoint3 DAT_145c08da0;
extern NiPoint3A DAT_1458dfe20, DAT_1458dfe30;
class VatsEffectControl { public: static void Disable(bool abClearTargets); };
extern void FUN_1401fc6f0(NiAVObject*);
extern void FUN_1401fc580(unsigned);
struct PickRefUpdateEvent {
    ObjectHandle Handle;
    bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
template<class T> class BSTEventSource { public: void Notify(const T&); };
namespace Workshop {
    bool IsReferenceWithinBuildableArea(const TESObjectREFR&,const TESObjectREFR&);
    bool WorkshopCanScrapRef(const TESObjectREFR&,bool);
    bool WorkshopCanSelectRef(const TESObjectREFR&);
    void HighlightAssignedReferences(Actor&);
    template<class T> BSTEventSource<T>& QSource();

// src: PC_PDB_2019 0x1402077d0
void SetSelectedEditItem(ObjectHandle ahRef) {
    if (ahRef.iBits == DAT_1458df96c.iBits)
        return;
    DAT_1458df96c = ahRef;
    NiPointer<TESObjectREFR> spref;
    ReferenceHandles::GetSmartPointer(DAT_1458df96c, spref);
    VatsEffectControl::Disable(true);
    const NiPoint3 origin = DAT_145c08da0;
    DAT_1458dfe20.Set(origin);
    DAT_1458dfe30.Set(origin);
    unsigned highlight = 0;
    if (spref.m_pObject && spref.m_pObject->Get3D()) {
        FUN_1401fc6f0(spref.m_pObject->Get3D());
        DAT_1458dfe20.Set(spref.m_pObject->data.Location);
        DAT_1458dfe30.Set(spref.m_pObject->data.Angle);
        NiPointer<TESObjectREFR> spworkshop;
        ReferenceHandles::GetSmartPointer(DAT_1458dfdbc, spworkshop);
        if (IsReferenceWithinBuildableArea(*spworkshop.m_pObject,*spref.m_pObject) &&
            WorkshopCanScrapRef(*spref.m_pObject,false) && !WorkshopCanSelectRef(*spref.m_pObject))
            highlight = 5;
    }
    FUN_1401fc580(highlight);
    if (spref.m_pObject) {
        const unsigned actorCharacter = 0x41;
        Actor* actor = spref.m_pObject->cFormType == actorCharacter ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (actor && !actor->IsDead(true))
            HighlightAssignedReferences(*actor);
    }
    PickRefUpdateEvent tempEvent;
    tempEvent.Handle = DAT_1458df96c;
    tempEvent.ActivateDistChange = false;
    tempEvent.ConnectionTypeChange = false;
    tempEvent.HasChanged = true;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
}
}
}   // namespace f4m_1402077d0
