// src/f4staging/f4blk_140e50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <new>
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140e55020
namespace f4m_140e55020 {
class Actor;
class AIProcess;
class TESPackage;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class ActorPackageData;
class MemoryManager;
class TES;

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

// src: PC_PDB_2019 (NiPoint3A)
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const { return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)); }
    float XYLength() const
    {
        __m128 v = _mm_load_ps(&x);
        __m128 sum = _mm_mul_ss(v, v);
        v = _mm_shuffle_ps(v, v, 0x55);
        v = _mm_mul_ss(v, v);
        sum = _mm_add_ss(sum, v);
        return _mm_cvtss_f32(_mm_sqrt_ss(sum));
    }
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    TESObjectCELL* GetParentCell() const { return pParentCell; }

    char data30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char dataC0[0xc8 - 0xc0];
    float fMarkerRadius;
    NiPoint3A Location;
    void* pBaseObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR {
public:
    unsigned int QFlyState() const { return eFlyState; }

    char dataF0[0x130 - 0xf0];
    unsigned int uiFlagsLow : 14;
    unsigned int eFlyState : 3;
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T>
class BSTSmartPointer {
public:
    T* p;
    BSTSmartPointer() : p(0) {}
    BSTSmartPointer(T* ptr) : p(ptr)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = p;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return p; }
    operator bool() const { return p != 0; }
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution {
public:
    virtual ~BSPathingSolution();
    long refCount;
    int pad0C;
    char data10[0x58 - 0x10];
    NiPoint3 EndPoint;
};

// src: PC_PDB_2019 (BSPathingRequest)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    void SetGoalRadius(float afRadius)
    {
        eRadiusMode = 1;
        fGoalRadius = afRadius;
        iGoalFlags = 0;
    }


    long refCount;
    int pad0C;
    char data10[0x48 - 0x10];
    float fGoalRadius;
    char data4C[0x54 - 0x4c];
    int iGoalFlags;
    char data58[0x83 - 0x58];
    unsigned char ucLowBits : 2;
    unsigned char eRadiusMode : 2;
};

// src: PC_PDB_2019 (PathingRequestFlyLand)
extern unsigned int FUN_140795140();
class PathingRequestFlyLand : public BSPathingRequest {
public:
    PathingRequestFlyLand();
    PathingRequestFlyLand(const PathingRequestFlyLand&);
    void SetFlightLimits(float afMaxDistance, float afRadius)
    {
        fMaxDistance = afMaxDistance;
        fFlightRadius = afRadius;
    }
    void SetLanding(float afRadius, float afHeight, bool abPerch)
    {
        fLandRadius = afRadius;
        fLandHeight = afHeight;
        bPerch = abPerch;
    }

    char data88[0x140 - 0x88];
    ObjectRefHandle hActor;
    char data144[0x154 - 0x144];
    float fLandRadius;
    float fLandHeight;
    bool bPerch;
    ObjectRefHandle hLandTarget;
    char data164[0x170 - 0x164];
    int eLandType;
    float fMaxDistance;
    float fFlightRadius;
    unsigned short usFlightFlags;
};

// src: PC_PDB_2019 (FindTriangleForLocationFilter)
struct FindTriangleForLocationFilter {
    virtual bool Check() const;
    ~FindTriangleForLocationFilter() {}
};

// src: PC_PDB_2019 (FindTriangleForLocationFilterCheckDeltaZ)
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
    FindTriangleForLocationFilterCheckDeltaZ() : fMaxDeltaZUp(3.402823466e+38f), fMaxDeltaZDown(3.402823466e+38f) {}
    virtual bool Check() const;
    float fMaxDeltaZUp;
    float fMaxDeltaZDown;
};

// src: PC_PDB_2019 (FindTriangleForLocationTraversableFilter)
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilterCheckDeltaZ {
    FindTriangleForLocationTraversableFilter(unsigned char, float, float);
    virtual bool Check() const;
    void* pTraversal;
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation {
public:
    struct Space {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual bool IsLoaded();
    };
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);
    void SetLocation(const NiPoint3& arLocation);

    NiPoint3 Location;
    char data0C[0x20 - 0x0c];
    Space* pSpace;
    char data28[0x30 - 0x28];
};

// src: PC_PDB_2019 (Pathing)
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 (IAIWorldLocation)
class IAIWorldLocation {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float GetRadius() const;
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool HasRadius() const;
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual ObjectRefHandle GetRef() const;
};

// src: PC_PDB_2019 (PackageLocation)
struct AIWorldLocationContext {
    AIWorldLocationContext(Actor* apActor, ActorPackageData* apData, TESPackage* apPackage);
    Actor* pActor;
    void* pData;
    void* pTarget;
};

