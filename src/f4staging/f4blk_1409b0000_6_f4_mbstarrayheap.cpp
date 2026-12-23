// src/f4staging/f4blk_1409b0000_6_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1409b6530
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1409b6530 {
// src: PC_PDB_2019 0x1409b6530 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define BSTARRAYHEAP_SPECIAL_MEMBERS

class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatController;
class CombatBehaviorController;
class CombatBlackboard;
class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (the class template: the member, the constructors, the destructor, the assignment, the conversion, the dereference, Acquire and Release; the bodies as the game's own copies of the reference instance have them)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
    bool operator==(TObject* pObject) const { return m_pObject == pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the struct template, its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (class over the kit's allocator and base, operator[] and GetLast)
template <class TElement, class TArrayAllocator>
class BSTArray : protected TArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(this->QBuffer())[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return static_cast<const TElement*>(this->QBuffer())[auiIndex]; }
    TElement& GetLast() { return (*this)[this->size - 1]; }
    const TElement& GetLast() const { return (*this)[this->size - 1]; }
};

// src: PDB 1.10.155 (class, members; the size, 0x18)
class BGSWorldLocation
{
public:
    NiPoint3 Point;          // 0x00
    uint8_t unknown00c[0x4];
    TESForm* pSpace;         // 0x10
};

// src: PDB 1.10.155 (class; the size, 0x50)
class CombatBlackboard
{
public:
    uint8_t unknown000[0x48];
    unsigned int uiFlags;    // 0x48
};

// src: PDB 1.10.155 (base, member; the size, 0x58)
class CombatBehaviorResource : public NiRefObject
{
public:
    uint8_t unknown010[0x30];
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;    // 0x40
};

// src: PDB 1.10.155 (class, GetResource with its parameters; the size, 0x78)
class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    uint8_t unknown000[0x78];
};

// src: PDB 1.10.155 (class, members, CheckMovement with its parameters; the size, 0x190)
class CombatController
{
public:
    // CombatController::CheckMovement (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_1408a1120(const BGSWorldLocation& arWorldLoc, float afRadius) const;

    uint8_t unknown000[0x58];
    CombatBlackboard* pCombatBlackboard;            // 0x58
    CombatBehaviorController* pBehaviorController;  // 0x60
    uint8_t unknown068[0x128];
};

// src: PDB 1.10.155 (base TESForm; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    BGSWorldLocation GetWorldLocation() const;

    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (base, members, the methods used; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsMobile() const;
    unsigned char GetTraversalFlags() const;
    unsigned char GetMobilityCrippled() const;

    uint8_t unknown110[0x218];
    CombatController* pCombatController;    // 0x328
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (class; its size)
class CombatTacticalUtilities
{
public:
    static bool CheckPartnerMovement(Actor& arActor, Actor& arPartner);
};

extern unsigned int DAT_145a5c828;
extern BSFixedString DAT_145ad9ca8;

bool CombatTacticalUtilities::CheckPartnerMovement(Actor& arActor, Actor& arPartner)
{
    bool bResult = true;  // Q14: the running result, kept for the bytes (the PDB lists no such local); 279 B with it and without it (early returns), but without it the bytes differ from the first instruction
    NiPointer<CombatBehaviorResource> spmovementResource;
    if (arPartner.IsMobile())
    {
        if (arActor.GetTraversalFlags() == arPartner.GetTraversalFlags())
        {
            CombatController* pCombatController = arPartner.pCombatController;  // Q14: the partner's combat controller, kept for the bytes (the PDB lists no such local); 279 B with it, 276 B without
            if (pCombatController->FUN_1408a1120(arActor.GetWorldLocation(), 0.0f))
            {
                if (!arPartner.GetMobilityCrippled())
                {
                    if ((arPartner.pCombatController->pCombatBlackboard->uiFlags & DAT_145a5c828) > 0)
                        bResult = false;
                    else if (arPartner.pCombatController->pBehaviorController->GetResource(DAT_145ad9ca8, spmovementResource))
                    {
                        if (spmovementResource->ThreadArray.size != 0)
                        {
                            if (spmovementResource->ThreadArray.GetLast().First >= 1)
                            {
                                if (spmovementResource->ThreadArray.GetLast().First > 2)
                                    bResult = false;
                            }
                            else
                                bResult = false;
                        }
                        else
                            bResult = false;
                    }
                }
                else
                    bResult = false;
            }
            else
                bResult = false;
        }
        else
            bResult = false;
    }
    else
        bResult = false;
    return bResult;
}
}   // namespace f4m_1409b6530
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
