// src/f4staging/f4blk_140720000_7_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140727110
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140727110 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct AITargetContext;
class BGSKeyword;
class BGSLocation;
class BGSPackageDataList;
class BGSPrimitive;
class IPackageData;
class TESObjectCELL;
class TESWorldSpace;

// The editor query follows three additional reference slots after the form methods.
class EditorReference : public TESObjectREFR {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual bool GetEditorLocation(NiPoint3* point, NiPoint3* angle, TESForm*& pform, void* pPrefCell);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class IAIWorldLocation { public: virtual ~IAIWorldLocation(); };
class BGSAIWorldLocationPrimitive : public IAIWorldLocation {};
class BGSAIWorldLocationRefRadius : public IAIWorldLocation {};
class BGSAIWorldLocationPointRadius : public IAIWorldLocation {};
class BGSAIWorldLocationInteriorCell : public IAIWorldLocation {};

class TESQuest {
public:
    BGSLocation* GetAliasedLoc(unsigned aiAliasID) const;
    Handle GetAliasedRef(unsigned aiAliasID) const;
    Handle GetAliasCollectionRef(unsigned auiAliasID, int aiIndex) const;
};

class BGSLocation {
public:
    char locationData[0x70];
    Handle worldMarkerHandle;
};

class IPackageData { public: virtual ~IPackageData(); };
class PackageDataHolder {
public:
    virtual ~PackageDataHolder();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual Handle GetRefHandle(AITargetContext* targContext) = 0;
};
class BGSPackageDataLocation : public PackageDataHolder, public IPackageData {};

struct AITargetContext {
    TESObjectREFR* ref;
    TESQuest* quest;
};

struct AIWorldLocationContext {
    // Location queries need the extended virtual interface of the context reference.
    EditorReference* ref;
    BGSPackageDataList* packageData;
    TESQuest* quest;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *ref) : m_pObject(ref) { if (ref) ref->IncRefCount(); }
  operator T*() const { return m_pObject; }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

extern bool FUN_14000ac90(const Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern BGSPrimitive* FUN_140093a10(ExtraDataList const* self);
extern BGSAIWorldLocationPrimitive* FUN_140009570(const NiPointer<TESObjectREFR>& aspRef);
extern BGSAIWorldLocationRefRadius* FUN_14000be80(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
extern TESObjectREFR* FUN_140481000(TESObjectREFR const* self, BGSKeyword* apKeyword);
extern void FUN_140daa180(Actor* self);
// The first location query supplies the world-space argument, the next supplies the cell.
extern TESWorldSpace* FUN_140482e10(TESObjectREFR* self);
extern TESObjectCELL* FUN_140482e40(TESObjectREFR* self);
extern const NiPoint3& FUN_140482e70(TESObjectREFR* self);
extern BGSAIWorldLocationPointRadius* FUN_1400080c0(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius);
extern BGSAIWorldLocationInteriorCell* FUN_140007540(TESObjectCELL* apCell);
extern IPackageData* FUN_1406a7120(BGSPackageDataList const* self, unsigned char aiUid);
extern BGSAIWorldLocationPointRadius* FUN_140007ff0(const NiPoint3& arPoint, TESObjectCELL* apParentCell, TESWorldSpace* apWorldSpace, float afRadius, float afOrientation);

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern NiPoint3 DAT_145c08da0;
extern float DAT_14371b438;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const = 0;
};

class PackageLocation : public IAIWorldLocationHandle {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    unsigned GetRadius() const {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }
    static ExtraDataList *GetExtraList(TESObjectREFR *ref) {
        return ref->spExtraList.pPtr;
    }
    const IAIWorldLocation* AllocateRef(const NiPointer<TESObjectREFR>& spref) const {
        if (FUN_140093a10(GetExtraList(spref)))
            return FUN_140009570(spref);
        return FUN_14000be80(spref, (float)GetRadius());
    }
    __forceinline void AllocateFromHandle(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        FUN_14000ac90(handle, spref);
        if (spref)
            result = AllocateRef(spref);
    }
    __forceinline void AllocateFromHandleNoPrimitive(const IAIWorldLocation*& result, const Handle& handle) const {
        NiPointer<TESObjectREFR> spref;
        FUN_14000ac90(handle, spref);
        if (spref)
            result = FUN_14000be80(spref, (float)GetRadius());
    }
    char eLocType;
    unsigned iRad;
    unsigned uiRefCollectionIndex;
    union {
        TESForm* pObject;
        unsigned iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned uiAliasID;
        unsigned char uiPackDataUID;
    };
};

// src: PC_PDB_2019 0x140727110
const IAIWorldLocation* PackageLocation::AllocateLocation(AIWorldLocationContext& arContext) const {
    MemoryContext scope(0x70);
    const IAIWorldLocation* result = 0;
    switch (eLocType) {
    case 0: {
        Handle handle;
        handle.iBits = iRefHandle;
        AllocateFromHandle(result, handle);
        break;
    }
    case 6: {
        BGSKeyword* keyword = eLocType == 6 ? (BGSKeyword*)pLocForm : 0;
        NiPointer<TESObjectREFR> spref(FUN_140481000(arContext.ref, keyword));
        if (spref)
            result = AllocateRef(spref);
        break;
    }
    case 2: {
        TESObjectREFR* ref = arContext.ref;
        Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor)
            FUN_140daa180(actor);
        float rad = (float)GetRadius();
        float radius = rad > DAT_14371b438 ? rad : DAT_14371b438;
        TESWorldSpace* ws = FUN_140482e10(ref);
        TESObjectCELL* cell = FUN_140482e40(ref);
        result = FUN_1400080c0(FUN_140482e70(ref), cell, ws, radius);
        break;
    }
    case 3: {
        NiPoint3 point = DAT_145c08da0;
        NiPoint3 angle = DAT_145c08da0;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            TESObjectCELL* cell = 0;
            TESWorldSpace* ws = 0;
            if (pform->cFormType == 0x3f)
                cell = (TESObjectCELL*)pform;
            else
                ws = (TESWorldSpace*)pform;
            float rad = (float)GetRadius();
            float radius = rad > DAT_14371b438 ? rad : DAT_14371b438;
            result = FUN_140007ff0(point, cell, ws, radius, angle.z);
        }
        break;
    }
    case 1:
        if (eLocType == 1 && pCell)
            result = FUN_140007540(pCell);
        break;
    case 8:
    case 9:
    case 14: {
        TESQuest* quest = arContext.quest;
        if (quest) {
            if (eLocType == 9) {
                BGSLocation* loc = quest->GetAliasedLoc(uiAliasID);
                if (loc)
                    AllocateFromHandle(result, Handle(loc->worldMarkerHandle));
            } else if (eLocType == 8) {
                AllocateFromHandle(result, quest->GetAliasedRef(uiAliasID));
            } else if (eLocType == 14) {
                AllocateFromHandle(result, quest->GetAliasCollectionRef(uiAliasID, uiRefCollectionIndex));
            }
            if (result)
                break;
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = FUN_14000be80(sprefSelf, (float)GetRadius());
        } else {
            NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
            result = FUN_14000be80(sprefSelf, (float)GetRadius());
        }
        break;
    }
    case 11: {
        // The package lookup returns the secondary interface, one pointer past the holder.
        IPackageData* pdata = FUN_1406a7120(arContext.packageData, uiPackDataUID);
        BGSPackageDataLocation* pform = pdata ? static_cast<BGSPackageDataLocation*>(pdata) : 0;
        AITargetContext targContext;
        targContext.ref = arContext.ref;
        targContext.quest = arContext.quest;
        AllocateFromHandleNoPrimitive(result, pform->GetRefHandle(&targContext));
        break;
    }
    case 12: {
        NiPointer<TESObjectREFR> sprefSelf(arContext.ref);
        result = FUN_14000be80(sprefSelf, (float)GetRadius());
        break;
    }
    case 13: {
        NiPoint3 point = DAT_145c08da0;
        NiPoint3 angle = DAT_145c08da0;
        TESForm* pform = 0;
        if (arContext.ref->GetEditorLocation(&point, &angle, pform, 0) && pform) {
            if (pform->cFormType == 0x3f) {
                result = FUN_140007540((TESObjectCELL*)pform);
            } else {
                float rad = (float)GetRadius();
                float radius = rad > DAT_14371b438 ? rad : DAT_14371b438;
                result = FUN_140007ff0(point, 0, (TESWorldSpace*)pform, radius, angle.z);
            }
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_140727110
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
