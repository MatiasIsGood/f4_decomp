#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <new>

class TESWorldSpace;
class TESBoundObject : public TESForm {};
class TESLeveledList {};
class LeveledObject : public TESBoundObject {
public:
    char modelAndBoundData[0x68 - sizeof(TESBoundObject)];
    TESLeveledList list;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
extern unsigned DAT_1438cce04;
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    void Set(T *object) {
        if (ptr != object) {
            T *old = ptr;
            if (object)
                object->IncRefCount();
            ptr = object;
            if (old)
                old->DecRefCount();
        }
    }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &handle, NiPointer<TESObjectREFR> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out.Set(static_cast<TESObjectREFR *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index)
            out.Set(0);
    } else {
        out.Set(0);
    }
    return out.ptr != 0;
}

class BSExtraData;
struct BaseExtraList {
    BSExtraData *pHead, **ppTail;
    unsigned char *pFlags;
};
extern void FUN_140080790(ExtraDataList *);
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    ExtraDataList();
    void SetCount(short count);
    void SetOverrideName(const char *name);
    __forceinline void Release() {
        if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount))) {
            FUN_140080790(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
struct ExtraOwner {
    ExtraDataList *ptr;
    ExtraOwner(ExtraDataList *extra) : ptr(extra) {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
    }
    ~ExtraOwner() {
        ExtraDataList *extra = ptr;
        if (extra)
            extra->Release();
    }
};

template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, reserve, sizeof(T));
    }
    __forceinline void DestructItems(unsigned start, unsigned count) {
        T *item = static_cast<T *>(data) + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    bool empty() const { return size == 0; }
    T *begin() {
        T *first = static_cast<T *>(data);
        if (!size)
            first = 0;
        return first;
    }
    T *end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class BGSKeyword;
struct KeywordChance {
    BGSKeyword *keyword;
    unsigned chance;
};
struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel, altLevelsPerTier;
    bool epic;
    BSScrapArray<KeywordChance> keywordChances;
};
class ContainerItemExtra {
    TESForm *pOwnerForm;
    void *pUnion;
    float fHealthMult;
public:
    ~ContainerItemExtra();
};
struct CALCED_OBJECT {
    TESBoundObject *object;
    const char *overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};
class BGSPrimitive;
class BGSObjectInstanceExtra;
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR *) {}
    NiPoint3 kLocation, kDirection;
    TESBoundObject *pObject;
    TESObjectCELL *pInterior;
    TESWorldSpace *pWorld;
    TESObjectREFR *pReference;
    BGSPrimitive *pAddPrimitive;
    void *pAdditionalData;
    ExtraOwner spExtra;
    INSTANCE_FILTER *pInstanceFilter;
    BGSObjectInstanceExtra *pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist, bClearStillLoadingFlag, bInitializeScripts, bInitiallyDisabled;

    __forceinline NEW_REFR_DATA(const NiPoint3 &pos, const NiPoint3 &rot, TESBoundObject *object,
                                TESObjectCELL *cell, TESWorldSpace *world, ExtraDataList *extra = 0,
                                INSTANCE_FILTER *filter = 0, bool persist = false, bool disabled = false)
        : kLocation(pos), kDirection(rot), pObject(object), pInterior(cell), pWorld(world),
          pReference(0), pAddPrimitive(0), pAdditionalData(0), spExtra(extra), pInstanceFilter(filter),
          pModExtra(0), uiMaxLevel(0), bForcePersist(persist), bClearStillLoadingFlag(true),
          bInitializeScripts(true), bInitiallyDisabled(disabled) {}
};

class TESDataHandler {
public:
    RefHandle CreateReferenceAtLocation(NEW_REFR_DATA &data);
};
extern TESDataHandler *DAT_1458cf080;
extern void FUN_1404115c0(TESObjectREFR *self, bool abVal);
extern void FUN_141403c20(TESObjectREFR &arAttachParent, TESObjectREFR &arAttachChild);
// The all-below mode is passed as a zero integer in the fifth argument.
extern void FUN_14015bdb0(TESLeveledList *, unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT> &,
                          int, bool, INSTANCE_FILTER *, const char *);
