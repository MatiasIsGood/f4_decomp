// src/f4staging/f4blk_140790000_b_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14079b500
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14079b500 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    unsigned char pad_0030[0x90];
    NiPoint3 Angle;   // 0xc0 (data.Angle)
    unsigned char pad_00cc[0x44];
};
class MagicTarget {
public:
    virtual ~MagicTarget();
    unsigned char pad_0008[0x10];
};
class IMovementState {
public:
    virtual ~IMovementState();
    void GetDirectionAngles(NiPoint3& arAngles, bool abHeadingOnly) const;
};
class ActorState : public IMovementState {
public:
    unsigned char pad_0008[0x1d0];
};
enum PROCESS_TYPE {
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};
class AIProcess;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    AIProcess* pCurrentProcess;   // 0x300
};

extern PROCESS_TYPE FUN_140db8920(const Actor* apActor);   // Actor::GetProcessLevel

class BSPathingCell;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPointer; }
    T& operator*() const { return *pPointer; }
    T* pPointer;
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell>& aspCell);
    BSPathingLocation(const BSPathingLocation& arLoc);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    const BSTSmartPointer<BSPathingCell>& GetCell() const;

    NiPoint3 Location;   // 0x0
    const void* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};
class BSPathingStart {
public:
    BSPathingLocation Location;   // 0x0
    float Tangent;   // 0x30
};
class BSPathingGoal {
public:
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};
class PathingRequestFly {
public:
    virtual ~PathingRequestFly();
    unsigned int uiRefCount;
    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    unsigned char pad_0098[0x28];
    float fRadius;   // 0xc0 (ActorAttributes.fRadius)
    unsigned char pad_00c4[0x7c];
    BSPointerHandle<TESObjectREFR> hActor;   // 0x140
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserveSize)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, auiReserveSize, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Reserve(uint32_t auiSize)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        SetAllocSize(functor, this->capacity, auiSize, sizeof(T));
    }
    template <class A0> uint32_t Add(A0 aP0);
    template <class A0, class A1> uint32_t Add(A0 aP0, A1 aP1);
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};
template <int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t bLocal : 1;
    union {
        void* data;
        char local[N];
    };
};

class BSPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    void* spActionAtNode;   // 0x30
    NiPoint3 Tangent;   // 0x38
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;   // 0x0
    void* spActionAtNode;   // 0x30
};
class BSPathingSolution {
public:
    void AddNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent)
    {
        CurrentPathingNodes.Add<BSPathingLocation, NiPoint3>(arLocation, arTangent);
    }

    unsigned int uiRefCount;
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x8
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;   // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
};

// PathBuilderFlight::GetFlightPositions
extern unsigned int FUN_1407a0160(const BSTSmartPointer<PathingRequestFly>& aspRequest, BSScrapArray<NiPoint3>& arPositionsA, float afRadius, const NiPoint3& aMovementAngle, bool abApplyInitialDir, bool abRetryOnFailureC);

namespace PathBuilderFlight {
bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
void PadSolution(const BSTSmartPointer<PathingRequestFly>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution, float afRadius);
void CalculateTangents(const BSTSmartPointer<BSPathingSolution>& aspSolution);

// src: PC_PDB_2019 0x14079b500
bool BuildFlightPath(const BSTSmartPointer<PathingRequestFly>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hActor, spref);
    if (spref) {
        PROCESS_TYPE eProcessLevel = PROCESS_TYPE_LOW;
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.pObject) : 0;
        if (pActor && pActor->pCurrentProcess)
            eProcessLevel = FUN_140db8920(pActor);

        const float fRadius = aspRequest->fRadius;
        PathingRequestFly* pRequest = aspRequest.pPointer;
        pRequest->Goal.fNormalizedSpeedAtGoal = 1.0f;
        const NiPoint3& rGoalPos = pRequest->Goal.Location.Location;
        const float fGoalZ = rGoalPos.z;
        NiPoint3 destPos = rGoalPos;
        const bool bValid = ValidateFlightPathLocation(*pRequest, destPos, fRadius);
        aspRequest->Goal.SetLocation(BSPathingLocation(destPos, aspRequest->Start.Location.GetCell()));

        if (eProcessLevel == PROCESS_TYPE_HIGH || eProcessLevel == PROCESS_TYPE_MIDDLE_HIGH) {
            NiPoint3 movementAngle;
            pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.pObject) : 0;
            if (pActor)
                pActor->GetDirectionAngles(movementAngle, false);
            else
                movementAngle = spref->Angle;

            BSScrapArray<NiPoint3> positionsA(32);
            FUN_1407a0160(aspRequest, positionsA, fRadius, movementAngle, true, true);

            aspSolution->CurrentPathingNodes.Reserve(positionsA.size + 3);
            aspSolution->AddNode(aspRequest->Start.Location, DAT_145c08da0);
            for (unsigned int i = 0; i < positionsA.size; ++i)
                aspSolution->AddNode(BSPathingLocation(positionsA[i], aspRequest->Start.Location.GetCell()), DAT_145c08da0);

            if (fabsf(aspRequest->Goal.Location.Location.z - fGoalZ) <= aspRequest->Goal.fGoalRadius) {
                const NiPoint3& rNewGoalPos = aspRequest->Goal.Location.Location;
                NiPoint3 dest = rNewGoalPos;
                float fDelta = aspSolution->CurrentPathingNodes[aspSolution->CurrentPathingNodes.size - 1].Location.Location.z - dest.z;
                if (fDelta > 0.0f) {
                    const float fMax = aspRequest->Goal.fGoalRadius - (dest.z - fGoalZ);
                    if (fDelta >= fMax)
                        fDelta = fMax;
                } else if (fDelta < 0.0f) {
                    if (!bValid) {
                        NiPoint3 minPos(destPos.x, destPos.y, -FLT_MAX);
                        ValidateFlightPathLocation(*aspRequest, minPos, fRadius);
                        float fMin = minPos.z - destPos.z;
                        if (fMin <= -aspRequest->Goal.fGoalRadius)
                            fMin = -aspRequest->Goal.fGoalRadius;
                        if (fDelta <= fMin)
                            fDelta = fMin;
                    } else {
                        fDelta = 0.0f;
                    }
                }
                dest.z += fDelta;

                BSPathingLocation destLocation(dest, aspRequest->Goal.Location.GetCell());
                aspRequest->Goal.SetLocation(destLocation);
                aspSolution->AddNode(destLocation, DAT_145c08da0);
            } else {
                aspSolution->AddNode(aspRequest->Goal.Location, DAT_145c08da0);
            }

            PadSolution(aspRequest, aspSolution, fRadius);
            CalculateTangents(aspSolution);
        }

        aspSolution->VirtualPathingNodes.Reserve(2);
        aspSolution->VirtualPathingNodes.Add(aspRequest->Start.Location);
        aspSolution->VirtualPathingNodes.Add(aspRequest->Goal.Location);

        bResult = fabsf(aspRequest->Goal.Location.Location.z - fGoalZ) <= aspRequest->Goal.fGoalRadius;
    }
    return bResult;
}
}
}   // namespace f4m_14079b500
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
