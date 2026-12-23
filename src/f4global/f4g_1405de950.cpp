#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>

class BGSKeyword;
class BGSLocation;
class BGSQuestInstanceText;
class TESBoundObject : public TESForm {};
class TESContainer;
class TESObjectCELL;
class TESWorldSpace;

// Memory context for the current thread.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSMemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    unsigned int uiPrevious;
};

struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
    BSReadWriteLock* pLock;
};

// The by-value arguments use separate four-byte copies passed by address.
struct RefHandle : BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > {
    RefHandle() {}
    RefHandle(const RefHandle& arHandle) { iBits = arHandle.iBits; }
};
extern RefHandle DAT_1438cce04; // the null handle
extern RefHandle DAT_145aa4390; // the player's handle

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        BSHandleRefObject* pObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        BSHandleRefObject* pObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR*>(pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}
extern void FUN_1405f3550(RefHandle& aHandle);

// GetHandle takes the reference first and constructs the return value in the second argument.
extern RefHandle* FUN_140411410(TESObjectREFR* self, RefHandle& result);                                   // GetHandle
extern void FUN_140481020(TESObjectREFR* self, TESObjectREFR* apRef, BGSKeyword* apKeyword); // SetLinkedRef
extern TESWorldSpace* FUN_14040f290(const TESObjectREFR* self);                        // GetWorldSpace
extern bool FUN_140480130(const TESObjectREFR* self);                                  // IsLeveledCreature
extern TESContainer* FUN_1404011f0(const TESObjectREFR* self);                         // HasContainer
extern void FUN_1403f9380(TESObjectREFR* self, TESObjectREFR* apObject, int aiNumber); // AddReferenceItem
extern void FUN_14040ecd0(TESObjectREFR* self);                                        // MarkAsPickedUp
extern void FUN_1404115c0(TESObjectREFR* self, bool abVal);                            // SetWantsDelete
extern void FUN_1401547a0(TESForm* self, unsigned short ausFlags, bool abBool);        // TESForm::SetInGameFormFlags
extern TESForm* FUN_140152c90(unsigned int aiSearchID);                                // TESForm::GetFormByNumericID
extern bool FUN_140d79250(Actor* self, unsigned int auiCurrentTime);                   // Actor::RecalcLeveledActor

// form flag 14: the reference was created at run time
static inline bool IsTemporary(const TESForm* apForm) { return (apForm->iFormFlags >> 14) & 1; }

class ExtraTextDisplayData : public BSExtraData {};
extern void FUN_1400c0b90(ExtraTextDisplayData* self, ExtraTextDisplayData& arDisplayData); // SetCustomName

class BaseExtraList {
public:
    void* pHead;
    void* pTail;
    void* pFlags;
};
extern bool FUN_140080710(const BaseExtraList* self, unsigned char acType);       // HasExtra
extern BSExtraData* FUN_140080530(BaseExtraList* self, unsigned char acType);     // UnlinkExtra
extern BSExtraData* FUN_140080410(BaseExtraList* self, BSExtraData* apExtra);     // AddExtra

class ExtraDataList;
extern void FUN_140080790(ExtraDataList* self);
extern BGSLocation* FUN_140090360(const ExtraDataList* self);              // GetLocation
extern void FUN_14008f660(ExtraDataList* self, int aiVal);                  // SetLevCreaModifier
extern ExtraTextDisplayData* FUN_1400892f0(ExtraDataList* self);           // UnlinkTextData
extern ExtraTextDisplayData* FUN_1400892e0(const ExtraDataList* self);     // GetTextData
class ExtraDataList {
public:
    ~ExtraDataList() { FUN_140080790(this); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    __forceinline BSExtraData* UnlinkExtra(unsigned char acType)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return FUN_140080710(&ExtraData, acType) ? FUN_140080530(&ExtraData, acType) : 0;
    }
    BSExtraData* AddExtra(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return FUN_140080410(&ExtraData, apExtra);
    }
    long uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
static inline ExtraDataList* GetExtraList(const TESObjectREFR* apRef) { return apRef->spExtraList.pPtr; }

struct ExtraListPointer : BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> {
    ExtraListPointer() { pPtr = 0; }

