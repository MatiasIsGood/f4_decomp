// src/f4staging/f4blk_142550000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14255fdb0
namespace f4m_14255fdb0 {
extern "C" void FUN_1424ad540(void* self, const float* vec);

extern "C" void FUN_14255fdb0(void* self, const float* vec)
{
    float tmp[3];
    tmp[0] = vec[0];
    tmp[1] = vec[1];
    tmp[2] = vec[2];
    FUN_1424ad540(self, tmp);
}
}   // namespace f4m_14255fdb0

// @f4 0x14255fe30
namespace f4m_14255fe30 {
struct Triangle {
    uint8_t pad00[6];
    uint16_t neighbor[3];
    uint8_t pad0c[4];
    uint32_t flags;
    uint8_t pad14[4];
};

struct Mesh {
    uint8_t pad00[0x28];
    Triangle* triangles;
    uint8_t pad30[8];
    uint32_t count;
};

bool FUN_14255fe30(Mesh* mesh, uint16_t index, uint32_t edge, uint16_t* outIndex, uint32_t* outEdge)
{
    *outIndex = 0xffff;
    *outEdge = 0xffffffff;
    Triangle* tris = mesh->triangles;
    Triangle* tri = &tris[index];
    if (!(tri->flags & (1 << edge))) {
        uint16_t other = tri->neighbor[edge];
        if (other != 0xffff && other < mesh->count) {
            Triangle* n = &tris[other];
            if (n) {
                for (int32_t i = 0; i < 3; ++i) {
                    if (!(n->flags & (1 << i)) && n->neighbor[i] == index) {
                        *outIndex = other;
                        *outEdge = i;
                        break;
                    }
                }
            }
        }
    }
    if (*outIndex != 0xffff && *outEdge != 0xffffffff)
        return true;
    return false;
}
}   // namespace f4m_14255fe30

// @f4 0x14255ff70
namespace f4m_14255ff70 {
extern "C" void FUN_1424ae760(void* self, uint16_t a, uint32_t b, uint32_t c);
extern "C" void FUN_1424ae840(void* self, uint16_t a, uint32_t b);

struct Param_14255ff70 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" int FUN_14255ff70(void** self, Param_14255ff70* param, uint16_t value)
{
    void* obj = *self;
    if (value != 0xFFFF) {
        FUN_1424ae760(obj, param->unk08, param->unk10, value);
        return 1;
    }
    FUN_1424ae840(obj, param->unk08, param->unk10);
    return 1;
}
}   // namespace f4m_14255ff70

// @f4 0x14255ffd0
namespace f4m_14255ffd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x118];
    Object3* m118; // +0x118
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char FUN_140744980(void*, void*, int, void*, void*, void*);
void FUN_140747c70(void*);
void FUN_141b107a0(void*, int, int);

int FUN_14255ffd0(Object* apArg1, unsigned short apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    Object4* value = (Object4*)&apArg1->m0->m118->m8;
    FUN_141b107a0(&tmp, apArg2, 0);
    int value2 = tmp;
    if ((FUN_140744980(value, value->m20, tmp, &apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_140747c70(value);
        } while ((FUN_140744980(value, value->m20, value2, &apArg2, apArg3, &tmp2)) == 0);
    }
    return 1;
}
}   // namespace f4m_14255ffd0
