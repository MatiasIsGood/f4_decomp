// src/f4staging/f4blk_142550000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142557be0
namespace f4m_142557be0 {
struct GroundPathRayValidator;

extern const float DAT_142c54434;  // the height tolerance

// src: RTTI (slot 2 of GroundPathRayValidator's vtable); the function's name is not known. Accepts the step when the
// height of the end point (+0x20) differs from the start point's (+0xC) by less than the tolerance DAT_142c54434.
bool FUN_142557be0(GroundPathRayValidator* object, const char* start, const char* end)
{
    return !(fabsf(*reinterpret_cast<const float*>(end + 0x20) - *reinterpret_cast<const float*>(start + 0xC)) >= DAT_142c54434);
}
}   // namespace f4m_142557be0

// @f4 0x142557f50
namespace f4m_142557f50 {
struct Position_142557f50 { float x, y, z; };

struct Element_142557f50
{
    Element_142557f50(const Element_142557f50& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position_142557f50 pos;     // 0x18
};

bool FUN_1424c9620(const Position_142557f50* pos, void* a, void* b, float* out);
bool FUN_1424b3360(void* target, uint16_t id, const Position_142557f50* pos, float* out);
void FUN_14255a9a0(void* self, const Element_142557f50* element);

class Owner_142557f50
{
public:
    char pad[0x40];
    void* first;    // 0x40
    void* second;   // 0x48
    bool FUN_142557f50(const Element_142557f50* request);
};

bool Owner_142557f50::FUN_142557f50(const Element_142557f50* request)
{
    Element_142557f50 element(*request);
    float lowZ = element.pos.z;
    float highZ = element.pos.z;
    if (FUN_1424c9620(&element.pos, first, second, &lowZ)
        && FUN_1424b3360(request->target, request->id, &request->pos, &highZ)
        && lowZ < highZ)
        FUN_14255a9a0(this, &element);
    return true;
}
}   // namespace f4m_142557f50
