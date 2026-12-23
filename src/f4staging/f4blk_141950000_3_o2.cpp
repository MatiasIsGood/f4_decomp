// src/f4staging/f4blk_141950000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141953ea0
namespace f4m_141953ea0 {
namespace hkgpMeshBase { struct Triangle { Triangle* m_next; uint8_t m_data[0x48]; int m_partId; }; }
class hkgpMesh {
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);
    void removePartTriangles(int id);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkgpMeshBase::Triangle* m_triangles;   // 30 (list head)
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
    uint8_t unk88;
    bool m_hasPartIds;                     // 89
};

// src: PC_PDB_2019 0x141953ea0
void hkgpMesh::removePartTriangles(int id) {
    for (hkgpMeshBase::Triangle* t = m_triangles; t;) {
        hkgpMeshBase::Triangle* next = t->m_next;
        if (t->m_partId == id)
            removeTriangle(t);
        t = next;
    }
    m_hasPartIds = false;
}
}   // namespace f4m_141953ea0

// @f4 0x141953f10
namespace f4m_141953f10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* next;
        uint8_t unknown008[0x4C];
        int32_t plane;
    };
}

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* triangle);

    uint8_t unknown000[0x30];
    hkgpMeshBase::Triangle* planeTriangles;
    uint8_t unknown038[0x51];
    uint8_t unknown089;
};

void FUN_141953f10(hkgpMesh* object, int32_t plane)
{
    hkgpMeshBase::Triangle* triangle = object->planeTriangles;
    if (triangle != NULL)
    {
        while (triangle != NULL)
        {
            hkgpMeshBase::Triangle* next = triangle->next;
            if (triangle->plane == plane)
                object->removeTriangle(triangle);
            triangle = next;
        }
        object->unknown089 = (uint8_t)triangle;
    }
    else
    {
        object->unknown089 = 0;
    }
}
}   // namespace f4m_141953f10

// @f4 0x141953f80
namespace f4m_141953f80 {
void FUN_141953f80(int64_t argument1,int argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t *value2;

  value2 = *(uint64_t **)(argument1 + 0x30);
  while (value1 = value2, value1 != (uint64_t *)0x0) {
    value2 = (uint64_t *)*value1;
    if (*(int *)((int64_t)value1 + 0x54) == argument2) {
      *(uint32_t *)((int64_t)value1 + 0x54) = argument3;
    }
  }
  return;
}
}   // namespace f4m_141953f80

// @f4 0x141953fb0
namespace f4m_141953fb0 {
extern uint32_t DAT_145b07e70;
extern uint64_t DAT_145b07e68;
struct Edge_141953fb0 { uint64_t m_triangle; uint32_t m_index; };
extern Edge_141953fb0 DAT_145b07e60;
extern const __m128 DAT_143828580;
extern const __m128 DAT_143828660;
extern const __m128 DAT_143828460;

__declspec(align(16)) struct Vec4_141953fb0
{
    float x;                          
    float y;                          
    float z;                          
    float w;                          
};

struct Transform_141953fb0
{
    Vec4_141953fb0 col0;              
    Vec4_141953fb0 col1;              
    Vec4_141953fb0 col2;              
    Vec4_141953fb0 col3;              
};

struct VertexHolder_141953fb0
{
    uint8_t unk00[0x20];              
    Vec4_141953fb0 position;          
};

struct Triangle_141953fb0
{
    Triangle_141953fb0* next;         
    uint8_t unk08[0x08];              
    VertexHolder_141953fb0* vertexA;  
    VertexHolder_141953fb0* vertexB;  
    VertexHolder_141953fb0* vertexC;  
    uint8_t unk28[0x28];              
    int32_t classification;           
};

struct Mesh_141953fb0
{
    uint8_t unk00[0x30];              
    Triangle_141953fb0* triangles;    
    uint8_t unk38[0x51];              
    uint8_t flag89;                   
};

struct Location_141953fb0
{
    Vec4_141953fb0 field00;           
    Vec4_141953fb0 field10;           
    Vec4_141953fb0 field20;           
    Vec4_141953fb0 field30;           
    Vec4_141953fb0 field40;           
    Vec4_141953fb0 field50;           
    uint32_t field60;                 
    uint64_t field68;                 
    uint64_t field70;                 
};

void FUN_14194a560(const Mesh_141953fb0* mesh, const Vec4_141953fb0& point, Location_141953fb0& location, bool check);
void FUN_14194f540(Mesh_141953fb0* mesh, Triangle_141953fb0* triangle);

void FUN_141953fb0(Mesh_141953fb0* self, int classification, const Transform_141953fb0& transform,
                   const Mesh_141953fb0* other, bool check)
{
    Triangle_141953fb0* triangle = self->triangles;
    if (triangle != 0)
    {
        const bool input = check;
        Location_141953fb0 location;

        while (triangle != 0)
        {
            Triangle_141953fb0* next = triangle->next;
            if (triangle->classification == classification)
            {
                VertexHolder_141953fb0* vertexA = triangle->vertexA;
                VertexHolder_141953fb0* vertexB = triangle->vertexB;
                location.field60 = 0;
                __m128 bpos = _mm_load_ps(&vertexB->position.x);
                __m128 sum = _mm_add_ps(bpos, _mm_load_ps(&vertexA->position.x));
                Vec4_141953fb0 point;
                _mm_store_ps(&point.x, sum);
                __m128 cpos = _mm_load_ps(&triangle->vertexC->position.x);
                __m128 centroid = _mm_mul_ps(_mm_add_ps(cpos, sum), DAT_143828580);
                uint32_t flags = DAT_145b07e70;

                __m128 yv = _mm_shuffle_ps(centroid, centroid, 0x55);
                __m128 xv = _mm_shuffle_ps(centroid, centroid, 0x00);
                __m128 zv = _mm_shuffle_ps(centroid, centroid, 0xaa);
                __m128 transformed = _mm_mul_ps(yv, _mm_load_ps(&transform.col1.x));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(xv, _mm_load_ps(&transform.col0.x)));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(zv, _mm_load_ps(&transform.col2.x)));
                transformed = _mm_add_ps(transformed, _mm_load_ps(&transform.col3.x));
                _mm_store_ps(&point.x, transformed);

                if ((flags & 1) == 0)
                {
                    *(uint32_t*)&DAT_145b07e68 = 0;
                    DAT_145b07e70 = flags | 1;
                    DAT_145b07e60.m_triangle = 0;
                }
                uint64_t context = DAT_145b07e60.m_triangle;

                __m128 constant0 = DAT_143828660;
                __m128 constant1 = DAT_143828460;
                __m128 zero = _mm_setzero_ps();
                location.field68 = context;
                uint64_t extra = DAT_145b07e68;
                _mm_store_ps(&location.field00.x, zero);
                _mm_store_ps(&location.field10.x, zero);
                _mm_store_ps(&location.field20.x, zero);
                _mm_store_ps(&location.field40.x, constant0);
                _mm_store_ps(&location.field50.x, constant1);
                location.field70 = extra;

                FUN_14194a560(other, point, location, true);

                bool less = _mm_ucomilt_ss(_mm_load_ps(&location.field50.x), zero) != 0;
                if (less == input)
                    FUN_14194f540(self, triangle);
            }
            triangle = next;
        }
        self->flag89 = 0;
        return;
    }
    self->flag89 = 0;
}
}   // namespace f4m_141953fb0
