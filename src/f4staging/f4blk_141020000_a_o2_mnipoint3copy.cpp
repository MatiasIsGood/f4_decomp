// src/f4staging/f4blk_141020000_a_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x14102af60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14102af60 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" float DAT_142c48d68;
extern "C" float DAT_142c4b1f4;
extern "C" bool DAT_142d5bac0[8][3];

struct CombatActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
}; 

struct __declspec(align(8)) CombatTarget : CombatActor
{
    unsigned char pad_0010[0xc0];
}; 

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
}; 

template <class T>
struct CombatHandlePtr
{
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject);
}; 

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    unsigned char pad_0020[0x108];

    void ComputeTargetBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const;
}; 

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (Actor instance)
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) throw();
};

template <class T>
inline CombatHandlePtr<T>::CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
{

    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = ahObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
    pObject = spObject.m_pObject;
}

// Inferred inline helper (name invented): the per-target body is a separate inline
// function in the original, shown by the lookup target being set up as an inlinee local.
static inline void ExpandBoundsForTarget(const CombatTarget& arTarget, NiPoint3* apCorners)
{
    CombatHandlePtr<Actor> sptarget(arTarget.hActor);
    if (sptarget.pObject)
    {
        NiPoint3 loc = sptarget.pObject->data.Location;
        for (unsigned int i = 0; i < 8; ++i)
            for (int j = 0; j < 3; ++j)
            {
                if (DAT_142d5bac0[i][j])
                {
                    if ((&loc.x)[j] > (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = (&loc.x)[j];
                }
                else if (!((&loc.x)[j] >= (&apCorners[i].x)[j]))
                    (&apCorners[i].x)[j] = (&loc.x)[j];
            }

    }
}

// src: PC_PDB_2019 0x14102af60
void CombatGroup::ComputeTargetBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const
{
    if (!abAlreadyInitialized)
    {
        const float highBound = DAT_142c48d68;
        const float lowBound = DAT_142c4b1f4;
        for (unsigned int i = 0; i < 8; ++i)
            for (int j = 0; j < 3; ++j)
                (&apCorners[i].x)[j] = DAT_142d5bac0[i][j] ? lowBound : highBound;
    }

    unsigned int uiCount = TargetArray.size;
    for (unsigned int t = 0; t < uiCount; ++t)
        ExpandBoundsForTarget(static_cast<CombatTarget*>(TargetArray.data)[t], apCorners);
}
}   // namespace f4m_14102af60
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
