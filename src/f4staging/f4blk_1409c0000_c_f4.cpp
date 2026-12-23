// src/f4staging/f4blk_1409c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409cc290
namespace f4m_1409cc290 {
class BGSBipedObjectForm;
class BGSKeyword;
struct BSExtraData;
class TBO_InstanceData;
class TESContainer;
class TESObjectREFR;
class NiNode;

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    bool IsBroken() const;
    BSExtraData* GetByType(unsigned char aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void IncRef() const { _InterlockedIncrement(&uiRefCount); }
    long DecRef() const { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: reasoned names (form type values)
enum
{
    ARMO_ID = 0x1d
};

// Slot 1 is the keyword test.  src: PC_PDB_2019 (class name), reasoned member name
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// Only the members this function reads are placed.
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unk008[0xc];
    unsigned int iFormID;        // 0x14
    unsigned short usFlags;      // 0x18
    unsigned char cFormType;     // 0x1a
};

class TESBoundObject : public TESForm
{
};

class TESObjectARMO : public TESBoundObject
{
public:
    unsigned char unk020[0x1f0];
    IKeywordFormBase Keywords;   // 0x210
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
};

BGSBipedObjectForm* FUN_140138af0(TESForm* apForm);   // BGSBipedObjectForm::GetFormAsBipedObject
BGSKeyword* FUN_1401e2a10();                           // PowerArmor::GetFrameKeyword

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// Only the layout and the walk ends of the engine's array.
template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // 0x10
    unsigned int uiPad14;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

// A plain forward iterator over the inventory list's items.
class BGSInventoryItemIterator
{
public:
    explicit BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

class TESObjectREFR
{
public:
    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    TESContainer* FUN_1404011f0();   // TESObjectREFR::HasContainer

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            BGSInventoryItemIterator it(pList->uiSize == 0 ? 0 : pList->pData);
            BGSInventoryItemIterator itEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; it != itEnd; ++it)
            {
                if (arFunctor(*it) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0();
            if (pContainer)
            {
                FUN_1409d9770(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    bool IsFurniture() const;
    NiNode* Get3D() const;   // a virtual in the game (slot 140)

    unsigned char unk000[0xe0];
    void* pLoadedData;                  // 0xe0
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    ExtraDataList* pExtraList;          // 0x100
};

// The data handler's list of the forms of one type.
class TESDataHandler
{
public:
    unsigned char unk000[0xdd0];
    BSTArray<TESForm*> Forms;    // 0xdd0, the forms of the type this function walks
};

extern TESDataHandler* DAT_1458cf080;   // the data handler singleton

class TaskQueueInterface
{
public:
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abFlag, BGSInventoryItem* apItem, bool abAddedFusionCore,
                                             bool abFlag2);
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

namespace
{
void MoveItemToPlayerInventory(TESObjectREFR& arFurniture, TESBoundObject& arObject, unsigned int auiStackID);
}

// The form walk's closure (the original is a lambda; its body is at 0x1409d3700).
struct AttachItemFunctor
{
    AttachItemFunctor(TESBoundObject& aItem, TESObjectREFR& aFurniture, bool& aFound, bool& aFromContainer, bool& aAttaches,
                      bool& aAddedFusionCore) :
        arItem(aItem), arArmorFurniture(aFurniture), bfound(aFound), abFromContainer(aFromContainer),
        battachesToArmor(aAttaches), baddedFusionCore(aAddedFusionCore)
    {
    }
    BSContainer::ForEachResult FUN_1409d3700(TESForm* apForm) const;

    TESBoundObject& arItem;
    TESObjectREFR& arArmorFurniture;
    bool& bfound;
    bool& abFromContainer;
    bool& battachesToArmor;
    bool& baddedFusionCore;
};

// What the form walk's closure works with; only what its body reads.
class BGSObjectInstanceExtra;

namespace BGSMod
{
namespace Attachment
{
class Mod
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apName, const TBO_InstanceData* apData) const;

    unsigned char unk000[0xc2];
    unsigned char cTargetFormType;   // 0xc2
};
}
}

class BGSObjectInstanceExtra
{
public:
    BGSObjectInstanceExtra();
    static void* operator new(size_t auiSize);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucIndex, unsigned char aucRank, bool abFlag);
};

// A recipe: the items it needs and the form it makes.
class BGSConstructibleObject : public TESForm
{
public:
    struct Component
    {
        TESForm* pForm;         // 0x00
        unsigned int uiCount;   // 0x08
    };

    unsigned char unk020[0x30];
    BSTArray<Component>* pRequiredItems;   // 0x50
    void* unk058;
    TESForm* pCreatedItem;                 // 0x60
};

// The mods one walk collects.
struct CollectedMods
{
    CollectedMods() : uiCount(0) {}

    BGSMod::Attachment::Mod* apMods[8];
    unsigned int uiCount;
};

// src: reasoned names (the extra data type of BGSObjectInstanceExtra; the form types of a recipe and of an object mod)
enum
{
    EXTRA_OBJECT_INSTANCE = 0x35,
    COBJ_ID = 0x8f,
    OMOD_ID = 0x90
};

// src: reasoned name (the scene graph update the body ends with)
void UpdateNode(NiNode* apNode);

// The inner walks the closure's body runs: other functions of the game's file, declared here by what they are given
// rather than with the closures the game passes them.
void FUN_1409db130(BGSObjectInstanceExtra* apExtra, BGSConstructibleObject*& arpRecipe, CollectedMods& arMods);
void FUN_1409daf20(TESObjectREFR& arRef, BGSMod::Attachment::Mod*& arpMod, bool& arbAttaches);
void FUN_1409db310(BGSObjectInstanceExtra* apExtra, BGSMod::Attachment::Mod*& arpMod, TESBoundObject& arItem, bool& arbAddedFusionCore,
                   TESObjectREFR& arRef, bool& arbAdd, CollectedMods& arMods);
BSContainer::ForEachResult FUN_1409d3100(NiNode*& arpRoot, BGSMod::Attachment::Mod* apMod);

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// The closure's body: when the form is the recipe that turns the item into an object mod, takes that mod off the
// furniture's armor (the item is leaving) or puts it on (the item is arriving). The game compiles it in the same file
// as its caller, and the caller depends on the body being visible. It follows the game's function but is not checked
// byte for byte here.
BSContainer::ForEachResult AttachItemFunctor::FUN_1409d3700(TESForm* apForm) const
{
    if (apForm && apForm->cFormType == COBJ_ID)
    {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pRequiredItems)
        {
            BSTArray<BGSConstructibleObject::Component>::iterator it = pRecipe->pRequiredItems->begin();
            if (it != pRecipe->pRequiredItems->end() && (*it).pForm && (*it).pForm->iFormID == arItem.iFormID && pRecipe->pCreatedItem &&
                pRecipe->pCreatedItem->cFormType == OMOD_ID)
            {
                BGSObjectInstanceExtra* pInstanceExtra =
                    reinterpret_cast<BGSObjectInstanceExtra*>(arArmorFurniture.pExtraList->GetByType(EXTRA_OBJECT_INSTANCE));
                bfound = true;
                if (abFromContainer)
                {
                    if (pInstanceExtra)
                    {
                        CollectedMods mods;
                        FUN_1409db130(pInstanceExtra, pRecipe, mods);
                        if (mods.uiCount)
                        {
                            pInstanceExtra->RemoveMod(mods.apMods[0], 0xff);
                            NiNode* pRoot = arArmorFurniture.Get3D();
                            if (pRoot)
                            {
                                for (unsigned int i = 0; i < mods.uiCount; ++i)
                                {
                                    if (FUN_1409d3100(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                        break;
                                }
                                UpdateNode(pRoot);
                            }
                        }
                    }
                }
                else
                {
                    BGSMod::Attachment::Mod* pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pRecipe->pCreatedItem);
                    if (pMod->cTargetFormType == ARMO_ID)
                    {
                        if (arArmorFurniture.pLoadedData && arArmorFurniture.IsFurniture())
                            FUN_1409daf20(arArmorFurniture, pMod, battachesToArmor);
                        if (battachesToArmor)
                        {
                            bool bAdd = true;
                            if (pInstanceExtra)
                            {
                                CollectedMods mods;
                                FUN_1409db310(pInstanceExtra, pMod, arItem, baddedFusionCore, arArmorFurniture, bAdd, mods);
                                if (mods.uiCount)
                                {
                                    NiNode* pRoot = arArmorFurniture.Get3D();
                                    if (pRoot)
                                    {
                                        for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        {
                                            if (FUN_1409d3100(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                                break;
                                        }
                                    }
                                    for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        pInstanceExtra->RemoveMod(mods.apMods[i], 0xff);
                                }
                            }
                            else
                            {
                                pInstanceExtra = new BGSObjectInstanceExtra();
                                arArmorFurniture.pExtraList->AddExtra(reinterpret_cast<BSExtraData*>(pInstanceExtra));
                            }
                            if (bAdd)
                            {
                                pInstanceExtra->AddMod(*pMod, 0, 1, true);
                                NiNode* pRoot = arArmorFurniture.Get3D();
                                if (pRoot)
                                {
                                    pMod->TryAttach3DRecurse(pRoot, 0, 0);
                                    if (PowerArmor::IsPowerArmorBattery(&arItem))
                                        baddedFusionCore = true;
                                    UpdateNode(pRoot);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bfound ? BSContainer::STOP : BSContainer::CONTINUE;
}

struct FindArmorStackFunctor;

// The stack walk's closure (the original is a lambda inside the item walk's lambda).
struct MatchStackFunctor
{
    MatchStackFunctor(BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult, BGSInventoryItem& aItem,
                      unsigned int& aStackID) :
        aspItemExtra(aExtra), containerResult(aResult), arInvItem(aItem), uiarmorStackID(aStackID)
    {
    }

    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
    BGSInventoryItem& arInvItem;
    unsigned int& uiarmorStackID;
};

void FUN_1409db580(BGSInventoryItem* apItem, const MatchStackFunctor& arFunctor);   // BGSInventoryItem::ForEachStack

// The item walk's closure (the original is a lambda): finds the furniture's armor piece that fills the item's slots.
struct FindArmorStackFunctor
{
    FindArmorStackFunctor(TESBoundObject*& aObj, BGSBipedObjectForm*& aBipObj, TESBoundObject& aItem, unsigned int& aStackID,
                          BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult) :
        pobj(aObj), pbipObj(aBipObj), arItem(aItem), uiarmorStackID(aStackID), aspItemExtra(aExtra), containerResult(aResult)
    {
    }

    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& arInvItem) const
    {
        pobj = arInvItem.pObject;
        if (pobj && pobj->cFormType == ARMO_ID)
        {
            BGSBipedObjectForm* pInvBipObj = FUN_140138af0(pobj);
            if (pInvBipObj && pInvBipObj->FillsMatchingBipedSlots(pbipObj))
            {
                if (pobj->iFormID == arItem.iFormID)
                {
                    uiarmorStackID = 0;
                    FUN_1409db580(&arInvItem, MatchStackFunctor(aspItemExtra, containerResult, arInvItem, uiarmorStackID));
                }
                else
                {
                    uiarmorStackID = 0;
                    containerResult = BSContainer::STOP;
                }
            }
        }
        return containerResult;
    }

    TESBoundObject*& pobj;
    BGSBipedObjectForm*& pbipObj;
    TESBoundObject& arItem;
    unsigned int& uiarmorStackID;
    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
};

void FUN_1409d9770(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<FindArmorStackFunctor>& arFunctor);

namespace PowerArmor
{
void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                        BSTSmartPointer<const ExtraDataList> aspItemExtra);
}

// src: PC_PDB_2019 0x1409cc290
void PowerArmor::HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                                    BSTSmartPointer<const ExtraDataList> aspItemExtra)
{
    MemoryContextScope memoryContext(0x65);
    bool bfound = false;
    bool battachesToArmor = false;
    bool baddedFusionCore = false;
    AttachItemFunctor attachItem(arItem, arArmorFurniture, bfound, abFromContainer, battachesToArmor, baddedFusionCore);
    BSTArray<TESForm*>& rForms = DAT_1458cf080->Forms;
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && attachItem.FUN_1409d3700(pForm) == BSContainer::STOP)
            break;
    }
    if (!battachesToArmor && !abFromContainer)
    {
        if (arItem.cFormType == ARMO_ID && static_cast<TESObjectARMO&>(arItem).Keywords.HasKeyword(FUN_1401e2a10(), 0) &&
            !(aspItemExtra && aspItemExtra->IsBroken()))
        {
            BGSBipedObjectForm* pbipObj = FUN_140138af0(&arItem);
            if (pbipObj)
            {
                unsigned int uiarmorStackID = 0;
                TESBoundObject* pobj = 0;
                BSContainer::ForEachResult containerResult = BSContainer::CONTINUE;
                FindArmorStackFunctor findArmorStack(pobj, pbipObj, arItem, uiarmorStackID, aspItemExtra, containerResult);
                arArmorFurniture.ForEachInventoryItem(findArmorStack);
                if (containerResult == BSContainer::STOP)
                {
                    MoveItemToPlayerInventory(arArmorFurniture, *pobj, uiarmorStackID);
                }
            }
        }
        else
        {
            MoveItemToPlayerInventory(arArmorFurniture, arItem, 0);
        }
    }
    DAT_145ac64f0->QueueSyncPowerArmorFurnitureVisuals(&arArmorFurniture, true, 0, baddedFusionCore, false);
}
}   // namespace f4m_1409cc290

// @f4 0x1409cc6a0
namespace f4m_1409cc6a0 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// Extra data type ids, passed as a byte.
const unsigned char EXTRA_DATA_CD = 0xCD;
const unsigned char EXTRA_DATA_CE = 0xCE;

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char aeType);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

class ExtraDataList {
public:
    char GetPowerArmorState() const;
    bool GetPowerArmorHandle(ObjectRefHandle& arHandle) const;

    void RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        BaseExtraList_.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtraList_;     // +0x08
    BSReadWriteLock ExtraRWLock;      // +0x20
};

class TESRace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136(void* apUnknown, bool abUnknown);
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    ExtraDataList* pExtraList;        // +0x100
};

class Actor : public TESObjectREFR {
};

class BGSDynamicPersistenceManager {
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abUnknown);
};

// BGSDynamicPersistenceManager::pInstanceS (set at run time).
extern BGSDynamicPersistenceManager* DAT_1458d0888;

namespace PowerArmor {
    TESRace* GetPowerArmorRace();
    void HandleKill(Actor& arWearer);
}

class TESRace : public TESForm {
};

// src: PC_PDB_2019 0x1409cc6a0
void PowerArmor::HandleKill(Actor& arWearer)
{
    const char cState = arWearer.pExtraList->GetPowerArmorState();
    if (static_cast<unsigned char>(cState - 3) <= 1) {
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CD);
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CE);
        ObjectRefHandle harmorFurniture;
        arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
        NiPointer<TESObjectREFR> sparmorFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
        if (sparmorFurniture) {
            sparmorFurniture->VirtualSlot136(nullptr, true);
            sparmorFurniture->VirtualSlot176();
            if (cState == 3) {
                BGSDynamicPersistenceManager* pManager = DAT_1458d0888;
                pManager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
            }
        }
    }
}
}   // namespace f4m_1409cc6a0

// @f4 0x1409cc980
namespace f4m_1409cc980 {
struct BSReadWriteLock_1409cc980
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESRace;

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

struct KeywordData_1409cc980
{
    uint8_t pad[8];
    uint8_t list[0x18];
    BSReadWriteLock_1409cc980 lock;     // 0x20
};

bool FUN_140080710(void* list, uint8_t keyword);

struct Actor_1409cc980
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual TESRace* GetRace();
    uint8_t pad[0x100 - 8];
    KeywordData_1409cc980* data;        // 0x100

