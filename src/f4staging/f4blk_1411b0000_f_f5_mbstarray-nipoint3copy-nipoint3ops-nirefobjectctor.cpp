// src/f4staging/f4blk_1411b0000_f_f5_mbstarray-nipoint3copy-nipoint3ops-nirefobjectctor.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <type_traits>
#include <DirectXMath.h>

// @f4 0x1411bfb20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
namespace f4m_1411bfb20 {
// src: PC_PDB_2019 0x1411bfb20
// CombatBehaviorChangeCoverPosition::Enter
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Moving from the cover the actor holds to a connected one: the cover has to be worth leaving and
// the actor has to be able to walk, then a cover search is built for the band the target is still
// worth covering against and the connected cover locations of the held cover are collected and
// shuffled.  The first of them that is on another cover edge, or far enough along this one, and
// that the search accepts becomes the new cover: cover on the same edge is reached by a straight
// path, cover on another edge by a path whose search area is the half space beside the actor, with
// a controller that carries the direction the actor leans while it runs.  A behaviour that does not
// get a path started fails and the thread ascends.

#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator> class BSTArray;
template <int iSize> class BSTSmallArrayHeapAllocator;
template <class T, int iCount> class BSTSmallArray;

// The engine's allocator: the combat objects below are built in its blocks.
void* AllocateDefaultAlignedBytes(size_t auiSize);

// Q14: helpers, the lanes of a four-lane value.
inline float VectorX(__m128 aValue) { return _mm_cvtss_f32(aValue); }
inline float VectorY(__m128 aValue) { return _mm_cvtss_f32(_mm_shuffle_ps(aValue, aValue, 0x55)); }
inline float VectorZ(__m128 aValue) { return _mm_cvtss_f32(_mm_shuffle_ps(aValue, aValue, 0xaa)); }

extern const __m128 DAT_142c4a520;

// Q14: gamebryo's normalisation on the DirectXMath lanes: zero when the length is zero or infinite.
inline __m128 Vector3Normalize(__m128 aValue)
{
    __m128 vLengthSq = _mm_mul_ps(aValue, aValue);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    const __m128 vLength = _mm_sqrt_ps(vLengthSq);
    __m128 vResult = _mm_div_ps(aValue, vLength);
    vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vLength, _mm_setzero_ps()));
    return _mm_and_ps(vResult, _mm_cmpneq_ps(vLength, DAT_142c4a520));
}

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h): the 16 byte aligned point the
// vector arithmetic runs on.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator+(const NiPoint3A& pt) const { NiPoint3A kResult; kResult = *this; kResult += pt; return kResult; }
    NiPoint3A& operator+=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = _mm_add_ps(*this, pt); return *this; }
};

template <unsigned int uiBits, unsigned int uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// One slot of the handle manager's table: the age and in-use bits of the handle, and the object.
struct HandleEntry
{
    unsigned int uiBits;             // +0x00
    BSHandleRefObject* pObject;      // +0x08
};

extern HandleEntry DAT_1438cd030[];  // HandleManager's handle table

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (inline in the engine header; the game keeps an out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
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

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;

// The reference's angle and world position.
struct OBJ_REFR
{
    NiPoint3A Angle;                // +0x00
    NiPoint3A Location;             // +0x10
    TESBoundObject* pBoundObject;   // +0x20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x90, 8>::type ReferenceData;   // +0x030
    OBJ_REFR data;                                       // +0x0c0
    std::aligned_storage<0x28, 8>::type MoveData;        // +0x0e8
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nStateFlags;
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) { }

    T* pPointer;                                         // +0x00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +0x08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;   // +0x00
    T* pPointer;              // +0x08
};

