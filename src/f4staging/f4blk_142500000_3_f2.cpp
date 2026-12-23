// src/f4staging/f4blk_142500000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142503660
namespace f4m_142503660 {
// src: RTTI
class NiPoint3
{
public:
    float FUN_141b8f780() const; // heading of the vector

    float x;
    float y;
    float z;
};

struct Target_142503660
{
    float FUN_142503660(const NiPoint3& point, float fallback) const;

    NiPoint3 position; // 0x00, holds the fixed angle in x for mode 4
    uint8_t  unk0C[0x2F];
    uint8_t  flags;    // 0x3B, bits 2-3 select the mode
};

// The angle from the point towards the target, or the fallback when it has none.
float Target_142503660::FUN_142503660(const NiPoint3& point, float fallback) const
{
    float result = fallback;
    uint32_t mode = flags & 0xC;
    if (mode != 4)
    {
        if (mode == 8 || mode == 0xC)
        {
            NiPoint3 offset;
            offset.x = position.x - point.x;
            offset.y = position.y - point.y;
            offset.z = position.z - point.z;
            if (offset.x != 0.0f || offset.y != 0.0f)
            {
                result = offset.FUN_141b8f780();
                if (result > 3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) - 3.14159265f;
                }
                else if (result < -3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) + 3.14159265f;
                }
            }
        }
    }
    else
    {
        result = position.x;
    }
    return result;
}
}   // namespace f4m_142503660

// @f4 0x142503730
namespace f4m_142503730 {
extern float const DAT_1438a6018;
extern float const DAT_142c49dd8;
extern float const DAT_142c49ddc;
extern float const DAT_142c4b1f0;
extern float const DAT_142c48d60;
extern float const DAT_142c49190[];

void BSWrap(float&, float, float);

inline void StoreAndWrap(float& target, float value, float lo, float hi) {
    target = value;
    BSWrap(target, lo, hi);
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    float GetZAngleFromVector() const;
    float Length() const { return sqrtf(x*x + y*y + z*z); }
};

class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    struct { char locationData[43]; unsigned char flags; } Location;
    void ComputeTargetAngle(const NiPoint3&, const NiPoint3&, float, NiPoint3&) const;
};

// src: PC_PDB_2019 0x142503730
void BSPathingGoal::ComputeTargetAngle(const NiPoint3& arLocation, const NiPoint3& arEuler, float afLookingHeight, NiPoint3& arRetAngle) const {
    arRetAngle.Set(0, 0, arEuler.z);
    switch (Location.flags & 12) {
    case 4: arRetAngle.z = TargetPoint.x; break;
    case 8:
    case 12: {
        NiPoint3 vec(TargetPoint.x - arLocation.x, TargetPoint.y - arLocation.y,
                     TargetPoint.z - (arLocation.z + afLookingHeight));
        float upper;
        if (vec.x != 0.0f || vec.y != 0.0f) {
            float angle = vec.GetZAngleFromVector();
            float lo = DAT_142c49ddc;
            upper = DAT_142c49dd8;
            StoreAndWrap(arRetAngle.z, angle, lo, upper);
        } else {
            upper = DAT_142c49dd8;
        }
        if ((Location.flags & 12) == 8) {
            float sine = vec.z / vec.Length();
            float pitch = sine > DAT_142c4b1f0 ? (sine < DAT_142c48d60 ? asinf(sine) : DAT_1438a6018) : -DAT_1438a6018;
            StoreAndWrap(arRetAngle.x, -pitch, DAT_142c49ddc, upper);
        }
        break;
    }
    }
}
}   // namespace f4m_142503730

// @f4 0x142503940
namespace f4m_142503940 {
uint32_t FUN_142503940(uint64_t arg1, uint64_t arg2, float arg3)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xfb);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) | 8);
    const float value81 = 1.17549435e-38f;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value151;
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value191;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value251;
    if (!(arg3 == value81)) {
        *reinterpret_cast<float*>(arg1 + 0xc) = arg3;
    }
    return value251;
}
}   // namespace f4m_142503940

// @f4 0x142503e40
namespace f4m_142503e40 {
extern "C" {
    extern const __m128 DAT_142c4a520;    // g_XMInfinity
    extern const float DAT_142c4b1b8;
}
namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
    };

    extern const XMVECTORI32 g_XMInfinity;
}

