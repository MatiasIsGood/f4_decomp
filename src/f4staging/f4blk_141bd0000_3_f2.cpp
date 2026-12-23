// src/f4staging/f4blk_141bd0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bd3460
namespace f4m_141bd3460 {
// Two arrays that belong to the same object: an array of 16-bit indexes, which this reorders, and
// the array of values the indexes point at, which this only ever reads.  The indexes are the only
// thing that moves.
struct IndexSorter
{
    char pad0000[0x18];           // 0x00
    unsigned short* indexes;      // 0x18
    char pad0020[0x18];           // 0x20
    float* values;                // 0x38
};

// One partition of [begin, end] around the value of the first index, then the same again on the
// nearer half; the further half is left to this function's own loop, so only the smaller side is
// ever short of a stack frame.
void FUN_141bd3460(IndexSorter* sorter, int begin, int end)
{
    int left = begin;
    int right = end;

    for (;;)
    {
        int lo = left;
        int hi = right;
        unsigned short pivot = sorter->indexes[(unsigned int)left];
        float pivotValue = sorter->values[pivot];

        while (left < right)
        {
            // Everything from here to the end of the step works through the index array as one
            // value: the scan that finds the element to move, and the placement it makes.
            while (pivotValue >= sorter->values[sorter->indexes[(unsigned int)right]] &&
                   left < right)
            {
                --right;
            }

            if (left != right)
            {
                unsigned short* slots = sorter->indexes;
                slots[(unsigned int)left] = slots[(unsigned int)right];
                ++left;
            }

            unsigned short* slots = sorter->indexes;

            while (pivotValue <= sorter->values[slots[(unsigned int)left]] && left < right)
            {
                ++left;
            }

            if (left != right)
            {
                slots[(unsigned int)right] = slots[(unsigned int)left];
                --right;
            }
        }

        right = hi;
        sorter->indexes[(unsigned int)left] = pivot;

        if (lo < left)
        {
            FUN_141bd3460(sorter, lo, left - 1);
        }

        if (hi <= left)
        {
            return;
        }

        ++left;
    }
}
}   // namespace f4m_141bd3460

// @f4 0x141bd3f30
namespace f4m_141bd3f30 {
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct Matrix{float elements[12];};
struct Rotation{float w,x,y,z;void FUN_1401a27b0(Matrix&);};
struct Mesh{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028;Matrix rotation;Point position;float scale;};
struct Node{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Mesh** children;};
struct Data{unsigned long long unk000; unsigned long long unk008;unsigned unk10;unsigned short active,unk16;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028;Rotation* rotations;Point* positions;unsigned long long unk40;float* sizes;float* radii;unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;Node* node;void FUN_141bd3f30();};
void Data::FUN_141bd3f30(){for(unsigned i=0;i<active;++i){Mesh* mesh=node->children[i];if(mesh){mesh->position=positions[i];if(rotations)rotations[i].FUN_1401a27b0(mesh->rotation);mesh->scale=fabsf(sizes[i]*radii[i]);}}}
}   // namespace f4m_141bd3f30
