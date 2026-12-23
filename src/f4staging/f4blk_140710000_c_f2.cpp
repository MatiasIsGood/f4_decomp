// src/f4staging/f4blk_140710000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>
#include <intrin.h>

// @f4 0x14071c330
namespace f4m_14071c330 {
class Actor;
class TESWorldSpace;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() throw() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESObjectCELL : public TESForm {
public:
    char pad20[0x40 - 0x20];
    unsigned char cellFlags;
};

class NiPoint3 {
public:
    float x, y, z;
    bool IsWithinXY(const NiPoint3& arPoint, float afRadius) const throw() {
        return fabsf(x - arPoint.x) < afRadius && fabsf(y - arPoint.y) < afRadius;
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESWorldSpace* GetWorldspace() throw();
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
    char padc0[0xd0 - 0xc0];
    NiPoint3 location;
};

class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    const unsigned* Raw() const { return &handle; }
    unsigned handle;
};

class Actor : public TESObjectREFR {
public:
    BSPointerHandle GetCurrentTarget() throw();
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned*, SmartPtr_14000ac90&) throw();
struct SmartPtr_14000ac90 {
    TESObjectREFR* p;
    __forceinline SmartPtr_14000ac90(const unsigned* ahHandle) throw() : p(0) { ResolveHandle_14000ac90(ahHandle, *this); }
    ~SmartPtr_14000ac90() throw() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) throw() {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle_14000ac90(const unsigned* ahHandle, SmartPtr_14000ac90& out) throw()
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class PackageLocation {
public:
    bool IsRefAtLocationTrigger(Actor* apPackOwner, TESObjectREFR* apRef, bool& abRefInsideTriggerOut) throw();
};

class TESPackage : public TESForm {
public:
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    TESWorldSpace* GetLocationWorld(Actor* apActor) throw();
    unsigned GetLocationRadius(Actor* apActor) throw();
    TESObjectREFR* GetLocationReference(Actor* apActor) throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();

    char pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;
};

extern TESObjectCELL* FUN_14071a3c0(TESPackage* self, Actor* apActor) throw();  // TESPackage::GetLocationCell
extern float FUN_140408390(const TESObjectREFR* self) throw();  // TESObjectREFR::GetModelBoundXYSize
extern float DAT_14371b438;

// src: PC_PDB_2019 0x14071c330
bool TESPackage::IsTargetAtLocation(Actor* apActor, int aiExtraRadius)
{
    if (!apActor)
        return false;
    SmartPtr_14000ac90 sptargref(apActor->GetCurrentTarget().Raw());
    TESObjectREFR* ptarget = sptargref.p;
    if (!ptarget)
        return false;
    TESWorldSpace* ptargetWorld = ptarget->GetWorldspace();
    TESObjectCELL* ptargetCell = ptarget->parentCell;
    if (ptargetCell && !(ptargetCell->cellFlags & 1))
        ptargetCell = 0;
    TESWorldSpace* plocWorld = GetLocationWorld(apActor);
    TESObjectCELL* plocCell = FUN_14071a3c0(this, apActor);
    if (plocCell && !(plocCell->cellFlags & 1))
        plocCell = 0;
    if (plocCell) {
        if (plocCell != ptargetCell)
            return false;
    } else if (ptargetCell || plocWorld != ptargetWorld) {
        return false;
    }
    PackageLocation* ploc = pPackLoc;
    bool btriggered = false;
    if (ploc && ploc->IsRefAtLocationTrigger(apActor, ptarget, btriggered))
        return btriggered;
    int iradius = GetLocationRadius(apActor);
    if (!iradius && ploc) {
        TESObjectREFR* plocRef = GetLocationReference(apActor);
        if (plocRef)
            iradius = static_cast<int>(FUN_140408390(plocRef));
    }
    float fradius = iradius > 0 ? static_cast<float>(iradius) : DAT_14371b438;
    bool bresult = false;
    if (GetLocationCoord(apActor).IsWithinXY(ptarget->location, fradius))
        bresult = true;
    return bresult;
}
}   // namespace f4m_14071c330
