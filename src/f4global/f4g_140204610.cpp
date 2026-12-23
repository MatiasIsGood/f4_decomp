#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include <new>
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "TESObjectREFR.h"

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class TElement>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    explicit BSTArrayIterator(TElement* ap) : p(ap) {}
    TElement& operator*() const { return *p; }
    bool operator!=(const BSTArrayIterator& rhs) const { return p != rhs.p; }
    BSTArrayIterator& operator++() { ++p; return *this; }

    TElement* p;
};

#include "BSTArray_inst.h"

template <class TElement>
class BSTArray<TElement, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<TElement> begin()
    {
        TElement* pfirst;
        if (!size)
            pfirst = 0;
        else
            pfirst = static_cast<TElement*>(QBuffer());
        return BSTArrayIterator<TElement>(pfirst);
    }

    BSTArrayIterator<TElement> end()
    {
        TElement* plast;
        if (!size)
            plast = 0;
        else
            plast = static_cast<TElement*>(QBuffer()) + size;
        return BSTArrayIterator<TElement>(plast);
    }
};

#include "Workshop_ExtraData.h"

class BGSKeyword;
class BSExtraData;

// The scrap-allocated array over pointer and index elements: its destructor frees the buffer.
template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    template <class Arg>
    unsigned int Add(Arg aArg)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), QAllocSize(), sizeof(TElement));
        if (uiIndex != (unsigned int)-1)
            new (static_cast<TElement*>(QBuffer()) + uiIndex) TElement(aArg);
        return uiIndex;
    }

    BSTArrayIterator<TElement> begin()
    {
        TElement* pitem = static_cast<TElement*>(QBuffer());
        if (!size)
            pitem = 0;
        return BSTArrayIterator<TElement>(pitem);
    }

    BSTArrayIterator<TElement> end()
    {
        TElement* pend;
        if (!size)
            pend = 0;
        else
            pend = static_cast<TElement*>(QBuffer()) + size;
        return BSTArrayIterator<TElement>(pend);
    }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// A scoped read lock: locks on construction, unlocks on destruction.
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

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckBase) const;

    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock lock(const_cast<BSReadWriteLock*>(&ExtraRWLock));
        return BaseExtraData.GetExtraData(aucType);
    }

    unsigned int uiRefCount;
    BaseExtraList BaseExtraData;
    BSReadWriteLock ExtraRWLock;
};

class TBO_InstanceData;

// The keyword interface of a form as its table holds it: slot 1 tests for a keyword.
class KeywordFormBase
{
public:
    virtual ~KeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// The reference's bases up to its keyword interface, in the reference's order, so the keyword test is a member call.
class KeywordRefView : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public KeywordFormBase
{
};

class TESBoundObject : public TESForm
{
};

namespace PowerUtils
{
    struct TraverseConnectionsOptions
    {
        unsigned int uiExcludedFormID;
        bool bFollowWires;
        bool bFollowAll;
    };

    class PowerGrid
    {
    public:
        bool ContainsNode(TESObjectREFR* apRef);

        template <class TFunctor>
        void TraverseConnections(TESObjectREFR* apStart, const TraverseConnectionsOptions& arOptions, const TFunctor& arFunctor);
    };
}

extern BGSKeyword* DAT_1458dfde8;
extern BGSKeyword* DAT_1458dff40;

struct GatherTerminalsLambda
{
    GatherTerminalsLambda(Workshop::ExtraData*& arpExtra, BSScrapArray<TESObjectREFR*>& arTerminalsA, BSScrapArray<TESObjectREFR*>& arTerminalLinksA)
        : pworkbenchExtra(arpExtra), terminalsA(arTerminalsA), terminalLinksA(arTerminalLinksA) {}

    Workshop::ExtraData*& pworkbenchExtra;
    BSScrapArray<TESObjectREFR*>& terminalsA;
    BSScrapArray<TESObjectREFR*>& terminalLinksA;
};

struct GatherLinkPairsLambda
{
    GatherLinkPairsLambda(Workshop::ExtraData*& arpExtra, PowerUtils::PowerGrid*& arpGrid, BSScrapArray<TESObjectREFR*>& arTerminalLinksA, BSScrapArray<TESObjectREFR*>& arRefsToUnlinkA)
        : pworkbenchExtra(arpExtra), pterminalGrid(arpGrid), terminalLinksA(arTerminalLinksA), refsToUnlinkA(arRefsToUnlinkA) {}

    Workshop::ExtraData*& pworkbenchExtra;
    PowerUtils::PowerGrid*& pterminalGrid;
    BSScrapArray<TESObjectREFR*>& terminalLinksA;
    BSScrapArray<TESObjectREFR*>& refsToUnlinkA;
};

struct FindNodeLambda
{
    FindNodeLambda(bool& arbConnected, TESObjectREFR*& arpTerminal) : bconnected(arbConnected), pterminal(arpTerminal) {}