// Actor::GetWalkSpeed, Actor::GetRadius and Actor::IsMirrored (not declared by the shared Actor).
float FUN_140d97b30(const Actor* apActor);
float FUN_140d864d0(const Actor* apActor);
bool FUN_140db8de0(const Actor* apActor);
// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) { }

    // The band cannot reach past a range the actor has no reason to cover at.
    void LimitTo(float afMaxRange)
    {
        if (fMaxRange >= afMaxRange)
            fMaxRange = afMaxRange;
        if (fMinRange >= fMaxRange)
            fMinRange = fMaxRange;
    }

    float fMinRange;
    float fMaxRange;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    void operator delete(void*, size_t) { }

    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation
{
public:
    ~BSPathingLocation();                                        // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);   // 0x1424891f0

    NiPoint3 Location;                                           // +0x00
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;                               // +0x10
    const void* pNavMeshes;                                      // +0x18
    BSPathingCell* spCell;                                       // +0x20
    unsigned short usTriangle;                                   // +0x28
    unsigned char uiFlags;                                       // +0x2a
    unsigned char uiClientData;                                  // +0x2b
    unsigned int unk02c;
};

// src: PC_PDB_2019 BSPathingStart  (bspathfinding/bspathingrequest.h)
class BSPathingStart
{
public:
    // Q14: helper, the new start location keeps the client data of the old one.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        const unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    BSPathingLocation Location;                                  // +0x00
    std::aligned_storage<0x8, 8>::type StartData;                // +0x30
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSPathingRequest  (bspathfinding/bspathingrequest.h)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                                        // +0x010
    std::aligned_storage<0x50, 8>::type Goal;                    // +0x048
    std::aligned_storage<0x18, 8>::type Restrictions;            // +0x098
    std::aligned_storage<0x10, 8>::type SearchParameters;        // +0x0b0
    std::aligned_storage<0x20, 8>::type ActorAttributes;         // +0x0c0
    std::aligned_storage<0x20, 8>::type ActorAvoidanceParameters;// +0x0e0
    void* spDefaultParameters;                                   // +0x100
    std::aligned_storage<0x18, 8>::type MeanderSettings;         // +0x108
    std::aligned_storage<0x18, 8>::type OptionalStartArray;      // +0x120
    bool bShouldMotionCorrectStartIdle;                          // +0x138
    bool bRequiresPathStartIdle;                                 // +0x139
    bool bDisablePathEndIdle;                                    // +0x13a
};

class CombatPathingSearchArea;
class CombatMathUtilitiesGenericShape;

// src: PC_PDB_2019 CombatMathUtilities  (game/ai/combat/combatmathutilities.h)
class CombatMathUtilities
{
public:
    // The shape kinds a search area can be given, each one copied into the generic block below.
    class Shape
    {
    public:
        Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) { }

        unsigned short usID;                  // +0x00
        unsigned char ucType;                 // +0x02
        CombatFlagsT<char> Flags;             // +0x03
    };

    // CombatMathUtilities::Plane, under a different name here: a shared header already has a
    // Plane of its own (hkcdPlanarGeometryPrimitives::Plane).
    class PlaneShape
    {
    public:
        PlaneShape(const NiPoint3A& arNormal, const NiPoint3A& arPoint)
        {
            Normal.x = arNormal.x;
            Normal.y = arNormal.y;
            Normal.z = arNormal.z;
            Normal.Unitize();
            fPosition = Normal.y * arPoint.y;
            fPosition += Normal.x * arPoint.x;
            fPosition += VectorZ(arPoint) * Normal.z;
        }

        NiPoint3 Normal;                      // +0x00
        float fPosition;                      // +0x0c
    };

    class HalfSpace : public Shape
    {
    public:
        HalfSpace(const NiPoint3A& arNormal, const NiPoint3A& arPoint);

        PlaneShape m_Plane;                   // +0x04
        NiPoint3 Point;                       // +0x14
    };

    // A shape of any kind, kept by value in a block big enough for the largest one.
    class GenericShape
    {
    public:
        template <class T>
        GenericShape(const T& arShape)
        {
            memcpy_s(pBuffer, uiMaxShapeSize, &arShape, sizeof(T));
        }

        static const unsigned int uiMaxShapeSize = 160;

        union
        {
            unsigned char pBuffer[uiMaxShapeSize];
            void* pAlign;
        };
    };
};