    __forceinline ~ExtraListPointer()
    {
        ExtraDataList* pList = pPtr;
        if (pList && _InterlockedDecrement(&pList->uiRefCount) == 0)
            delete pList;
    }
};
class BGSPrimitive;
struct INSTANCE_FILTER;
class BGSObjectInstanceExtra : public BSExtraData {};
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior,
                  TESWorldSpace* apWorld)
        : kLocation(arLocation), kDirection(arDirection), pObject(apObject), pInterior(apInterior), pWorld(apWorld),
          pReference(0), pAddPrimitive(0), pAdditionalData(0), pInstanceFilter(0), pModExtra(0), uiMaxLevel(0),
          bForcePersist(false), bClearStillLoadingFlag(true), bInitializeScripts(true), bInitiallyDisabled(false)
    {
    }
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESBoundObject* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    ExtraListPointer spExtra;
    INSTANCE_FILTER* pInstanceFilter;
    BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;
};
class TESDataHandler {
public:
    // CreateReferenceAtLocation returns the handle through a slot after the object pointer.
    RefHandle FUN_1401140b0(NEW_REFR_DATA& arData);
};
extern TESDataHandler* DAT_1458cf080;

class TES;
extern TES* DAT_145aa4288;
extern bool FUN_1400f73a0(TES* self, TESObjectCELL* apCell, bool abIgnorebuffered);          // IsCellLoaded
extern int FUN_1400f8b00(TES* self, const TESObjectCELL* apCell, NiPoint3* apPos);          // GetCellPriority
extern bool FUN_1403b5990(const TESObjectCELL* apCell, const TESObjectREFR* apRef);         // CheckRefWants3D
class ModelLoader;
extern ModelLoader* DAT_1458cee90;
extern void FUN_1400e3d80(ModelLoader* self, TESObjectREFR* apRef, int aePriority, bool abAllowQueueReferenceQueuing);
static inline ModelLoader* GetModelLoader() { return DAT_1458cee90; }

class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* DAT_1458d0888;
extern bool FUN_14018bf80(BGSDynamicPersistenceManager* self, TESObjectREFR* apRef, TESForm* apOwner); // PromoteReference

extern void FUN_14018ca80(void* self);
extern void FUN_14018cb20(void* self);
struct RefPromoteAutoLock {
    RefPromoteAutoLock() { FUN_14018ca80(this); }
    ~RefPromoteAutoLock() { FUN_14018cb20(this); }
    char cPad;
};

extern BSFixedString DAT_1459da838, DAT_1458e29a8; // the alias type names (reference, ref collection)

class TESQuest;
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load();
    virtual void InitItem();
    virtual const BSFixedString& QType() const;
    virtual TESQuest* QExternalQuest() const;
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias* GetLinkedAlias() const;
    bool IsRefType() const { return QType().pData == DAT_1459da838.pData || QType().pData == DAT_1458e29a8.pData; }
    // uiFlags bits read here (names by use)
    bool IsForcedRefs() const { return (uiFlags >> 11) & 1; }
    bool IsInitiallyDisabled() const { return (uiFlags >> 15) & 1; }
    bool IsCreateDeleteWhenDone() const { return (uiFlags >> 19) & 1; }
    bool HasExternalLink() const { return (uiFlags >> 20) & 1; }
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};
extern unsigned int FUN_1405f5960(const BGSBaseAlias* self);                // QForceToAlias
extern void FUN_1405f49d0(BGSBaseAlias* self, BGSBaseAlias* apAlias);       // LinkToAlias
extern void FUN_1405f8580(const BGSBaseAlias* self);                        // UpdateLinkedAliases
class BGSRefAlias : public BGSBaseAlias {};
extern void FUN_14057b100(const BGSRefAlias* self, RefHandle ahRef, bool abRecalc); // ApplyToRef
// The map names this address BGSRefAlias::QCreatedFillData; the listing reads a form type straight from the result
extern TESBoundObject* FUN_140585660(const BGSRefAlias* self);
// The map names this address TESTopic::QDialogueType; its code returns the created-at alias id of a created fill
extern unsigned int FUN_1405f58c0(const BGSRefAlias* self);
extern unsigned int FUN_1405f58e0(const BGSRefAlias* self);  // QCreateLevelMod
extern bool FUN_140585640(const BGSRefAlias* self);          // QCreateInFlag

