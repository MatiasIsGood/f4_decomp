// src/f4staging/f4blk_140720000_7_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x140727910
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140727910 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BGSPackageDataList;
class HandleManager;
class IPackageData;

// src: PC_PDB_2019 (the thread's current memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; user copy constructor: handles are returned through a hidden slot)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}

    uint32_t iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // the engine's release form: the pointer copied to a local first (as in other verified NiPointer matches)
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry DAT_1438cd030[];

class BGSKeyword;

// src: PC_PDB_2019 (BGSKeyword: a form)
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019 (TESWorldSpace: a form)
class TESWorldSpace : public TESForm
{
};

// src: PC_PDB_2019 (TESObjectCELL: TESForm at 0, TESFullName at 20, two spin locks at 30, sCellFlags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (cell flag 1: an interior cell)
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint8_t pad20[0x40 - 0x20];
    uint16_t sCellFlags;   // 40
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, pParentCell at b8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void PlaceholderSlot74();   // slot 74 (+0x250)
    virtual void PlaceholderSlot75();   // slot 75 (+0x258)
    virtual void PlaceholderSlot76();   // slot 76 (+0x260)
    virtual bool GetEditorLocation(NiPoint3& arPoint, NiPoint3& arAngle, TESForm*& arpForm, TESForm* apForm);   // slot 77 (+0x268)

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);   // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();       // src: PC_PDB_2019 0x140482e70
    TESObjectCELL* FUN_140482e40();                       // src: PC_PDB_2019 0x140482e40 (GetPackageStartLocationInteriorCell)
    TESWorldSpace* FUN_140482e10();                       // src: PC_PDB_2019 0x140482e10 (the start location's worldspace)

    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0)
class Actor : public TESObjectREFR
{
public:
    void RememberPackageStartLocation();   // src: PC_PDB_2019 0x140daa180
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.iBits;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || (uint32_t)arPtr->m_uiRefCount >> 11 != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BGSLocation: hWorldLocMarker at 70)
class BGSLocation : public TESForm
{
public:
    uint8_t pad20[0x50 - 0x20];                   // TESFullName at 20, BGSKeywordForm at 30
    BGSLocation* pParentLoc;                      // 50
    class TESFaction* pUnreportedCrimeFaction;    // 58
    class BGSMusicType* pMusicType;               // 60
    class BGSEncounterZone* pZone;                // 68
    BSPointerHandle<TESObjectREFR> hWorldLocMarker;   // 70
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;                                          // 0x1405dd0a0
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;                        // 0x1405dcf60
    BSPointerHandle<TESObjectREFR> GetAliasCollectionRef(unsigned int auiAliasID, int aiIndex) const;   // 0x1405dce70
};

// src: PC_PDB_2019 (AIWorldLocationContext, 0x18 bytes)
class AIWorldLocationContext
{
public:
    TESObjectREFR& rUser;                      // 00
    const BGSPackageDataList& rPackageData;    // 08
    const TESQuest* pQuest;                    // 10
};

// src: PC_PDB_2019 (AITargetContext, 0x10 bytes)
class AITargetContext
{
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}

    TESObjectREFR& rUser;      // 00
    const TESQuest* pQuest;    // 08
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(unsigned char aucUID) const;   // 0x1406a7120
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

class IAIWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocationHandle: four slots)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const = 0;
    virtual void PlaceholderSlot2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const = 0;
};

// src: PC_PDB_2019 (IPackageDataAIWorldLocationHandle: IAIWorldLocationHandle at 0, IPackageData at 8)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

// src: PC_PDB_2019 (IAITarget, 0x10 bytes)
class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    // src: reasoned name (slot 4: the target reference for a context)
    virtual BSPointerHandle<TESObjectREFR> GetTargetRef(AITargetContext& arContext) const = 0;   // slot 4 (+0x20)
};

namespace BGSAIWorldLocationUtils
{
    bool IsRefAtLocationRef(TESObjectREFR& arRef, TESObjectREFR& arThatRef, float afRadius);   // 0x1406a31d0
    bool IsRefAtLocationPoint(TESObjectREFR& arThatRef, const NiPoint3& arPoint, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius);   // 0x1406a32f0
}

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;

