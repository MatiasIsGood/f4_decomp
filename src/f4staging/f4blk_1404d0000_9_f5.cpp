// src/f4staging/f4blk_1404d0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

// @f4 0x1404d98f0
namespace f4m_1404d98f0 {
class BGSLocation;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFRHandle;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

// Walks a BSTArray's elements.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

// The workshop list: a BSTArray of reference handles.
struct WorkshopHandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTArrayIterator<const TESObjectREFRHandle> const_iterator;

    const_iterator begin() const
    {
        const TESObjectREFRHandle* pFirst = 0;
        if (size)
            pFirst = static_cast<const TESObjectREFRHandle*>(data);
        return const_iterator(pFirst);
    }
    const_iterator end() const
    {
        const TESObjectREFRHandle* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = static_cast<const TESObjectREFRHandle*>(data) + size;
        return const_iterator(pLast);
    }
};

// The handle table.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<T*>(spSmartPointerOut)->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return static_cast<T*>(spSmartPointerOut) != 0;
}
extern "C" WorkshopHandleArray* FUN_1401f65e0();
extern "C" BGSLocation* FUN_14040eff0(TESObjectREFR* apReference);

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) char DAT_146a8c830;

class Script
{
public:
    static bool LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d98f0
bool Script::LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef)
    {
        BGSLocation* pLocation = FUN_14040eff0(arData.pActionRef);
        if (pLocation)
        {
            for (const TESObjectREFRHandle& hWorkshop : *FUN_1401f65e0())
            {
                NiPointer<TESObjectREFR> spworkshop;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hWorkshop, spworkshop);
                if (spworkshop && FUN_14040eff0(spworkshop) == pLocation)
                {
                    ActorValueOwner& rOwner = *spworkshop;
                    const ActorValueInfo& rPlayerOwned = *ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
                    if (rOwner.GetActorValue(rPlayerOwned) != 0.0f)
                    {
                        afReturnValue = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("LocationHasPlayerOwnedWorkshop >> %0.0f", afReturnValue);
    return true;
}
}   // namespace f4m_1404d98f0
