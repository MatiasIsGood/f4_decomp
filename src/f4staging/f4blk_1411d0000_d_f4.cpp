// src/f4staging/f4blk_1411d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1411dd380
namespace f4m_1411dd380 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        if (ptr)
        {
            ptr->handleRef.DecRefCount();
        }
    }
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* form, uint32_t flags);
};

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer(T* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& req); // +0x60
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* buffer;
};

inline void SaveRequest(BSPathingStreamWrite& stream, BSPathingRequest* req)
{
    stream.WriteRequest(BSTSmartPointer<BSPathingRequest>(req));
}

bool FUN_14000ab60(uint32_t& handle, TESObjectREFR*& outRef);

class CombatPathRequestFlyingAttack
{
public:
    BSPathingRequest* spRequest; // 0x00
    uint32_t hTarget;            // 0x08

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411dd380
void CombatPathRequestFlyingAttack::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        SaveRequest(stream, spRequest);
    }
    uint32_t handle = hTarget;
    TESObjectREFR* spref = 0;
    FUN_14000ab60(handle, spref);
    NiPointerHolder<TESObjectREFR> target = { spref };
    apSaveGameBuffer->SaveFormID(target.ptr, 0);
    target.Release();
}
}   // namespace f4m_1411dd380

// @f4 0x1411dd8d0
namespace f4m_1411dd8d0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its form ID at 0x14, form type at 0x1a, BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData00[0x14];
    unsigned int uiFormID;                // 0x14
    char cFormData18[0x1a - 0x18];
    unsigned char cFormType;              // 0x1a
    char cFormData1B[0x20 - 0x1b];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// An actor held through its handle: the looked-up smart pointer and the plain pointer.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (BSPathingRequest::SetActorAvoidanceParametersIgnoreOneActor)
class BSPathingRequest
{
public:
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiActorFormID) throw();
};

// src: PC_PDB_2019 (CombatPath, 64 bytes: hActor 0x10, eState 0x14; slot 17 gives its pathing request)
class CombatPath
{
public:
    enum STATE
    {
        STATE_NONE = 0
    };

    virtual ~CombatPath();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Unknown78();
    virtual void Unknown80();
    virtual BSPathingRequest* GetPathingRequest();   // slot 17

    char cData08[0x10 - 0x08];
    BSPointerHandle<Actor> hActor;   // 0x10
    STATE eState;                    // 0x14
};

// src: PC_PDB_2019 (BGSWorldLocation: a position in a worldspace or cell)
class BGSWorldLocation
{
public:
    void* pSpace;       // 0x00: the worldspace or cell
    float fX;           // 0x08
    float fY;           // 0x0c
    float fZ;           // 0x10
};

// The polymorphic part of a path destination (slot 0 updates a location from an actor and a reference; name assumed).
class CombatPathDestination
{
public:
    virtual void UpdateLocation(Actor* apActor, TESObjectREFR* apRef, BGSWorldLocation& arLocation);   // slot 0
};

// src: PC_PDB_2019 (CombatPathDestinationLocation: the location it leads to, then its own data)
class CombatPathDestinationLocation
{
public:
    void SetupRequest(CombatPath* apPath) const;

    BGSWorldLocation Location;   // 0x00
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationRef, 56 bytes: CombatPathDestinationLocation base at 0x08, hRef 0x28,
// UpdateRefTimer 0x2c)
class CombatPathDestinationRef : public CombatPathDestination, public CombatPathDestinationLocation
{
public:
    void SetupRequest(CombatPath* apPath);

    BSPointerHandle<TESObjectREFR> hRef;       // 0x28
    char cUpdateRefTimer[0x38 - 0x2c];         // 0x2c
};

// Sets the path request up for the reference: updates the location from it and, when it is an actor, lets the path
// pass close to it.
// src: PC_PDB_2019 0x1411dd8d0
void CombatPathDestinationRef::SetupRequest(CombatPath* apPath)
{
    BSPathingRequest* pRequest = apPath->GetPathingRequest();
    if (apPath->eState == CombatPath::STATE_NONE)
    {
        ActorPtr spActor(apPath->hActor);
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spActor && spRef)
        {
            UpdateLocation(spActor, spRef, Location);
            TESObjectREFR* pRef = spRef;
            Actor* pRefActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            if (pRefActor)
                pRequest->SetActorAvoidanceParametersIgnoreOneActor(pRef->uiFormID);
        }
    }
    CombatPathDestinationLocation::SetupRequest(apPath);
}
}   // namespace f4m_1411dd8d0

