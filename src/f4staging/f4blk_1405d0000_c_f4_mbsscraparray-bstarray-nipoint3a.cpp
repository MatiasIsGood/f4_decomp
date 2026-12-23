// src/f4staging/f4blk_1405d0000_c_f4_mbsscraparray-bstarray-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "OBJ_REFR.h"
#include "BSTSingletonImplicit.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1405dc1e0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1405dc1e0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405dc1e0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types)

class HandleManager;
class TESFile;
class TESObjectREFR;
class TESQuest;
class BGSLocation;
class BGSKeyword;
class TESBoundObject;
class BSFixedString;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

enum MEM_CONTEXT
{
    MC_QUEST = 0x64
};

// the thread's memory context, set for the scope
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

public:
    T* m_pObject;
};

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const ObjectRefHandle& ahHandle);
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool FUN_14000ac90(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& arspObject);

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& ahHandle) { FUN_14000ac90(ahHandle, *this); }
};

extern const ObjectRefHandle DAT_1438cce04;   // the invalid handle
extern const ObjectRefHandle DAT_145aa4390;   // the player's handle

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <class T>
class BSTSmallArray1 : public BSTArrayBase
{
};

struct HandleSmallArray
{
    BSTSmallArrayHeapAllocatorCore Core;
    unsigned int size;
    unsigned int pad14;

    const ObjectRefHandle* QBuffer() const { return static_cast<const ObjectRefHandle*>(Core.uiUsingInternalBuffer ? (const void*)Core.Buffer.InternalA : Core.Buffer.pExternal); }
    const ObjectRefHandle& operator[](unsigned int i) const { return QBuffer()[i]; }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount = 1)
    {
        unsigned int uiRest = size - auiIndex - auiCount;
        unsigned int uiMove = uiRest < auiCount ? uiRest : auiCount;
        MoveItems(QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class ExtraDataList
{
public:
    void SetLocation(BGSLocation* apLocation);
};

class ExtraDataListPtr
{
public:
    ExtraDataList* operator->() const { return pPtr; }
    ExtraDataList* pPtr;
};

class BGSLocation : public TESForm
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);

    uint8_t unknown020[0x50];
    ObjectRefHandle hWorldLocMarker;   // 70
    uint8_t unknown074[0xcc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void* operator new(size_t aSize);
    TESObjectREFR();
    virtual void Unk_4a();
    virtual void Unk_4b();
    virtual void Unk_4c();
    virtual void Unk_4d();
    virtual void Unk_4e();
    virtual void Unk_4f();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5a();
    virtual void Unk_5b();
    virtual void Unk_5c();
    virtual void Unk_5d();
    virtual void Unk_5e();
    virtual void Unk_5f();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6a();
    virtual void Unk_6b();
    virtual void Unk_6c();
    virtual void Unk_6d();
    virtual void Unk_6e();
    virtual void Unk_6f();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7a();
    virtual void Unk_7b();
    virtual void Unk_7c();
    virtual void Unk_7d();
    virtual void Unk_7e();
    virtual void Unk_7f();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8a();
    virtual void Unk_8b();
    virtual void Unk_8c();
    virtual void Unk_8d();
    virtual void Unk_8e();
    virtual void Unk_8f();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9a();
    virtual void Unk_9b();
    virtual void Unk_9c();
    virtual void Unk_9d();
    virtual void Unk_9e();
    virtual void Unk_9f();
    virtual void Unk_a0();
    virtual void Unk_a1();
    virtual void Unk_a2();
    virtual void Unk_a3();
    virtual void Unk_a4();
    virtual void Unk_a5();
    virtual void Unk_a6();
    virtual void Unk_a7();
    virtual void Unk_a8();
    virtual void Unk_a9();
    virtual void SetObjectReference(TESBoundObject* apObject);

    BGSLocation* GetCurrentLocation() const;
    ObjectRefHandle GetHandle();

    uint8_t unknown030[0x90];
    OBJ_REFR data;                  // c0
    uint8_t unknown0f0[0x10];
    ExtraDataListPtr spExtraList;   // 100
    uint8_t unknown108[0x8];
};

// TESForm::SetTemporary
void FUN_140153f00(TESForm* apForm);

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apSubject, TESObjectREFR* apTarget, const TESForm* apQuest);

    uint8_t unknown000[0x70];
};

