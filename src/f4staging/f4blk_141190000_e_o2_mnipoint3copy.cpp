// src/f4staging/f4blk_141190000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14119e720
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14119e720 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14119e720 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts and template arguments of the stand-in types; template parameter names are ours)

class Actor;
class CombatNavmeshSearch;
class CombatPath;
class CombatPathingRequest;

// src: PDB 1.10.155 (the size, 0x4, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the class template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: reasoned (slot 0 of the pointee: its scalar deleting destructor)
struct VDeletable { virtual void* ScalarDelete(unsigned int auiFlags); };

// src: PDB 1.10.155 (the class template, the member, the constructors and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && p->DecRef() == 0) reinterpret_cast<VDeletable*>(pPtr)->ScalarDelete(1); }

    T* pPtr;
};

class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PDB 1.10.155 (the virtual destructor, the member at its offset, IncRef and DecRef; the size, 0x88)
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)); }

    uint8_t unknown008[0x78];
    unsigned int iRefCount;
    uint8_t unknown084[0x4];
};

// src: PDB 1.10.155 (the member at its offset, IncRef and DecRef; the size, 0x78)
class BSPathingLOSMap
{
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);
    ~BSPathingLOSMap();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)); }

    uint8_t unknown000[0x70];
    unsigned int iRefCount;
    uint8_t unknown074[0x4];
};

// src: PDB 1.10.155 (the member; the size, 0x8)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (base, members, the destructor; the size, 0x30)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    ~CombatPathingGoalPolicySearchWander() throw();

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PDB 1.10.155 (the member; the size, 0x8)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (base, members, the constructor; the size, 0x18)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard() : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) { pSearch = 0; }

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (the virtual destructor and the refcounted base at its offset; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    uint8_t unknown140[0x28];
};

template <class TGoalPolicy, class TSearchPolicy> class CombatPathingRequestGeneric;

// src: PDB 1.10.155 (the class template, the member, the constructor; the size, 0x8)
template <class TRequest>
class CombatPathRequest
{
public:
    CombatPathRequest() : spRequest() {}

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

// src: PDB 1.10.155 (the class template, base, members and the constructor with its parameters; the size, 0x50)
template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<TGoalPolicy, TSearchPolicy> >
{
public:
    CombatPathRequestGeneric(const TGoalPolicy& arGoalPolicy, const TSearchPolicy& arSearchPolicy) : GoalData(arGoalPolicy), SearchData(arSearchPolicy) {}

    TGoalPolicy GoalData;
    TSearchPolicy SearchData;
};

// src: PDB 1.10.155 (class)
class CombatPathDestination
{
};

// src: PDB 1.10.155 (base, class; the size, 0x1)
class CombatPathDestinationNone : public CombatPathDestination
{
};

// src: PDB 1.10.155 (the class template, the member; the size, 0x8)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155 (class)
class CombatPathUtilities
{
protected:
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aParameters) throw();

public:

    template <class TGoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x14119e720
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander>(Actor* apActor, const CombatPathingGoalPolicySearchWander& arGoalPolicy, CombatFlagsT<__int64> aParameters)
{
    return CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(
        apActor,
        CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(arGoalPolicy, CombatPathingSearchPolicyStandard()),
        CombatPathDestinationNone(),
        aParameters);
}
}   // namespace f4m_14119e720
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
