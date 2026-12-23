// src/f4staging/f4blk_142530000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142538c60
namespace f4m_142538c60 {
extern float DAT_142c48d60;
extern float DAT_1438a8da0;

struct Message_142538c60 {
    uint64_t unk00;  
    uint32_t unk08;  
    uint8_t unk0c;  
};

struct Point_142538c60 {
    __m128 coords;  
};

struct PathSolution_142538c60 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
    uint64_t unk78;  
    uint64_t unk80;  
    uint64_t unk88;  
    uint64_t unk90;  
    uint64_t unk98;  
    uint32_t unkA0;  
};

struct StateData_142538c60 {
    __m128 unk00;                  
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    PathSolution_142538c60* path;  
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    float unk48;                   
};

struct __declspec(align(16)) Delta_142538c60 {
    float x;  
    float y;  
    float z;  
    float w;  
};

struct ActionData_142538c60 {
    float result;  
};

bool FUN_14249dde0(PathSolution_142538c60* path, float parameter, Point_142538c60& point);
bool FUN_14249df60(PathSolution_142538c60* path, float parameter, float maxDistance, bool useExact,
                   float& result, Point_142538c60& point, float extra);

static inline float Floor_142538c60(float value)
{
    return floorf(value);
}

bool FUN_142538c60(Message_142538c60* self, const StateData_142538c60& state, ActionData_142538c60& output)
{
    __m128 one = _mm_load_ss(&DAT_142c48d60);
    bool useFallback = true;

    if (self->unk0c != 0) {
        float nextParameter = Floor_142538c60(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&state.unk48), one)));
        Point_142538c60 point;
        if (FUN_14249dde0(state.path, nextParameter, point)) {
            float radius = DAT_1438a8da0;
            Delta_142538c60 delta;
            _mm_store_ps(reinterpret_cast<float*>(&delta), _mm_sub_ps(state.unk00, point.coords));
            if (radius > 0.0f) {
                float dy = delta.y, dx = delta.x;
                float distance = sqrtf(dx * dx + dy * dy);
                if (distance > radius) {
                    const bool found = FUN_14249df60(state.path, state.unk48, radius, true,
                                                     output.result, point, _mm_cvtss_f32(one));
                    useFallback = !found;
                }
            }
        }
    }

    if (useFallback) {
        float fallback = Floor_142538c60(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&state.unk48), one)));
        (&output.result)[0] = fallback;
    }

    PathSolution_142538c60* path = state.path;
    const float current = output.result;
    const float minimum = state.unk48;
    const float maximum = (float)((&path->unkA0)[0] - 1);
    if (current > maximum)
        output.result = maximum;
    else if (!(current >= minimum))
        (&output.result)[0] = minimum;

    return true;
}
}   // namespace f4m_142538c60
