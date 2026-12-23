// src/f4staging/f4blk_141130000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141139160
namespace f4m_141139160 {
extern "C" {
int FUN_141138610(void* self);
}

struct _141139160_Vec3 {
    float x;
    float y;
    float z;
    _141139160_Vec3& operator+=(const _141139160_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _141139160_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _141139160_Mesh {
    uint8_t pad00[0x10];
    _141139160_Vec3* verts;
    uint8_t pad18[0x10];
    _141139160_Tri* tris;
};

struct _141139160_Item40 {
    _141139160_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _141139160_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _141139160_Item24 {
    _141139160_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _141139160_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_141139160_Array<_141139160_Item40>* arr, uint32_t idx, const _141139160_Item40* item);
void FUN_140876910(_141139160_Array<_141139160_Item24>* arr, uint32_t idx, const _141139160_Item24* item);
void FUN_140868d40(void* arr1a8, _141139160_Item40* item);
}

struct CombatPathingGoalPolicyFlank_141139160 {};
struct CombatPathingSearchPolicyFlank_141139160 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_141139160 {
    uint8_t pad000[0x178];
    _141139160_Array<_141139160_Item40> a178;
    _141139160_Array<_141139160_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0xa4];
    uint8_t flag;
    int UpdateSearchTunnel_141139160();
};

static inline uint32_t _141139160_Find(_141139160_Array<_141139160_Item24>* arr, uint16_t val) {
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
int CombatNavmeshSearchTunnel_141139160<T0, T1>::UpdateSearchTunnel_141139160() {
    int ret = FUN_141138610(this);
    if (this->flag) {
        _141139160_Array<_141139160_Item24>* p190 = &this->a190;
        _141139160_Array<_141139160_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _141139160_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _141139160_Item40* arr = p178->data_ptr();
            _141139160_Mesh* mesh = arr[idx].mesh;
            const _141139160_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _141139160_Vec3* verts = mesh->verts;
            _141139160_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _141139160_Item40 tmp;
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
                    _141139160_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _141139160_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_141139160<CombatPathingGoalPolicyFlank_141139160, CombatPathingSearchPolicyFlank_141139160>::UpdateSearchTunnel_141139160();
}   // namespace f4m_141139160

// @f4 0x1411393b0
namespace f4m_1411393b0 {
extern "C" {
int FUN_141138c30(void* self);
}

struct _1411393b0_Vec3 {
    float x;
    float y;
    float z;
    _1411393b0_Vec3& operator+=(const _1411393b0_Vec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct _1411393b0_Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct _1411393b0_Mesh {
    uint8_t pad00[0x10];
    _1411393b0_Vec3* verts;
    uint8_t pad18[0x10];
    _1411393b0_Tri* tris;
};

struct _1411393b0_Item40 {
    _1411393b0_Mesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    _1411393b0_Vec3 pos;
    float f1c;
    float f20;
    uint16_t u24;
    uint8_t b26;
    uint8_t b27;
};

struct _1411393b0_Item24 {
    _1411393b0_Mesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct _1411393b0_Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void FUN_1408769a0(_1411393b0_Array<_1411393b0_Item40>* arr, uint32_t idx, const _1411393b0_Item40* item);
void FUN_140876910(_1411393b0_Array<_1411393b0_Item24>* arr, uint32_t idx, const _1411393b0_Item24* item);
void FUN_140868d40(void* arr1a8, _1411393b0_Item40* item);
}

struct CombatPathingGoalPolicyFlankDistant_1411393b0 {};
struct CombatPathingSearchPolicyStandard_1411393b0 {};
template <class T0, class T1>
struct CombatNavmeshSearchTunnel_1411393b0 {
    uint8_t pad000[0x178];
    _1411393b0_Array<_1411393b0_Item40> a178;
    _1411393b0_Array<_1411393b0_Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x54];
    uint8_t flag;
    int UpdateSearchTunnel_1411393b0();
};

static inline uint32_t _1411393b0_Find(_1411393b0_Array<_1411393b0_Item24>* arr, uint16_t val) {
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
int CombatNavmeshSearchTunnel_1411393b0<T0, T1>::UpdateSearchTunnel_1411393b0() {
    int ret = FUN_141138c30(this);
    if (this->flag) {
        _1411393b0_Array<_1411393b0_Item24>* p190 = &this->a190;
        _1411393b0_Array<_1411393b0_Item40>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = _1411393b0_Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            _1411393b0_Item40* arr = p178->data_ptr();
            _1411393b0_Mesh* mesh = arr[idx].mesh;
            const _1411393b0_Tri& tri = mesh->tris[arr[idx].triIdx];
            const _1411393b0_Vec3* verts = mesh->verts;
            _1411393b0_Vec3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].pos.x != cx || arr[0].pos.y != cy || arr[0].pos.z != cz)) {
                {
                    _1411393b0_Item40 tmp;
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
                    _1411393b0_Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    FUN_140876910(p190, 0, &tmp2);
                }
                FUN_140868d40(p1a8, p178->data_ptr());
                idx = 1;
            }
            _1411393b0_Item40* elem = &p178->data_ptr()[idx];
            elem->pos.x = cx;
            elem->pos.y = cy;
            elem->pos.z = cz;
            FUN_140868d40(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel_1411393b0<CombatPathingGoalPolicyFlankDistant_1411393b0, CombatPathingSearchPolicyStandard_1411393b0>::UpdateSearchTunnel_1411393b0();
}   // namespace f4m_1411393b0