// The shape kind of a half space (CombatMathUtilities::HalfSpace::ucShapeType).
extern const unsigned char DAT_145a5cfd0;

inline CombatMathUtilities::HalfSpace::HalfSpace(const NiPoint3A& arNormal, const NiPoint3A& arPoint)
    : Shape(DAT_145a5cfd0), m_Plane(arNormal, arPoint)
{
    Point.x = arPoint.x;
    Point.y = arPoint.y;
    Point.z = VectorZ(arPoint);
}

// src: PC_PDB_2019 CombatPathingRequest  (game/ai/combat/combatpathingrequest.h)
class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest();                                      // 0x1411ed6e0
    virtual ~CombatPathingRequest();                             // 0x1411ed740

    void AddSearchArea(const CombatMathUtilities::GenericShape& arShape, unsigned short ausID,
                       bool abExclude);                          // 0x1411edee0

    ActorHandle hActor;                                          // +0x140
    CombatFlagsT<int> Flags;                                     // +0x144
    float fTargetHeight;                                         // +0x148
    float fSearchRadius;                                         // +0x14c
    float fSearchDistance;                                       // +0x150
    NiPointer<CombatPathingSearchArea> spSearchArea;             // +0x158
    void* spUpdatingPath;                                        // +0x160
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();
    virtual void vf8();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& arDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void vf13();
    virtual void vf14();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void vf16();
    virtual CombatPathingRequest* GetPathingRequest();
};

// src: PC_PDB_2019 CombatPathController  (game/ai/combat/combatpath.h)
class CombatPathController : public CombatObject
{
public:
    CombatPathController() : spNextController(0) { }

    NiPointer<CombatPathController> spNextController;            // +0x10
};

// src: PC_PDB_2019 CombatChangePositionPathController
//      (game/ai/combat/combatbehaviorusecover.cpp)
class CombatChangePositionPathController : public CombatPathController
{
public:
    CombatChangePositionPathController(unsigned int auiDirection) : uiDirection(auiDirection) { }

    unsigned int uiDirection;                                    // +0x18
};

// CombatPath::AddPathController and CombatPath::SetSearchDistance under the placeholder names the
// pack resolves by address, and the out of line NiPointer<CombatPath>::operator=.
void FUN_1411da5e0(CombatPath* apPath, CombatPathController* apController);
void FUN_1411dad60(CombatPath* apPath, float afDistance);
void* FUN_140863fb0(NiPointer<CombatPath>* apspPath, CombatPath* apPath);

// src: PC_PDB_2019 Pathing  (bspathfinding/bspathing.h)
class Pathing;
extern Pathing* DAT_1458cd038;

class Pathing
{
public:
    static Pathing* GetSingleton() { return DAT_1458cd038; }

    BSPathingLocation MakePathingLocation(const Actor* apActor);  // 0x140768570
};

// src: PC_PDB_2019 CombatCoverData  (game/ai/combat/combatcoverutilities.h)
class CombatCoverData
{
public:
    int eCoverType;                                              // +0x00
    unsigned char ucMinCoverHeight;                              // +0x04
    unsigned char ucMaxCoverHeight;                              // +0x05
    CombatFlagsT<short> Flags;                                   // +0x06
};

// src: PC_PDB_2019 BSNavmeshEdgeHandle  (bspathfinding/bsnavmesh.h)
class BSNavmeshEdgeHandle
{
public:
    uint64_t unk000;
    uint64_t unk008;
    unsigned int unk010;
    unsigned int unk014;
};

// src: PC_PDB_2019 CombatCoverEdge  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;                                   // +0x00
    NiPoint3 VertexArray[2];                                     // +0x18
    NiPoint3 Normal;                                             // +0x30
    NiPoint3 EdgeVector;                                         // +0x3c
    float fLength;                                               // +0x48
    unsigned int uiCoverKey;                                     // +0x4c
    unsigned short usCoverEdgeIndexArray[2];                     // +0x50
    unsigned int unk054;
};

