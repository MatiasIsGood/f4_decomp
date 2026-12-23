// src/f4staging/f4blk_140f00000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140f0eb90
namespace f4m_140f0eb90 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abNoDisabled, bool abIgnoreWorld,
        bool abIgnoreZ) const;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

extern "C" TESObjectREFR* DAT_145aa4388;    // the player

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    static int DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
        const BSPointerHandle<Actor>& ahCompare2);
};

// src: PC_PDB_2019 0x140f0eb90
// Orders two actors by their distance to the player: -1 when the first is closer, 1 when it is farther, 0 when they
// are as far or either actor no longer exists.
int ProcessLists::DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
    const BSPointerHandle<Actor>& ahCompare2)
{
    // Look both actors up by their handles.
    // Q14: each lookup goes through an inline helper whose result is copied into a holder that keeps the pointer as
    // a member. A holder handed straight to GetSmartPointer reads both actors from the stack after every call, and
    // a holder derived from the pointer keeps the first actor in a saved register where the game reads it again
    // from its stack slot after releasing the second.
    BSScopedHandleRef<Actor> spact1(LookupActorByHandle(ahCompare1));
    BSScopedHandleRef<Actor> spact2(LookupActorByHandle(ahCompare2));

    // Compare their squared distances to the player.
    int iResult = 0;
    if (spact1 && spact2)
    {
        float fDist1 = spact1->GetDistanceSqFromReference(DAT_145aa4388, false, false, true);
        float fDist2 = spact2->GetDistanceSqFromReference(DAT_145aa4388, false, false, true);
        if (fDist1 < fDist2)
            iResult = -1;
        else
            iResult = fDist1 > fDist2;
    }
    return iResult;
}
}   // namespace f4m_140f0eb90
