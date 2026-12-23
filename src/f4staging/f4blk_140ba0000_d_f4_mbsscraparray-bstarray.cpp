// src/f4staging/f4blk_140ba0000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSExtraData.h"
#include <new>

// @f4 0x140bade50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bade50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class BGSInventoryList;
class HandleManager;

class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = this->size;
            if (uiCount) {
                size_t ulCount = uiCount;
                T* pIter = pItems;
                do {
                    pIter->~T();
                    ++pIter;
                    --ulCount;
                } while (ulCount);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObj) {
        if (m_pObject != apObj) {
            if (apObj) {
                apObj->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = apObj;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T** operator&() { return &m_pObject; }

    T* m_pObject;
};



class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    uint8_t pad00[0x18];
};

class BGSInventoryList {
public:
    uint8_t pad00[0x08];
    BaseExtraList Extra;     // 0x08
    BSReadWriteLock Lock;    // 0x20
};

class TESObjectREFR {
public:
    void IncRefCount() { Ref.IncRefCount(); }
    void DecRefCount() {
        Ref.DecRefCount();
    }
    uint8_t pad00[0x20];
    BSHandleRefObject Ref;               // 0x20
    uint8_t pad30[0xd0];
    BGSInventoryList* pInventoryList;    // 0x100
};


struct HandleTableEntry {
    NiPointer<TESObjectREFR> spPointer;
    uint32_t iHandleEntryBits;
    uint32_t pad0c;
};
extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) {
    uint32_t iBits = arHandle.iBits;
    if (iBits != 0) {
        uint32_t iIndex = iBits & 0x1fffff;
        HandleTableEntry& rEntry = DAT_1438cd030[iIndex];
        arOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            !arOut.m_pObject ||
            (arOut.m_pObject->Ref.m_uiRefCount >> 11) != iIndex) {
            arOut = 0;
        }
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

template <class Mgr>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        Mgr::GetSmartPointer(arHandle, *this);
    }
};
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

namespace BuildABot {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

struct ModIndexChain {
    bool** ppFlag;
    void* pMods;
    bool* pFlag;
    void** ppMods;
};

void FUN_140bb3740(BSExtraData* apExtra, void* apFunctor);
void FUN_140bb3b10(void* apFunctor, void* apPairList);

struct GlobalFormData {
    uint8_t pad00[0x50];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequired;
};
extern GlobalFormData* DAT_1459de2e0;
extern const char* DAT_1437324d0;
extern const char* DAT_1437324e8;
extern const char* DAT_143732500;
extern const char* DAT_143732518;
extern const char* DAT_143732530;
extern const char DAT_142d1aa70[];

namespace UIUtils {
    void PlayMenuSound(const char* apSound);
}

class ExamineMenu;
namespace ExamineConfirmMenu {
    class ICallback {
    public:
        ICallback(ExamineMenu* apMenu) : pThisMenu(apMenu) {}
        virtual ~ICallback() {}
        ExamineMenu* pThisMenu;
    };
    struct InitData {
        InitData(const char* apTitle, const char* apBody, bool abFlag);
        uint8_t pad[0x20];
    };
    struct InitDataBuild {
        InitDataBuild(
            const char* apTitle,
            const char* apItemName,
            const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& arReq,
            const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
        uint8_t pad[0x40];
    };
    struct InitDataScrap {
        InitDataScrap(
            const char* apTitle,
            const char* apBody,
            const char* apBtn,
            const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arReq);
        uint8_t pad[0x40];
    };
}

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        ~ModChoiceData();
        uint8_t pad[0x38];
    };
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual const char* GetBuildName();

    bool GenerateBestRecipe(
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequired,
        const BGSInventoryList& arInv,
        BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
    uint8_t pad08[0x248];
    uint8_t Inventory[0x40]; // 0x250
};



class RobotModMenu;

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback);
};

namespace {
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    BaseBotConfirmCallback(ExamineMenu* apMenu) : ICallback(apMenu) {}
};

class FavoriteMissingComponentsConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    FavoriteMissingComponentsConfirmCallback(ExamineMenu* apMenu, const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arMissing)
        : ICallback(apMenu), MissingItems(arMissing) {}
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> MissingItems;
};
}

class RobotModMenu : public ExamineMenu {
public:
    void ShowBaseBotConfirm(bool ModBuildConfirm);
};

__forceinline ExamineConfirmMenu::InitData* MakeBuildData(
    void* apMem,
    RobotModMenu* apMenu,
    GlobalFormData* apGlobal,
    const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed)
{
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& rReq = *apGlobal->pRequired;
    const char* pTitle = DAT_1437324e8;
    return reinterpret_cast<ExamineConfirmMenu::InitData*>(
        new (apMem) ExamineConfirmMenu::InitDataBuild(pTitle, reinterpret_cast<WorkbenchMenuBase*>(apMenu)->GetBuildName(), rReq, arConsumed));
}

// src: PC_PDB_2019 0x140bade50
void RobotModMenu::ShowBaseBotConfirm(bool ModBuildConfirm) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());

    BGSInventoryList* pInv = sprobot->pInventoryList;
    BSExtraData* pExtra = 0;
    {
        BSAutoReadLock lock(pInv->Lock);
        pExtra = pInv->Extra.GetExtraData(0x35);
    }

    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator> Mods;
    bool bFound = false;
    ModIndexChain chain;
    chain.pMods = &Mods;
    chain.pFlag = &bFound;
    chain.ppMods = &chain.pMods;
    chain.ppFlag = &chain.pFlag;
    FUN_140bb3740(pExtra, &chain);

    BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > totalConsumedItems;
    GlobalFormData* pGlobal = DAT_1459de2e0;
    bool bRecipeOk = false;
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> requiredCopy;

    if (pGlobal) {
        bRecipeOk = GenerateBestRecipe(pGlobal->pRequired, *reinterpret_cast<const BGSInventoryList*>(&this->Inventory), totalConsumedItems);
        void* pRequiredCopyPtr = &requiredCopy;
        FUN_140bb3b10(&pRequiredCopyPtr, pGlobal->pRequired);
    }

    if (ModBuildConfirm) {
        if (bRecipeOk) {
            UIUtils::PlayMenuSound("UIMenuCancel");
            void* pMem = MemoryManager::Instance().Allocate(0x20, 0, false);
            ExamineConfirmMenu::InitData* pData = pMem ? new (pMem) ExamineConfirmMenu::InitData(DAT_1437324d0, DAT_142d1aa70, false) : 0;
            ShowConfirmMenu(pData, 0);
        } else {
            void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
            FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
            void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
            ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
                new (pDataMem) ExamineConfirmMenu::InitDataScrap(DAT_143732500, DAT_143732518, DAT_143732530, requiredCopy)) : 0;
            ShowConfirmMenu(pScrap, pFavCb);
        }
    } else if (bRecipeOk) {
        void* pCbMem = MemoryManager::Instance().Allocate(0x10, 0, false);
        BaseBotConfirmCallback* pBotCb = pCbMem ? new (pCbMem) BaseBotConfirmCallback(this) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pBuild = pDataMem ? MakeBuildData(pDataMem, this, pGlobal, totalConsumedItems) : 0;
        ShowConfirmMenu(pBuild, pBotCb);
    } else {
        void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
        FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
            new (pDataMem) ExamineConfirmMenu::InitDataScrap(DAT_143732500, DAT_143732518, DAT_143732530, requiredCopy)) : 0;
        ShowConfirmMenu(pScrap, pFavCb);
    }

    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}
}   // namespace f4m_140bade50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