// src: PC_PDB_2019 CombatCoverEdgeSegment  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];                                       // +0x08
    float fLOSOffsetArray[2];                                     // +0x10
};

// src: PC_PDB_2019 CombatCoverEdgeLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdgeLocation
{
public:
    unsigned short usCoverEdgeIndex;                             // +0x00
    unsigned short usCoverEdgeSegmentIndex;                      // +0x02
    float fCoverOffset;                                          // +0x04
};

// src: PC_PDB_2019 CombatConnectedCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatConnectedCoverLocation : public CombatCoverEdgeLocation
{
public:
    float fDistance;                                             // +0x08
    unsigned char ucDirection;                                    // +0x0c
    unsigned char unk00d[3];
};

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    bool CheckValid() const;                                     // 0x14100bda0
    bool ReserveCoverLocation();                                 // 0x14100bdf0
    void UnreserveCoverLocation();                               // 0x14100be50

    // The point the actor stands at: the attack location while it is leaning out of the cover, the
    // cover itself otherwise.
    const NiPoint3& QLocation() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }

    CombatCoverEdge CoverEdge;                                   // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment;                     // +0x068
    NiPoint3 CoverLocation;                                      // +0x080
    NiPoint3 AttackLocation;                                     // +0x08c
    NiPoint3 ThreatLocation;                                     // +0x098
    ActorHandle hActor;                                          // +0x0a4
    int eActorStance;                                            // +0x0a8
    CombatFlagsT<int> Flags;                                     // +0x0ac
    float fCoverOffset;                                          // +0x0b0
    float fAttackOffset;                                         // +0x0b4
    unsigned char ucMinHeight;                                   // +0x0b8
    unsigned char ucMaxHeight;                                   // +0x0b9
    unsigned short unk0ba;
    unsigned int unk0bc;
};

// The out of line NiPointer<CombatCoverLocation>::operator= the pack resolves by address.
void* FUN_1408b3c30(NiPointer<CombatCoverLocation>* apspLocation, CombatCoverLocation* apLocation);

// The heap backed array reaches its items through the block the allocator holds.
template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();                                           // 0x141b11be0

    BSTSmallArrayHeapAllocatorCore()
    {
        BSTSmallArrayHeapAllocatorCore* ap[1] = { this };
        ap[0]->uiCapacity = 0;
        bLocal = 1;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
};

template <>
class BSTSmallArrayHeapAllocator<256> : public BSTSmallArrayHeapAllocatorCore
{
public:

    void* QBuffer() const
    {
        return bLocal ? const_cast<char*>(aLocal) : pHeap;
    }

    union
    {
        void* pHeap;
        char aLocal[256];
    };
};

