// src/f4staging/f4blk_141010000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>

// @f4 0x14101c0f0
namespace f4m_14101c0f0 {
struct NavVec3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct NavSrc { NavObj* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3 pos; };
struct NavState {
    NavObj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CoverGoal {
    uint8_t pad00[0x18];
    float rMin;
    float rMax;
    uint8_t pad20[0x2c];
    NavVec3 center;
};

extern "C" {
bool __fastcall FUN_14086c350(void* obj, void* pos, float limit);
void* __fastcall FUN_140869890(void* self, uint64_t packed, const NavState* st, float farg, float dist);
}

struct NavSearchNode {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub* p170;
    uint8_t pad178[0x60];
    CoverGoal* goal;

    // src: PC_PDB_2019 0x14101c0f0
    void* FUN_14101c0f0(const NavSrc* src, float arg3);
};

void* NavSearchNode::FUN_14101c0f0(const NavSrc* src, float arg3) {
    NavSub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, const_cast<NavVec3*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = src->q00;
    uint16_t w = src->w08;
    NavState st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.f20 = 0.0f; st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    CoverGoal* g = this->goal;
    float dx = x - g->center.x;
    float rmin = g->rMin;
    float dy = y - g->center.y;
    float dz = z - g->center.z;
    float d2 = dy * dy + dx * dx + dz * dz;
    float dist;
    if (d2 < rmin * rmin) {
        dist = rmin - sqrtf(d2);
    } else {
        float rmax = g->rMax;
        if (d2 > rmax * rmax) {
            dist = sqrtf(d2) - rmax;
        } else {
            dist = 0.0f;
        }
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_14101c0f0

// @f4 0x14101c7f0
namespace f4m_14101c7f0 {
struct Data
{
    float unknown000;
    float unknown004;
};

float FUN_14101c7f0(Data* object, float value)
{
    float first = object->unknown000;
    float firstSquared = first * first;
    if (value < firstSquared)
        return first - sqrtf(value);
    float second = object->unknown004;
    float secondSquared = second * second;
    if (value > secondSquared)
        return sqrtf(value) - second;
    return 0.0f;
}
}   // namespace f4m_14101c7f0