// BGSBaseAlias::AllForceIntoMap
struct ForceEntry {
    const BGSBaseAlias* pKey;
    unsigned int uiValue;
    ForceEntry* pNext;
};
extern void FUN_141b10830(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
struct ForceMap {
    unsigned __int64 uiPad;
    unsigned int uiState, uiCapacity, uiFree, uiLastFree;
    ForceEntry* pSentinel;
    void* pAllocator;
    ForceEntry* pEntries;
    struct iterator { ForceEntry* entry; iterator(ForceEntry* p) : entry(p) {} };
    __forceinline iterator Find(const BGSBaseAlias* apKey) const
    {
        unsigned int uiHash;
        FUN_141b10830(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        if (pEntries) {
            ForceEntry* pEntry = pEntries + (size_t(uiCapacity - 1) & uiHash);
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return 0;
    }
    __forceinline bool GetAt(const BGSBaseAlias* apKey, unsigned int& arValue) const
    {
        ForceEntry* pFound = Find(apKey).entry;
        if (pFound) {
            arValue = pFound->uiValue;
            return true;
        }
        return false;
    }
};
extern ForceMap DAT_143714130;
// BGSBaseAlias::QForceToAlias as the game inlines it at its first site here (the second site calls it)
static __forceinline unsigned int ForceToAliasOf(const BGSBaseAlias* apAlias)
{
    unsigned int uiResult = 0xffffffff;
    DAT_143714130.GetAt(apAlias, uiResult);
    return uiResult;
}

// BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>
struct HandleSmallArray {
    unsigned int uiAllocSize; // high bit: the local buffer is in use
    union {
        RefHandle* pHeap;
        unsigned int LocalBuffer[2];
    };
    unsigned int uiSize;
    RefHandle* QBuffer() { return (uiAllocSize & 0x80000000) ? reinterpret_cast<RefHandle*>(LocalBuffer) : pHeap; }
    const RefHandle& GetAt(unsigned int auiIndex)
    {
        if (uiSize > auiIndex)
            return QBuffer()[auiIndex];
        return DAT_1438cce04;
    }
};
extern void FUN_1405f66b0(HandleSmallArray* self, unsigned int aiIndex, unsigned int aiHowMany); // Remove

template <class T> struct BSTArrayIterator {
    T* current;
    explicit BSTArrayIterator(T* first) : current(first) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& rhs) const { return current != rhs.current; }
};
template <class T> static inline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* first = 0;
    if (arArray.size) first = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(first);
}
template <class T> static inline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* last;
    if (!arArray.size) last = 0;
    else last = static_cast<T*>(arArray.data) + arArray.size;
    return BSTArrayIterator<T>(last);
}
template <class T> static inline T& ArrayAt(BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex)
{
    return static_cast<T*>(arArray.data)[auiIndex];
}
template <class T> static inline void ArrayPush(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arValue)
{
    unsigned int uiIndex;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
        uiIndex = arArray.AddUninitialized(kFunctor, arArray.capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff) {
        T* pItem = static_cast<T*>(arArray.data) + uiIndex;
        if (pItem)
            *pItem = arValue;
    }
}
extern unsigned int FUN_14021f080(BSTArray<RefHandle, BSTArrayHeapAllocator>& arArray, const RefHandle& arValue); // AddUnique

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int auiSize) const;
};
template <class T, class Alloc, unsigned int N> class BSTObjectArena : public Alloc {
public:
    struct Page {
        T Items[N];
        Page* pNext;
    };
    struct iterator {
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        T& operator*() const { return *pCur; }
        void operator++()
        {
            ++pCur;
            if (pCur >= pPage->Items + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->Items;
            }
        }
        T* pCur;
        Page* pPage;
    };
    BSTObjectArena() : pHead(0), ppTailNext(&pHead), pTail(0), pFreePages(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();
    T* EndCursor() const
    {
        T* pCursor = pEnd;
        if (pTail && pCursor >= pTail->Items + N) {
            Page* pNextPage = pTail->pNext;
            if (pNextPage)
                pCursor = pNextPage->Items;
        }
        return pCursor;
    }
    iterator end() const { return iterator(EndCursor(), 0); }
    iterator begin() const { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(pHead ? pBegin : 0, pHead); }
    void Push(const T& arValue)
    {
        if (!pTail || pEnd == pTail->Items + N) {
            Page* pPage = pFreePages;
            if (pPage)
                pFreePages = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTailNext = pPage;
                ppTailNext = &pPage->pNext;
                pTail = pPage;
            } else {
                pTail = 0;
            }
            pEnd = reinterpret_cast<T*>(pTail);
            if (!pBegin)
                pBegin = pEnd;
        }
        T* pSlot = pEnd++;
        ++uiSize;
        new (pSlot) T(arValue);
    }
    Page* pHead;
    Page** ppTailNext;
    Page* pTail;
    Page* pFreePages;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

class QueuedPromoteQuestTask {
public:
    virtual ~QueuedPromoteQuestTask();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) delete this; }
    char TaskData[0x28];
    long uiRefCount; // 0x30
};
extern BGSQuestInstanceText* FUN_140574be0(const TESQuest* apQuest, unsigned int auiInstanceID); // CreateInstanceData

