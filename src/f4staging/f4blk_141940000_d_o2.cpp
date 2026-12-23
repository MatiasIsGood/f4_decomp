// src/f4staging/f4blk_141940000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194d350
namespace f4m_14194d350 {
struct hkgpMesh_VertexBlock {
    char pad_00[0xe08];
    hkgpMesh_VertexBlock* m_prev;
    hkgpMesh_VertexBlock* m_next;
    int m_used;
    int m_pad;
};

struct hkgpMesh_Vertex {
    hkgpMesh_Vertex* m_next;
    hkgpMesh_Vertex* m_prev;
    char pad_10[0x30];
    hkVector4f m_pos;
    char pad_50[0x10];
    hkgpMesh_VertexBlock* m_block;
};

struct hkgpMesh_Triangle {
    hkgpMesh_Triangle* m_next;
    hkgpMesh_Triangle* m_prev;
    hkgpMesh_Vertex* m_v[3];
};

class hkgpMesh {
public:
    char pad_00[0x10];
    hkgpMesh_VertexBlock* m_blocks;
    hkgpMesh_Vertex* m_vertices;
    int m_numVertices;
    char pad_24[0xc];
    hkgpMesh_Triangle* m_triangles;

    void invalidateConvexHull();
    int removeUnusedVertices();
};

int hkgpMesh::removeUnusedVertices() {
    int removed = 0;
    for (hkgpMesh_Vertex* v = m_vertices; v; v = v->m_next) {
        hkSimdFloat32 zero;
        zero.setZero();
        v->m_pos.setComponent<0>(zero);
    }
    for (hkgpMesh_Triangle* t = m_triangles; t; t = t->m_next) {
        t->m_v[0]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[1]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[2]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    hkgpMesh_Vertex* v = m_vertices;
    while (v) {
        hkgpMesh_Vertex* cur = v;
        v = v->m_next;
        if (cur->m_pos.getComponent<0>().isEqualZero()) {
            hkgpMesh_Vertex* next = cur->m_next;
            hkgpMesh_Vertex* prev = cur->m_prev;
            if (next) {
                next->m_prev = prev;
            }
            if (prev) {
                prev->m_next = next;
            } else {
                m_vertices = next;
            }
            --m_numVertices;
            hkgpMesh_VertexBlock* blk = cur->m_block;
            if (--blk->m_used == 0) {
                if (blk->m_prev) {
                    blk->m_prev->m_next = blk->m_next;
                } else {
                    m_blocks = blk->m_next;
                }
                if (blk->m_next) {
                    blk->m_next->m_prev = blk->m_prev;
                }
                hkContainerHeapAllocator().get(blk).blockFree(blk, 0xe20);
            }
            ++removed;
        }
    }
    if (removed) {
        invalidateConvexHull();
    }
    return removed;
}
}   // namespace f4m_14194d350

// @f4 0x14194d880
namespace f4m_14194d880 {
void FUN_14194d880(int64_t argument1,uint32_t argument2)
{
  uint64_t *value1;

  for (value1 = *(uint64_t **)(argument1 + 0x18); value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    *(uint32_t *)((int64_t)value1 + 0x54) = argument2;
  }
  return;
}
}   // namespace f4m_14194d880

// @f4 0x14194d8b0
namespace f4m_14194d8b0 {
struct Target_14194d8b0 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0C;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1C;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
    uint32_t value;  
};

struct Node_14194d8b0 {
    Node_14194d8b0* next;       
    void* unk08;                
    Target_14194d8b0* targetA;  
    Target_14194d8b0* targetB;  
    Target_14194d8b0* targetC;  
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    void* unk48;                
    uint32_t flags;             
};

struct Owner_14194d8b0 {
    void* unk00;               
    void* unk08;               
    void* unk10;               
    void* unk18;               
    void* unk20;               
    void* unk28;               
    Node_14194d8b0* head;      
};

void FUN_14194d8b0(Owner_14194d8b0* owner)
{
    Node_14194d8b0* node = owner->head;
    while (node != 0)
    {
        node->targetA->value = node->flags | 0x3f000000;
        node->targetB->value = node->flags | 0x3f000000;
        node->targetC->value = node->flags | 0x3f000000;
        node = node->next;
    }
}
}   // namespace f4m_14194d8b0