private:
    // src: PC_PDB_2019 0x1407289b0 (private, inline)
    unsigned int GetRadius() const
    {
        switch (eLocType)
        {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }

public:
    char eLocType;                       // 08
    unsigned int iRad;                   // 0c
    unsigned int uiRefCollectionIndex;   // 10
    union
    {
        TESForm* pObject;
        unsigned int iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned int uiAliasID;
        unsigned char uiPackDataUID;
    };                                   // 18
};

// src: PC_PDB_2019 0x140727910
bool PackageLocation::IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const
{
    MemoryContextScope kScope(0x70);
    bool bResult = false;
    if (apThatRef)
    {
        switch (eLocType)
        {
        case 0:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12:
        case 14:
            {
                NiPointer<TESObjectREFR> spref;
                switch (eLocType)
                {
                case 0:
                    // Q14: the union keeps the raw handle bits (PDB: unsigned int iRefHandle); the game copies them into a handle
                    // temporary before the lookup, as its kept PackageLocation::GetLocReference (0x140726700) also does.
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(reinterpret_cast<const BSPointerHandle<TESObjectREFR>&>(iRefHandle)), spref);
                    break;
                case 6:
                    // Q14: the game tests the type again before it reads the keyword (cmp 6 inside this case)
                    spref = arContext.rUser.GetLinkedRef(eLocType == 6 ? static_cast<BGSKeyword*>(pLocForm) : 0);
                    break;
                case 8:
                case 9:
                case 14:
                    if (arContext.pQuest)
                    {
                        if (eLocType == 9)
                        {
                            BGSLocation* pLoc = arContext.pQuest->GetAliasedLoc(uiAliasID);
                            if (pLoc)
                            {
                                // Q14: the game copies the marker handle into a temporary before the lookup (no named local in the PDB)
                                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(pLoc->hWorldLocMarker), spref);
                            }
                        }
                        else if (eLocType == 8)
                        {
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContext.pQuest->GetAliasedRef(uiAliasID), spref);
                        }
                        else if (eLocType == 14)
                        {
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arContext.pQuest->GetAliasCollectionRef(uiAliasID, uiRefCollectionIndex), spref);
                        }
                    }
                    if (!spref)
                        spref = &arContext.rUser;
                    break;
                case 11:
                    {
                        IAITarget* pTarget = static_cast<IAITarget*>(arContext.rPackageData.GetByUID(uiPackDataUID));
                        AITargetContext targContext(arContext.rUser, arContext.pQuest);
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pTarget->GetTargetRef(targContext), spref);
                    }
                    break;
                case 12:
                    spref = &arContext.rUser;
                    break;
                }
                if (spref)
                    bResult = BGSAIWorldLocationUtils::IsRefAtLocationRef(*spref, *apThatRef, static_cast<float>(GetRadius()));
            }
            break;
        case 2:
        case 3:
        case 13:
            {
                NiPoint3 point;
                TESObjectCELL* pCell = 0;
                TESWorldSpace* pWorld = 0;
                switch (eLocType)
                {
                case 2:
                    {
                        TESObjectREFR& rUser = arContext.rUser;
                        Actor* pActor = rUser.cFormType == 0x41 ? static_cast<Actor*>(&rUser) : 0;
                        if (pActor)
                            pActor->RememberPackageStartLocation();
                        point = rUser.GetPackageStartLocationCoord();
                        pCell = rUser.FUN_140482e40();
                        pWorld = rUser.FUN_140482e10();
                    }
                    break;
                case 3:
                case 13:
                    {
                        NiPoint3 angle(NiPoint3::ZERO);
                        TESForm* pform = 0;
                        if (arContext.rUser.GetEditorLocation(point, angle, pform, 0) && pform)
                        {
                            if (pform->cFormType == 0x3f)
                                pCell = static_cast<TESObjectCELL*>(pform);
                            else
                                pWorld = static_cast<TESWorldSpace*>(pform);
                        }
                    }
                    break;
                }
                if (eLocType == 13 && pCell && pCell->IsInterior())
                    bResult = apThatRef->pParentCell == pCell;
                else if (pCell || pWorld)
                    bResult = BGSAIWorldLocationUtils::IsRefAtLocationPoint(*apThatRef, point, pCell, pWorld, static_cast<float>(GetRadius()));
            }
            break;
        case 1:
            // Q14: the game tests the type again inside this case (cmp 1)
            if (eLocType == 1 && pCell)
                bResult = pCell->IsInterior() && apThatRef->pParentCell == pCell;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_140727910
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