class TESQuest : public TESForm {
public:
    void FinishedLoadingQuestReferences();
    RefHandle GetAliasedRefHandle(unsigned int auiAliasID) const;

    char pad_0020[0x18];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA; // 0x38
    unsigned int uiCurrentInstanceID;                                    // 0x50
    BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;                  // 0x58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;            // 0x70
    char pAliasedLocMap[0x30];                                           // 0x88
    BSTArray<HandleSmallArray, BSTArrayHeapAllocator> hAliasedHandlesA;  // 0xb8
    BSReadWriteLock AliasAccessLock;                                     // 0xd0
    char pad_00d8[0x1d8];
    unsigned int uiTotalRefsAliased;                                     // 0x2b0
    char pad_02b4[0x14];
    const void* pStartEventData;                                         // 0x2c8
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;                     // 0x2d0
    BSTArray<RefHandle, BSTArrayHeapAllocator> PromotedRefsArray;        // 0x2d8
};
extern void FUN_1405dbf30(const TESQuest* self, bool abReserve);                   // ReserveAliasedForms
extern unsigned int FUN_1405e2ba0(const TESQuest* self, unsigned int auiAliasID); // GetAliasIndex
extern void FUN_1405dafe0(TESQuest* self, unsigned int auiAliasID, RefHandle ahRef); // StoreRefHandleInAlias
extern void FUN_1405f81a0(TESQuest* self, unsigned int auiAliasIndex, RefHandle ahOldRef, RefHandle ahNewRef); // SwapAliasedRefsAt

__forceinline RefHandle TESQuest::GetAliasedRefHandle(unsigned int auiAliasID) const
{
    RefHandle hRef = DAT_1438cce04;
    if (auiAliasID == 0xfffffffe) {
        hRef = DAT_145aa4390;
    } else {
        unsigned int uiIndex = FUN_1405e2ba0(this, auiAliasID);
        if (uiIndex != 0xffffffff)
            hRef = ArrayAt(const_cast<TESQuest*>(this)->hAliasedHandlesA, uiIndex).GetAt(0);
    }
    return hRef;
}

