// src/f4staging/f4blk_140f50000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include <float.h>

// @f4 0x140f54a20
namespace f4m_140f54a20 {
extern unsigned DAT_1438cce04;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// This handle is copied into an argument slot and returned through a caller buffer.
struct ObjectHandle : RefHandle {
    ObjectHandle() { iBits = DAT_1438cce04; }
    ObjectHandle(const ObjectHandle &other) { iBits = other.iBits; }
};
struct ReferenceMethods {
    void *otherMethods[192];
    bool (*IsDead)(TESObjectREFR *, bool);
};
// The distance call takes the reference object first.
extern float FUN_14040f6f0(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T *m_pObject;
};

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct RefPointer : NiPointer<TESObjectREFR> {
    explicit RefPointer(ObjectHandle &h) { FUN_14000ab60(h, *this); }
    explicit RefPointer(const ObjectHandle &h) { FUN_14000ac90(h, *this); }
};
class PackageTarget {
  public:
    void SetTargReference(TESObjectREFR *apRef);
};
// The target getter returns a handle through a buffer after the object pointer.
// The setter receives a copy of the handle by address.
extern RefHandle *FUN_14072a210(const PackageTarget *, RefHandle *);
extern void FUN_1407296f0(PackageTarget *, ObjectHandle);
class PackageLocation {
  public:
    void SetLocReference(TESObjectREFR *apRef);
};

typedef BSTArray<ObjectHandle, BSTArrayHeapAllocator> AvoidRefs;

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
struct AvoidIterator : BSTArrayIteratorBase {
    explicit AvoidIterator(AvoidRefs &refs) {
        pointer = refs.size == 0 ? 0 : static_cast<ObjectHandle *>(refs.data);
    }

    static AvoidIterator end(AvoidRefs &refs) {
        return AvoidIterator(!refs.size ? 0 : static_cast<ObjectHandle *>(refs.data) + refs.size);
    }
    AvoidIterator(ObjectHandle *p) : pointer(p) {}

    bool operator!=(const AvoidIterator &other) const { return pointer != other.pointer; }
    AvoidIterator Erase(AvoidRefs &refs) {
        ObjectHandle *data = static_cast<ObjectHandle *>(refs.data);
        unsigned index = static_cast<unsigned>(pointer - data);
        if (refs.size == 1) {
            if (data)
                refs.size = 0;
        } else {
            unsigned remaining = refs.size - index - 1;
            refs.MoveItems(data, index, index + 1, remaining, sizeof(ObjectHandle));
            --refs.size;
        }
        if (!refs.size)
            return AvoidIterator(0);
        return AvoidIterator(static_cast<ObjectHandle *>(refs.data) + index);
    }
    ObjectHandle *pointer;
};

class TESPackage {
  public:
    virtual ~TESPackage();
    char packageData[0x30];
    PackageLocation *pLocation;
    PackageTarget *pTarget;
    char packageState[0xc8 - 0x48];
};

class FleePackage : public TESPackage {
  public:
    // Both the input handle and the return slot arrive by address.
    ObjectHandle GetClosestAvoidedRef(ObjectHandle ahRef);

    AvoidRefs AvoidRefsA;
    NiPoint3 pFleePoint;
    float fFleeTimer;
    RefHandle hTeleportDoor;
    RefHandle hRefFleeTo;
    bool bEvaluatePoint;
};

static inline bool IsDisabled(TESObjectREFR *ref) { return (ref->iFormFlags >> 11) & 1; }
enum VisitAction { Stop, Continue };
struct AvoidVisitor {
    FleePackage *self;
    RefPointer &spfromref;
    float &fdistSq;
    ObjectHandle &hClosest;
    ObjectHandle &ahRef;
    bool &bchangeTarget;
    AvoidIterator &it;
    AvoidVisitor(FleePackage *self, RefPointer &spfromref, float &fdistSq, ObjectHandle &hClosest,
                 ObjectHandle &ahRef, bool &bchangeTarget, AvoidIterator &it)
        : self(self), spfromref(spfromref), fdistSq(fdistSq), hClosest(hClosest), ahRef(ahRef),
          bchangeTarget(bchangeTarget), it(it) {}
    __forceinline VisitAction operator()(bool &bremove) const {
        ObjectHandle *pHandle = it.pointer;
        bremove = false;
        RefPointer spref(static_cast<const ObjectHandle &>(*pHandle));
        if (spref.m_pObject && !IsDisabled(spref.m_pObject) &&
            !(*reinterpret_cast<ReferenceMethods **>(spref.m_pObject))->IsDead(spref.m_pObject, false)) {
            float fdist = FUN_14040f6f0(spref.m_pObject, spfromref.m_pObject, false, false, true);
            if (fdist < fdistSq) {
                fdistSq = fdist;
                hClosest = *pHandle;
            }
        } else {
            RefHandle target;
            bchangeTarget |= self->pTarget && FUN_14072a210(self->pTarget, &target)->iBits == pHandle->iBits;
            if (ahRef.iBits == self->hRefFleeTo.iBits)
                self->hRefFleeTo.iBits = 0;
            bremove = true;
        }
        return Continue;
    }
};

// src: PC_PDB_2019 0x140f54a20
ObjectHandle FleePackage::GetClosestAvoidedRef(ObjectHandle ahRef) {
    ObjectHandle hClosest;
    RefPointer spfromref(ahRef);
    if (spfromref.m_pObject) {
        if (bEvaluatePoint) {
            float fdistSq = FLT_MAX;
            bool bchangeTarget = false;
            AvoidIterator it(AvoidRefsA);
            AvoidVisitor visit(this, spfromref, fdistSq, hClosest, ahRef, bchangeTarget, it);
            VisitAction action = Continue;
            while (it != AvoidIterator::end(AvoidRefsA) && action == Continue) {
                bool remove;
                action = visit(remove);
                if (remove)
                    it = it.Erase(AvoidRefsA);
                else
                    ++it.pointer;
            }
            if (bchangeTarget) {
                if (AvoidRefsA.size) {
                    ObjectHandle &first = *static_cast<ObjectHandle *>(AvoidRefsA.data);
                    FUN_1407296f0(pTarget, first);
                    RefPointer spnew(*static_cast<ObjectHandle *>(AvoidRefsA.data));
                    pLocation->SetLocReference(spnew.m_pObject);
                } else {
                    pTarget->SetTargReference(static_cast<TESObjectREFR *>(0));
                    pLocation->SetLocReference(0);
                }
            }
        }
    }
    return hClosest;
}
}   // namespace f4m_140f54a20