// @f4 0x1411dda00
namespace f4m_1411dda00 {
class Actor;
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// The current AI time in seconds.
extern float DAT_145ac7a08;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    float fStart;               // 00
    float fTarget;              // 04
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;         // 00
    TESForm* pWorldSpace;       // 10
};

// src: PC_PDB_2019 (CombatObject, the base of CombatPath)
// src: reasoned name (its members are not needed here)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint64_t unk08;             // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
class CombatPath : public CombatObject
{
public:
    // src: reasoned name (the states of a path; only their values are used here)
    enum STATE
    {
        STATE_0,
        STATE_1,
        STATE_2,
        STATE_3,
        STATE_4,
        STATE_5,
        STATE_6,
        STATE_7,
        STATE_8,
        STATE_9
    };

    BSPointerHandle<Actor> hActor;          // 10
    STATE eState;                           // 14
    STATE eLastState;                       // 18
};

// src: PC_PDB_2019 (CombatPathDestination)
class CombatPathDestination
{
public:
    // src: reasoned name (the values: nothing changed, the destination is gone, the destination moved)
    enum UPDATE_RESULT
    {
        UPDATE_NONE = 0,
        UPDATE_INVALID = 1,
        UPDATE_CHANGED = 2
    };
};

// src: PC_PDB_2019 (CombatPathDestinationLocation; 0x20 bytes)
// src: reasoned name (the location and a float after it)
class CombatPathDestinationLocation
{
public:
    BGSWorldLocation kLocation; // 00
    float fValue;               // 18
};

// src: PC_PDB_2019 (CombatPathDestinationRef; 0x38 bytes, its CombatPathDestinationLocation base at 08)
class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    virtual ~CombatPathDestinationRef();
    // src: reasoned name (virtual slot 1: moves the destination to the reference; true when it changed)
    virtual bool UpdateDestination(CombatPath* apPath, TESObjectREFR* apRef);

    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);

    BSPointerHandle<TESObjectREFR> hRef;    // 28
    AITimer UpdateRefTimer;                 // 2c
};

