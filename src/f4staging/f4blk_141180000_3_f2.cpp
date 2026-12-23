// src/f4staging/f4blk_141180000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141183450
namespace f4m_141183450 {
extern "C" {
int FUN_141182990(void* self);
}

struct _141183450_Vec3 {
    float x;
    float y;
    float z;
    _141183450_Vec3& operator+=(const _141183450_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _141183450_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _141183450_Mesh {
    uint8_t pad00[0x10];
    _141183450_Vec3* verts;
    uint8_t pad18[0x10];
    _141183450_Tri* tris;
};

struct _141183450_Item40 {
    _141183450_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _141183450_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _141183450_Item24 {
    _141183450_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _141183450_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_141183450_Array<_141183450_Item40>* arr, uint32_t idx, const _141183450_Item40* item);
void FUN_140876910(_141183450_Array<_141183450_Item24>* arr, uint32_t idx, const _141183450_Item24* item);
void FUN_140868d40(void* arr1a8, _141183450_Item40* item);
}

struct CombatPathingGoalPolicyFindValidLocation_141183450 {};
struct CombatPathingSearchPolicyStandard_141183450 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_141183450 {
    uint8_t pad000[0x178];
    _141183450_Array<_141183450_Item40> a178;
    _141183450_Array<_141183450_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x44];
    uint8_t flag;
    int UpdateSearchTunnel_141183450();
};

static inline uint32_t _141183450_Find(_141183450_Array<_141183450_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_141183450<T0, T1>::UpdateSearchTunnel_141183450() {
    int ret = FUN_141182990(this);
    if (this->flag) {
        _141183450_Array<_141183450_Item24>* p190 = &this->a190;
        _141183450_Array<_141183450_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _141183450_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _141183450_Item40* arr = p178->data_ptr();
            _141183450_Mesh* mesh = arr[idx].mesh;
            const _141183450_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _141183450_Vec3* verts = mesh->verts;
            _141183450_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _141183450_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    FUN_1408769a0(p178, 0, &tmp);
                }
                {
                    _141183450_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _141183450_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_141183450<CombatPathingGoalPolicyFindValidLocation_141183450, CombatPathingSearchPolicyStandard_141183450>::UpdateSearchTunnel_141183450();
}   // namespace f4m_141183450

// @f4 0x1411836a0
namespace f4m_1411836a0 {
extern "C" {
int FUN_141182ef0(void* self);
}

struct _1411836a0_Vec3 {
    float x;
    float y;
    float z;
    _1411836a0_Vec3& operator+=(const _1411836a0_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411836a0_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411836a0_Mesh {
    uint8_t pad00[0x10];
    _1411836a0_Vec3* verts;
    uint8_t pad18[0x10];
    _1411836a0_Tri* tris;
};

struct _1411836a0_Item40 {
    _1411836a0_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411836a0_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411836a0_Item24 {
    _1411836a0_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411836a0_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_1411836a0_Array<_1411836a0_Item40>* arr, uint32_t idx, const _1411836a0_Item40* item);
void FUN_140876910(_1411836a0_Array<_1411836a0_Item24>* arr, uint32_t idx, const _1411836a0_Item24* item);
void FUN_140868d40(void* arr1a8, _1411836a0_Item40* item);
}

struct CombatPathingGoalPolicyReturnToCombatArea_1411836a0 {};
struct CombatPathingSearchPolicyStandard_1411836a0 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411836a0 {
    uint8_t pad000[0x178];
    _1411836a0_Array<_1411836a0_Item40> a178;
    _1411836a0_Array<_1411836a0_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x6c];
    uint8_t flag;
    int UpdateSearchTunnel_1411836a0();
};

static inline uint32_t _1411836a0_Find(_1411836a0_Array<_1411836a0_Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel_1411836a0<T0, T1>::UpdateSearchTunnel_1411836a0() {
    int ret = FUN_141182ef0(this);
    if (this->flag) {
        _1411836a0_Array<_1411836a0_Item24>* p190 = &this->a190;
        _1411836a0_Array<_1411836a0_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411836a0_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411836a0_Item40* arr = p178->data_ptr();
            _1411836a0_Mesh* mesh = arr[idx].mesh;
            const _1411836a0_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411836a0_Vec3* verts = mesh->verts;
            _1411836a0_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411836a0_Item40 tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.pos = arr[0].pos;
                    tmp.f20 = arr[0].f20;
                    tmp.u24 = arr[0].u24;
                    tmp.b26 = arr[0].b26;
                    tmp.b27 = arr[0].b27;
                    FUN_1408769a0(p178, 0, &tmp);
                }
                {
                    _1411836a0_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411836a0_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411836a0<CombatPathingGoalPolicyReturnToCombatArea_1411836a0, CombatPathingSearchPolicyStandard_1411836a0>::UpdateSearchTunnel_1411836a0();
}   // namespace f4m_1411836a0
