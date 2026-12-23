// src/f4staging/f4blk_1403b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1403b5b00
namespace f4m_1403b5b00 {
// src: PC_PDB_2019 0x1403b5b00
// src: ext/fnv_decomp/src/fallout_shared/tesobjectcell_decl_variant.cpp:32

class TESObjectCELL;
class TESObjectREFR;
class Actor;
class NiAVObject;
class TESBoundObject;
class TESWorldSpace;
struct ExtraDataList;
class QueuedReference;
class NiPoint3;
class TES;

enum IO_TASK_PRIORITY
{
};

extern TES* tes;
extern TESBoundObject* DAT_1459d6f00;
extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6f08;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        m_pObject = Acquire(arPtr.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent = 0) : pCurrent(apCurrent) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    bool operator!=(const BSTArrayConstIterator& arOther) const
    {
        return pCurrent != arOther.pCurrent;
    }
    bool operator!=(const T* apOther) const
    {
        return pCurrent != apOther;
    }
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent = 0) : BSTArrayConstIterator<T>(apCurrent) {}
    ~BSTArrayIterator() {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        this->pCurrent = arOther.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> RBegin()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(&static_cast<T*>(data)[size - 1]);
    }

    T* REnd()
    {
        if (size == 0)
            return 0;
        return static_cast<T*>(data) - 1;
    }
};

class TESObjectREFR : public TESForm
{
public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void InitHavok();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() const;

    bool HasTemp3D();

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }

    unsigned char pad20[8];
    long iRefCount;
    unsigned char pad2C[0x8c];
    TESObjectCELL* pParentCell;
    struct
    {
        unsigned char padC0[0x20];
        TESBoundObject* pObjectReference;
    } data;
    unsigned char padE8[0x18];
    ExtraDataList* spExtraList;
};

struct BSTObjectArenaScrapAllocBase
{
    void* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator = BSTObjectArenaScrapAlloc, unsigned int N = 32>
class BSTObjectArena : public Allocator
{
public:
    static const size_t BufferSizeC = sizeof(T) * N;

    struct Page
    {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    static char* PageEnd(Page* apPage)
    {
        return apPage->cBuffer + BufferSizeC;
    }

    static T* PageEndT(Page* apPage)
    {
        return reinterpret_cast<T*>(apPage->cBuffer + BufferSizeC);
    }

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0)
    {
    }

    ~BSTObjectArena();

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(static_cast<unsigned int>(sizeof(Page))));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            pCurrAddPos = pCurr->cBuffer;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        void* pSlot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return pSlot;
    }

    unsigned int Add(const T& arItem)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arItem);
        return Size - 1;
    }

    struct Iterator
    {
        T* pCurrPos;
        Page* pCurrPage;

        Iterator(T* apPos, Page* apPage)
            : pCurrPos(apPos)
            , pCurrPage(apPage)
        {
        }

        Iterator(const Iterator& arOther)
            : pCurrPos(arOther.pCurrPos)
            , pCurrPage(arOther.pCurrPage)
        {
        }

        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        bool operator!=(const Iterator& arOther) const
        {
            return pCurrPos != arOther.pCurrPos;
        }
    };

    Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End() const
    {
        T* pEnd = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pEnd >= PageEndT(pCurr))
        {
            if (pCurr->pNext)
                pEnd = reinterpret_cast<T*>(pCurr->pNext->cBuffer);
        }
        return Iterator(pEnd, 0);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedRef, bool abFlag, NiAVObject* apObject);
};

namespace
{
    void QueueCellReference(TESObjectCELL* apCell, NiPointer<TESObjectREFR>& arspRef, IO_TASK_PRIORITY aPriority, bool aHighPriorityOnly);
}

class TESObjectCELL : public TESForm
{
public:
    void QueueReferences(bool abHighPriorityOnly);
    void QueueCombinedObjectArt();
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);

    unsigned char pad20[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    unsigned char bAutoWaterLoaded;
    unsigned char bCellDetached;
    unsigned char pad47;
    ExtraDataList* spExtraList;
    unsigned char pad50[0x20];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
    unsigned char pad88[0x38];
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
    void* pLoadedData;

private:
    void CellRefLockEnter();
};

void TESObjectCELL::QueueReferences(bool abHighPriorityOnly)
{
    CellRefLockEnter();

    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> roomsToAttach;
    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> refsToQueue;
    BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 64> actorsToQueue;

    BSTArrayIterator<NiPointer<TESObjectREFR> > iter = ReferencesA.RBegin();
    NiPointer<TESObjectREFR>* iterEnd = ReferencesA.REnd();
    for (; iter != iterEnd; --iter)
    {
        TESObjectREFR* pkRef = iter->m_pObject;
        if (!pkRef)
            continue;
        TESBoundObject* pObj = pkRef->data.pObjectReference;
        if (pObj == DAT_1459d6f00 || pObj == DAT_1459d6ef0 || pObj == DAT_1459d6f08)
        {
            roomsToAttach.Add(*iter);
        }
        else if (pkRef->AsActor())
        {
            actorsToQueue.Add(*iter);
        }
        else
        {
            refsToQueue.Add(*iter);
        }
    }

    for (NiPointer<TESObjectREFR>& spRef : roomsToAttach)
    {
        if (spRef->Get3D() && !spRef->HasTemp3D())
        {
            if (!CheckRefWants3D(this, spRef))
                spRef->Set3D(0, true);
        }
        else if (CheckRefWants3D(this, spRef))
        {
            tes->AttachModel(spRef, this, 0, false, 0);
        }
    }

    IO_TASK_PRIORITY epriority = tes->GetCellPriority(this, 0);

    for (NiPointer<TESObjectREFR>& spRef : actorsToQueue)
    {
        QueueCellReference(this, spRef, epriority, abHighPriorityOnly);
    }

    kSpinLock.Unlock();
    QueueCombinedObjectArt();

    for (NiPointer<TESObjectREFR>& spRef : refsToQueue)
    {
        QueueCellReference(this, spRef, epriority, abHighPriorityOnly);
    }
}
}   // namespace f4m_1403b5b00