    bool FUN_1409cc980();
};

struct BSAutoWriteLock_1409cc980
{
    explicit BSAutoWriteLock_1409cc980(BSReadWriteLock_1409cc980* l) throw() : lock(l) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1409cc980() throw() { if (lock) lock->FUN_141b10bf0(); }
    BSReadWriteLock_1409cc980* lock;
};

bool Actor_1409cc980::FUN_1409cc980()
{
    bool has;
    {
        KeywordData_1409cc980* d = data;
        BSAutoWriteLock_1409cc980 guard(&d->lock);
        has = FUN_140080710(d->list, 0xbb);
    }
    if (has && GetRace() == PowerArmor::GetPowerArmorRace())
        return true;
    return false;
}
}   // namespace f4m_1409cc980

// @f4 0x1409cca10
namespace f4m_1409cca10 {
class HandleManager;

// src: PC_PDB_2019 (NiRefObject: the virtual functions and the reference count)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();   // src: modding-community layout (virtual slot 1)
    long uiRefCount;
};

// src: RTTI (BSHandleRefObject; the low 10 bits of the count hold the references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

extern const uint32_t DAT_1438cce04;  // the value of an empty handle

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    uint32_t uiHandle;   // src: reasoned name
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESBoundObject;
class TESObjectREFR;

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x140099b90
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& ahPowerArmor) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};


// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class TESFurniture;
class TESNPC;
class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESObjectARMO;

enum SEX
{
    SEX_MALE,     // guess
    SEX_FEMALE    // guess
};

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // src: PC_PDB_2019 0x140d74610
    SEX GetSex() const;
    // src: PC_PDB_2019 0x140da4320
    TESNPC* GetNPC() const;
    // src: reasoned name (the race member)
    TESRace* GetRace() const { return pRace; }
    // src: reasoned name (whether this actor is the player character)
    bool IsPlayerRef() const;

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
    ActorMover* pActorMover;                 // +308
    BGSKeyword* pSpeakingAnimArchType;       // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // +318
    TESPackage* pInitialPackage;             // +320
    CombatController* pCombatController;     // +328
    TESFaction* pVendorFaction;              // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;     // +370
    uint32_t eCriticalStage;                 // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    uint32_t hDialogueItemTarget;            // +37C BSPointerHandle, simplified to its 4 bytes
    uint32_t hCurrentCombatTarget;           // +380 BSPointerHandle, simplified to its 4 bytes
    uint32_t hMyKiller;                      // +384 BSPointerHandle, simplified to its 4 bytes
    float fCheckMyDeadBodyTimer;             // +388
    float fVoiceTimer;                       // +38C
    float fVoiceLengthTotal;                 // +390
    float fUnderWaterTimer;                  // +394
    int iThiefCrimeStamp;                    // +398
    int iActionValue;                        // +39C
    float fTimeronAction;                    // +3A0
    uint32_t fCalculateVendorFactionTimer;   // +3A4 AITimeStamp, simplified to its 4 bytes
    unsigned int iIntimidateBribeDayStamp;   // +3A8
    float fEquippedWeight;                   // +3AC
    // +3B0 AddedSpellsA (24 bytes, BSTSmallArray)
    uint64_t uiUnknown3B0;  // meaning unknown
    uint64_t uiUnknown3B8;  // meaning unknown
    uint64_t uiUnknown3C0;  // meaning unknown
    // +3C8 pMagicCastersA (32 bytes, ActorMagicCaster*[32B])
    uint64_t uiUnknown3C8;  // meaning unknown
    uint64_t uiUnknown3D0;  // meaning unknown
    uint64_t uiUnknown3D8;  // meaning unknown
    uint64_t uiUnknown3E0;  // meaning unknown
    // +3E8 pSelectedSpell (32 bytes, MagicItem*[32B])
    uint64_t uiUnknown3E8;  // meaning unknown
    uint64_t uiUnknown3F0;  // meaning unknown
    uint64_t uiUnknown3F8;  // meaning unknown
    uint64_t uiUnknown400;  // meaning unknown
    CastPowerItem* pCastPowerItems;          // +408
    TESForm* pSelectedPower;                 // +410
    TESRace* pRace;                          // +418
};