// src: PC_PDB_2019 0x1411dda00
// Follows the destination reference while the path is in a state that allows it: a reference that is gone makes
// the destination invalid, and when the update timer has run out the destination is moved to the reference.
CombatPathDestination::UPDATE_RESULT CombatPathDestinationRef::Update(CombatPath* apPath)
{
    CombatPathDestination::UPDATE_RESULT eResult = CombatPathDestination::UPDATE_NONE;
    CombatPath::STATE eState = apPath->eState;
    // Only in states 2, 3 and 9 of the path.
    if (eState == CombatPath::STATE_2 || eState == CombatPath::STATE_3 || eState == CombatPath::STATE_9) {
        // Coming from state 1 or 7, only when the path is now in state 1, 3, 7 or 9.
        CombatPath::STATE eLastState = apPath->eLastState;
        if ((eLastState != CombatPath::STATE_1 && eLastState != CombatPath::STATE_7)
            || eState == CombatPath::STATE_1 || eState == CombatPath::STATE_3
            || eState == CombatPath::STATE_7 || eState == CombatPath::STATE_9) {
            // Look the reference up by its handle.
            // Q14: the lookup goes through an inline helper and the owning holder is made in the branch where the
            // reference was found; one owning holder handed straight to the lookup saves rbx on entry and gives
            // this, the path and the result other registers.
            NiPointer<TESObjectREFR> spfound(LookupRefByHandle(hRef));
            if (!spfound) {
                // The reference is gone.
                // Q14: the result is assigned and returned at the end; returning it here saves rbx on entry and
                // swaps the registers of this and the result.
                eResult = CombatPathDestination::UPDATE_INVALID;
            } else {
                BSScopedHandleRef<TESObjectREFR> spref(spfound);
                // When the update timer has run out, move the destination to the reference.
                if (DAT_145ac7a08 - UpdateRefTimer.fStart >= UpdateRefTimer.fTarget) {
                    if (UpdateDestination(apPath, spref))
                        eResult = CombatPathDestination::UPDATE_CHANGED;
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_1411dda00

// @f4 0x1411ddc90
namespace f4m_1411ddc90 {
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Resolves a handle once; holds a reference and keeps the raw pointer for use.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }
    operator T*() const { return pPointer; }
    T& operator*() const { return *pPointer; }

    NiPointer<T> spPointer;  // member names are guesses
    T* pPointer;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO (guess)
extern float DAT_145ac7a08;            // current time (guess)

class BGSWorldLocation
{
public:
    BGSWorldLocation() : Point(DAT_145c08da0), pSpace(0) {}

    float GetDistanceSquared(const BGSWorldLocation& arOther) const;

    NiPoint3 Point;
    TESForm* pSpace;
};

class AITimer
{
public:
    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }

    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};

class CombatObject
{
public:
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;   // +0x10
};

class CombatAIFormulas
{
public:
    static float CalcPathRefLocationUpdateTime(Actor* apActor, TESObjectREFR* apRef);
};

extern SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance;

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;   // name is a guess
    uint64_t uiUnknown18;        // meaning unknown
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
protected:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);

public:
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
    AITimer UpdateRefTimer;                // +0x2C
};

// src: PC_PDB_2019 0x1411ddc90
bool CombatPathDestinationRef::UpdateRef(CombatPath* apPath, TESObjectREFR& arRef)
{
    bool bUpdated = false;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (spactor)
    {
        BGSWorldLocation targetWorldLoc;
        CalculateRefLocation(*spactor, arRef, targetWorldLoc);
        float fDistance = fCombatPathingRefLocationUpdateDistance.uValue.f;
        if (targetWorldLoc.GetDistanceSquared(Location) > fDistance * fDistance)
        {
            Location = targetWorldLoc;
            bUpdated = true;
        }
        UpdateRefTimer.Start(CombatAIFormulas::CalcPathRefLocationUpdateTime(spactor, &arRef));
    }
    return bUpdated;
}
}   // namespace f4m_1411ddc90

// @f4 0x1411ddfb0
namespace f4m_1411ddfb0 {
// src: PC_PDB_2019 0x1411ddfb0
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
    NiPoint3& operator=(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    float x, y, z;
};
class TESWorldSpace;
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject; // +0x20
};

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->kHandleRefObject.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
    unsigned int uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class CombatPath;
namespace CombatPathDestination { enum UPDATE_RESULT { kResult0 = 0 }; }

struct CombatPathDestinationRefEntry_1411ddfb0
{
    BSPointerHandle<TESObjectREFR> hRef;
    unsigned int uiData;
};

struct CombatPathData_1411ddfb0
{
    char pad000[0x198];
    unsigned int uiDestinationIndex; // +0x198
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80();
    virtual CombatPathData_1411ddfb0* GetData_1411ddfb0(); // slot 17 (+0x88)
    char pad08[0x0c];
    unsigned int eState; // +0x14
};

class CombatPathDestinationRef
{
public:
    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);
    void* pVTable_1411ddfb0;
    BGSWorldLocation kLocation;            // +0x08
    unsigned int uiData;                   // +0x20
    unsigned int pad24;
    BSPointerHandle<TESObjectREFR> hRef;   // +0x28
};

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestination::UPDATE_RESULT Update(CombatPath* apPath);
    char pad30[0x08];
    CombatPathDestinationRefEntry_1411ddfb0* pRefs; // +0x38
};

CombatPathDestination::UPDATE_RESULT CombatPathDestinationRefs::Update(CombatPath* apPath)
{
    if (apPath->eState - 1 <= 3)
    {
        if (hRef.uiHandle == 0)
        {
            CombatPathData_1411ddfb0* pData = apPath->GetData_1411ddfb0();
            if (pData->uiDestinationIndex != 0xffffffff)
            {
                NiPointer<TESObjectREFR> spref;
                hRef = pRefs[pData->uiDestinationIndex].hRef;
                uiData = pRefs[pData->uiDestinationIndex].uiData;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
                kLocation = spref ? spref->GetWorldLocation() : kLocation;
            }
        }
    }
    return CombatPathDestinationRef::Update(apPath);
}
}   // namespace f4m_1411ddfb0
