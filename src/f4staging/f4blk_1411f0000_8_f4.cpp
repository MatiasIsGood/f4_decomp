// src/f4staging/f4blk_1411f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "OBJ_REFR.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"

// @f4 0x1411f85f0
namespace f4m_1411f85f0 {
class Actor;
class NiPoint3;

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

template <class T>
class CombatFlagsT {
public:
    T iFlags;
};

class CombatPath {
public:
    unsigned char pad00[0x50];
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

};

class CombatPathUtilities {
public:
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 0x1411f85f0
CombatPath* CombatPathUtilities::CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags)
{
    return new CombatAnimatedPath(apActor, arPoint, aFlags);
}
}   // namespace f4m_1411f85f0

// @f4 0x1411f8670
namespace f4m_1411f8670 {
class Actor;
class CombatPath;
class TESForm;

// A location in a worldspace.  src: PC_PDB_2019 (layout)
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
};

// The flag sets' common base. It has a destructor of its own: that is what keeps a copy of a flag set in memory
// (the game stores the changed flags to a stack slot before passing them by value); its name is not known.
class CombatFlagsBase
{
public:
    ~CombatFlagsBase() {}
};

// A set of path flags.
template <class T>
class CombatFlagsT : public CombatFlagsBase
{
public:
    void Set(T aiFlags) { iFlags |= aiFlags; }

    T iFlags;
};

// The default destination radius.
extern float DAT_142d79a04;

class BSPathingRequest
{
public:
    // The scalar deleting destructor (vtable slot 0), called with 1 to free the object.
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long iRefCount;   // 0x08
};

// A reference to an object that counts its own references.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// A path request to orbit around the destination.
class CombatPathRequestOrbit
{
public:
    explicit CombatPathRequestOrbit(float afRadius);

    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x00
    float fRadius;                                 // 0x08
};

// Where a path should end: a point in a space and how close counts as arrived.
class CombatPathDestinationLocation
{
public:
    explicit CombatPathDestinationLocation(const BGSWorldLocation& arLocation)
        : kLocation(arLocation.kLocation), pSpace(arLocation.pSpace), fRadius(DAT_142d79a04)
    {
    }

    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
    float fRadius;           // 0x18
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters);

protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const REQUEST& arRequest, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8670
// Builds a path that orbits a world location at a radius.
CombatPath* CombatPathUtilities::CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation kDestination(arDestinationWorldLoc);
    CombatPathRequestOrbit kRequest(afOrbitRadius);
    CombatFlagsT<__int64> kParameters(aParameters);
    kParameters.Set(0x400);
    return CreateCombatPath(apActor, kRequest, kDestination, kParameters);
}
}   // namespace f4m_1411f8670

// @f4 0x1411f8710
namespace f4m_1411f8710 {
class Actor;
class BGSInventoryList;
class CombatPath;
struct LOADED_REF_DATA;
class TESForm;
class TESObjectCELL;

// A world position and the cell or worldspace it belongs to (0x18 bytes).
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // 00
    TESForm* pSpace;  // 10
};

// Path destination holding a world location and goal radius (0x20 bytes).
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Destination;  // 00
    float fRadius;                 // 18
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

class CombatPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~CombatPathingRequest();
};

// Private stand-in of the flag-only TESObjectREFR.h, which does not declare GetWorldLocation.
class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;

    uint8_t unk00[0xb8];
    TESObjectCELL* pParentCell;         // b8
    OBJ_REFR data;                      // c0
    LOADED_REF_DATA* pLoadedData;       // f0
    BGSInventoryList* pInventoryList;   // f8
    uint8_t unk100[0x8];                // 100
    unsigned short usRefScale;          // 108
    unsigned char eModelState;          // 10a
    bool bPredestroyed;                 // 10b
    uint8_t unk10c[4];
};

// CombatPath::DEFAULT_RADIUS (-1.0f), unnamed in the shared symbol map.
extern const float DAT_142d79a04;

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);

    ~CombatPathRequestLanding()
    {
        CombatPathingRequest* p = pRequest;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }

    CombatPathingRequest* pRequest;                                               // 00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;   // 08
    float fHeading;                                                               // 0c
    LANDING_TYPE eLandingType;                                                    // 10
    float fSearchRadius;                                                          // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                         CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8710
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                                   CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    float fRadius = DAT_142d79a04;
    // Q14: copy through __restrict pointers in this function so the back end hoists loads ahead of stores and reuses xmm0 for z.
    const BGSWorldLocation* __restrict pWorldLocation = &apLandingRef->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Destination;
    location.fRadius = fRadius;
    pLocation->Point.x = pWorldLocation->Point.x;
    pLocation->Point.y = pWorldLocation->Point.y;
    pLocation->Point.z = pWorldLocation->Point.z;
    pLocation->pSpace = pWorldLocation->pSpace;
    CombatPathRequestLanding landRequest(apLandingRef, apLandingRef->data.Angle.z, aeLandingType, 0.0f);

    return CreateCombatPath<CombatPathRequestLanding, CombatPathDestinationLocation>(apActor, landRequest, location, aParameters | 0x400);
}
}   // namespace f4m_1411f8710

