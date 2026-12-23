// src/f4staging/f4blk_140290000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14029b0b0
namespace f4m_14029b0b0 {
struct Vec3_14029b0b0
{
    float x;
    float y;
    float z;

    Vec3_14029b0b0& operator=(const Vec3_14029b0b0& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Vec4_14029b0b0
{
    float x;
    float y;
    float z;
    float w;
};

// One input vertex of a triangle.
struct Vertex_14029b0b0
{
    Vec4_14029b0b0 vectorA;             // 0x00
    Vec4_14029b0b0 vectorB;             // 0x10
    Vec3_14029b0b0 point0;              // 0x20
    char pad2C[0x30 - 0x2C];
    Vec3_14029b0b0 point1;              // 0x30
    char pad3C[0x40 - 0x3C];
    Vec3_14029b0b0 point2;              // 0x40
    char pad4C[0x50 - 0x4C];
    Vec3_14029b0b0 point3;              // 0x50
    char pad5C[0x60 - 0x5C];
    unsigned __int64 value60;           // 0x60
    char pad68[0x80 - 0x68];
    unsigned char color[4];             // 0x80
    char pad84[0x90 - 0x84];
    unsigned short key;                 // 0x90
    char pad92[0xA0 - 0x92];
    unsigned short slot;                // 0xA0
    char padA2[0xB0 - 0xA2];
    unsigned int valueB0;               // 0xB0
};

// Vertex and index storage for up to 0x800 vertices, one array per attribute.
struct TriangleBatch_14029b0b0
{
    Vec3_14029b0b0 points[4][0x800];    // 0x000000
    unsigned __int64 values[0x800];     // 0x018000
    char pad1C000[0x20000 - 0x1C000];
    Vec4_14029b0b0 vectors[2][0x800];   // 0x020000
    unsigned char colors[0x800][4];     // 0x030000
    unsigned int extras[0x800];         // 0x032000
    unsigned short indices[0x1800];     // 0x034000
    unsigned short keys[0x800];         // 0x037000
    char pad38000[0x346000 - 0x38000];
    unsigned short triangleTags[0x800]; // 0x346000
    unsigned short indexCount;          // 0x347000
    unsigned short vertexCount;         // 0x347002
};

void FUN_14029b0b0(Vertex_14029b0b0* first, Vertex_14029b0b0* second, Vertex_14029b0b0* third,
                   TriangleBatch_14029b0b0* batch, unsigned char tag)
{
    unsigned short foundThird = 0xFFFF;
    unsigned short foundSecond = 0xFFFF;
    unsigned short foundFirst = 0xFFFF;
    for (unsigned short i = 0; i < batch->vertexCount; ++i)
    {
        if (first->key != 0xFFFF && batch->keys[i] == first->key)
            foundFirst = i;
        else if (first->slot != 0xFFFF)
            foundFirst = first->slot;

        if (second->key != 0xFFFF && batch->keys[i] == second->key)
            foundSecond = i;
        else if (second->slot != 0xFFFF)
            foundSecond = second->slot;

        if (third->key != 0xFFFF && batch->keys[i] == third->key)
            foundThird = i;
        else if (third->slot != 0xFFFF)
            foundThird = third->slot;
    }

    if (foundFirst != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundFirst;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = first->point0;
        batch->points[1][batch->vertexCount] = first->point1;
        batch->points[2][batch->vertexCount] = first->point2;
        batch->points[3][batch->vertexCount] = first->point3;
        batch->vectors[0][batch->vertexCount] = first->vectorA;
        batch->values[batch->vertexCount] = first->value60;
        batch->vectors[1][batch->vertexCount] = first->vectorB;
        batch->colors[batch->vertexCount][0] = first->color[0];
        batch->colors[batch->vertexCount][1] = first->color[1];
        batch->colors[batch->vertexCount][2] = first->color[2];
        batch->colors[batch->vertexCount][3] = first->color[3];
        batch->extras[batch->vertexCount] = first->valueB0;
        batch->keys[batch->vertexCount] = first->key;
        first->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = first->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundSecond != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundSecond;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = second->point0;
        batch->points[1][batch->vertexCount] = second->point1;
        batch->points[2][batch->vertexCount] = second->point2;
        batch->points[3][batch->vertexCount] = second->point3;
        batch->vectors[0][batch->vertexCount] = second->vectorA;
        batch->values[batch->vertexCount] = second->value60;
        batch->vectors[1][batch->vertexCount] = second->vectorB;
        batch->colors[batch->vertexCount][0] = second->color[0];
        batch->colors[batch->vertexCount][1] = second->color[1];
        batch->colors[batch->vertexCount][2] = second->color[2];
        batch->colors[batch->vertexCount][3] = second->color[3];
        batch->extras[batch->vertexCount] = second->valueB0;
        batch->keys[batch->vertexCount] = second->key;
        second->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = second->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    if (foundThird != 0xFFFF)
    {
        batch->indices[batch->indexCount] = foundThird;
    }
    else if (batch->vertexCount < 0x800)
    {
        batch->points[0][batch->vertexCount] = third->point0;
        batch->points[1][batch->vertexCount] = third->point1;
        batch->points[2][batch->vertexCount] = third->point2;
        batch->points[3][batch->vertexCount] = third->point3;
        batch->vectors[0][batch->vertexCount] = third->vectorA;
        batch->values[batch->vertexCount] = third->value60;
        batch->vectors[1][batch->vertexCount] = third->vectorB;
        batch->colors[batch->vertexCount][0] = third->color[0];
        batch->colors[batch->vertexCount][1] = third->color[1];
        batch->colors[batch->vertexCount][2] = third->color[2];
        batch->colors[batch->vertexCount][3] = third->color[3];
        batch->extras[batch->vertexCount] = third->valueB0;
        batch->keys[batch->vertexCount] = third->key;
        third->slot = batch->vertexCount;
        batch->indices[batch->indexCount] = third->slot;
        ++batch->vertexCount;
    }
    ++batch->indexCount;

    batch->triangleTags[batch->indexCount / 3 - 1] = tag;
}
}   // namespace f4m_14029b0b0
