// src/f4staging/f4blk_141c70000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141c7e120
namespace f4m_141c7e120 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator-=(const NiPoint3 &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[0][0] * p.x + entry[1][0] * p.y + entry[2][0] * p.z,
                        entry[0][1] * p.x + entry[1][1] * p.y + entry[2][1] * p.z,
                        entry[0][2] * p.x + entry[1][2] * p.y + entry[2][2] * p.z);
    }
};

extern float FUN_1400269b0(NiPoint3 *);
extern void FUN_14027f2b0(NiMatrix3 *, float angle, float x, float y, float z);

struct SectionFrame {
    const NiPoint3 *direction, *firstAxis, *secondAxis;
};

bool FUN_141c7e120(const SectionFrame *frame, const NiPoint3 &center, const NiPoint3 *next,
                   float width, NiPoint3 *points, NiPoint3 *axes, NiPoint3 &direction) {
    NiPoint3 first, second;
    if (!frame->direction && !next)
        return false;
    // At the last point, carry the previous frame forward.
    if (!next) {
        direction = *frame->direction;
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        FUN_14027f2b0(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    } else if (!frame->direction) {
        direction = *next;
        direction -= center;
        // Build the initial frame from the outgoing segment.
        NiPoint3 seed(0.0f, 0.1f, 1.0f);
        seed.unitize();
        second = seed.cross(direction);
        second.unitize();
        first = second.cross(direction);
        first.unitize();
    } else {
        // At an interior point, bisect the incoming and outgoing directions.
        NiPoint3 delta = *next - center;
        delta.unitize();
        direction = delta;
        direction += *frame->direction;
        FUN_1400269b0(&direction);
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        FUN_14027f2b0(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    }
    FUN_1400269b0(&direction);
    NiPoint3 side = second * (0.5f * width);
    points[0] = center;
    points[0] += side;
    points[1] = center;
    points[1] -= side;
    side = first * (0.5f * width);
    points[2] = center;
    points[2] += side;
    points[3] = center;
    points[3] -= side;
    axes[0] = first;
    axes[1] = second;
    return true;
}
}   // namespace f4m_141c7e120

// @f4 0x141c7ed40
namespace f4m_141c7ed40 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysRecycleBoundModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysRecycleBoundModifier {
public:
    virtual ~BSPSysRecycleBoundModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 boundOffset;   // 30
    NiPoint3 boundExtent;   // 3C
};

bool FUN_141c64ff0(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysRecycleBoundModifier) and RTTI. Equal when
// the modifier base is equal and the bound offset and extent match.
bool IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other)
{
    bool equal = FUN_141c64ff0(modifier, other);
    if (equal) {
        equal &= SamePoint(other->boundOffset, modifier->boundOffset);
        equal &= SamePoint(other->boundExtent, modifier->boundExtent);
    }
    return equal;
}
}   // namespace f4m_141c7ed40