// Only the fields this function reaches; the base classes (TESActorBase and others) are collapsed.
class TESNPC
{
public:
    uint64_t uiUnknown000;   // meaning unknown (base classes)
    uint64_t uiUnknown008;   // meaning unknown (base classes)
    uint64_t uiUnknown010;   // meaning unknown (base classes)
    uint64_t uiUnknown018;   // meaning unknown (base classes)
    uint64_t uiUnknown020;   // meaning unknown (base classes)
    uint64_t uiUnknown028;   // meaning unknown (base classes)
    uint64_t uiUnknown030;   // meaning unknown (base classes)
    uint64_t uiUnknown038;   // meaning unknown (base classes)
    uint64_t uiUnknown040;   // meaning unknown (base classes)
    uint64_t uiUnknown048;   // meaning unknown (base classes)
    uint64_t uiUnknown050;   // meaning unknown (base classes)
    uint64_t uiUnknown058;   // meaning unknown (base classes)
    uint64_t uiUnknown060;   // meaning unknown (base classes)
    uint64_t uiUnknown068;   // meaning unknown (base classes)
    uint64_t uiUnknown070;   // meaning unknown (base classes)
    uint64_t uiUnknown078;   // meaning unknown (base classes)
    uint64_t uiUnknown080;   // meaning unknown (base classes)
    uint64_t uiUnknown088;   // meaning unknown (base classes)
    uint64_t uiUnknown090;   // meaning unknown (base classes)
    uint64_t uiUnknown098;   // meaning unknown (base classes)
    uint64_t uiUnknown0A0;   // meaning unknown (base classes)
    uint64_t uiUnknown0A8;   // meaning unknown (base classes)
    uint64_t uiUnknown0B0;   // meaning unknown (base classes)
    uint64_t uiUnknown0B8;   // meaning unknown (base classes)
    uint64_t uiUnknown0C0;   // meaning unknown (base classes)
    uint64_t uiUnknown0C8;   // meaning unknown (base classes)
    uint64_t uiUnknown0D0;   // meaning unknown (base classes)
    uint64_t uiUnknown0D8;   // meaning unknown (base classes)
    uint64_t uiUnknown0E0;   // meaning unknown (base classes)
    uint64_t uiUnknown0E8;   // meaning unknown (base classes)
    uint64_t uiUnknown0F0;   // meaning unknown (base classes)
    uint64_t uiUnknown0F8;   // meaning unknown (base classes)
    uint64_t uiUnknown100;   // meaning unknown (base classes)
    uint64_t uiUnknown108;   // meaning unknown (base classes)
    uint64_t uiUnknown110;   // meaning unknown (base classes)
    uint64_t uiUnknown118;   // meaning unknown (base classes)
    uint64_t uiUnknown120;   // meaning unknown (base classes)
    uint64_t uiUnknown128;   // meaning unknown (base classes)
    uint64_t uiUnknown130;   // meaning unknown (base classes)
    uint64_t uiUnknown138;   // meaning unknown (base classes)
    uint64_t uiUnknown140;   // meaning unknown (base classes)
    uint64_t uiUnknown148;   // meaning unknown (base classes)
    uint64_t uiUnknown150;   // meaning unknown (base classes)
    uint64_t uiUnknown158;   // meaning unknown (base classes)
    uint64_t uiUnknown160;   // meaning unknown (base classes)
    uint64_t uiUnknown168;   // meaning unknown (base classes)
    uint64_t uiUnknown170;   // meaning unknown (base classes)
    uint64_t uiUnknown178;   // meaning unknown (base classes)
    uint64_t uiUnknown180;   // meaning unknown (base classes)
    uint64_t uiUnknown188;   // meaning unknown (base classes)
    uint64_t uiUnknown190;   // meaning unknown (base classes)
    uint64_t uiUnknown198;   // meaning unknown (base classes)
    uint64_t uiUnknown1A0;   // meaning unknown (base classes)
    uint64_t uiUnknown1A8;   // meaning unknown (base classes)
    uint64_t uiUnknown1B0;   // meaning unknown (base classes)
    uint64_t uiUnknown1B8;   // meaning unknown (base classes)
    uint64_t uiUnknown1C0;   // meaning unknown (base classes)
    uint64_t uiUnknown1C8;   // meaning unknown (base classes)
    uint64_t uiUnknown1D0;   // meaning unknown (base classes)
    uint64_t uiUnknown1D8;   // meaning unknown (base classes)
    uint64_t uiUnknown1E0;   // meaning unknown (base classes)
    uint64_t uiUnknown1E8;   // meaning unknown (base classes)
    uint64_t uiUnknown1F0;   // meaning unknown (base classes)
    uint64_t uiUnknown1F8;   // meaning unknown (base classes)
    uint64_t uiUnknown200;   // meaning unknown (base classes)
    uint64_t uiUnknown208;   // meaning unknown (base classes)
    uint64_t uiUnknown210;   // meaning unknown (base classes)
    uint64_t uiUnknown218;   // meaning unknown (base classes)
    // +220 AttachParents (BGSAttachParentArray, 24 bytes)
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // data (NPC_DATA), meaning unknown here
    TESClass* pCl;                       // +240
    void* pHeadRelatedData;              // +248 TESNPC::HeadRelatedData*, simplified
    BGSListForm* pGiftFilter;            // +250
    TESCombatStyle* pCombatStyle;        // +258
    unsigned int iFileOffset;            // +260
    TESRace* pOriginalRace;              // +268
    TESNPC* pFaceNPC;                    // +270
    NiPoint3 MorphWeight;                // +278
    float fHeight;                       // +284
    float fHeightMax;                    // +288
    TESNPC* pSoundCreature;              // +290
    uint64_t uiUnknown298;   // ShortName (BGSLocalizedString), meaning unknown here
    TESObjectARMO* pFarSkin;             // +2A0
    TESFurniture* pPowerArmorFurn;       // +2A8

