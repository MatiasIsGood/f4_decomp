// src/f4staging/f4blk_140730000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14073d140
namespace f4m_14073d140 {
struct Point3_14073d140 {
    float x;
    float y;
    float z;

    bool operator==(const Point3_14073d140& other) const { return x == other.x && y == other.y && z == other.z; }
};

struct Vector4_14073d140 {
    Vector4_14073d140(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

// The body's id, returned by value.
struct Unknown14073d140Id {
    ~Unknown14073d140Id() {}

    uint32_t value;
};

struct Unknown14073d140World;
class Unknown14073d140Body {
public:
    Unknown14073d140Id FUN_141d7f7c0();
};
struct Unknown14073d140Entity;

extern Point3_14073d140 DAT_145c08da0;
extern float DAT_145a05f20;
extern Vector4_14073d140 DAT_143828640;

void FUN_141d70a50(Unknown14073d140World* world, Unknown14073d140Entity* entity, bool arg2, bool arg3, uint32_t arg4, bool arg5, void* arg6);
Unknown14073d140Body* FUN_141d7f370(Unknown14073d140Entity* entity);
bool FUN_141d80870(Unknown14073d140Body* body);
void FUN_141d7f930(Unknown14073d140Body* body, const Vector4_14073d140* linear);
void FUN_141d7fa50(Unknown14073d140Body* body, const Vector4_14073d140* angular);

class Unknown14073d140 {
public:
    uint64_t unk00;
    Unknown14073d140World* unk08;
    uint32_t unk10;

    void FUN_14073d140(Unknown14073d140Entity* entity, const Point3_14073d140* linear, const Point3_14073d140* angular);
};

// Sets the entity's linear and angular velocity, scaled to the physics world.
void Unknown14073d140::FUN_14073d140(Unknown14073d140Entity* entity, const Point3_14073d140* linear, const Point3_14073d140* angular)
{
    if (!unk08) {
        return;
    }
    FUN_141d70a50(unk08, entity, true, true, unk10, true, nullptr);
    Unknown14073d140Body* body = FUN_141d7f370(entity);
    if (!body) {
        return;
    }
    if (body->FUN_141d7f7c0().value == 0x7fffffff) {
        return;
    }
    if (FUN_141d80870(body)) {
        return;
    }
    if (*linear == DAT_145c08da0 && *angular == DAT_145c08da0) {
        FUN_141d7f930(body, &DAT_143828640);
    } else {
        float scale = DAT_145a05f20;
        Vector4_14073d140 linearScaled(linear->x * scale, linear->y * scale, linear->z * scale, 0.0f);
        Vector4_14073d140 angularScaled(angular->x * scale, angular->y * scale, angular->z * scale, 0.0f);
        FUN_141d7f930(body, &linearScaled);
        FUN_141d7fa50(body, &angularScaled);
    }
}
}   // namespace f4m_14073d140
