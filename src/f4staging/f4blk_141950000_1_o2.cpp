// src/f4staging/f4blk_141950000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141951420
namespace f4m_141951420 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void FUN_141951420(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951420

// @f4 0x141951430
namespace f4m_141951430 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void FUN_141951430(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951430

// @f4 0x141951440
namespace f4m_141951440 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void FUN_141951440(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951440

// @f4 0x141951450
namespace f4m_141951450 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void FUN_141951450(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace f4m_141951450

// @f4 0x141951460
namespace f4m_141951460 {
struct StringBuilder_141951460
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    char text[0x200];           
};

extern const char DAT_142c4c16c[];

int FUN_1419668f0(void* object, bool flag);
void FUN_1416de070(StringBuilder_141951460* builder, char* buffer, uint32_t capacity);
StringBuilder_141951460* FUN_14174d030(StringBuilder_141951460* message, const char* text);
StringBuilder_141951460* FUN_14174d100(StringBuilder_141951460* message, int value);
int FUN_1416de030(uint32_t id, char* message, const char* file, uint32_t line);
void FUN_1416de130(StringBuilder_141951460* builder);

bool FUN_141951460(void* object, bool verbose)
{
    int result = FUN_1419668f0(object, true);
    if (verbose && result)
    {
        StringBuilder_141951460 builder;
        FUN_1416de070(&builder, builder.text, 0x200);
        FUN_14174d030(FUN_14174d100(FUN_14174d030(&builder, "Invalid mesh topology ("), result), DAT_142c4c16c);
        if (FUN_1416de030(0x4c5c2afa, builder.text, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0x98a))
            __debugbreak();
        FUN_1416de130(&builder);
    }
    return result == 0;
}
}   // namespace f4m_141951460

// @f4 0x141951650
namespace f4m_141951650 {
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        inline hkUlong uid() const
        {
            return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index);
        }

        inline int nextIndex() const
        {
            return static_cast<int>((static_cast<hkInt64>(9) >> (m_index * 2)) & 3);
        }

        inline Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        inline Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex()];
        }
    };
};

class hkgpMesh
{
public:
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);
};

// src: PC_PDB_2019 0x141951650
void hkgpMesh::bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges)
{
    for (int i = 0; i < edges.getSize(); ++i)
    {
        for (int j = i + 1; j < edges.getSize(); ++j)
        {
            const hkgpMeshBase::Edge& ei = edges[i];
            const hkgpMeshBase::Edge& ej = edges[j];
            bool bound = false;
            if (!ej.m_triangle || (ei.start() == ej.end() && ei.end() == ej.start()))
            {
                ei.m_triangle->m_links[ei.m_index] = ej.uid();
                if (ej.m_triangle)
                {
                    ej.m_triangle->m_links[ej.m_index] = ei.uid();
                }
                bound = true;
            }
            if (bound)
            {
                edges.removeAt(j);
                edges.removeAt(i);
                --i;
                break;
            }
        }
    }
}
}   // namespace f4m_141951650
