// src/f4staging/f4blk_140ec0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140ec5230
namespace f4m_140ec5230 {
class DoorTeleportData;

// A counted pointer to a reference-counted object.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// TESObjectREFR::GetTeleport and TESObjectREFR::GetDistanceSqFromReference; the shared header does not declare them yet.
DoorTeleportData* FUN_14047fc20(const TESObjectREFR* apRef);
float FUN_14040f6f0(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abDisabledRefs, bool abIgnoreWorldspace,
                    bool abUse3D);

// The player.
extern TESObjectREFR* DAT_145aa4388;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

// Q14: BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, carried here as a body. The game
// compiles this template member in the same file, out of line, and the callback below depends on that: because the
// compiler can see that the function keeps no pointer to arSmartPointer, the callback holds the reference in a register
// across its calls. This body follows the game's function (look the handle up, check its age and index, clear both
// on a stale handle) but is not checked byte for byte; the unit's own definition replaces it.
bool FUN_14000ab60(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits)
    {
        const unsigned int uiIndex = uiBits & 0x1fffff;
        const unsigned int uiAge = uiBits & 0x3e00000;
        const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->GetRefCount() >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

inline bool IsDisabled(const TESForm* apForm) { return (apForm->iFormFlags >> 11) & 1; }

// A scrap array of references kept sorted by distance from the player.
struct SortedRefArray : public BSScrapArrayAllocator, public BSTArrayBase
{
    // Orders two references by their distance from the player.
    static __forceinline int Compare(TESObjectREFR* apLeft, TESObjectREFR* apRight)
    {
        TESObjectREFR* pPlayer = DAT_145aa4388;
        return (int)(FUN_14040f6f0(apLeft, pPlayer, false, false, true) - FUN_14040f6f0(apRight, pPlayer, false, false, true));
    }

    __forceinline void InsertSorted(TESObjectREFR* apItem)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        int iLow = 0;
        if (size == 0)
        {
            uiIndex = 0;
        }
        else
        {
            int iHigh = size - 1;
            while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
            {
                unsigned int uiMiddle = iLow + ((iHigh - iLow) >> 1);
                int iResult = Compare(apItem, static_cast<TESObjectREFR**>(data)[uiMiddle]);
                if (iResult > 0)
                {
                    iLow = uiMiddle + 1;
                }
                else if (iResult < 0)
                {
                    iHigh = uiMiddle - 1;
                }
                else
                {
                    uiIndex = uiMiddle;
                }
            }
            if (uiIndex == 0xFFFFFFFF)
            {
                uiIndex = iLow;
            }
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, uiIndex, sizeof(TESObjectREFR*)))
            {
                new (&static_cast<TESObjectREFR**>(data)[uiIndex]) TESObjectREFR*(apItem);
            }
        }
    }
};

// The captures of the callback that collects the doors near the player.
struct NearbyDoorCollector
{
    BSContainer::ForEachResult operator()(const void* apKey, ObjectRefHandle& ahRef) const;

    const float* pfMaxDistanceSq;
    SortedRefArray* pDoors;
};

// A lambda's operator() in the game (PlayerCharacter.cpp); the closure's name and its two captures are reasoned.
// src: PC_PDB_2019 0x140ec5230
BSContainer::ForEachResult NearbyDoorCollector::operator()(const void* apKey, ObjectRefHandle& ahRef) const
{
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(ahRef, spref);
    if (spref)
    {
        if (FUN_14047fc20(spref) && !(FUN_14040f6f0(spref, DAT_145aa4388, false, false, true) >= *pfMaxDistanceSq) &&
            !IsDisabled(spref))
        {
            pDoors->InsertSorted(spref);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140ec5230