class PackageLocation {
public:
    virtual void v0();
    virtual IAIWorldLocation* CreateWorldLocation(const AIWorldLocationContext& arContext) const;
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage {
public:
    const NiPoint3 GetLocationCoord(Actor* apActor);

    bool TestFlag(unsigned int auiBit) const { return ((usFlags >> auiBit) & 1) != 0; }
    void ClearFlag(unsigned int auiBit) { usFlags &= ~(1 << auiBit); }

    char data00[0x2a];
    unsigned short usFlags;
    char data2C[0x38 - 0x2c];
    PackageLocation* pLocation;
    char data40[0x70 - 0x40];
    void* pTarget;
};

// src: PC_PDB_2019 (MovementControllerNPC interfaces)
struct IMovementFlyLand {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int QueryRequestState(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

struct MovementControllerNPC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual IMovementFlyLand* QueryInterface(const void* apType);
    long refCount;
};

extern TES* DAT_145aa4288;
extern Pathing* DAT_1458cd038;
extern char DAT_146594838[];
extern float DAT_143794db0;
extern const float DAT_142c48d68;
extern float DAT_143748460;
extern unsigned short DAT_143794dc8;
extern void* DAT_1459d6f18;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern TESPackage* FUN_140e2a710(AIProcess* self);
extern bool FUN_140dae8e0(const Actor* self, void* aspRet);
extern bool FUN_1400f7200(TES* self, const NiPoint3& aCoord);
extern void FUN_140e03e80(Actor* self, bool abFromScript);
extern const BSTSmartPointer<MovementControllerNPC>& FUN_140dadbf0(const Actor* self);
extern ActorPackageData* FUN_140e2a6b0(AIProcess* self);
extern void* FUN_1400030d0(unsigned __int64 aSize);
extern TESWorldSpace* FUN_14040f290(const TESObjectREFR* self);
extern void FUN_140daf050(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, const NiPoint3& aGoalLocation,
    TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
extern bool FUN_140dae310(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspPathingRequest);
extern void FUN_140e3bc40(AIProcess* self, Actor* apActor, int emovemode, bool abCheckAlwaysRun);
extern void FUN_1406ad9d0(const IAIWorldLocation* apLoc);
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern TESWorldSpace* FUN_14071a150(TESPackage* self, Actor* apActor);
extern TESObjectCELL* FUN_14071a3c0(TESPackage* self, Actor* apActor);
extern bool FUN_1400f9fe0(TES* self, const NiPoint3& acoord, float& afHeight);
extern bool FUN_1403f73d0(const TESObjectREFR* self);
extern bool FUN_140dad130(Actor* self);
extern bool FUN_140dad120(Actor* self);
extern void FUN_140e2a800(AIProcess* self, Actor* apActor, int ainumb);

inline AIWorldLocationContext::AIWorldLocationContext(Actor* apActor, ActorPackageData* apData, TESPackage* apPackage)
    : pActor(apActor), pData(reinterpret_cast<char*>(apData) + 8), pTarget(apPackage->pTarget)
{
}

// src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};

static inline void* MemoryManagerAllocate(unsigned __int64 aSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
}

// src: PC_PDB_2019 (AIProcess)
class AIProcess {
public:
    void ProcessLand_High(Actor* apActor);
};

// src: PC_PDB_2019 0x140e55020
void AIProcess::ProcessLand_High(Actor* apActor)
{
    TESPackage* pPackage = FUN_140e2a710(this);
    if (pPackage->TestFlag(13)) {
        BSTSmartPointer<BSPathingSolution> spSolution;
        FUN_140dae8e0(apActor, &spSolution);
        if (spSolution) {
            if (!FUN_1400f7200(DAT_145aa4288, spSolution->EndPoint))
                FUN_140e03e80(apActor, false);
        }
    } else if (apActor->QFlyState() == 2) {
        BSTSmartPointer<BSPathingRequest> spcurRequest;
        FUN_140dae8e0(apActor, &spcurRequest);
        IMovementFlyLand* pFlyLand = FUN_140dadbf0(apActor) ? FUN_140dadbf0(apActor)->QueryInterface(DAT_146594838) : 0;
        bool bLanding = spcurRequest && spcurRequest->GetType() == FUN_140795140() && pFlyLand
            && pFlyLand->QueryRequestState(spcurRequest) == 0;
        if (pPackage->TestFlag(15) && bLanding) {
            AIWorldLocationContext locContext(apActor, FUN_140e2a6b0(this), pPackage);
            IAIWorldLocation* pLoc = pPackage->pLocation->CreateWorldLocation(locContext);
            
            
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pLoc->GetRef());
            if (spref) {
                BSPathingLocation location = DAT_1458cd038->MakePathingLocation(spref.m_pObject);
                if (location.pSpace && location.pSpace->IsLoaded()) {
                    NiPoint3A pos = apActor->Location - spref->Location;
                    if (!(pos.XYLength() >= DAT_143794db0)) {
                        FindTriangleForLocationFilterCheckDeltaZ filter;
                        if (!location.ResolveToClosestNavmeshAndTriangle(filter))
                            location.SetLocation(spref->Location);
                        void* pMemory = FUN_1400030d0(sizeof(PathingRequestFlyLand));
                        BSTSmartPointer<PathingRequestFlyLand> spRequest(
                            pMemory ? new (pMemory) PathingRequestFlyLand(*static_cast<PathingRequestFlyLand*>(spcurRequest.p)) : 0);
                        spRequest->eRadiusMode = 0;
                        spRequest->SetFlightLimits(3.402823466e+38f, DAT_143748460);
                spRequest->usFlightFlags = DAT_143794dc8;
                        FUN_140daf050(apActor, spRequest, location.Location, apActor->GetParentCell(), FUN_14040f290(apActor), -1.0f, 0, false);
                        FUN_140dae310(apActor, spRequest);
                        FUN_140e3bc40(this, apActor, 0x41, true);
                        pPackage->ClearFlag(15);
                    }
                }
            }
            FUN_1406ad9d0(pLoc);
        }
        if (!bLanding || pPackage->TestFlag(11)) {
            void* pMemory = MemoryManagerAllocate(sizeof(PathingRequestFlyLand));
            BSTSmartPointer<PathingRequestFlyLand> spRequest(pMemory ? new (pMemory) PathingRequestFlyLand() : 0);
            spRequest->hActor = apActor->GetHandle();
            if (pPackage->TestFlag(11)) {
                BSPathingLocation location = DAT_1458cd038->MakePathingLocation(apActor);
                FindTriangleForLocationFilterCheckDeltaZ filter;
                if (!location.ResolveToClosestNavmeshAndTriangle(filter))
                    location.SetLocation(apActor->Location);
                FUN_140daf050(apActor, spRequest, location.Location, apActor->GetParentCell(), FUN_14040f290(apActor), -1.0f, 0, false);
                spRequest->eLandType = 0;
                spRequest->eRadiusMode = 0;
                spRequest->SetFlightLimits(3.402823466e+38f, DAT_143748460);
                spRequest->usFlightFlags = DAT_143794dc8;
                pPackage->ClearFlag(11);
            } else {
                bool bHasLocation = pPackage->pLocation != 0;
                TESWorldSpace* pWorld;
                TESObjectCELL* pCell;
                NiPoint3 locationCoord;
                if (bHasLocation) {
                    pWorld = FUN_14071a150(pPackage, apActor);
                    pCell = FUN_14071a3c0(pPackage, apActor);
                    locationCoord = pPackage->GetLocationCoord(apActor);
                } else {
                    pWorld = FUN_14040f290(apActor);
                    pCell = apActor->pParentCell;
                    BSPathingLocation searchStart = DAT_1458cd038->MakePathingLocation(apActor);
                    FindTriangleForLocationTraversableFilter filterAll(1, DAT_142c48d68, DAT_142c48d68);
                    FindTriangleForLocationTraversableFilter filterWalk(0, DAT_142c48d68, DAT_142c48d68);
                    if (!searchStart.ResolveToClosestNavmeshAndTriangle(filterAll)
                        && !searchStart.ResolveToClosestNavmeshAndTriangle(filterWalk)) {
                        NiPoint3 pos = apActor->Location;
                        FUN_1400f9fe0(DAT_145aa4288, pos, pos.z);
                        searchStart.SetLocation(pos);
                    }
                    locationCoord = searchStart.Location;
                }
                FUN_140daf050(apActor, spRequest, locationCoord, pCell, pWorld, -1.0f, 0, false);
                if (bHasLocation) {
                    AIWorldLocationContext locContext(apActor, FUN_140e2a6b0(this), pPackage);
                    IAIWorldLocation* pLoc = pPackage->pLocation->CreateWorldLocation(locContext);
                    
                    
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pLoc->GetRef());
                    if (spref) {
                        if (spref->pBaseObject != DAT_1459d6f18)
                            spRequest->SetGoalRadius(spref->fMarkerRadius);
                        spRequest->eLandType = FUN_1403f73d0(spref) ? 2 : 0;
                        spRequest->hLandTarget = spref->GetHandle();
                    } else {
                        if (pLoc->HasRadius())
                            spRequest->SetGoalRadius(pLoc->GetRadius());
                        spRequest->eLandType = 0;
                    }
                    FUN_1406ad9d0(pLoc);
                } else {
                    spRequest->eRadiusMode = 0;
                    spRequest->eLandType = 0;
                }
            }
            spRequest->SetLanding(200.0f, 400.0f, pPackage->TestFlag(12));
            FUN_140dae310(apActor, spRequest);
            FUN_140e3bc40(this, apActor, 0x41, true);
        }
    } else if (apActor->QFlyState() == 3) {
        if (!FUN_140dad130(apActor))
            FUN_140dad120(apActor);
    }
    if (apActor->QFlyState() == 0 || apActor->QFlyState() == 5)
        FUN_140e2a800(this, apActor, 1);
}
}   // namespace f4m_140e55020
