// src: PC_PDB_2019 0x140218320
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "ActorValue.h"
#include "TESObjectREFR.h"
#include "PowerUtils_GridConnection.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
extern void* DAT_1458df790;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdbc;
class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
void FUN_141b10930(BSReadWriteLock* apLock);
void FUN_141b10bf0(BSReadWriteLock* apLock);
struct ExtraDataReadLock
{
    ExtraDataReadLock(BSReadWriteLock* lock) : pLock(lock) { FUN_141b10930(pLock); }
    ~ExtraDataReadLock()
    {
        if (pLock != nullptr)
            FUN_141b10bf0(pLock);
    }
    BSReadWriteLock* pLock;
};
class HandleManager;
// One slot of the handle table: in-use, age and index bits, and the object.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];
struct WorkshopSmartPointer
{
    TESObjectREFR* m_pObject;
};
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
inline bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, WorkshopSmartPointer& arSmartPointerOut)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        TESObjectREFR* pObject = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (pObject)
            pObject->IncRefCount();
        TESObjectREFR* pOld = arSmartPointerOut.m_pObject;
        arSmartPointerOut.m_pObject = pObject;
        if (pOld)
            pOld->DecRefCount();
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<BSHandleRefObject*>(pObject)->m_uiRefCount >> 11) != iIndex)
        {
            arHandle.iBits = 0;
            pOld = arSmartPointerOut.m_pObject;
            arSmartPointerOut.m_pObject = 0;
            if (pOld)
                pOld->DecRefCount();
        }
    }
    else
    {
        TESObjectREFR* pOld = arSmartPointerOut.m_pObject;
        arSmartPointerOut.m_pObject = 0;
        if (pOld)
            pOld->DecRefCount();
    }
    return arSmartPointerOut.m_pObject != 0;
}
BSExtraData* FUN_140080680(BaseExtraList* apList, unsigned char acType);
struct ScrapSetEntry
{
    TESObjectREFR* Elem;
};
struct ScrapSetNode
{
    ScrapSetEntry Entries[6];
    ScrapSetNode* pNodes[7];
    unsigned int uiUsedEntries;
};
void FUN_141b13830(void* apAllocator);
void* FUN_141b138a0(void* apAllocator, unsigned int auiSize);
void FUN_140065150(void* apSet);
struct ScrapSet
{
    ScrapSet()
    {
        FUN_141b13830(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 6;
        pRoot = nullptr;
        pAvailNodes = nullptr;
        ScrapSetNode* pNode = (ScrapSetNode*)FUN_141b138a0(this, 0x80);
        pNode->uiUsedEntries = 0;
        pNode->pNodes[0] = nullptr;
        pRoot = pNode;
    }
    ~ScrapSet() { FUN_140065150(this); }
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    ScrapSetNode* pRoot;
    ScrapSetNode* pAvailNodes;
};
namespace PowerUtils
{
    class PowerGrid;
}
struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase
{
    class iterator
    {
    public:
        iterator(PowerUtils::PowerGrid* const* apPtr) : ptr(apPtr) {}
        iterator(const iterator& arOther) : ptr(arOther.ptr) {}
        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                ptr = arOther.ptr;
            return *this;
        }
        bool operator!=(PowerUtils::PowerGrid* const* apEnd) const { return ptr != apEnd; }
        PowerUtils::PowerGrid* operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        PowerUtils::PowerGrid* const* ptr;
    };
    iterator begin() const
    {
        iterator kIter(0);
        kIter = iterator(size == 0 ? 0 : static_cast<PowerUtils::PowerGrid* const*>(data));
        return kIter;
    }
    PowerUtils::PowerGrid* const* end() const
    {
        return !size ? 0 : static_cast<PowerUtils::PowerGrid* const*>(data) + size;
    }
};
// Workshop::ExtraData (extra data type 0xBF): the fields this function reads.
struct WorkshopExtraDataLayout : public BSExtraData
{
    PowerUtils::PowerGrid* pCurrentPowerGrid;   // 0x18
    PowerGridArray PowerGridA;   // 0x20
};
struct PowerGridVisitor
{
    ScrapSet* poweredSetBefore;
};
struct GridConnectionArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~GridConnectionArray()
    {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }
    class iterator
    {
    public:
        iterator(PowerUtils::GridConnection* apPtr) : ptr(apPtr) {}
        iterator(const iterator& arOther) : ptr(arOther.ptr) {}
        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                ptr = arOther.ptr;
            return *this;
        }
        bool operator!=(const PowerUtils::GridConnection* apEnd) const { return ptr != apEnd; }
        PowerUtils::GridConnection& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        PowerUtils::GridConnection* ptr;
    };
    iterator begin()
    {
        iterator kIter(0);
        kIter = iterator(size == 0 ? 0 : static_cast<PowerUtils::GridConnection*>(data));
        return kIter;
    }
    PowerUtils::GridConnection* end()
    {
        return !size ? 0 : static_cast<PowerUtils::GridConnection*>(data) + size;
    }
};
TESObjectREFR* FUN_140152c90(unsigned int auiFormID);
PowerUtils::PowerGrid* FUN_1401f7950(WorkshopExtraDataLayout* apExtraData, TESObjectREFR* apItem);
void FUN_140227300(WorkshopExtraDataLayout* apExtraData, PowerGridVisitor* apVisitor);
void FUN_140242290(PowerUtils::PowerGrid* apGrid, unsigned int auiFormID, GridConnectionArray* apConnections);
void FUN_1401f7440(WorkshopExtraDataLayout* apExtraData, TESObjectREFR* apItem, TESObjectREFR* apConnectedItem, TESObjectREFR* apConnectionItem, bool abUpdatePower);
void FUN_140201b10(TESObjectREFR* apItem, WorkshopExtraDataLayout* apExtraData);
TESObjectREFR* FUN_140481000(TESObjectREFR* apItem, void* apKeyword);
void FUN_140242160(PowerUtils::PowerGrid* apGrid, ScrapSet* apSet);
void FUN_140204610(TESObjectREFR* apItem);
struct PoweredAfterLambda
{
    ScrapSet* poweredSetAfter;
    __int64* diffCount;
};
struct PoweredBeforeLambda
{
    ScrapSet* poweredSetBefore;
    __int64* diffCount;
};
struct PoweredAfterShim
{
    const PoweredAfterLambda* rFunctor;
};
struct PoweredBeforeShim
{
    const PoweredBeforeLambda* rFunctor;
};
void FUN_1402297d0(ScrapSetNode* apNode, PoweredAfterShim* apShim);
void FUN_140229510(ScrapSetNode* apNode, PoweredBeforeShim* apShim);
namespace Workshop
{
    void ClearSnappedPowerConnections(TESObjectREFR& arItem)
    {
        ActorValueInfo* pTransmitsPower = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
        if (arItem.GetActorValue(*pTransmitsPower) != 0.0f)
        {
            WorkshopSmartPointer spworkshop = {};
            FUN_14000ab60(DAT_1458dfdbc, spworkshop);
            if (spworkshop.m_pObject != nullptr)
            {
                ExtraDataList* pExtraList = spworkshop.m_pObject->spExtraList.pPtr;
                WorkshopExtraDataLayout* pExtraData = nullptr;
                {
                    ExtraDataReadLock autoLock(&pExtraList->ExtraRWLock);
                    pExtraData = static_cast<WorkshopExtraDataLayout*>(FUN_140080680(&pExtraList->ExtraData, 0xBF));
                }
                if (pExtraData != nullptr)
                {
                    PowerUtils::PowerGrid* pPowerGrid = FUN_1401f7950(pExtraData, &arItem);
                    if (pPowerGrid != nullptr)
                    {
                        ScrapSet poweredSetBefore;
                        PowerGridVisitor arVisitor;
                        arVisitor.poweredSetBefore = &poweredSetBefore;
                        FUN_140227300(pExtraData, &arVisitor);
                        bool removedConnection = false;
                        GridConnectionArray connectionsA;
                        FUN_140242290(pPowerGrid, arItem.iFormID, &connectionsA);
                        GridConnectionArray::iterator iter = connectionsA.begin();
                        PowerUtils::GridConnection* const pConnectionsEnd = connectionsA.end();
                        for (; iter != pConnectionsEnd; ++iter)
                        {
                            PowerUtils::GridConnection& connection = *iter;
                            if (FUN_140152c90(connection.uiConnector) == nullptr)
                            {
                                TESObjectREFR* pConnectedItem = FUN_140152c90(connection.uiConnection);
                                if (pConnectedItem != nullptr)
                                {
                                    ActorValueInfo* pConnectedTransmitsPower = ActorValue::QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
                                    if (pConnectedItem->GetActorValue(*pConnectedTransmitsPower) != 0.0f &&
                                        (DAT_1458df790 == nullptr || FUN_140481000(pConnectedItem, DAT_1458df790) != &arItem))
                                    {
                                        FUN_1401f7440(pExtraData, &arItem, pConnectedItem, nullptr, false);
                                        FUN_140201b10(pConnectedItem, pExtraData);
                                        removedConnection = true;
                                    }
                                }
                            }
                        }
                        if (removedConnection)
                        {
                            ScrapSet poweredSetAfter;
                            PowerGridArray::iterator gridIter = pExtraData->PowerGridA.begin();
                            PowerUtils::PowerGrid* const* const pGridsEnd = pExtraData->PowerGridA.end();
                            for (; gridIter != pGridsEnd; ++gridIter)
                            {
                                PowerUtils::PowerGrid* pGrid = *gridIter;
                                if (pGrid != nullptr)
                                    FUN_140242160(pGrid, &poweredSetAfter);
                            }
                            __int64 diffCount = 0;
                            PoweredAfterLambda lambdaAfter;
                            lambdaAfter.poweredSetAfter = &poweredSetAfter;
                            lambdaAfter.diffCount = &diffCount;
                            PoweredAfterShim shimAfter;
                            shimAfter.rFunctor = &lambdaAfter;
                            if (poweredSetBefore.pRoot != nullptr)
                                FUN_1402297d0(poweredSetBefore.pRoot, &shimAfter);
                            PoweredBeforeLambda lambdaBefore;
                            lambdaBefore.poweredSetBefore = &poweredSetBefore;
                            lambdaBefore.diffCount = &diffCount;
                            PoweredBeforeShim shimBefore;
                            shimBefore.rFunctor = &lambdaBefore;
                            if (poweredSetAfter.pRoot != nullptr)
                                FUN_140229510(poweredSetAfter.pRoot, &shimBefore);
                            FUN_140204610(&arItem);
                        }
                    }
                }
                spworkshop.m_pObject->DecRefCount();
            }
        }
    }
}
