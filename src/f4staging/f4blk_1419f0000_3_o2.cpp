// src/f4staging/f4blk_1419f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419f3af0
namespace f4m_1419f3af0 {
int64_t FUN_1419f3af0(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;
  int64_t value4;

  value1 = *argument2;
  value4 = (int64_t)(int)argument2[1];
  value2 = *(int64_t *)
           (*(int64_t *)(argument1 + 0x100) + 0x10 +
           (value4 + (int64_t)*(int *)(value1 + 0x40) * 8) * 8);
  if ((value2 == 0) &&
     (value3 = *(uint64_t *)(value1 + 0x28 + value4 * 8) & 0xfffffffffffffffc, value3 != 0)) {
    value2 = *(int64_t *)
             (*(int64_t *)(argument1 + 0x100) + 0x10 +
             ((uint64_t)(*(uint32_t *)(value1 + 0x28 + value4 * 8) & 3) +
             (int64_t)*(int *)(value3 + 0x40) * 8) * 8);
  }
  return value2;
}
}   // namespace f4m_1419f3af0

// @f4 0x1419f3b40
namespace f4m_1419f3b40 {
struct Edge
{
    void* m0;
    int m8;
    int m_c;
};

struct EdgeInfo
{
    void* m0;
    void* m8;
};

struct MeshThing
{
    uint8_t pad0[0x40];
    int m40;
};

struct ThisThing
{
    uint8_t pad0[0x100];
    void* m100;
};

void FUN_1419f3b40(ThisThing* apArg1, Edge* apArg2, EdgeInfo* apArg3)
{
    if (apArg3 != 0)
    {
        *apArg3 = *(EdgeInfo*)apArg2;
    }
    __int64 m40 = *(int*)((uint8_t*)apArg2->m0 + 0x40);
    __int64 m8 = apArg2->m8;
    __int64 index = m40 * 8 + m8;
    ((void**)((uint8_t*)apArg1->m100 + 0x10))[index] = apArg3;

    void* element = (uint8_t*)apArg2->m0 + (__int64)apArg2->m8 * 8;
    unsigned __int64 qword = *(unsigned __int64*)((uint8_t*)element + 0x28);
    if ((qword & 0xfffffffffffffffc) != 0)
    {
        MeshThing* ptr = (MeshThing*)(qword & 0xfffffffffffffffc);
        int flags = *(int*)((uint8_t*)element + 0x28) & 3;
        ((void**)((uint8_t*)apArg1->m100 + 0x10))[ptr->m40 * 8 + flags] = 0;
    }
}
}   // namespace f4m_1419f3b40

// @f4 0x1419f3bb0
namespace f4m_1419f3bb0 {
struct PtrArray_1419f5d30;

struct Object_1419f3bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t unk28;
    int32_t unk2c;
};

struct PtrArray_1419f3bb0 {
    Object_1419f3bb0** items;   
    int32_t size;              
    uint32_t sizeAndFlags;     
};

struct Pool_1419f3bb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Owner_1419f3bb0 {
    uint8_t unk000[0x120];
    Pool_1419f3bb0 pool;       
    uint8_t unk150pad[0x150 - 0x120 - 0x20];
    PtrArray_1419f3bb0 array;  
    uint32_t unk158;
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,PtrArray_1419f5d30*,int32_t);
void FUN_1419f6930(Pool_1419f3bb0* pool, int32_t index);

void FUN_1419f3bb0(Owner_1419f3bb0* owner, Object_1419f3bb0* entry)
{
    if (entry == 0)
        return;

    if (entry->unk2c != -1)
        return;

    entry->unk2c = owner->array.size;

    PtrArray_1419f3bb0* array = &owner->array;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (PtrArray_1419f5d30*)array, 8);

    array->items[array->size] = entry;
    ++array->size;

    int32_t index = entry->unk28;
    if (index != 0)
    {
        Pool_1419f3bb0* pool = &owner->pool;
        FUN_1419f6930(pool, index);
        uint32_t freeHead = pool->unk18;
        uint64_t* slot = (uint64_t*)pool->unk00;
        *(uint32_t*)((uint8_t*)slot + index * 24 + 0x10) = freeHead;
        --pool->unk10;
        pool->unk18 = index;
        entry->unk28 = 0;
    }
}
}   // namespace f4m_1419f3bb0

// @f4 0x1419f3c80
namespace f4m_1419f3c80 {
template <class T>
inline void copyElements(T* dst, const T* src, int count)
{
    int n = count; while (n > 0) { *dst++ = *src++; --n; }
}

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& back() { return m_data[m_size - 1]; }

    void removeAt(int i)
    {
        m_size--;
        if (m_size != i)
        {
            copyElements(m_data + i, m_data + m_size, 1);
        }
    }
};

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        uint64_t m_edge[2];
        float m_vertex[4];
        float m_error;
        int m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };

    uint8_t m_config[80];
    void* m_cstMetric;
    void* m_geometry;
    uint8_t m_topology[144];
    hkArrayBase<void*> m_vertices;
    hkArrayBase<void*> m_triangles;
    hkArrayBase<void*> m_edgesStorage;
    uint8_t m_edgesTree[48];
    hkArrayBase<EdgeInfo*> m_invalidEdges;

    void removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo);
};

// src: PC_PDB_2019 0x1419f3c80
void hkgpCgoInternal::removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo)
{
    if (edgeInfo->m_invalidIndex != -1)
    {
        m_invalidEdges.back()->m_invalidIndex = edgeInfo->m_invalidIndex;
        m_invalidEdges.removeAt(edgeInfo->m_invalidIndex);
        edgeInfo->m_invalidIndex = -1;
    }
}
}   // namespace f4m_1419f3c80

// @f4 0x1419f3ce0
namespace f4m_1419f3ce0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkgpCgoInternal;
struct Object2;

struct hkgpCgoInternal
{
    void getRing(int v0, int v1, void* ring) const;
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1419f4660(void*, void*, void*);

// src: PC_PDB_2019 0x1419f3ce0
void hkgpCgoInternal::getRing(int v0, int v1, void* ring) const
{
    FUN_1419f4660((uint8_t*)&this->mf0->m10 + ((__int64)v0 << 6), (uint8_t*)&this->mf0->m10 + ((__int64)v1 << 6), ring);
}
}   // namespace f4m_1419f3ce0