// src: PC_PDB_2019 0x1405de950
void TESQuest::FinishedLoadingQuestReferences()
{
    BSMemoryContextScope kMemoryContext(0x6c);
    if (spPromoteTask) {
        RefPromoteAutoLock promotelocker;
        BSAutoWriteLock kLock(AliasAccessLock);
        bool bcreate = false;
        BSTObjectArena<BGSRefAlias*, BSTObjectArenaScrapAlloc, 128> forcedrefsA;
        FUN_1405dbf30(this, false);
        for (unsigned int i = 0; i < pAliasesA.size; ++i) {
            BGSBaseAlias* palias = ArrayAt(pAliasesA, i);
            if (palias && palias->IsRefType()) {
                BGSRefAlias* prefalias = static_cast<BGSRefAlias*>(palias);
                for (unsigned int j = 0; j < ArrayAt(hAliasedHandlesA, i).uiSize;) {
                    bool bremoved = false;
                    if (palias->IsForcedRefs()) {
                        forcedrefsA.Push(prefalias);
                    } else {
                        RefHandle href = ArrayAt(hAliasedHandlesA, i).QBuffer()[j];
                        NiPointer<TESObjectREFR> spref;
                        FUN_14000ab60(href, spref);
                        if (spref) {
                            unsigned int uiforceto = ForceToAliasOf(palias);
                            if (IsTemporary(spref)) {
                                if (palias->eFillType != 4) {
                                    TESForm* pform = FUN_140152c90(spref->iFormID);
                                    if (pform && pform->IsReference()) {
                                        RefHandle hgoodref;
                                        FUN_140411410(static_cast<TESObjectREFR*>(pform), hgoodref);
                                        ArrayAt(hAliasedHandlesA, i).QBuffer()[j] = hgoodref;
                                        FUN_14021f080(PromotedRefsArray, hgoodref);
                                        FUN_1405dafe0(this, uiforceto, hgoodref);
                                        FUN_14057b100(prefalias, hgoodref, true);
                                    } else {
                                        FUN_1405f66b0(&ArrayAt(hAliasedHandlesA, i), j, 1);
                                        --uiTotalRefsAliased;
                                        // Both alias types query the location after removal. The type comparison survives.
                                        if (palias->QType().pData == DAT_1458e29a8.pData)
                                            FUN_140090360(GetExtraList(spref));
                                        else
                                            FUN_140090360(GetExtraList(spref));
                                        bremoved = true;
                                    }
                                    FUN_1405f3550(href);
                                } else {
                                    bcreate = true;
                                }
                            } else {
                                FUN_14057b100(prefalias, href, true);
                            }
                        }
                    }
                    j += bremoved ? 0 : 1;
                }
            }
        }
        if (bcreate) {
            for (unsigned int i = 0; i < pAliasesA.size; ++i) {
                BGSBaseAlias* palias = ArrayAt(pAliasesA, i);
                if (palias && palias->IsRefType() && palias->eFillType == 4) {
                    BGSRefAlias* prefalias = static_cast<BGSRefAlias*>(palias);
                    for (unsigned int j = 0; j < ArrayAt(hAliasedHandlesA, i).uiSize;) {
                        RefHandle href = ArrayAt(hAliasedHandlesA, i).GetAt(j++);
                        NiPointer<TESObjectREFR> spref;
                        FUN_14000ab60(href, spref);
                        if (spref && IsTemporary(spref)) {
                            FUN_140481020(spref, 0, 0);
                            const RefHandle& hcreateat = GetAliasedRefHandle(FUN_1405f58c0(prefalias));
                            NiPointer<TESObjectREFR> spcreateat;
                            FUN_14000ac90(hcreateat, spcreateat);
                            RefHandle hnewref = DAT_1438cce04;
                            if (spcreateat && !IsTemporary(spcreateat)) {
                                TESBoundObject* pobject = FUN_140585660(prefalias);
                                if (pobject->cFormType == 0x38 ||
                                    pobject->cFormType == 0x2e)
                                    pobject = spref->data.pObjectReference;
                                if (pobject) {
                                    BSExtraData* pmodextra = GetExtraList(spref)->UnlinkExtra(0x35);
                                    bool bdisabled = palias->IsInitiallyDisabled();
                                    TESObjectCELL* pcell = spcreateat->pParentCell;
                                    TESWorldSpace* pworld = FUN_14040f290(spcreateat);
                                    NEW_REFR_DATA refData(spcreateat->data.Location, spcreateat->data.Angle, pobject, pcell, pworld);
                                    refData.bClearStillLoadingFlag = false;
                                    refData.bInitiallyDisabled = bdisabled;
                                    refData.pModExtra = static_cast<BGSObjectInstanceExtra*>(pmodextra);
                                    hnewref = DAT_1458cf080->FUN_1401140b0(refData);
                                }
                            }
                            NiPointer<TESObjectREFR> spnewref;
                            FUN_14000ab60(hnewref, spnewref);
                            if (spnewref) {
                                FUN_1405f81a0(this, i, href, hnewref);
                                FUN_14018bf80(DAT_1458d0888, spnewref, this);
                                ArrayPush(PromotedRefsArray, hnewref);
                                FUN_1401547a0(spnewref, 0x40, false);
                                FUN_1405dafe0(this, FUN_1405f5960(prefalias), hnewref);
                                if (FUN_140480130(spnewref)) {
                                    unsigned int levelMod = FUN_1405f58e0(prefalias);
                                    FUN_14008f660(GetExtraList(spnewref), levelMod);
                                    FUN_140d79250(spnewref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spnewref)) : 0,
                                                  0xffffffff);
                                    if (spnewref->pParentCell && FUN_1400f73a0(DAT_145aa4288, spnewref->pParentCell, false) &&
                                        FUN_1403b5990(spnewref->pParentCell, spnewref))
                                        FUN_1400e3d80(GetModelLoader(), spnewref,
                                                      FUN_1400f8b00(DAT_145aa4288, spnewref->pParentCell, 0), false);
                                }
                                ExtraTextDisplayData* ptextdata = FUN_1400892f0(GetExtraList(spref));
                                if (ptextdata) {
                                    ExtraTextDisplayData* pnewtextdata = FUN_1400892e0(GetExtraList(spnewref));
                                    if (!pnewtextdata) {
                                        GetExtraList(spnewref)->AddExtra(ptextdata);
                                    } else {
                                        FUN_1400c0b90(pnewtextdata, *ptextdata);
                                        delete ptextdata;
                                    }
                                }
                                FUN_14057b100(prefalias, hnewref, true);
                                if (FUN_140585640(prefalias) && spcreateat && FUN_1404011f0(spcreateat)) {
                                    FUN_1403f9380(spcreateat, spnewref, 1);
                                    FUN_14040ecd0(spnewref);
                                }
                                if (palias->IsCreateDeleteWhenDone())
                                    FUN_1404115c0(spnewref, true);
                                spnewref->iFormFlags &= ~0x200000u;
                            }
                            FUN_1405f3550(href);
                        }
                    }
                }
            }
        }
        for (BGSRefAlias* palias : forcedrefsA)
            FUN_14057b100(palias, palias ? RefHandle(GetAliasedRefHandle(palias->uiAliasID)) : RefHandle(DAT_1438cce04), true);
        FUN_1405dbf30(this, true);
        BGSQuestInstanceText* pinstance = FUN_140574be0(this, uiCurrentInstanceID + 1);
        if (pinstance) {
            ++uiCurrentInstanceID;
            ArrayPush(InstanceDataA, pinstance);
            AddChange(0x8000000);
        }
        spPromoteTask = 0;
        for (BGSBaseAlias* palias : pAliasesA) {
            if (palias) {
                if (palias->HasExternalLink()) {
                    BGSBaseAlias* plinked = palias->GetLinkedAlias();
                    if (plinked)
                        FUN_1405f49d0(palias, plinked);
                }
                FUN_1405f8580(palias);
            }
        }
    }
}
