// src/f4staging/f4blk_142540000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x14254d4d0
namespace f4m_14254d4d0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class BSPathingDoor;
class NiAVObject;
class BSNavmesh;
template <class Key, class Value> class BSTScrapHashMap;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Slot names from the Pathing vtable in the symbol map; unnamed slots are placeholders.
class BSPathing
{
public:
    virtual ~BSPathing();
    virtual void UnknownVirtual08();
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arNavmeshes);
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual unsigned int GetSelectedDebugRef() const;
    virtual bool GetPathingDoorFromCollision(NiAVObject* apObject, BSTSmartPointer<BSPathingDoor>& aspDoor);
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& aspDoor, NiPoint3A& arAngle);
};

extern BSPathing* DAT_1458ceb18;            // BSPathing::pInstanceS
extern const float DAT_146594e88;           // DEG_90
extern const float DAT_146594e90;           // fValidDoorAngleRangeC
extern const DirectX::XMVECTORF32 DAT_142c4a520;  // DirectX::g_XMInfinity

namespace MovementUtils
{
void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

// Arc cosine clamped to [-1, 1].
inline float NiACos(float fValue)
{
    if (fValue > -1.0f)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

// Unit vector, or zero when the length is zero or infinite (helper name is a guess).
inline DirectX::XMVECTOR SafeNormalize3(DirectX::FXMVECTOR aVector)
{
    using namespace DirectX;
    XMVECTOR length = XMVectorSqrt(XMVector3Dot(aVector, aVector));
    XMVECTOR result = XMVectorAndInt(XMVectorDivide(aVector, length), XMVectorNotEqual(XMVectorZero(), length));
    return XMVectorAndInt(result, XMVectorNotEqual(length, DAT_142c4a520));
}

namespace
{
struct IsClosedDoorOnPath
{
    static bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPoint3A& aPreviousNodeLoc, const NiPoint3A& aNextNodeLoc);
};

// src: PC_PDB_2019 0x14254d4d0
bool IsClosedDoorOnPath::ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPoint3A& aPreviousNodeLoc, const NiPoint3A& aNextNodeLoc)
{
    using namespace DirectX;
    bool bValid = false;
    NiPoint3A doorAngle;
    if (aspDoor.pPtr && DAT_1458ceb18->GetPathingDoorRefrAngle(aspDoor, doorAngle))
    {
        NiPoint3A doorDirection;
        MovementUtils::ComputeDirectionFromEulerAngles(doorAngle, doorDirection);
        XMVECTOR cosAngle = XMVector3Dot(NiPoint3A(SafeNormalize3(XMVectorSubtract(aNextNodeLoc, aPreviousNodeLoc))), NiPoint3A(SafeNormalize3(doorDirection)));
        if (fabsf(NiACos(XMVectorGetX(cosAngle)) - DAT_146594e88) > DAT_146594e90)
            bValid = true;
    }
    return bValid;
}
}
}   // namespace f4m_14254d4d0

// @f4 0x14254ddb0
namespace f4m_14254ddb0 {
__declspec(align(16)) struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct NiMatrix3
{
    NiPoint3A row[3];
};

struct MovementStateFollowPath
{
    void* m0;
    void* m8;

    float FUN_14254ddb0() const;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1438487b0;
extern float DAT_1438487b4;
extern float DAT_1438487b8;
extern void* DAT_146594740;

void FUN_1424e9d80(float, float, float, NiMatrix3&);

float MovementStateFollowPath::FUN_14254ddb0() const
{
    void* p = m8;
    if (p != 0)
    {
        void* q = (*(void* (**)(void*, void*))(*(uint64_t*)p + 0x18))(p, &DAT_146594740);
        if (q != 0)
        {
            NiPoint3A angles;
            void* p0 = *(void**)((uint8_t*)this - 8);
            (*(void (**)(void*, NiPoint3A*))(*(uint64_t*)p0 + 0x48))(p0, &angles);
            NiMatrix3 mat;
            FUN_1424e9d80(angles.z, angles.x, angles.y, mat);
            NiPoint3 vel;
            vel.x = DAT_145c08da0;
            vel.y = DAT_145c08da4;
            vel.z = DAT_145c08da8;
            float f = 0.0f;
            (*(void (**)(void*, NiPoint3*, float*))(*(uint64_t*)q + 0x18))(q, &vel, &f);
            NiPoint3A velA;
            velA.x = vel.x;
            velA.y = vel.y;
            velA.z = vel.z;
            void* p0b = *(void**)((uint8_t*)this - 8);
            float speed = (*(float (**)(void*))(*(uint64_t*)p0b + 0x28))(p0b);
            angles.x = mat.row[0].x * DAT_1438487b0 + mat.row[1].x * DAT_1438487b4 + mat.row[2].x * DAT_1438487b8;
            angles.y = mat.row[0].y * DAT_1438487b0 + mat.row[1].y * DAT_1438487b4 + mat.row[2].y * DAT_1438487b8;
            angles.z = mat.row[0].z * DAT_1438487b0 + mat.row[1].z * DAT_1438487b4 + mat.row[2].z * DAT_1438487b8;
            __m128 m0 = _mm_load_ps(&angles.x);
            __m128 ms = _mm_set1_ps(speed);
            __m128 mv = _mm_load_ps(&velA.x);
            __m128 diff = _mm_sub_ps(_mm_mul_ps(m0, ms), mv);
            NiPoint3A d;
            _mm_store_ps(&d.x, diff);
            return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        }
    }
    void* p0 = *(void**)((uint8_t*)this - 8);
    return (*(float (**)(void*))(*(uint64_t*)p0 + 0x28))(p0);
}
}   // namespace f4m_14254ddb0
