// src/f4staging/f4blk_140af0000_8_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140af8790
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140af8790 {
// The checkParents closure of GetTrackingRef, written out as the closure type the compiler generates: its one reference capture and its call operator.
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (enumerators, the null handle and the handle bits)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1 << INDEX_BITS) - 1,
        AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : iBits(0) {}

    bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
    unsigned int QAge() const { return iBits & AGE_MASK; }

    static const BSUntypedPointerHandle hNull;

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment)
template <class TRefType, class THandleBase>
class BSPointerHandle : public THandleBase
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aHandle) : THandleBase(aHandle) {}
    BSPointerHandle(const THandleBase& aHandle) : THandleBase(aHandle) {}

    const BSPointerHandle& operator=(const BSPointerHandle& aHandle)
    {
        this->iBits = aHandle.iBits;
        return *this;
    }
};

class TESObjectREFR;
class HandleManager;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

// src: PDB 1.10.155 (the smart pointer member and the reference counting)
template <class TRefType>
class NiPointer
{
public:
    NiPointer(TRefType* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    NiPointer& operator=(TRefType* apObject)
    {
        if (m_pObject != apObject)
        {
            TRefType* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }

    operator TRefType*() const { return m_pObject; }
    TRefType* operator->() const { return m_pObject; }

    TRefType* m_pObject;
};

// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int uiAge) const { return IsInUse() && QAge() == uiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// The handle table of BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >, read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the manager interface methods); GetSmartPointer as the header defines it, called out of line here, and CreateHandle declared only.
template <class TRefType, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<TRefType>& arSmartPointer)
    {
        if (ahHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = ahHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = ahHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            arSmartPointer = static_cast<TRefType*>(static_cast<BSHandleRefObject*>(rentry.spPointer));
            if (!rentry.IsValid(uiEntryAge) ||
                (arSmartPointer->m_uiRefCount >> 11) != uiEntryIndex)
            {
                ahHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
    static BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> > CreateHandle(TRefType* apObject);
    static BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> > GetHandle(TRefType* apObject)
    {
        if (apObject && (apObject->m_uiRefCount & 0x3FF) == 0)
            return BSUntypedPointerHandle<21, 5>::hNull;
        return CreateHandle(apObject);
    }
    static bool IsValid(const BSPointerHandle<TRefType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        unsigned int uiIndex = ahHandle.iBits & BSUntypedPointerHandle<21, 5>::INDEX_MASK;
        unsigned int uiAge = ahHandle.iBits & BSUntypedPointerHandle<21, 5>::AGE_MASK;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
        bool bValid = false;
        if (rEntry.IsValid(uiAge))
            bValid = (rEntry.spPointer->m_uiRefCount >> 11) == uiIndex;
        return bValid;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectHandleManager;

// src: PDB 1.10.155 (the smart pointer over the manager interface)
template <class THandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        THandleManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

class TESWorldSpace;
class TESObjectCELL;

// src: PDB 1.10.155 (the bases up to the parent cell, and the three methods)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetInterior() const;
    TESObjectREFR* GetWorldLocationMarkerRef() const;
    ObjectHandle GetHandle();

    uint8_t unknown030[0xB8 - 0x30];
    TESObjectCELL* pParentCell;
};

// src: PDB 1.10.155 (the player character type, derived from the reference type)
class PlayerCharacter : public TESObjectREFR
{
};

extern NiPointer<PlayerCharacter> pPlayer;

// src: PDB 1.10.155 (the parent space node: its world-space flag and its world-space and interior-cell pointers)
struct ParentSpaceNode
{
    bool bWorldSpace;
    uint8_t unknown001[7];
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pInteriorCell;
};

// src: PDB 1.10.155 (the teleport link: its door reference and door teleport location)
struct TeleportLink
{
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// src: PDB 1.10.155 (the array over its heap allocator and base: indexing through the buffer)
template <class TArrayValue, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    const TArrayValue& operator[](unsigned int uiIndex) const { return static_cast<const TArrayValue*>(QBuffer())[uiIndex]; }
    TArrayValue& operator[](unsigned int uiIndex) { return static_cast<TArrayValue*>(QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (the teleport path: its spaces and doors arrays, its endpoints and its world-map-only flag)
class TeleportPath
{
public:
    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;
    NiPoint3 Start;
    NiPoint3 End;
    bool bWorldMapOnly;
};

// The player marker handle, set when the player marker is created (MapMarker::hPlayerMarkerLoc_S).
extern ObjectHandle DAT_145a66cf0;

// src: PDB 1.10.155 (the checkParents closure: its one reference capture, and its call operator through the placeholder)
struct CheckParentsLambda
{
    bool& matchingParents;

    void FUN_140af9300(ObjectHandle ahHandle) const; // MapMarker::GetTrackingRef checkParents lambda operator()
};

// src: PDB 1.10.155 (the map marker class: its scope enumeration and its tracking-ref method)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static ObjectHandle GetTrackingRef(ObjectHandle ahTarget, const TeleportPath* apPathToRef, MARKER_SCOPE aeScope, bool abValidatePath);
};

// src: PC_PDB_2019 0x140af8790
ObjectHandle MapMarker::GetTrackingRef(ObjectHandle ahTarget, const TeleportPath* apPathToRef, MARKER_SCOPE aeScope, bool abValidatePath)
{
    BSPointerHandleSmartPointer<ObjectHandleManager> sptargetRef(ahTarget);
    ObjectHandle hTrackingRef;
    bool matchingParents;
    CheckParentsLambda checkParents = { matchingParents };

    matchingParents = false;
    checkParents.FUN_140af9300(ahTarget);

    if (MS_WORLD == aeScope)
    {
        if (apPathToRef && (apPathToRef->Spaces.size != 0 || apPathToRef->Doors.size != 0))
        {
            if (sptargetRef && sptargetRef->GetInterior())
            {
                bool success = false;
                TESObjectREFR* pWorldLocationMarkerRef = sptargetRef->GetWorldLocationMarkerRef();
                if (pWorldLocationMarkerRef && !pWorldLocationMarkerRef->GetInterior())
                {
                    checkParents.FUN_140af9300(pWorldLocationMarkerRef->GetHandle());
                    if (matchingParents)
                    {
                        hTrackingRef = ObjectHandleManager::GetHandle(pWorldLocationMarkerRef);
                        success = true;
                    }
                }

                for (int i = (int)apPathToRef->Spaces.size - 1; !success && i >= 0; --i) // stop as soon as a tracking ref is found
                {
                    if (!apPathToRef->Spaces[i].bWorldSpace)
                        continue;
                    if ((unsigned int)i >= apPathToRef->Doors.size)
                        continue;

                    checkParents.FUN_140af9300(ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor));
                    if (matchingParents)
                    {
                        hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor);
                        success = true;
                    }
                }

                if (success)
                {
                    BSPointerHandleSmartPointer<ObjectHandleManager> sptrackingRef(hTrackingRef);
                    if (!matchingParents)
                        hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
                }
                else
                {
                    hTrackingRef = DAT_145a66cf0;
                }
            }
            else
            {
                if (!matchingParents) // no match yet: scan the doors backwards
                {
                    for (int i = (int)apPathToRef->Spaces.size - 1; i >= 0; --i)
                    {
                        if (!apPathToRef->Spaces[i].bWorldSpace)
                            continue;
                        if ((unsigned int)i >= apPathToRef->Doors.size)
                            continue;

                        checkParents.FUN_140af9300(ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor));
                        if (matchingParents)
                            hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[i].pDoor);
                    }

                    if (!matchingParents)
                        hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
                }
                else
                {
                    hTrackingRef = ahTarget;
                }
            }
        }
        else
        {
            hTrackingRef = BSUntypedPointerHandle<21, 5>::hNull;
        }
    }
    else if (aeScope == MS_LOCAL)
    {
        if (apPathToRef && !apPathToRef->bWorldMapOnly)
        {
            if (apPathToRef->Doors.size > 0)
                hTrackingRef = ObjectHandleManager::GetHandle(apPathToRef->Doors[0].pDoor);
            else if (apPathToRef->Spaces.size == 1)
                hTrackingRef = ahTarget;
        }
    }

    if (sptargetRef && (!abValidatePath || (apPathToRef && (apPathToRef->Doors.size != 0 || apPathToRef->Spaces.size != 0))))
    {
        if (!ObjectHandleManager::IsValid(hTrackingRef))
        {
            if (aeScope == MS_WORLD)
            {
                if (!sptargetRef->GetInterior() && matchingParents)
                    hTrackingRef = ahTarget;
            }
            else if (aeScope == MS_LOCAL)
            {
                if (sptargetRef->pParentCell == pPlayer->pParentCell)
                    hTrackingRef = ahTarget;
            }
        }
    }

    return hTrackingRef;
}
}   // namespace f4m_140af8790
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