// The engine's dynamic array on the small block: the allocator, then the element count.
template <class T>
class BSTArray<T, BSTSmallArrayHeapAllocator<256> > : public BSTSmallArrayHeapAllocator<256>, public BSTArrayBase
{
public:
    BSTArray() { }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestroyItems();
            this->Deallocate();
            this->size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) const
    {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    void DestroyItems()
    {
        T* pItem = static_cast<T*>(this->QBuffer());
        for (size_t uiLeft = this->size; uiLeft != 0; --uiLeft)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

// Sixteen items of sixteen bytes kept in the array itself.
template <class T>
class BSTSmallArray<T, 16> : public BSTArray<T, BSTSmallArrayHeapAllocator<256> >
{
};

// Shuffle<T,Allocator>, the free function that mixes the collected locations.
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray);                   // 0x1411c8c10

class CombatAimController;
class CombatController;

// src: PC_PDB_2019 CombatCoverSearchData  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchData
{
public:
    CombatCoverSearchData(CombatController* apController, CombatFlagsT<int> aFlags,
                          const CombatRange& arOptimalRange,
                          const CombatRange& arMaximumRange);    // 0x1410090e0
    ~CombatCoverSearchData();                                    // 0x141009a60

    ActorHandle hActor;                                          // +0x00
    CombatFlagsT<int> Flags;                                     // +0x04
    CombatRange OptimalRange;                                    // +0x08
    CombatRange MaximumRange;                                    // +0x10
    float fActorRadius;                                          // +0x18
    float fActorHighAttackOffset;                                // +0x1c
    float fActorLowAttackOffset;                                 // +0x20
    float fActorSpeed;                                           // +0x24
    unsigned char ucActorMinCoverHeight;                         // +0x28
    unsigned char ucActorVeryLowCoverHeight;                     // +0x29
    unsigned char ucActorLowCoverHeight;                         // +0x2a
    unsigned char ucActorLowNarrowCoverHeight;                   // +0x2b
    unsigned char ucActorMidCoverHeight;                         // +0x2c
    unsigned char ucActorHighCoverHeight;                        // +0x2d
    unsigned char ucActorStandCoverHeight;                       // +0x2e
    unsigned char ucActorCrouchCoverHeight;                      // +0x2f
    NiPoint3 ActorLocation;                                      // +0x30
    NiPoint3 ThreatLocation;                                     // +0x3c
    NiPoint3 ThreatAimLocation;                                  // +0x48
    std::aligned_storage<0x18, 8>::type SecondaryThreatArray;    // +0x58
    NiPointer<CombatAimController> spAimController;              // +0x70
};

class CombatCoverSearchResult;

// src: PC_PDB_2019 CombatCoverSearch  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearch : public CombatObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);      // 0x14100aa20

    void FinishedSearch();                                       // 0x14100add0
    void FinishedPath();                                         // 0x14100ade0
    void SetRequest(const CombatPathingRequest* apRequest);      // 0x14100b1d0

    CombatCoverSearchData SearchData;                            // +0x010
    BSTArray<CombatCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;               // +0x088
    BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator> CoverEdgeSegmentArray; // +0x0a0
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> CoverEdgeLocationArray;  // +0x0b8
    std::aligned_storage<0x30, 8>::type CoverKeySet;             // +0x0d0
    std::aligned_storage<0x30, 8>::type CoverLocationKeySet;     // +0x100
    CombatCoverSearchResult* pCoverSearchResult;                 // +0x130
    const CombatPathingRequest* pRequest;                        // +0x138
    NiPointer<CombatPathingSearchArea> spSearchArea;             // +0x140
    int eResult;                                                 // +0x148
    NiPoint3 CoverLocation;                                      // +0x14c
    NiPoint3 CurrentLocation;                                    // +0x158
    float fCurrentDistance;                                      // +0x164
    float fCurrentCoverOffset;                                   // +0x168
    unsigned int ResultLock;                                     // +0x16c
    unsigned int unk170;
    unsigned int unk174;
};

// src: PC_PDB_2019 CombatCoverUtilities  (game/ai/combat/combatcoverutilities.h)
class CombatCoverUtilities
{
public:
    static CombatCoverLocation* CheckCoverLocation(const CombatCoverEdge& arEdge,
                                                   const CombatCoverEdgeSegment& arSegment,
                                                   float afCoverOffset,
                                                   CombatCoverSearch* apSearch);   // 0x14100c530
    static bool FindConnectedCoverLocations(
        const CombatCoverLocation* apCoverLocation, CombatCoverSearch* apSearch, float afRadius,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arArray);                 // 0x14100ce70
    static unsigned int GetCoverOffsetDirection(float afCoverOffset);              // 0x14100dab0
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;   // +0x000
    float fMaxRange;                                      // +0x1b0
    float fOptimalMinRange;                               // +0x1b4
    float fOptimalMaxRange;                               // +0x1b8
    float fActorExtents;                                  // +0x1bc
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    const NiPoint3& GetTargetLocation() const;            // 0x14108d7a0