// @f4 0x1411f8920
namespace f4m_1411f8920 {
class Actor;
class CombatPath;
class CombatPathDestinationNone;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    ~BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatPathRequestData
{
public:
    virtual void DeleteThis(unsigned int);
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) DeleteThis(1); }
    volatile long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class CombatPathRequestFlyingAttack
{
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget);

    NiPointer<CombatPathRequestData> spData;
    uint64_t data08[2];
};

template <class T>
class CombatFlagsT
{
public:
    struct Value { T v; Value(T a) : v(a) {} };
    CombatFlagsT(T f) : Flags(f) {}
    Value Flags;
};
class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters);
protected:
    template <class Req, class Dest>
    static CombatPath* CreateCombatPath(Actor* apActor, const Req& arRequest, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8920
CombatPath* CombatPathUtilities::CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestFlyingAttack flyingAttackRequest(apTarget->GetHandle());
    return CreateCombatPath<CombatPathRequestFlyingAttack, CombatPathDestinationNone>(apActor, flyingAttackRequest, CombatFlagsT<__int64>(aParameters.Flags.v | 0x400));
}
}   // namespace f4m_1411f8920

// @f4 0x1411f8e20
namespace f4m_1411f8e20 {
extern const char DAT_142d09110[]; // "CombatCoveredPath"
extern unsigned int DAT_145a59524; // CombatCoveredPath::GetClassType class type
extern unsigned int DAT_145a59528; // CombatCoveredPath::GetClassType static guard

// src: PDB 1.10.155
struct AITimer
{
    int iTimer;
    float fTimer;
};

// src: PDB 1.10.155
struct BSUntypedPointerHandle
{
    unsigned int uiHandle;
};

// src: PDB 1.10.155
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class CombatObjectBase : public NiRefObject
{
public:
    static unsigned int GenerateClassType(const char* apClassName); // 0x14108a550
};

// src: PDB 1.10.155
class CombatObject : public CombatObjectBase
{
};

// src: PDB 1.10.155
class CombatPathController : public CombatObject
{
};

// src: PDB 1.10.155
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kStateNone = 0
    };
    enum SPEED
    {
        kSpeedNone = 0
    };

    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int auiPoint);
    virtual bool GetPathDestination_2(void* apLocation);
    virtual bool GetPathDistance(float* apfDistance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float afDistance, void* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed_2(SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiPoint);
    virtual void* GetRequest();
    virtual void* GetPathingRequest();
    virtual unsigned int GetPathType() const;

    BSUntypedPointerHandle hActor;         // 0x10
    STATE eState;                          // 0x14
    STATE eLastState;                      // 0x18
    SPEED eSpeed;                          // 0x1c
    AITimer RetryTimer;                    // 0x20
    AITimer WaitTimer;                     // 0x28
    NiPointer<CombatPathController> spPathController; // 0x30
    int iFlags;                            // 0x38
};

// src: PDB 1.10.155
class CombatCoveredPath : public CombatPath
{
public:
    static unsigned int GetClassType()
    {
        unsigned int uiClassType;

        if ((DAT_145a59528 & 1) == 0)
        {
            DAT_145a59528 |= 1;
            uiClassType = CombatObjectBase::GenerateClassType(DAT_142d09110);
            DAT_145a59524 = uiClassType;
        }
        else
        {
            uiClassType = DAT_145a59524;
        }
        return uiClassType;
    }

    STATE eInternalState;                  // 0x40
    NiPointer<CombatPath> spCoveredPath;   // 0x48
};

// src: PDB 1.10.155
class CombatPathUtilities
{
public:
    static CombatPath* GetChildPath(const CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411f8e20
CombatPath* CombatPathUtilities::GetChildPath(const CombatPath* apPath)
{
    const NiPointer<CombatPath>& rChildPath = static_cast<const CombatCoveredPath*>(apPath)->spCoveredPath;

    return apPath->GetPathType() == CombatCoveredPath::GetClassType() ?
        rChildPath : NiPointer<CombatPath>();
}
}   // namespace f4m_1411f8e20
