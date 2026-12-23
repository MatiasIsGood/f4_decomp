#include "Actor.h"
#include "ActorPackage.h"
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &other) {
        if (other.m_pObject)
            other.m_pObject->IncRefCount();
        m_pObject = other.m_pObject;
    }
    NiPointer &operator=(const NiPointer &other) {
        if (m_pObject != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            T *old = m_pObject;
            m_pObject = other.m_pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    void set(T *p) {
        if (m_pObject != p) {
            T *old = m_pObject;
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
    }
    NiPointer &operator=(T *p) {
        if (m_pObject != p) {
            if (p)
                p->IncRefCount();
            T *old = m_pObject;
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle>
static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out, ReferenceHandle *mutableHandle) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out.set(static_cast<T *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.m_pObject->m_uiRefCount >> 11) != index) {
            if (mutableHandle)
                mutableHandle->iBits = 0;
            out.set(0);
        }
    } else
        out.reset();
    return out.m_pObject != 0;
}
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, &handle);
}
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, 0);
}

class PackageLocation {
public:
    TESObjectREFR *GetLocReference() const;
};
struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
public:
    bool IsInterruptPackage();
    TESObjectREFR *GetLocationReference(Actor *apActor);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    char targetAndActions[0x80];
    int ePROCEDURE_TYPE;
    bool TestFlag(unsigned bit) const { return ((PackData.iPackageSpecificFlags >> bit) & 1) != 0; }
    bool UseLocation() const { return !TestFlag(2); }
};
class ExtraDataList {
public:
    TESPackage *GetPackageExtra() const;
    int GetPackageExtraIndex();
};
// GetPackageExtraTarget writes a handle to a result buffer after the receiver and returns that buffer.
extern ReferenceHandle *FUN_14008b790(ExtraDataList *self, ReferenceHandle *result);
// The direct GetRunOncePackage call passes the process as its receiver.
extern TESPackage *FUN_140e72b90(AIProcess *self);
// GetCurrentPackage takes the actor as receiver. The shared class omits the method.
extern TESPackage *FUN_140da8e60(Actor const *self);
extern int *DAT_143797790[];

class AIProcess {
public:
    struct MiddleLowProcessData *pMiddleLow;
    struct MiddleHighProcessData *pMiddleHigh;
    struct HighProcessData *pHigh;
    ActorPackage CurrentPackage;
    char processData[0xbc - 0x48];
    ReferenceHandle hTarget, hGenericLocation;
    int GetRunOnceProcedureIndex() const;
    TESObjectREFR *GetCurrentDestinationReference(Actor *apActor, bool abInterrupt);
};
// src: PC_PDB_2019 0x140e29360
TESObjectREFR *AIProcess::GetCurrentDestinationReference(Actor *apActor, bool abInterrupt) {
    TESPackage *package = CurrentPackage.pPackage;
    int procedureIndex;
    if (FUN_140e72b90(this))
        procedureIndex = GetRunOnceProcedureIndex();
    else
        procedureIndex = CurrentPackage.iCurrentProcedureIndex;
    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ab60(hTarget, sptarget);
    if (!abInterrupt && (!package || package->IsInterruptPackage())) {
        package = apActor->spExtraList.pPtr->GetPackageExtra();
        procedureIndex = apActor->spExtraList.pPtr->GetPackageExtraIndex();
        ReferenceHandle extraTarget;
        FUN_14000ac90(*FUN_14008b790(apActor->spExtraList.pPtr, &extraTarget), sptarget);
    }
    if (!package || package->ePROCEDURE_TYPE == -1)
        return 0;
    NiPointer<TESObjectREFR> spdest(sptarget);
    NiPointer<TESObjectREFR> spgenicloc;
    FUN_14000ac90(ReferenceHandle(hGenericLocation), spgenicloc);
    TESObjectREFR *location = 0;
    switch (DAT_143797790[package->ePROCEDURE_TYPE][procedureIndex]) {
        case 26: {
            TESObjectREFR *targetRef = spdest.m_pObject;
            if (targetRef) {
                Actor *targetActor = targetRef->cFormType == 0x41 ? static_cast<Actor *>(targetRef) : 0;
                if (targetActor) {
                    TESPackage *targetPackage = FUN_140da8e60(targetActor);
                    if (targetPackage) {
                        location = targetPackage->GetLocationReference(targetActor);
                        spdest = location;
                    }
                }
            }
            break;
        }
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 27:
        case 29:
        case 41:
        case 43:
        case 49:
            if (package->pPackLoc)
                location = package->pPackLoc->GetLocReference();
            spdest = location;
            // Both location paths share the fallback after releasing the previous destination.
            goto fallback;
        case 46:
            if (package->UseLocation() && package->pPackLoc) {
                location = package->pPackLoc->GetLocReference();
                spdest = location;
            } else if (apActor->pCurrentProcess) {
                if (!sptarget.m_pObject) {
                    spdest = spgenicloc;
                    if (!spdest.m_pObject)
                        spdest = apActor;
                }
            }
            break;
        case 55:
            if (package->pPackLoc) {
                location = package->pPackLoc->GetLocReference();
                spdest = location;
            }
        fallback:
            if (!spdest.m_pObject) {
                if (spgenicloc.m_pObject)
                    spdest = spgenicloc;
                else {
                    if (apActor) {
                        spdest.m_pObject = apActor;
                        apActor->IncRefCount();
                    }
                }
            }
            break;
    }
    return spdest.m_pObject;
}