    std::aligned_storage<0x18, 8>::type UnreachableTargetArray;   // +0x00
    CombatController* pCombatController;                          // +0x18
    bool bTargetDetected;                                         // +0x20
    bool bTargetLost;                                             // +0x21
    bool bTargetKnown;                                            // +0x22
    bool bTargetSuspected;                                        // +0x23
    bool bTargetInvestigated;                                     // +0x24
    bool bTargetConfirmed;                                        // +0x25
    bool bTargetLOS;                                              // +0x26
    bool bTarget360LOS;                                           // +0x27
    bool bTargetObstructed;                                       // +0x28
    int eTargetLOSLocation;                                       // +0x2c
    NiPoint3 TargetLastSeenLocation;                              // +0x30
    NiPoint3 TargetLastVisibleLocation;                           // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp;                         // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp;                     // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;                   // +0x50
    float fTargetVisibility;                                      // +0x54
    AITimeStamp fLastAttackTimeStamp;                             // +0x58
    AITimeStamp fLastAttackedTimeStamp;                           // +0x5c
    AITimeStamp fLastDamagedTimeStamp;                            // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp;                      // +0x64
    AITimeStamp fPathStartedTimeStamp;                            // +0x68
    bool bInitializing;                                           // +0x6c
    bool bFleeing;                                                // +0x6d
    unsigned char cStartingConfidence;                            // +0x6e
    unsigned char cCurrentConfidence;                             // +0x6f
    float fThreatRatio;                                           // +0x70
    float fConfidenceModifier;                                    // +0x74
    float fContinuousDamageTaken;                                 // +0x78
    float fThreatScore;                                           // +0x7c
    std::aligned_storage<0x18, 8>::type AnticipatedThreatArray;   // +0x80
    std::aligned_storage<0x18, 8>::type UnreachableLocations;     // +0x98
    AITimer ThreatRatioUpdateTimer;                               // +0xb0
    AITimer ThreatUpdateTimer;                                    // +0xb8
};

class CombatBehaviorController;
class CombatGroup;
class CombatBlackboard;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    bool SetupPathingRequest(CombatPathingRequest* apRequest) const;   // 0x1408a1d80

    uint64_t EventSource[8];                                 // +0x000
    CombatGroup* pCombatGroup;                               // +0x040
    CombatState* pCombatState;                               // +0x048
    CombatInventory* pCombatInventory;                       // +0x050
    CombatBlackboard* pCombatBlackboard;                     // +0x058
    CombatBehaviorController* pBehaviorController;           // +0x060
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
struct BSTTuple
{
public:
    T1 First;
    T2 Second;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CheckSuppressiveFireAvailable() const;                         // 0x1411bbf50

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& QContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apReference,
                                          const NiPoint3& arLocation);        // 0x1410b6b10
    static bool CheckStraightPath(TESObjectREFR* apReference, const NiPoint3& arStart,
                                  NiPoint3& arEnd, float afTolerance,
                                  float afStepHeight);                        // 0x1410b4950
};

class CombatAIFormulas
{
public:
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arLocation,
                                CombatRange& arRange);                        // 0x14123cb40
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afRadius,
                                  CombatFlagsT<__int64> aFlags);              // 0x1411f7920
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arLocation,
                                          float afRadius,
                                          CombatFlagsT<__int64> aFlags);      // 0x1411f84a0
};

// The largest float there is, the smallest cover band worth searching, the radius connected cover
// is collected in, the direction the actor leans while it runs, and the search distance of the
// path to cover on another edge.
extern const float DAT_142c48d68;
extern const float DAT_143720750;
extern const float DAT_143720e88;
extern const float DAT_143720ea0;
extern const float DAT_143720eb8;

// The radius of the path to the new cover.
extern const float DAT_142d79a04;