extern void *FUN_1400030d0(size_t size);
enum { kAmmo = 0x2c, kLeveledActor = 0x2e, kLeveledItem = 0x38 };

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x14140a820
TESObjectREFR *PlaceAtMeHelper(const NiPoint3 &aPos, const NiPoint3 &aRot, TESObjectCELL *apCell,
                              TESWorldSpace *apWorld, TESForm &arObject, unsigned auiCount,
                              unsigned short ausCalcLevel, bool abForcePersist, bool abInitiallyDisable,
                              bool abTransient, TESObjectREFR *apAttachParent) {
    TESObjectREFR *pplacedRef = 0;
    RefHandle handle;
    handle.iBits = DAT_1438cce04;
    if (arObject.cFormType == kLeveledActor || arObject.cFormType == kLeveledItem) {
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        FUN_14015bdb0(&static_cast<LeveledObject &>(arObject).list, ausCalcLevel,
                      static_cast<unsigned short>(auiCount), calcobjA, 0, true, 0, 0);
        for (CALCED_OBJECT &item : calcobjA) {
            if (item.object) {
                while (item.count > 0 && auiCount > 0) {
                    if (item.object->cFormType == kAmmo) {
                        unsigned count = unsigned(item.count) < auiCount ? item.count : auiCount;
                        ExtraOwner extra(new (MemoryManager::Instance().Allocate(
                            sizeof(ExtraDataList), 0, false)) ExtraDataList);
                        extra.ptr->SetCount(short(count < 32767 ? count : 32767));
                        NEW_REFR_DATA refData(aPos, aRot, item.object, apCell, apWorld,
                                              extra.ptr, 0, abForcePersist, abInitiallyDisable);
                        handle = DAT_1458cf080->CreateReferenceAtLocation(refData);
                        auiCount -= count;
                        item.count = 0;
                    } else {
                        NEW_REFR_DATA refData(aPos, aRot, item.object, apCell, apWorld,
                                              0, &item.instanceFilter, abForcePersist);
                        handle = DAT_1458cf080->CreateReferenceAtLocation(refData);
                        NiPointer<TESObjectREFR> spplacedref;
                        RefHandle placed = handle;
                        FUN_14000ac90(placed, spplacedref);
                        if (item.overrideName && spplacedref.ptr)
                            spplacedref.ptr->spExtraList.pPtr->SetOverrideName(item.overrideName);
                        --item.count;
                        --auiCount;
                    }
                }
            }
            if (!auiCount)
                break;
        }
    } else if (arObject.IsBoundObject()) {
        TESBoundObject *object = static_cast<TESBoundObject *>(&arObject);
        if (object->cFormType == kAmmo) {
            ExtraOwner extra(new (FUN_1400030d0(sizeof(ExtraDataList))) ExtraDataList);
            extra.ptr->SetCount(short(auiCount < 32767 ? auiCount : 32767));
            NEW_REFR_DATA refData(aPos, aRot, object, apCell, apWorld,
                                  extra.ptr, 0, abForcePersist, abInitiallyDisable);
            handle = DAT_1458cf080->CreateReferenceAtLocation(refData);
        } else {
            NEW_REFR_DATA refData(aPos, aRot, object, apCell, apWorld,
                                  0, 0, abForcePersist, abInitiallyDisable);
            for (unsigned i = 0; i < auiCount; ++i)
                handle = DAT_1458cf080->CreateReferenceAtLocation(refData);
        }
    }
    if (handle.iBits) {
        NiPointer<TESObjectREFR> spplacedref;
        RefHandle placed = handle;
        FUN_14000ac90(placed, spplacedref);
        if (spplacedref.ptr) {
            pplacedRef = spplacedref.ptr;
            if (abTransient)
                FUN_1404115c0(pplacedRef, true);
            if (apAttachParent)
                FUN_141403c20(*apAttachParent, *pplacedRef);
        }
    }
    return pplacedRef;
}
}
}