    bool& bconnected;
    TESObjectREFR*& pterminal;
};

void FUN_1402265f0(ExtraDataList* apList, const GatherTerminalsLambda& arFunctor, BGSKeyword* apKeyword);
void FUN_140226970(ExtraDataList* apList, const GatherLinkPairsLambda& arFunctor);
int FUN_14022af40(PowerUtils::PowerGrid* apGrid, unsigned int auiFormID, const PowerUtils::TraverseConnectionsOptions& arOptions, BSScrapArray<unsigned int>& arVisitedA, const FindNodeLambda& arFunctor);
void FUN_140481020(TESObjectREFR* apRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);

template <class TFunctor>
void PowerUtils::PowerGrid::TraverseConnections(TESObjectREFR* apStart, const TraverseConnectionsOptions& arOptions, const TFunctor& arFunctor)
{
    if (ContainsNode(apStart))
    {
        BSScrapArray<unsigned int> visitedA;
        if (arOptions.uiExcludedFormID)
            visitedA.Add<const unsigned int&>(arOptions.uiExcludedFormID);
        FUN_14022af40(this, apStart->GetFormID(), arOptions, visitedA, arFunctor);
    }
}

// Q14: Workshop::ExtraData::ForEachPowerGrid / GetPowerGrid are omitted from Workshop_ExtraData.h, so the inlined grid walk is written here.
template <class TFunctor>
__forceinline void ForEachPowerGrid(Workshop::ExtraData& arExtra, const TFunctor& arFunctor)
{
    for (PowerUtils::PowerGrid* pgrid : arExtra.PowerGridA)
    {
        if (pgrid && !arFunctor(*pgrid))
            break;
    }
}

struct FindGridFunctor
{
    FindGridFunctor(TESObjectREFR* apRef, PowerUtils::PowerGrid*& arpGrid) : pRef(apRef), pGrid(arpGrid) {}

    bool operator()(PowerUtils::PowerGrid& arGrid) const
    {
        if (arGrid.ContainsNode(pRef))
        {
            pGrid = &arGrid;
            return false;
        }
        return true;
    }

    TESObjectREFR* pRef;
    PowerUtils::PowerGrid*& pGrid;
};

__forceinline PowerUtils::PowerGrid* GetPowerGrid(Workshop::ExtraData& arExtra, TESObjectREFR* apRef)
{
    PowerUtils::PowerGrid* pgrid = 0;
    ForEachPowerGrid(arExtra, FindGridFunctor(apRef, pgrid));
    return pgrid;
}

namespace TerminalUtils
{
    BGSKeyword* GetTerminalLinkKeyword(const TESObjectREFR& arReference);
    void EstablishTerminalLinks(TESObjectREFR& arReference);
}

// src: PC_PDB_2019 0x140204610
void TerminalUtils::EstablishTerminalLinks(TESObjectREFR& arReference)
{
    TESObjectREFR* pworkshop;
    if (DAT_1458dfde8 && reinterpret_cast<const KeywordRefView&>(arReference).HasKeyword(DAT_1458dfde8, 0))
        pworkshop = &arReference;
    else
        pworkshop = arReference.spExtraList.pPtr->GetLinkedRef(DAT_1458dff40, true);

    if (!pworkshop)
        return;

    Workshop::ExtraData* pworkbenchExtra = static_cast<Workshop::ExtraData*>(pworkshop->spExtraList.pPtr->GetByType(0xbf));
    if (!pworkbenchExtra)
        return;

    BSScrapArray<TESObjectREFR*> terminalsA;
    BSScrapArray<TESObjectREFR*> terminalLinksA;
    FUN_1402265f0(pworkshop->spExtraList.pPtr, GatherTerminalsLambda(pworkbenchExtra, terminalsA, terminalLinksA), DAT_1458dff40);

    for (TESObjectREFR* pterminal : terminalsA)
    {
        PowerUtils::PowerGrid* pterminalGrid = GetPowerGrid(*pworkbenchExtra, pterminal);

        BSScrapArray<TESObjectREFR*> refsToUnlinkA;
        ExtraDataList* ptermExtra = pterminal->spExtraList.pPtr;
        FUN_140226970(ptermExtra, GatherLinkPairsLambda(pworkbenchExtra, pterminalGrid, terminalLinksA, refsToUnlinkA));

        for (TESObjectREFR* punlink : refsToUnlinkA)
        {
            BGSKeyword* pkeyword = GetTerminalLinkKeyword(*punlink);
            if (pkeyword)
                FUN_140481020(punlink, 0, pkeyword);
        }

        if (pterminalGrid)
        {
            for (TESObjectREFR* plink : terminalLinksA)
            {
                PowerUtils::PowerGrid* plinkGrid = GetPowerGrid(*pworkbenchExtra, plink);
                if (plinkGrid && plinkGrid == pterminalGrid)
                {
                    bool bconnected = false;
                    PowerUtils::TraverseConnectionsOptions options;
                    options.uiExcludedFormID = 0;
                    options.bFollowWires = true;
                    options.bFollowAll = false;
                    plinkGrid->TraverseConnections(plink, options, FindNodeLambda(bconnected, pterminal));
                    if (bconnected)
                    {
                        // Q14: the terminal is read before the keyword lookup
                        TESObjectREFR* plinkTarget = pterminal;
                        BGSKeyword* pkeyword = GetTerminalLinkKeyword(*plink);
                        if (static_cast<TESForm*>(plinkTarget->data.pObjectReference)->cFormType == 0x37 && pkeyword)
                            FUN_140481020(plink, plinkTarget, pkeyword);
                    }
                }
            }
        }
    }

    if (!terminalsA.size && terminalLinksA.size)
    {
        for (TESObjectREFR* plink : terminalLinksA)
            FUN_140481020(plink, 0, GetTerminalLinkKeyword(*plink));
    }
}