// src: PDB 1.10.155 (the class, its base, the size, the constructor, the conversion, the subtraction and Length; the kit's
// NiPoint3A header carries none of them, so this stand-in carries them, counted debt)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    NiPoint3A(const __m128& avVector) { _mm_store_ps(&x, avVector); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
    }

    unsigned int unknown00c;
};
// src: PDB 1.10.155 (XMVector3Length's shape followed by a guard that turns an infinite length into zero; not in the map)
inline float Length3(const NiPoint3A& v)
{
    __m128 V = v;
    __m128 vLengthSq = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    __m128 vLength = _mm_sqrt_ps(vLengthSq);
    vLength = _mm_and_ps(vLength, _mm_cmpneq_ps(vLength, DAT_142c4a520));
    return _mm_cvtss_f32(vLength);
}

// src: PDB 1.10.155 (class, enumeration, member, method and parameter names and layouts of the stand-in types)

class BSFixedString;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingSolution;
class MovementMessage;
struct PathFollowerStateUpdateData;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the class template, from its instance, the getPtr accessor and the smart pointer member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor and the element access)
template <class T, class TAllocator>
class BSTArray
{
public:
    unsigned int QSize() const { return iSize; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(pBuffer)[auiIndex]; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unknown00c;
    unsigned int iSize;
    unsigned int unknown014;
};

class BSTArrayHeapAllocator;

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingLocation
{
public:
    NiPoint3 Location;
    unsigned int unknown00c;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<class BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    unsigned int unknown02c;
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingNode
{
public:
    bool IsTeleportDoorNode() const;

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    unsigned int unknown044;
};

// src: PDB 1.10.155 (the class template, from its instance, the size accessor; the size, 0x80)
template <class T>
class BSTSmallArray
{
public:
    unsigned int QSize() const { return iSize; }

    unsigned int unknown000;
    unsigned int unknown004;
    unsigned int unknown008;
    unsigned int unknown00c;
    unsigned int unknown010;
    unsigned int unknown014;
    unsigned int unknown018;
    unsigned int unknown01c;
    unsigned int unknown020;
    unsigned int unknown024;
    unsigned int unknown028;
    unsigned int unknown02c;
    unsigned int unknown030;
    unsigned int unknown034;
    unsigned int unknown038;
    unsigned int unknown03c;
    unsigned int unknown040;
    unsigned int unknown044;
    unsigned int unknown048;
    unsigned int unknown04c;
    unsigned int unknown050;
    unsigned int unknown054;
    unsigned int unknown058;
    unsigned int unknown05c;
    unsigned int unknown060;
    unsigned int unknown064;
    unsigned int unknown068;
    unsigned int unknown06c;
    unsigned int unknown070;
    unsigned int unknown074;
    unsigned int iSize;
    unsigned int unknown07c;
};

class BSVirtualPathingNode;

// src: PDB 1.10.155 (the class, its members, the size, the methods used)
class BSPathingSolution
{
public:
    bool FindPointOnPath(float afFirstParameter, float afDistance, bool abUseSplineLength, float& arfRetParameter,
                         NiPoint3A& arRetPoint, float afTolerance) const;
    bool FindTangentOnPath(float afParameter, NiPoint3& arRetTangent) const;
    float ComputeDistanceBetweenParameters(float afFirstParameter, float afSecondParameter) const;
    const BSPathingNode* GetLastNode() const
    {
        return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1];
    }

    unsigned int unknown000;
    unsigned int unknown004;
    BSTSmallArray<BSVirtualPathingNode> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    unsigned short unknown0ae;
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (the class, its members, the size)
class BSPathingRequest
{
public:
    unsigned int unknown000;
    unsigned int unknown004;
    unsigned int unknown008;
    unsigned int unknown00c;
    unsigned int unknown010;
    unsigned int unknown014;
    unsigned int unknown018;
    unsigned int unknown01c;
    unsigned int unknown020;
    unsigned int unknown024;
    unsigned int unknown028;
    unsigned int unknown02c;
    unsigned int unknown030;
    unsigned int unknown034;
    unsigned int unknown038;
    unsigned int unknown03c;
    unsigned int unknown040;
    unsigned int unknown044;
    BSPathingGoal Goal;
    unsigned int unknown098;
    unsigned int unknown09c;
    unsigned int unknown0a0;
    unsigned int unknown0a4;
    unsigned int unknown0a8;
    unsigned int unknown0ac;
    unsigned int unknown0b0;
    unsigned int unknown0b4;
    unsigned int unknown0b8;
    unsigned int unknown0bc;
    unsigned int unknown0c0;
    unsigned int unknown0c4;
    unsigned int unknown0c8;
    unsigned int unknown0cc;
    unsigned int unknown0d0;
    unsigned int unknown0d4;
    unsigned int unknown0d8;
    unsigned int unknown0dc;
    unsigned int unknown0e0;
    unsigned int unknown0e4;
    unsigned int unknown0e8;
    unsigned int unknown0ec;
    unsigned int unknown0f0;
    unsigned int unknown0f4;
    unsigned int unknown0f8;
    unsigned int unknown0fc;
    unsigned int unknown100;
    unsigned int unknown104;
    unsigned int unknown108;
    unsigned int unknown10c;
    unsigned int unknown110;
    unsigned int unknown114;
    unsigned int unknown118;
    unsigned int unknown11c;
    unsigned int unknown120;
    unsigned int unknown124;
    unsigned int unknown128;
    unsigned int unknown12c;
    unsigned int unknown130;
    unsigned int unknown134;
    unsigned int unknown138;
    unsigned int unknown13c;
};

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;

// src: PDB 1.10.155 (the class, its base, virtual slots 0 to 5, the methods used)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const = 0;
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEuler) const = 0;
    virtual float DoGetMovementSpeed() const = 0;

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool IsCharacterStateGroundBased() const;
    bool CanMoveVertical() const;
};