// src: PC_PDB_2019 CombatBehaviorChangeCoverPosition  (game/ai/combat/combatbehaviorusecover.h)
__forceinline void AssignPoint3A_1(NiPoint3A& arDst, const NiPoint3& arSrc, unsigned int auiCond)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    if (auiCond & 1)
        arDst.z = arSrc.z;
    else
        arDst.z = arSrc.z;
}
__forceinline void AssignPoint3A_2(NiPoint3A& arDst, const NiPoint3& arSrc, unsigned int auiCond)
{
    if (auiCond & 1)
    {
        arDst.x = arSrc.x;
        arDst.y = arSrc.y;
    }
    else
    {
        arDst.x = arSrc.x;
        arDst.y = arSrc.y;
    }
    arDst.z = arSrc.z;
}
class CombatBehaviorChangeCoverPosition
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x08
    unsigned int uiConnectedCoverDirection;                             // +0x10
    AITimer CheckCoverLocationTimer;                                    // +0x14
};

// src: PC_PDB_2019 0x1411bfb20
void CombatBehaviorChangeCoverPosition::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());

    CombatBehaviorContextCover& rContext = QContext();
    if (rContext.spCoverLocation->CoverEdgeSegment.eCoverType >= 3
        && FUN_140d97b30(spattacker.pPointer) > 0.0f
        && rContext.spCoverLocation->CheckValid())
    {
        CombatState* const pCombatState = GetCombatController()->pCombatState;
        const NiPoint3& rThreatLocation = pCombatState->GetTargetLocation();
        const float fDistance =
            sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, rThreatLocation));

        CombatRange coverRange;
        CombatRange maximumCoverRange;
        CombatAIFormulas::CalcCoverRanges(spattacker.pPointer, rThreatLocation, coverRange);

        float fMaximumRange = GetCombatController()->pCombatInventory->fMaxRange;
        if (fMaximumRange >= fDistance)
            fMaximumRange = fDistance;
        maximumCoverRange.fMaxRange =
            fMaximumRange > coverRange.fMaxRange ? fMaximumRange : coverRange.fMaxRange;
        maximumCoverRange.fMinRange = coverRange.fMinRange;

        coverRange.LimitTo(pCombatState->bTargetKnown ? DAT_142c48d68 : fDistance);
        {
            float fLim = pCombatState->bTargetKnown ? DAT_142c48d68 : fDistance;
            float fMax = maximumCoverRange.fMaxRange;
            if (fMax >= fLim)
                fMax = fLim;
            maximumCoverRange.fMaxRange = fMax;
            if (maximumCoverRange.fMinRange >= fMax)
                maximumCoverRange.fMinRange = fMax;
        }

        if (coverRange.fMaxRange - coverRange.fMinRange >= DAT_143720750)
        {
            NiPointer<CombatCoverSearch> spCoverSearch(new CombatCoverSearch(CombatCoverSearchData(
                GetCombatController(), 0x201, coverRange, maximumCoverRange)));

            CombatPathingRequest request;
            request.Start.SetLocation(Pathing::GetSingleton()->MakePathingLocation(spattacker.pPointer));
            request.Flags.Flags |= 0x400000;

            GetCombatController()->SetupPathingRequest(&request);
            spCoverSearch->SetRequest(&request);
            rContext.spCoverLocation->UnreserveCoverLocation();
            const unsigned int uiCoverDirection = FUN_140db8de0(spattacker.pPointer) ? 0 : 1;

            BSTSmallArray<CombatConnectedCoverLocation, 16> connectedCoverLocationArray;
            if (CombatCoverUtilities::FindConnectedCoverLocations(
                    rContext.spCoverLocation, spCoverSearch, DAT_143720e88,
                    connectedCoverLocationArray))
            {
                Shuffle(connectedCoverLocationArray);

                for (unsigned int uiIndex = 0;
                     uiIndex < connectedCoverLocationArray.size && !spPath; ++uiIndex)
                {
                    const CombatConnectedCoverLocation& rConnected =
                        connectedCoverLocationArray[uiIndex];
                    const CombatCoverEdge& rEdge =
                        spCoverSearch->CoverEdgeArray[rConnected.usCoverEdgeIndex];
                    const CombatCoverEdgeSegment& rSegment =
                        spCoverSearch->CoverEdgeSegmentArray[rConnected.usCoverEdgeSegmentIndex];

                    if (rEdge.uiCoverKey == rContext.spCoverLocation->CoverEdge.uiCoverKey
                        && fabsf(rConnected.fCoverOffset - rContext.spCoverLocation->fCoverOffset)
                            < spCoverSearch->SearchData.fActorRadius * 2.0f
                        && (rSegment.eCoverType < 5
                            || uiCoverDirection == CombatCoverUtilities::GetCoverOffsetDirection(
                                   rConnected.fCoverOffset)))
                        continue;

                    spCoverSearch->fCurrentDistance = rConnected.fDistance;
                    FUN_1408b3c30(&spCoverLocation,
                                  CombatCoverUtilities::CheckCoverLocation(
                                      rEdge, rSegment, rConnected.fCoverOffset,
                                      spCoverSearch));
                    if (!spCoverLocation)
                        continue;

                    uiConnectedCoverDirection = rConnected.ucDirection;
                    NiPoint3 coverLocation(spCoverLocation->QLocation());
                    if (spCoverLocation->CoverEdge.uiCoverKey
                        != rContext.spCoverLocation->CoverEdge.uiCoverKey)
                    {
                        FUN_140863fb0(&spPath, CombatPathUtilities::CreatePath(
                                                   spattacker.pPointer,
                                                   spCoverLocation->QLocation(), DAT_142d79a04,
                                                   0x400402));

                        NiPoint3A kUp; AssignPoint3A_1(kUp, uiConnectedCoverDirection == 0 ? NiPoint3::UNIT_Z : -NiPoint3::UNIT_Z, uiIndex);
                        const NiPoint3& rLoc = spCoverLocation->QLocation();
                        NiPoint3A kToCover;
                        kToCover.x = rLoc.x - spattacker.pPointer->data.Location.x;
                        kToCover.y = rLoc.y - spattacker.pPointer->data.Location.y;
                        kToCover.z = rLoc.z - spattacker.pPointer->data.Location.z;
                        NiPoint3A kNormal;
                        kNormal = Vector3Normalize(DirectX::XMVector3Cross(kToCover, kUp));
                        const float fRadius = FUN_140d864d0(spattacker.pPointer);
                        const NiPoint3A kOffset(kNormal * fRadius * 2.0f);
                        spPath->GetPathingRequest()->AddSearchArea(
                            CombatMathUtilities::HalfSpace(kNormal, kOffset + spattacker.pPointer->data.Location), 0, false);

                        float fSearchDistance = DAT_143720ea0 * rConnected.fDistance;
                        if (fSearchDistance <= DAT_143720eb8)
                            fSearchDistance = DAT_143720eb8;
                        FUN_1411dad60(spPath, fSearchDistance);

                        FUN_1411da5e0(spPath,
                                      new CombatChangePositionPathController(
                                          uiConnectedCoverDirection));
                        spPath->Queue();
                    }
                    else if (CombatUtilities::CheckStraightPath(
                                 spattacker.pPointer, spattacker.pPointer->data.Location, coverLocation,
                                 2.0f, -1.0f))
                    {
                        FUN_140863fb0(&spPath, CombatPathUtilities::CreateStraightPath(
                                                   spattacker.pPointer,
                                                   spCoverLocation->QLocation(),
                                                   DAT_142d79a04, 2));
                        spPath->Queue();
                    }
                    else
                    {
                        spCoverLocation = 0;
                        continue;
                    }
                }
            }

            rContext.spCoverLocation->ReserveCoverLocation();
            spCoverSearch->FinishedSearch();
            spCoverSearch->FinishedPath();
        }
    }

    if (!spPath)
        CombatBehaviorAccessors::Fail();
}
}   // namespace f4m_1411bfb20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