    // src: reasoned name (the power armor furniture member)
    TESFurniture* GetPowerArmorFurniture() const { return pPowerArmorFurn; }
};


extern Actor* DAT_1459d6fd0;  // the player character

inline bool Actor::IsPlayerRef() const { return this == DAT_1459d6fd0; }

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019b650
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESObjectREFR& arFurniture, NiPoint3& arPosition);
    // src: PC_PDB_2019 0x14019bd80
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESFurniture& arFurniture, NiPoint3& arPosition);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1401e2c70
    TESFurniture* GetDefaultFrameFurniture();
    NiPoint3A GetExitLocation(const Actor& arActor);
}

// src: PC_PDB_2019 0x1409cca10
NiPoint3A PowerArmor::GetExitLocation(const Actor& arActor)
{
    NiPoint3A ExitLocation;

    // Find the power armor frame the actor is linked to.
    BSPointerHandle<TESObjectREFR> hPowerArmor;
    arActor.spExtraList->GetPowerArmorHandle(hPowerArmor);
    // Q14: the lookup fills a plain pointer inside an inline helper and a second holder takes over the release.
    // With one holder that releases in its destructor handed straight to the lookup, the pointer is read back
    // from the stack after the calls and the function grows by 12 bytes.
    BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(hPowerArmor));

    // Exit beside the frame itself, else beside the actor's own power armor furniture, else the default frame.
    if (arActor.GetRace())
    {
        if (spfurniture)
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *spfurniture, ExitLocation);
        }
        else if (arActor.GetNPC() && arActor.GetNPC()->GetPowerArmorFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(),
                                                       *arActor.GetNPC()->GetPowerArmorFurniture(), ExitLocation);
        }
        else if (GetDefaultFrameFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *GetDefaultFrameFurniture(),
                                                       ExitLocation);
        }
    }
    return ExitLocation;
}
}   // namespace f4m_1409cca10
