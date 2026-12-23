// src/f4staging/f4blk_141420000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"

// @f4 0x14142cfa0
namespace f4m_14142cfa0 {
class HandleManager;

class ActorValueInfo {
public:
    char formAndValueData[0x16c];
    unsigned int uFlags;    // 0x16c
    int eAVType;            // 0x170
};

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() : pObject(0) {}
    NiPointer(const NiPointer &arCopy) {
        T *pNew = arCopy.pObject;
        if (pNew)
            pNew->IncRefCount();
        pObject = pNew;
    }
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &aspSmartPointerOut);
};

// Add takes a counted copy by value and receives its address.
extern unsigned int FUN_14021eaa0(void *apArray, NiPointer<TESObjectREFR> aspItem);

namespace Workshop {
bool IsResourceObject(TESObjectREFR &arRefr);
}

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ActorValueInfoIterator {
    ActorValueInfo **pCurrent;
    ActorValueInfoIterator(ActorValueInfo **apCurrent) : pCurrent(apCurrent) {}
    ActorValueInfoIterator(const ActorValueInfoIterator &arCopy) : pCurrent(arCopy.pCurrent) {}
    ActorValueInfo *operator*() const { return *pCurrent; }
    ActorValueInfoIterator &operator++() {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const ActorValueInfoIterator &arRhs) const { return pCurrent != arRhs.pCurrent; }
};

class ActorValueInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ActorValueInfo **QData() const { return static_cast<ActorValueInfo **>(data); }
    ActorValueInfoIterator begin(unsigned int count) const {
        ActorValueInfo **pFirst = 0;
        if (count)
            pFirst = QData();
        return ActorValueInfoIterator(pFirst);
    }
    ActorValueInfoIterator end(unsigned int count) const {
        if (!count)
            return ActorValueInfoIterator(0);
        return ActorValueInfoIterator(QData() + count);
    }
};

class TESDataHandler {
public:
    char precedingFormArrays[0x998];
    ActorValueInfoArray ActorValueInfoA;    // 0x998
};

extern TESDataHandler *DAT_1458cf080;

namespace GameScript { namespace {
class GetWorkshopResourceObjectsLinkedRefChildVisitor;

struct CountResourcesClosure {
    GetWorkshopResourceObjectsLinkedRefChildVisitor *pThis;
    NiPointer<TESObjectREFR> *pspitem;
    unsigned int *puinonzeroResourceCount;
    unsigned int *puimatchingResourceCount;
};

extern BSContainer::ForEachResult FUN_141407cc0(CountResourcesClosure *apClosure, ActorValueInfo *apInfo);

struct AddResourceObjectFunctor {
    AddResourceObjectFunctor() {}
};

// CheckItem receives the address of an empty functor as its fourth argument.
extern bool FUN_14141bc40(GetWorkshopResourceObjectsLinkedRefChildVisitor *apThis, TESObjectREFR &arRefr,
                          const ActorValueInfo &arInfo, const AddResourceObjectFunctor &arFunctor);

static inline bool IsDisabled(const TESObjectREFR &arRefr) { return (arRefr.iFormFlags & 0x800) != 0; }
static inline bool IsDeleted(const TESObjectREFR &arRefr) { return (arRefr.iFormFlags & 0x20) != 0; }
static inline bool IsHidden(const ActorValueInfo &arInfo) { return (arInfo.uFlags & 2) != 0; }

static __forceinline void ForEachResourceValue(ActorValueInfoIterator aIter, const ActorValueInfoArray &arArray,
                                               unsigned int count, CountResourcesClosure &arClosure) {
    ActorValueInfoIterator last = arArray.end(count);
    for (; aIter != last; ++aIter) {
        ActorValueInfo *pInfo = *aIter;
        if (pInfo && pInfo->eAVType == 9 && !IsHidden(*pInfo)) {
            if (FUN_141407cc0(&arClosure, pInfo) == BSContainer::kStop)
                break;
        }
    }
}

class GetWorkshopResourceObjectsLinkedRefChildVisitor {
public:
    void *pResultsA;
    const ActorValueInfo *pResourceValue;
    int eType;

    // The incoming handle is indirect, and the lookup uses its address unchanged.
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhItem);
};

// src: PC_PDB_2019 0x14142cfa0
BSContainer::ForEachResult GetWorkshopResourceObjectsLinkedRefChildVisitor::operator()(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhItem) {
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arhItem, spitem);
    if (spitem.pObject && !IsDisabled(*spitem.pObject) && !IsDeleted(*spitem.pObject) &&
        Workshop::IsResourceObject(*spitem.pObject)) {
        if (pResourceValue) {
            if (FUN_14141bc40(this, *spitem.pObject, *pResourceValue, AddResourceObjectFunctor()))
                FUN_14021eaa0(pResultsA, spitem);
        } else {
            unsigned int uinonzeroResourceCount = 0;
            unsigned int uimatchingResourceCount = 0;
            CountResourcesClosure countResources;
            countResources.pspitem = &spitem;
            countResources.puinonzeroResourceCount = &uinonzeroResourceCount;
            countResources.puimatchingResourceCount = &uimatchingResourceCount;
            ActorValueInfoArray &arArray = DAT_1458cf080->ActorValueInfoA;
            const unsigned int count = arArray.size;
            countResources.pThis = this;
            ForEachResourceValue(arArray.begin(count), arArray, count, countResources);
            if (eType == 2 && uimatchingResourceCount == uinonzeroResourceCount)
                FUN_14021eaa0(pResultsA, spitem);
        }
    }
    return BSContainer::kContinue;
}

} }
}   // namespace f4m_14142cfa0
