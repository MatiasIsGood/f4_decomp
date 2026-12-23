// src/f4staging/f4blk_1424e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1424ec270
namespace f4m_1424ec270 {
extern const float DAT_142c48d60;  // the upper limit
extern const float DAT_142c6756c;  // a scale factor

// Returns the product of the two values and the scale DAT_142c6756c, clamped to [0, DAT_142c48d60].
float FUN_1424ec270(float first, float second)
{
    float value = first * second * DAT_142c6756c;
    if (value > DAT_142c48d60) {
        return DAT_142c48d60;
    }
    if (value >= 0.0f) {
        return value;
    }
    return 0.0f;
}
}   // namespace f4m_1424ec270

// @f4 0x1424ec2a0
namespace f4m_1424ec2a0 {
// Linear interpolation from start to end by t.
float FUN_1424ec2a0(float start, float end, float t)
{
    return (end - start) * t + start;
}
}   // namespace f4m_1424ec2a0

// @f4 0x1424ec2c0
namespace f4m_1424ec2c0 {
struct Vector3
{
    float x;
    float y;
    float z;
};

void FUN_1424ec2c0(const Vector3& start, const Vector3& end, float weight, Vector3* result)
{
    result->x = (end.x - start.x) * weight + start.x;
    result->y = (end.y - start.y) * weight + start.y;
    result->z = (end.z - start.z) * weight + start.z;
}
}   // namespace f4m_1424ec2c0

// @f4 0x1424ec310
namespace f4m_1424ec310 {
// src: REASONED lowers the stored value only for a nonnegative candidate.
void LowerValueIfNonnegative(float candidate, float* value) {
    if (candidate >= 0.0f) {
        if (candidate >= *value) {
            candidate = *value;
        }
        *value = candidate;
    }
}
}   // namespace f4m_1424ec310

// @f4 0x1424ec330
namespace f4m_1424ec330 {
struct Vec3_1424ec330
{
	float x, y, z;
};

static inline float Clamp_1424ec330(float a, float l)
{
	float nl = -l;
	if (a > l)
		return l;
	if (!(a >= nl))
		return nl;
	return a;
}

void FUN_1424ec330(const Vec3_1424ec330* v, const Vec3_1424ec330* limit, Vec3_1424ec330* out)
{
	out->x = Clamp_1424ec330(v->x, limit->x);
	out->y = Clamp_1424ec330(v->y, limit->y);
	out->z = Clamp_1424ec330(v->z, limit->z);
}
}   // namespace f4m_1424ec330

// @f4 0x1424ec3c0
namespace f4m_1424ec3c0 {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1424ec3c0
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed) {
    // Q14: The two independent horizontal components are read in y, x order.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const float z = arDirection.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
    fSpeed = afSpeed;
}
}   // namespace f4m_1424ec3c0

// @f4 0x1424ec510
namespace f4m_1424ec510 {
extern "C" void* DAT_14302ef18;
extern "C" void* DAT_14302eee0;
extern "C" void FUN_1424ee750(void* self);
extern "C" void FUN_1424f0e40(void* self);
extern "C" void FUN_1424f0f30(void* self);
extern "C" void FUN_1424f0fc0(void* self);

extern "C" void FUN_1424ec510(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_14302ef18;
    FUN_1424ee750(p);
    FUN_1424f0e40(p + 0x48);
    FUN_1424f0f30(p + 0x30);
    FUN_1424f0fc0(p + 0x10);
    *reinterpret_cast<void**>(p) = &DAT_14302eee0;
}
}   // namespace f4m_1424ec510

// @f4 0x1424ec560
namespace f4m_1424ec560 {
class MovementControllerNPC;

extern const void* DAT_146594918;  // an interface id

void* FUN_1424e7950();

struct Self_1424ec560 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void* Find(const void* const* id);
};

// src: RTTI (slot 5 of the vtables of MovementControllerNPC and MovementControllerAI); the function's name is not known.
// Returns the controller's own interface for DAT_146594918, or FUN_1424e7950's answer when it has none.
void* FUN_1424ec560(Self_1424ec560* object)
{
    void* found = object->Find(&DAT_146594918);
    if (found) {
        return found;
    }
    return FUN_1424e7950();
}
}   // namespace f4m_1424ec560

// @f4 0x1424ec590
namespace f4m_1424ec590 {
class MovementControllerAI;

void FUN_1424ec590(MovementControllerAI*)
{
}
}   // namespace f4m_1424ec590

// @f4 0x1424ec8d0
namespace f4m_1424ec8d0 {
struct MovementState;
struct MovementQuery;
struct Lock;

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);

struct Lock
{
    uint32_t owner;
    uint32_t depth;
};

struct LockGuard
{
    Lock* lock;

    void Enter(Lock* source)
    {
        lock = source;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct QueryEntry
{
    MovementQuery* query;
    MovementState* state;
};

struct QueryEntries
{
    uint32_t capacityAndFlags;
    union
    {
        QueryEntry inlineEntries[11];
        QueryEntry* heapEntries;
    };
    uint32_t count;

    const QueryEntry* Data() const
    {
        return (capacityAndFlags & 0x80000000) ? inlineEntries : heapEntries;
    }

};

struct MovementControllerNPC
{
    uint8_t controllerState[0x48];
    QueryEntries entries;
    Lock lock;

    MovementState* FUN_1424ec8d0(MovementQuery* const& query);
};

MovementState* MovementControllerNPC::FUN_1424ec8d0(MovementQuery* const& query)
{
    LockGuard guard;
    guard.Enter(&lock);
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t index = 0; index < entries.count && found == 0xFFFFFFFF; ++index)
    {
        if (query == entries.Data()[index].query)
            found = index;
    }
    MovementState* state = 0;
    if (found != 0xFFFFFFFF)
        state = entries.Data()[found].state;
    guard.Leave();
    return state;
}
}   // namespace f4m_1424ec8d0

// @f4 0x1424ec990
namespace f4m_1424ec990 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MovementState;
struct MovementQuery;
struct Lock;

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);

struct Lock
{
    uint32_t owner;
    uint32_t depth;
};

struct LockGuard
{
    Lock* lock;

    void Enter(Lock* source)
    {
        lock = source;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct QueryEntry
{
    MovementQuery* query;
    MovementState* state;
};

struct QueryEntries
{
    uint32_t capacityAndFlags;
    union
    {
        QueryEntry inlineEntries[11];
        QueryEntry* heapEntries;
    };
    uint32_t count;

    const QueryEntry* Data() const
    {
        return (capacityAndFlags & 0x80000000) ? inlineEntries : heapEntries;
    }

};

struct MovementControllerNPC
{
    uint8_t controllerState[0x48];
    QueryEntries entries;
    Lock lock;

    MovementState* FUN_1424ec990(MovementQuery* const& query);
};

// MovementControllerAI::GetInterface in the 2019 PC symbols; placeholder name kept (this parameter type MovementQuery* const& is not a stand-in)
MovementState* MovementControllerNPC::FUN_1424ec990(MovementQuery* const& query)
{
    LockGuard guard;
    guard.Enter(&lock);
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t index = 0; index < entries.count && found == 0xFFFFFFFF; ++index)
    {
        if (query == entries.Data()[index].query)
            found = index;
    }
    MovementState* state = 0;
    if (found != 0xFFFFFFFF)
        state = entries.Data()[found].state;
    guard.Leave();
    return state;
}
}   // namespace f4m_1424ec990