class TESConditionItem;

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;

    bool QAllowReserved() const { return (uiFlags >> 9) & 1; }
    bool QAllowReuse() const { return (uiFlags >> 3) & 1; }
    bool QAllowCleared() const { return (uiFlags >> 16) & 1; }
    unsigned int QFillType() const { return eFillType; }

    void* AliasName;               // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    BGSLocation* pForcedLoc;               // 28
    BGSKeyword* pForcedFromAliasFilter;    // 30
    TESQuest* pExternalQuest;              // 38
    TESCondition* pConditions;             // 40
    unsigned int uiForcedFromAlias;        // 48
    unsigned int uiForcedFromEvent;        // 4c
    unsigned int uiForcedEventData;        // 50
    unsigned int uiExternalAlias;          // 54
    unsigned int uiClosestToAlias;         // 58

    unsigned int QForcedEventData() const { return uiForcedEventData; }
};

// the checked cast to a location alias
BGSLocAlias* FUN_1405f4950(BGSBaseAlias* apAlias);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;

    unsigned int uiID;      // 00
    unsigned int uiIndex;   // 04
};

// BGSStoryEvent::QBaseForm
TESForm* FUN_1407ec720(const BGSStoryEvent* apEvent, unsigned int auiIndex);

class BGSStoryEventMember
{
public:
    unsigned int eType;
    uint8_t unknown004[0x14];
};

class BGSStoryEventManager
{
public:
    const BSTArray<BGSStoryEventMember>* GetEventMemberArray(unsigned int auiEventID) const;
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

class TESDataHandler
{
public:
    uint8_t unknown000[0xa70];
    BSTArray<TESForm*> LocationArray;   // a70
};

extern TESDataHandler* DAT_1458cf080;     // TESDataHandler::pinstanceS
extern TESBoundObject* DAT_1459d6f18;
extern BGSBaseAlias* DAT_1459dafb8;

inline TESForm** FormBegin(BSTArray<TESForm*>& arArray)
{
    TESForm** p = 0;
    if (arArray.size)
        p = static_cast<TESForm**>(arArray.data);
    return p;
}

inline TESForm** FormEnd(BSTArray<TESForm*>& arArray)
{
    TESForm** p = 0;
    if (arArray.size)
        p = static_cast<TESForm**>(arArray.data) + arArray.size;
    return p;
}

struct FormIterator
{
    FormIterator(TESForm** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    TESForm*& operator*() const { return *pCurrent; }
    FormIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    TESForm** pCurrent;
};

struct GetAllGoodLocationsFunctor
{
    BGSLocAlias* palias;                        // 00
    NiPointer<TESObjectREFR> sptestref;         // 08
    BSScrapArray<BGSLocation*>* pclearedlocs;   // 10
    BSScrapArray<BGSLocation*>* punclearedlocs; // 18
    const TESQuest* pquest;                     // 20
    TESForm* ptarget;                           // 28
    bool bfound;                                // 30

