// src/f4staging/f4blk_141020000_a_f5_mbstarrayheap-bsuntypedpointerhandle-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14102a3e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14102a3e0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14102a3e0 (function name and the locals)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts and template arguments of the stand-in
// types; untouched ranges are gaps named by their offset)

class HandleManager;

// src: PDB 1.10.155 (bases, the member at its offset; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr and the conversion); the bodies as the game's own copies have them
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

// src: reasoned layout (an entry of the HandleManager table: handle bits, then the object), as in the verified 0x14000aef0
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];  // the handle table of HandleManager

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, the non-const handle overload)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge
                || (arSmartPointer->NiRefObject::GetRefCount() >> 11) != uiIndex)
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
};

// src: PDB 1.10.155 (members, the constructor from a handle with its parameter, the conversion and the dereference,
// the destructor compiler-generated over the NiPointer member; the size, 0x10)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;
    TObject* pObject;
};

// src: PDB 1.10.155 (the array over the kit's allocator and base: operator[] with its parameter)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (member, QActor; the size, 0x10)
class CombatActor
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155 (base; the size, 0x18)
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base; the size, 0xd0)
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, the arrays at their offsets; the size, 0x128)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

    bool CheckMemberTargetIntersection() const;
};

// src: PC_PDB_2019 0x14102a3e0
bool CombatGroup::CheckMemberTargetIntersection() const
{
    // Q14: both sizes are read into locals before the tests (the game loads both sizes before its first test).
    const unsigned int uiMembers = MemberArray.size;
    const unsigned int uiTargets = TargetArray.size;
    if (uiMembers == 0 || uiTargets == 0 || (uiMembers == 1 && uiTargets == uiMembers))
        return false;

    MemoryManager::AutoScrapBuffer memberLocationBuffer(MemberArray.size * sizeof(NiPoint3), 8);
    MemoryManager::AutoScrapBuffer targetLocationBuffer(TargetArray.size * sizeof(NiPoint3), 8);
    NiPoint3* memberLocations = static_cast<NiPoint3*>(memberLocationBuffer.pPtr);
    NiPoint3* targetLocations = static_cast<NiPoint3*>(targetLocationBuffer.pPtr);

    NiPoint3 memberCenter = NiPoint3::ZERO;
    NiPoint3 targetCenter = NiPoint3::ZERO;
    unsigned int uiMemberCount = 0;

    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].QActor());
        if (spmember)
        {
            memberLocations[uiMemberCount] = spmember->data.Location;
            memberCenter += memberLocations[uiMemberCount];
            ++uiMemberCount;
        }
    }

    unsigned int uiTargetCount = 0;
    for (unsigned int i = 0; i < TargetArray.size; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].QActor());
        if (sptarget)
        {
            targetLocations[uiTargetCount] = sptarget->data.Location;
            targetCenter += targetLocations[uiTargetCount];
            ++uiTargetCount;
        }
    }

    float fMemberScale = 1.0f / uiMemberCount;
    float fTargetScale = 1.0f / uiTargetCount;
    NiPoint3 center = memberCenter + targetCenter;
    center *= 1.0f / (uiMemberCount + uiTargetCount);
    memberCenter *= fMemberScale;
    targetCenter *= fTargetScale;

    NiPoint3 direction = targetCenter - memberCenter;
    float fScale = sqrtf((center - memberCenter).Dot(direction));
    NiPoint3 splitPoint = memberCenter + direction * fScale;
    NiPoint3 normal = memberCenter - splitPoint;

    unsigned int uiMemberFrontCount = 0;
    for (unsigned int i = 0; i < uiMemberCount; ++i)
    {
        if ((memberLocations[i] - splitPoint).Dot(normal) < 0.0f)
            ++uiMemberFrontCount;
    }

    unsigned int uiTargetFrontCount = 0;
    for (unsigned int i = 0; i < uiTargetCount; ++i)
    {
        if ((targetLocations[i] - splitPoint).Dot(normal) < 0.0f)
            ++uiTargetFrontCount;
    }

    float fMemberFrontFraction = uiMemberFrontCount * fMemberScale;
    float fTargetFrontFraction = uiTargetFrontCount * fTargetScale;

    if (fMemberFrontFraction > 0.33f && fTargetFrontFraction > 0.33f)
        return true;
    if (fMemberFrontFraction < 0.67f && fTargetFrontFraction < 0.67f)
        return true;
    return false;
}
}   // namespace f4m_14102a3e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