// src: PDB 1.10.155 (the struct, its members, the size)
struct PathFollowerStateUpdateData
{
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    const IMovementState& rMovementState;
    IMovementControllerRegisterInterface* pRegisterInterface;
    const NiPoint3A& rCurrentPointOnPath;
    const float fCurrentParameter;
    const float fDistanceToGoal;
    const float fTimeDelta;
    unsigned int unknown054;
    unsigned int unknown058;
    unsigned int unknown05c;
};

// src: PDB 1.10.155 (the class, virtual slots 0 to 3)
struct ICheckEndReachedFunctor
{
    virtual ~ICheckEndReachedFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const = 0;
    virtual void SaveGame(BSPathingStreamWrite& arStream) const;
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PDB 1.10.155 (the struct, its base, its member, the size)
struct CheckGoalReachedFunctor : public ICheckEndReachedFunctor
{
    virtual bool IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const;

    float fPointOnRadiusParameter;
    unsigned int unknown00c;
};

// src: PDB 1.10.155 (the two distance checks, inlined in the game; the names are this stand-in's own)
__forceinline bool IsWithinGroundRange(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A kOffset = arUpdateData.CurrentLocation - NiPoint3A(arUpdateData.spPath->GetLastNode()->Location.Location);
    float fMaxDist = arUpdateData.rMovementState.GetMovementSpeed() * arUpdateData.fTimeDelta;
    return sqrtf(kOffset.y * kOffset.y + kOffset.x * kOffset.x) < fMaxDist;
}
__forceinline bool IsWithinVerticalRange(const PathFollowerStateUpdateData& arUpdateData)
{
    NiPoint3A kOffset = arUpdateData.CurrentLocation - NiPoint3A(arUpdateData.spPath->GetLastNode()->Location.Location);
    return Length3(kOffset) < arUpdateData.rMovementState.GetMovementSpeed() * arUpdateData.fTimeDelta;
}
// src: PC_PDB_2019 0x142503e40
bool CheckGoalReachedFunctor::IsEndReached(const PathFollowerStateUpdateData& arUpdateData) const
{
    // Q14: one boolean expression, returned directly. The early exit, the two null-selects of the inlined
    // GetLastNode() and the epilogue order all follow from this shape; the statement form hoists a zero register.
    return (arUpdateData.fCurrentParameter >= fPointOnRadiusParameter) &&
           (!(((arUpdateData.spRequest->Goal.Location.uiClientData & 3) != 1) ||
              (arUpdateData.fCurrentParameter >=
               static_cast<float>(arUpdateData.spPath->CurrentPathingNodes.QSize() - 1)))
                ? (((arUpdateData.rMovementState.IsCharacterStateGroundBased() &&
                    IsWithinGroundRange(arUpdateData)) ||
                   (arUpdateData.rMovementState.CanMoveVertical() && IsWithinVerticalRange(arUpdateData)) ||
                   (arUpdateData.rMovementState.GetMovementSpeed() < DAT_142c4b1b8)))
                : true);
}
}   // namespace f4m_142503e40