    GetAllGoodLocationsFunctor(BGSLocAlias* apAlias, BSScrapArray<BGSLocation*>& arCleared, BSScrapArray<BGSLocation*>& arUncleared, const TESQuest* apQuest, TESForm* apTarget)
        : palias(apAlias), pclearedlocs(&arCleared), punclearedlocs(&arUncleared), pquest(apQuest), ptarget(apTarget), bfound(false)
    {
    }
};

// `anonymous namespace'::GetAllGoodLocationsFunctor::operator()
BSContainer::ForEachResult FUN_1405f08a0(GetAllGoodLocationsFunctor* apThis, TESForm* apForm);

// the closest-first sort's lambda: the reference, captured by value
struct ClosestLocSort
{
    ClosestLocSort(const NiPointer<TESObjectREFR>& arspRef) : spref(arspRef) {}
    NiPointer<TESObjectREFR> spref;
};

// QuickSort<BGSLocation*, lambda, BSScrapArrayAllocator>
void FUN_1405ec190(BSScrapArray<BGSLocation*>* apArray, const ClosestLocSort& arSort);

inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }

struct LocMapEntry
{
    unsigned int uiKey;
    BGSLocation* pValue;
    LocMapEntry* pNext;
};

struct LocMapIterator
{
    LocMapIterator(LocMapEntry* apEntry, LocMapEntry* apEnd) : pEntry(apEntry), pEnd(apEnd)
    {
        while (pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }
    LocMapIterator& operator++()
    {
        ++pEntry;
        while (pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
        return *this;
    }

    LocMapEntry* pEntry;
    LocMapEntry* pEnd;
};

class TESQuest : public TESForm
{
public:
    BGSLocation* FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
    static bool CanLocBeAlias(BGSLocation* apLoc, bool abAllowReserved, bool abAllowCleared);
    static bool IsFormReserved(unsigned int auiFormID);
    __declspec(noalias) static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();

private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    ObjectRefHandle DoGetAliasedRef(unsigned int auiAliasID) const;
    bool CheckIsLocAlreadyAliased(BGSLocation* apLoc) const;

public:
    __forceinline ObjectRefHandle DoGetAliasedRefInline(unsigned int auiAliasID) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(const_cast<BSReadWriteLock&>(AliasAccessLock));
        ObjectRefHandle hResult = DAT_1438cce04;
        if (auiAliasID == 0xFFFFFFFE)
            hResult = DAT_145aa4390;
        else
        {
            unsigned int uiIndex = GetAliasIndex(auiAliasID);
            if (uiIndex != 0xFFFFFFFF)
                hResult = 0 < hAliasedHandlesA[uiIndex].size ? hAliasedHandlesA[uiIndex][0] : DAT_1438cce04;
        }
        return hResult;
    }

    LocMapIterator LocMapBegin() const
    {
        if (!pLocMapTable)
            return LocMapIterator(0, 0);
        return LocMapIterator(pLocMapTable, pLocMapTable + uiLocMapSize);
    }
    LocMapIterator LocMapEnd() const
    {
        if (!pLocMapTable)
            return LocMapIterator(0, 0);
        return LocMapIterator(pLocMapTable + uiLocMapSize, pLocMapTable + uiLocMapSize);
    }

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*> pAliasesA;               // 70
    uint8_t unknown088[0xc];
    unsigned int uiLocMapSize;                        // 94
    uint8_t unknown098[0x18];
    LocMapEntry* pLocMapTable;                        // b0
    BSTArray<HandleSmallArray> hAliasedHandlesA;      // b8
    BSReadWriteLock AliasAccessLock;                  // d0
};

// src: PC_PDB_2019 0x1405dc1e0
BGSLocation* TESQuest::FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const
{
    BGSLocation* ploc = 0;
    if (apAlias)
    {
        TESForm* ptarget = 0;
        switch (apAlias->QFillType())
        {
        case 4:
            if (apAlias->uiExternalAlias != 0xFFFFFFFF && apAlias->QExternalQuest())
            {
                unsigned int uiExternalAlias = apAlias->uiExternalAlias;
                ploc = apAlias->QExternalQuest()->GetAliasedLoc(uiExternalAlias);
                if (ploc && IsDeleted(ploc))
                    ploc = 0;
            }
            break;

        case 3:
        {
            if (!apTriggerEvent || apTriggerEvent->uiIndex != apAlias->uiForcedFromEvent || apAlias->uiForcedEventData == 0xFFFFFFFF)
                break;
            const BSTArray<BGSStoryEventMember>* pmembers = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberArray(apTriggerEvent->uiIndex);
            if (!pmembers || pmembers->size <= apAlias->QForcedEventData())
                break;
            unsigned int eType = (*pmembers)[apAlias->QForcedEventData()].eType;
            if (eType == 2)
            {
                ploc = static_cast<BGSLocation*>(apTriggerEvent->QForm(apAlias->QForcedEventData()));
                if (ploc)
                {
                    if (IsDeleted(ploc))
                        ploc = 0;
                    else
                    {
                        if (apAlias->pConditions->pHead)
                        {
                            AutoMemContext kMemContext(MC_QUEST);
                            NiPointer<TESObjectREFR> spref(new TESObjectREFR);
                            FUN_140153f00(spref);
                            spref->SetObjectReference(DAT_1459d6f18);
                            spref->spExtraList->SetLocation(ploc);
                            ObjectRefHandle hMarker = ploc->hWorldLocMarker;
                            NiPointer<TESObjectREFR> splocref;
                            FUN_14000ac90(hMarker, splocref);
                            if (splocref)
                                spref->data.Location = splocref->data.Location;
                            ConditionCheckParams paramdata(spref, 0, this);
                            if (!apAlias->pConditions->IsTrue(paramdata))
                                ploc = 0;
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spref->GetHandle());
                        }
                        if (ploc && !CanLocBeAlias(ploc, apAlias->QAllowReserved(), apAlias->QAllowCleared()))
                            ploc = 0;
                    }
                }
                break;
            }
            if (eType != 4)
                break;
            ptarget = FUN_1407ec720(apTriggerEvent, apAlias->QForcedEventData());
            if (!ptarget)
                break;
        }
        // fall through
        case 0:
        {
            AutoMemContext kMemContext(MC_QUEST);
            BSScrapArray<BGSLocation*> clearedlocs(16);
            BSScrapArray<BGSLocation*> unclearedlocs(16);
            GetAllGoodLocationsFunctor func(apAlias, clearedlocs, unclearedlocs, this, ptarget);
            func.sptestref = GetGoodLocationsTestCharacter();

            BSTArray<TESForm*>& rArray = DAT_1458cf080->LocationArray;
            FormIterator it(FormBegin(rArray));
            FormIterator* pit = &it;
            for (FormIterator end(FormEnd(rArray)); *pit != end; ++*pit)
            {
                if (**pit && FUN_1405f08a0(&func, **pit) == BSContainer::Stop)
                    break;
            }

            BSScrapArray<BGSLocation*>* plocs = &unclearedlocs;
            if (!unclearedlocs.size)
                plocs = &clearedlocs;
            BGSBaseAlias* pnearalias = 0;
            if (apAlias->uiClosestToAlias == 0xFFFFFFFE)
                pnearalias = DAT_1459dafb8;
            else
            {
                unsigned int uiIndex = GetAliasIndex(apAlias->uiClosestToAlias);
                if (uiIndex != 0xFFFFFFFF)
                    pnearalias = pAliasesA[uiIndex];
            }
            if (pnearalias)
            {
                NiPointer<TESObjectREFR> spnearref;
                if (FUN_1405f4950(pnearalias))
                {
                    BGSLocation* pnearloc = GetAliasedLoc(pnearalias->uiAliasID);
                    ObjectRefHandle hMarker = pnearloc->hWorldLocMarker;
                    spnearref = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hMarker);
                }
                else
                {
                    ObjectRefHandle hRef = DoGetAliasedRefInline(pnearalias->uiAliasID);
                    spnearref = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hRef);
                }
                if (spnearref)
                    FUN_1405ec190(plocs, ClosestLocSort(spnearref));
            }

            unsigned int uiCount = plocs->size;
            while (uiCount && !ploc)
            {
                unsigned int uiIndex = 0;
                if (!pnearalias)
                    uiIndex = BSRandom::UnsignedInt(uiCount);
                ploc = (*plocs)[uiIndex];
                if (!ploc || (!apAlias->QAllowReuse() && CheckIsLocAlreadyAliased(ploc)))
                {
                    plocs->RemoveFast(uiIndex);
                    --uiCount;
                    ploc = 0;
                }
            }
            break;
        }

