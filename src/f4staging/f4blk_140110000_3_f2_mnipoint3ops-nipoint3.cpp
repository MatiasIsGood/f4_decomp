// src/f4staging/f4blk_140110000_3_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140113d40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140113d40 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern void FUN_1400269b0(NiPoint3*) throw();
class BGSPrimitive;
class TESObjectCELL;
class TESWorldSpace;
class NiAVObject : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
};
class TESBoundObject : public TESForm {
public:
    struct Methods {
        void* formOperations[79];
        void (*UnClone3D)(TESBoundObject*, TESObjectREFR*) throw();
        void* boundOperations[14];
        void (*Clone3D)(TESBoundObject*, TESObjectREFR*, NiPointer<NiAVObject>&) throw();
    };
    const Methods& MethodsOf() { return **reinterpret_cast<const Methods* const*>(this); }
    void Clone3D(TESObjectREFR* ref, NiPointer<NiAVObject>& temp) throw() { MethodsOf().Clone3D(this, ref, temp); }
    void UnClone3D(TESObjectREFR* ref) throw() { MethodsOf().UnClone3D(this, ref); }
    float GetBoundSize() const throw();
};
class TESModel { public: static unsigned GetModelLength(TESForm*) throw(); };
class TES {
public:
    char loadedGrid[0x58];
    TESObjectCELL* pInteriorCell;
    TESWorldSpace* GetWorldSpace() const throw();
    bool GetLandHeight(const NiPoint3&, float&) throw();
};
extern TES* DAT_145aa4288;
extern const NiPoint3 DAT_145c08da0;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { public: unsigned value; };
template<class T, class Base = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Base {
public:
    BSPointerHandle() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class ExtraDataList;
extern void FUN_140080790(ExtraDataList*) throw();
class ExtraDataList {
public:
    long refCount;
    void release() throw() {
        if (!_InterlockedDecrement(&refCount)) {
            FUN_140080790(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 kLocation, kDirection;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    struct ExtraOwner { ExtraDataList* ptr; ExtraOwner() : ptr(0) {} ~ExtraOwner() throw() { if (ptr) ptr->release(); } } spExtra;
    struct INSTANCE_FILTER* pInstanceFilter;
    class BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist, bClearStillLoadingFlag, bInitializeScripts, bInitiallyDisabled;
    NEW_REFR_DATA(const NiPoint3& location, const NiPoint3& direction, TESBoundObject* object, TESObjectCELL* interior, TESWorldSpace* world, BGSPrimitive* primitive, void* additionalData)
        : kLocation(location.x, location.y, location.z), kDirection(direction.x, direction.y, direction.z), pObject(object), pInterior(interior), pWorld(world),
          pReference(0), pAddPrimitive(primitive), pAdditionalData(additionalData), pInstanceFilter(0), pModExtra(0), uiMaxLevel(0),
          bForcePersist(false), bClearStillLoadingFlag(true), bInitializeScripts(true), bInitiallyDisabled(false) {}
};
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&) throw();
    ObjectRefHandle CreateReferenceInLoadedArea(TESBoundObject*, const NiPoint3&, const NiPoint3&, bool, BGSPrimitive*, void*);
};
// src: PC_PDB_2019 0x140113d40
ObjectRefHandle TESDataHandler::CreateReferenceInLoadedArea(TESBoundObject* apObject, const NiPoint3& aLocation,
    const NiPoint3& aDirection, bool abCalcLocation, BGSPrimitive* apAddPrimitive, void* apAdditionalData) {
    MemoryContext context(100);
    ObjectRefHandle result;
    if (apObject) {
        NiPoint3 loc(aLocation.x, aLocation.y, aLocation.z);
        NiPoint3 dir(aDirection.x, aDirection.y, aDirection.z);
        if (abCalcLocation) {
            float radius = apObject->GetBoundSize();
            if (radius <= 0.0f && TESModel::GetModelLength(apObject)) {
                NiPointer<NiAVObject> sptemp;
                apObject->Clone3D(0, sptemp);
                apObject->UnClone3D(0);
                radius = apObject->GetBoundSize();
            }
            float distance = radius * 2.5f + 60.0f;
            if (distance > 0.0f) {
                if (distance > 2048.0f) distance = 2048.0f;
                if (!apAddPrimitive) {
                    if (apObject->cFormType != 0x22) {
                        FUN_1400269b0(&dir);
                        loc += dir * distance;
                    }
                    dir = DAT_145c08da0;
                }
                if (!DAT_145aa4288->pInteriorCell) {
                    float flandhgt = 0.0f;
                    DAT_145aa4288->GetLandHeight(loc, flandhgt);
                    if (loc.z < flandhgt) loc.z = flandhgt;
                }
            }
        }
        TESWorldSpace* world = DAT_145aa4288->GetWorldSpace();
        TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
        if (interior) world = 0;
        NEW_REFR_DATA refData(loc, dir, apObject, interior, world, apAddPrimitive, apAdditionalData);
        result = CreateReferenceAtLocation(refData);
    }
    return result;
}
}   // namespace f4m_140113d40
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
