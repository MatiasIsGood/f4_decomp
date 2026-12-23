// src/f4staging/f4blk_140480000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140483180
namespace f4m_140483180 {
class HandleManager;
class Actor;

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

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (ExtraReservedMarkers; its members are not used here)
class ExtraReservedMarkers
{
public:
    // src: PC_PDB_2019 0x1400b96a0
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiMarkerIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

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
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (takes over the reference of a handle lookup that is known to have found its object and drops
// it when it goes out of scope)
template <class T>
class BSFoundHandleRef : public NiPointer<T>
{
public:
    explicit BSFoundHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSFoundHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSFoundHandleRef(const BSFoundHandleRef&);
    BSFoundHandleRef& operator=(const BSFoundHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR_ExtraData.cpp that looks for a
// furniture marker held by an actor other than the given one)
struct lambda_0f9d7db6086c1673a2e2331a09f182b8
{
    const TESObjectREFR* pRef;              // 00
    Actor*& rpActor;                        // 08
    bool& rbOtherActor;                     // 10
    ExtraReservedMarkers*& rpMarkers;       // 18

    BSContainer::ForEachResult operator()(unsigned int aiIndex) const;
};

// src: PC_PDB_2019 0x140483180
BSContainer::ForEachResult lambda_0f9d7db6086c1673a2e2331a09f182b8::operator()(unsigned int aiIndex) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    // Find the actor using this marker of the reference; another actor there ends the search.
    // Q14: both lookups go through an inline helper; an owning pointer handed straight to the lookup is cleared
    // before the marker's handle is read and keeps other registers.
    BSScopedHandleRef<Actor> spuser(LookupActorByHandle(pRef->GetMarkerUser(aiIndex, true)));
    if (spuser && spuser != rpActor) {
        rbOtherActor = true;
        eResult = BSContainer::kStop;
    } else if (rpMarkers) {
        // Otherwise find the actor that reserved this marker; another actor there ends the search too.
        // Q14: the reserver is held by a holder made only once the lookup found it, which releases without a
        // test; the null-testing holder tests the pointer again before the release.
        NiPointer<Actor> spres(LookupActorByHandle(rpMarkers->GetMarkerReserver(aiIndex)));
        if (spres) {
            BSFoundHandleRef<Actor> spreserver(spres);
            if (spreserver != rpActor) {
                rbOtherActor = true;
                eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140483180