        case 2:
            if (apAlias->uiForcedFromAlias != 0xFFFFFFFF)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(DoGetAliasedRef(apAlias->uiForcedFromAlias));
                if (spref)
                {
                    ploc = spref->GetCurrentLocation();
                    if (ploc)
                    {
                        ploc = ploc->FindLocationWithKeyword(apAlias->pForcedFromAliasFilter);
                        if (ploc)
                        {
                            if (IsDeleted(ploc))
                                ploc = 0;
                            else if (!CanLocBeAlias(ploc, apAlias->QAllowReserved(), apAlias->QAllowCleared()))
                                ploc = 0;
                        }
                    }
                }
            }
            break;

        case 1:
            ploc = apAlias->pForcedLoc;
            if (ploc)
            {
                if (IsDeleted(ploc))
                    ploc = 0;
                else if (!apAlias->QAllowReserved() && IsFormReserved(ploc->iFormID))
                    ploc = 0;
            }
            break;
        }
    }
    return ploc;
}

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation* apLoc) const
{
    bool bAliased = false;
    LocMapIterator it = LocMapBegin();
    LocMapIterator itEnd = LocMapEnd();
    while (it.pEntry != itEnd.pEntry && !bAliased)
    {
        BGSLocation* pLoc = it.pEntry ? it.pEntry->pValue : 0;
        ++it;
        if (pLoc && pLoc == apLoc)
            bAliased = true;
    }
    return bAliased;
}
}   // namespace f4m_1405dc1e0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
