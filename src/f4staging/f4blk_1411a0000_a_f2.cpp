// src/f4staging/f4blk_1411a0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <cstdint>
#include <cmath>

// @f4 0x1411aa040
namespace f4m_1411aa040 {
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
struct NavRef1D8 {
    uint8_t pad00[0x1c];
    float f1C;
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
    NavRef1D8* p1D8;
    uint8_t pad1e0[0x18];
    NavVec3 target;
    float pad204;
    float f208;

    // src: PC_PDB_2019 0x1411aa040
    void* AddStartNode(const NavSrc* src, float arg3);
};

void* NavSearchNode::AddStartNode(const NavSrc* src, float arg3) {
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
    float dx = x - this->target.x;
    float dy = y - this->target.y;
    float dz = z - this->target.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float r1 = this->p1D8->f1C;
    float r0 = this->f208;
    float r = (r1 > r0) ? r1 : r0;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa040

// @f4 0x1411aa1e0
namespace f4m_1411aa1e0 {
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
struct NavRef1D8 {
    uint8_t pad00[0x1c];
    float f1C;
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
    NavRef1D8* p1D8;
    uint8_t pad1e0[0x18];
    NavVec3 target;
    float pad204;
    float f208;

    // src: PC_PDB_2019 0x1411aa1e0
    void* FUN_1411aa1e0(const NavSrc* src, float arg3);
};

void* NavSearchNode::FUN_1411aa1e0(const NavSrc* src, float arg3) {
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
    float dx = x - this->target.x;
    float dy = y - this->target.y;
    float dz = z - this->target.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float r1 = this->p1D8->f1C;
    float r0 = this->f208;
    float r = (r1 > r0) ? r1 : r0;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa1e0

// @f4 0x1411aa380
namespace f4m_1411aa380 {
struct NavVec3_1411aa380 { float x, y, z; };
struct NavVt_1411aa380 { void* f0; uint32_t (*GetType)(void*); };
struct NavObj_1411aa380 { NavVt_1411aa380* vtbl; };
struct NavSrc_1411aa380 { NavObj_1411aa380* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3_1411aa380 pos; };
struct NavState_1411aa380 {
    NavObj_1411aa380* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3_1411aa380 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub_1411aa380 {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};

extern "C" {
bool __fastcall FUN_14086c350(void* obj, void* pos, float limit);
void* __fastcall FUN_140869890(void* self, uint64_t packed, const NavState_1411aa380* st, float farg, float dist);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NavSearchNode_1411aa380 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub_1411aa380* p170;
    uint8_t pad178[0x88];
    float tX;
    float tY;
    float tZ;

    void* AddStartNode(const NavSrc_1411aa380* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa380
void* NavSearchNode_1411aa380::AddStartNode(const NavSrc_1411aa380* src, float arg3) {
    NavSub_1411aa380* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, const_cast<NavVec3_1411aa380*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj_1411aa380* obj = src->q00;
    uint16_t w = src->w08;
    float x = src->pos.x;
    float y = src->pos.y;
    float z = src->pos.z;
    NavState_1411aa380 st;
    st.f20 = 0.0f;
    st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt_1411aa380* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->tX != DAT_145c08da0 || this->tY != DAT_145c08da4 || this->tZ != DAT_145c08da8) {
        float dx = x - this->tX;
        float dy = y - this->tY;
        float dz = z - this->tZ;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa380

// @f4 0x1411aa500
namespace f4m_1411aa500 {
struct NavVec3_1411aa500 { float x, y, z; };
struct NavVt_1411aa500 { void* f0; uint32_t (*GetType)(void*); };
struct NavObj_1411aa500 { NavVt_1411aa500* vtbl; };
struct NavSrc_1411aa500 { NavObj_1411aa500* q00; uint16_t w08; uint8_t pad0a[6]; NavVec3_1411aa500 pos; };
struct NavState_1411aa500 {
    NavObj_1411aa500* q00; uint16_t w08, pad0a; uint32_t pad0c;
    NavVec3_1411aa500 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct NavSub_1411aa500 {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};

extern "C" {
bool __fastcall FUN_14086c350(void* obj, void* pos, float limit);
void* __fastcall FUN_140869890(void* self, uint64_t packed, const NavState_1411aa500* st, float farg, float dist);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct NavSearchNode_1411aa500 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    NavSub_1411aa500* p170;
    uint8_t pad178[0x88];
    float tX;
    float tY;
    float tZ;

    void* AddStartNode(const NavSrc_1411aa500* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa500
void* NavSearchNode_1411aa500::AddStartNode(const NavSrc_1411aa500* src, float arg3) {
    NavSub_1411aa500* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, const_cast<NavVec3_1411aa500*>(&src->pos), sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj_1411aa500* obj = src->q00;
    uint16_t w = src->w08;
    float x = src->pos.x;
    float y = src->pos.y;
    float z = src->pos.z;
    NavState_1411aa500 st;
    st.f20 = 0.0f;
    st.w24 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.b27 = fl;
    NavVt_1411aa500* vt = obj->vtbl;
    st.b26 = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->tX != DAT_145c08da0 || this->tY != DAT_145c08da4 || this->tZ != DAT_145c08da8) {
        float dx = x - this->tX;
        float dy = y - this->tY;
        float dz = z - this->tZ;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
    return res;
}
}   // namespace f4m_1411aa500

// @f4 0x1411aa680
namespace f4m_1411aa680 {
struct _1411aa680_Vec3 { float x, y, z; };
struct _1411aa680_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411aa680_Obj { _1411aa680_Vt* vtbl; };
struct _1411aa680_Src { _1411aa680_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411aa680_Vec3 pos; };
struct _1411aa680_State {
    _1411aa680_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411aa680_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411aa680_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411aa680 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411aa680_Sub* p170;
    uint8_t pad178[0x70];
    _1411aa680_Vec3 target;
    void InitStartNode_1411aa680(_1411aa680_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1411aa680* self, uint32_t packed, _1411aa680_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411aa680::InitStartNode_1411aa680(_1411aa680_Src* src, float arg3)
{
    _1411aa680_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411aa680_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411aa680_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411aa680

// @f4 0x1411aa7d0
namespace f4m_1411aa7d0 {
struct _1411aa7d0_Vec3 { float x, y, z; };
struct _1411aa7d0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1411aa7d0_Obj { _1411aa7d0_Vt* vtbl; };
struct _1411aa7d0_Src { _1411aa7d0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1411aa7d0_Vec3 pos; };
struct _1411aa7d0_State {
    _1411aa7d0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1411aa7d0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1411aa7d0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1411aa7d0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1411aa7d0_Sub* p170;
    uint8_t pad178[0x70];
    _1411aa7d0_Vec3 target;
    void InitStartNode_1411aa7d0(_1411aa7d0_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1411aa7d0* self, uint32_t packed, _1411aa7d0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1411aa7d0::InitStartNode_1411aa7d0(_1411aa7d0_Src* src, float arg3)
{
    _1411aa7d0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1411aa7d0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1411aa7d0_State st;
    float x = src->pos.x; float y = src->pos.y; float z = src->pos.z;
    st.w24 = 0; st.b26 = 0;
    st.pos.x = x; st.pos.y = y; st.pos.z = z;
    st.q00 = obj; st.w08 = w;
    st.f20 = 0.0f;
    st.b27 = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->target.y;
    float dx = x - this->target.x;
    float dz = z - this->target.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = FUN_140869890(this, packed, &st, arg3, dist);
    if (!this->p120) this->p120 = res;
}
}   // namespace f4m_1411aa7d0
