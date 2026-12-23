// src/f4staging/f4blk_1408b0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cstdint>
#include <cmath>

// @f4 0x1408b6130
namespace f4m_1408b6130 {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float DAT_143724110;

struct NavMesh_FUN_1408b6130
{
    virtual void Unk00();
    virtual int GetID();
};

struct Location_FUN_1408b6130
{
    NavMesh_FUN_1408b6130* navmesh;
    unsigned short triangle;
    char pad0a[6];
    float x, y, z;
};

struct Parent_FUN_1408b6130
{
    void* navmesh;
    unsigned short triangle;
    char pad0a[6];
    unsigned int edge;
};

struct Node_FUN_1408b6130
{
    float cost;
    Location_FUN_1408b6130 location;
};

struct OpenNode_FUN_1408b6130
{
    char pad00[0x30];
    void* parentNavmesh;
    unsigned short parentTriangle;
    char pad3a[6];
    unsigned int parentEdge;
    char pad44[0xc];
    Node_FUN_1408b6130* parent;
};

struct Search_FUN_1408b6130;


struct Policy_FUN_1408b6130
{
    char pad00[0x18];
    float defaultCost;
};

float FUN_1411ec8d0(Policy_FUN_1408b6130* policy, Location_FUN_1408b6130* from, Location_FUN_1408b6130* to, Parent_FUN_1408b6130* edge, float distance);
OpenNode_FUN_1408b6130* FUN_140869890(Search_FUN_1408b6130* search, unsigned int key, Location_FUN_1408b6130* location, float cost, float distance);

struct Search_FUN_1408b6130
{
    char pad000[0x1e8];
    float goalX, goalY, goalZ;
    char pad1f4[0x4];
    Policy_FUN_1408b6130 policy;
};

void FUN_1408b6130(Search_FUN_1408b6130* self, Location_FUN_1408b6130* location, Parent_FUN_1408b6130* edge, Node_FUN_1408b6130* node, float scale)
{
    Location_FUN_1408b6130* target = &node->location;
    float dx = target->x - location->x;
    float dy = target->y - location->y;
    float dz = target->z - location->z;
    Policy_FUN_1408b6130* policy = &self->policy;
    float cost = FUN_1411ec8d0(policy, target, location, edge, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > DAT_143724110)
        cost = DAT_143724110;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = node->cost;
    unsigned int id = location->navmesh->GetID();
    unsigned int key = location->triangle | (id << 16);
    float gx = location->x - self->goalX;
    float gy = location->y - self->goalY;
    float gz = location->z - self->goalZ;
    OpenNode_FUN_1408b6130* open = FUN_140869890(self, key, location, base + cost * scale, sqrtf(gx * gx + gy * gy + gz * gz));
    if (open)
    {
        open->parent = node;
        open->parentNavmesh = edge->navmesh;
        open->parentTriangle = edge->triangle;
        open->parentEdge = edge->edge;
    }
}
}   // namespace f4m_1408b6130

// @f4 0x1408b6590
namespace f4m_1408b6590 {
struct _1408b6590_Vec3 { float x, y, z; };
struct _1408b6590_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1408b6590_Obj { _1408b6590_Vt* vtbl; };
struct _1408b6590_Src { _1408b6590_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1408b6590_Vec3 pos; };
struct _1408b6590_State {
    _1408b6590_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1408b6590_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1408b6590_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1408b6590 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1408b6590_Sub* p170;
    uint8_t pad178[0x70];
    _1408b6590_Vec3 target;
    void InitStartNode_1408b6590(_1408b6590_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1408b6590* self, uint32_t packed, _1408b6590_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1408b6590::InitStartNode_1408b6590(_1408b6590_Src* src, float arg3)
{
    _1408b6590_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1408b6590_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1408b6590_State st;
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
}   // namespace f4m_1408b6590

// @f4 0x1408b66e0
namespace f4m_1408b66e0 {
struct _1408b66e0_Vec3 { float x, y, z; };
struct _1408b66e0_Vt { void* f0; uint32_t (*GetType)(void*); };
struct _1408b66e0_Obj { _1408b66e0_Vt* vtbl; };
struct _1408b66e0_Src { _1408b66e0_Obj* q00; uint16_t w08; uint8_t pad0a[6]; _1408b66e0_Vec3 pos; };
struct _1408b66e0_State {
    _1408b66e0_Obj* q00; uint16_t w08, pad0a; uint32_t pad0c;
    _1408b66e0_Vec3 pos; uint32_t pad1c; float f20; uint16_t w24; uint8_t b26; uint8_t b27;
};
struct _1408b66e0_Sub {
    uint8_t pad00[0xc0];
    float fC0;
    uint8_t padc4[0x94];
    void* p158;
};
struct CombatNavmeshSearchT_1408b66e0 {
    uint8_t pad00[0x120];
    void* p120;
    uint8_t pad128[0x48];
    _1408b66e0_Sub* p170;
    uint8_t pad178[0x70];
    _1408b66e0_Vec3 target;
    void InitStartNode_1408b66e0(_1408b66e0_Src* src, float arg3);
};

extern "C" {
bool FUN_14086c350(void* obj, void* pos, float limit);
void* FUN_140869890(CombatNavmeshSearchT_1408b66e0* self, uint32_t packed, _1408b66e0_State* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT_1408b66e0::InitStartNode_1408b66e0(_1408b66e0_Src* src, float arg3)
{
    _1408b66e0_Sub* sub = this->p170;
    uint32_t hit = (sub->p158 && FUN_14086c350(sub->p158, &src->pos, sub->fC0)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    _1408b66e0_Obj* obj = src->q00;
    uint16_t w = src->w08;
    _1408b66e0_State st;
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
}   // namespace f4m_1408b66e0
