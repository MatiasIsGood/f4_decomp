// src/f4staging/f4blk_141020000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14102a0c0
namespace f4m_14102a0c0 {
// src: PC_PDB_2019 0x14102a0c0

class Actor;
class TESForm;
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class U>
class BSPointerHandle : public U {
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) throw();
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
    float GetDistanceSquared(BGSWorldLocation const& arOther) const throw();
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    unsigned char pad00[0x20];
    BSHandleRefObject m_refObject;

    BGSWorldLocation GetWorldLocation() const throw();
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const throw();
};

struct CombatMember {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad04[0x14];
};

struct CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatGroup {
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    unsigned char pad08[0x18];
    CombatMemberArray MemberArray;

    Actor* FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const;
};

extern float DAT_142c48d68;
extern Actor* DAT_145aa4388;

static inline void ReleaseActor(Actor* apActor) throw()
{
    BSHandleRefObject* pRef = &apActor->m_refObject;
    long iRemaining = _InterlockedExchangeAdd(&pRef->m_refCount, -1) - 1;
    if ((iRemaining & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))pRef->m_vtable[1])(pRef);
}

// src: PC_PDB_2019 0x14102a0c0
Actor* CombatGroup::FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const
{
    float fMaxDistanceSquared;
    if (afMaxDistance == DAT_142c48d68)
        fMaxDistanceSquared = DAT_142c48d68;
    else
        fMaxDistanceSquared = afMaxDistance * afMaxDistance;

    Actor* pClosest = 0;
    unsigned int uiCount = MemberArray.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = ((CombatMember*)MemberArray.data)[i].hActor;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            Actor* pMember = spmember.m_pObject;
            if (pMember) {
            if (pMember != apIgnoreMember && pMember != DAT_145aa4388 && pMember->IsInActiveCombat()) {
                BGSWorldLocation memberWorldLoc = pMember->GetWorldLocation();
                float fDistance = arWorldLoc.GetDistanceSquared(memberWorldLoc);
                if (fDistance < fMaxDistanceSquared) {
                    fMaxDistanceSquared = fDistance;
                    pClosest = pMember;
                }
                ReleaseActor(pMember);
            } else {
                ReleaseActor(pMember);
            }
            }
        }
    }
    return pClosest;
}
}   // namespace f4m_14102a0c0
