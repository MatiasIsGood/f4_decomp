// src/f4staging/f4blk_140b20000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x140b27840
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b27840 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject : public TESForm {
};

struct TESFullName {
    static const char* GetFullName(const TESForm* apForm);
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        explicit iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunc) {
        for (T& rItem : *this) {
            if (arFunc(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (BSScrapArrayAllocator::data) {
            BSScrapArrayAllocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiThreadID;
    volatile uint32_t uiSem;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* spStackData;
};

class BGSInventoryList {
public:
    uint64_t aEventSourceState[11];
    BSTArray<BGSInventoryItem> kData;
    float fCachedWeight;
    uint32_t uiCachedFlags;
    BSReadWriteLock rwLock;
};

class TESContainer;
class TESObjectREFR;

TESContainer* FUN_1404011f0(TESObjectREFR* apRef);

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
    };

    namespace GFx {
        class Movie : public RefCountVImpl {
        public:
            void Release();
        };

        class Value;
    }

    template <class T>
    class Ptr {
    public:
        Ptr(T* apObj) {
            if (apObj)
                apObj->AddRef();
            pObject = apObj;
        }
        Ptr(const Ptr& arOther) {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr() {
            if (pObject)
                pObject->Release();
        }

        T* pObject;
    };
}

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* apComponent) const;
};

extern FavoritesManager* DAT_145a5fc90;

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> ComponentArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > ScrapComponentArray;

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pRecipe;
        void* pMod;
        ComponentArray* pComponents;
        void* pLooseMod;
        uint64_t aChoiceFlags[3];
    };

    bool GenerateBestRecipe(
        ComponentArray* apComponents,
        const BGSInventoryList& arInventory,
        ScrapComponentArray& arOutScrap);

    uint64_t aMenuBase[8];
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint64_t aMenuState[19];
    TESObjectREFR* pInventoryRef;
    uint64_t aWorkbenchState[45];
    BGSInventoryList kInventoryList;
    BSTArray<ModChoiceData> aModChoiceData;
    uint32_t uiCurrentModIndex;
};

struct MiscItemFinder;
BSContainer::ForEachResult FUN_140b2f8f0(MiscItemFinder* apFinder, BGSInventoryItem* apItem);

struct ContainerObjectAdapter {
    BGSInventoryItem* pScratch;
    MiscItemFinder* pFinder;
};

void FUN_140b2b4d0(TESContainer* apContainer, ContainerObjectAdapter& arFunc);

struct MiscItemFinder {
    MiscItemFinder(
        TESBoundObject* apForm,
        Scaleform::GFx::Value* apComponentsArr,
        Scaleform::GFx::Movie* apMovie,
        uint32_t auiIndex,
        WorkbenchMenuBase* apMenu,
        ComponentArray* apRecipeComponents,
        const BGSInventoryList& arInventory)
        : aComponents()
        , pForm(apForm)
        , pComponentsArr(apComponentsArr)
        , spMovie(apMovie)
        , uiIndex(auiIndex)
        , uiFoundCount(0) {
        apMenu->GenerateBestRecipe(apRecipeComponents, arInventory, aComponents);
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) {
        return FUN_140b2f8f0(this, &arItem);
    }

    ScrapComponentArray aComponents;
    TESBoundObject* pForm;
    Scaleform::GFx::Value* pComponentsArr;
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint32_t uiIndex;
    uint32_t uiFoundCount;
};

class TESObjectREFR {
public:
    uint64_t aRefState[31];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140b27840
struct ExamineComponentVisitor {
    WorkbenchMenuBase* pMenu;
    Scaleform::GFx::Value* pComponentsArr;
    uint32_t* pIndex;
    uint32_t* pFlags;

    // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult operator()(TESBoundObject* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b27840
BSContainer::ForEachResult ExamineComponentVisitor::operator()(TESBoundObject* apForm, uint32_t auiCount) const {
    if (apForm->IsBoundObject()) {
        const char* pFullName = TESFullName::GetFullName(apForm);
        if (strlen(pFullName)) {
            uint32_t uiIndex = (*pIndex)++;
            MiscItemFinder invfunc(
                apForm,
                pComponentsArr,
                pMenu->spMovie.pObject,
                uiIndex,
                pMenu,
                static_cast<WorkbenchMenuBase::ModChoiceData*>(pMenu->aModChoiceData.data)[pMenu->uiCurrentModIndex].pComponents,
                pMenu->kInventoryList);

            TESObjectREFR* pRef = pMenu->pInventoryRef;
            BGSInventoryList* pList = pRef->pInventoryList;
            if (pList) {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
                pList->kData.ForEach(invfunc);
            } else {
                TESContainer* pContainer = FUN_1404011f0(pRef);
                if (pContainer) {
                    BGSInventoryItem& rScratch = BGSInventoryItem::GetScratchItem();
                    ContainerObjectAdapter kAdapter = { &rScratch, &invfunc };
                    FUN_140b2b4d0(pContainer, kAdapter);
                }
            }

            if (DAT_145a5fc90->IsComponentFavorite(apForm)) {
                *pFlags |= 1;
            } else if (!DAT_145a5fc90->IsComponentFavorite(apForm) && invfunc.uiFoundCount < auiCount) {
                *pFlags |= 2;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b27840
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
