// src/f4staging/f4blk_140030000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"

// @f4 0x140031d60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140031d60 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned - one entry of a race's animation sub-graph list
struct SubGraphNode
{
    char pad_00[0x18];
    unsigned int startIndex;
    char pad_1c[0x54];
};

// src: reasoned - the nodes and their sorted index table
struct SubGraphData
{
    BSTArray<SubGraphNode, BSTArrayHeapAllocator> nodes;
    BSTArray<unsigned int, BSTArrayHeapAllocator> nodeIndices;
};

class RaceSubGraphData
{
public:
    SubGraphData SubGraphDataArrayA[10];
    char pad_1e0[0x20];

    void InitializeData();
};

extern "C"
{
    unsigned int FUN_1400333c0(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
    void FUN_140033510(BSTArray<SubGraphNode, BSTArrayHeapAllocator>& nodes, bool& descending,
        unsigned int first, unsigned int last);
}

// src: PC_PDB_2019 0x140031d60
void RaceSubGraphData::InitializeData()
{
    for (SubGraphData* graph = SubGraphDataArrayA; graph != SubGraphDataArrayA + 10; ++graph)
    {
        unsigned int count = graph->nodes.size;
        struct SortOrder { bool descending; } order = {};
        if (count > 1)
        {
            unsigned int last = --count;
            if (last != 0)
            {
                unsigned int pivot = FUN_1400333c0(graph->nodes, order.descending, 0, last);
                if (pivot != 0)
                    FUN_140033510(graph->nodes, order.descending, 0, pivot - 1);
                if (pivot < graph->nodes.size - 1)
                    FUN_140033510(graph->nodes, order.descending, pivot + 1, last);
            }
        }

        if (graph->nodes.size != 0)
        {
            unsigned int startIndex = static_cast<SubGraphNode*>(graph->nodes.data)[0].startIndex;
            if (graph->nodeIndices.data != 0)
            {
                graph->nodeIndices.Deallocate();
                graph->nodeIndices.size = 0;
            }
            unsigned int capacity = graph->nodeIndices.capacity;
            unsigned int indexCount = startIndex + 1;
            unsigned int newCapacity = indexCount + graph->nodeIndices.size;
            if (graph->nodeIndices.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&graph->nodeIndices),
                capacity, newCapacity, sizeof(unsigned int)))
            {
                unsigned int* index = static_cast<unsigned int*>(graph->nodeIndices.data) + graph->nodeIndices.size;
                if (indexCount != 0)
                {
                    for (__int64 i = indexCount; i != 0; --i)
                    {
                        if (index != 0)
                            *index = 0xFFFFFFFF;
                        ++index;
                    }
                }
                graph->nodeIndices.size += indexCount;
            }
            for (unsigned int j = 0; j < graph->nodes.size; ++j)
            {
                if (indexCount == 0)
                    break;
                unsigned int start = static_cast<SubGraphNode*>(graph->nodes.data)[j].startIndex;
                if (start < indexCount)
                {
                    for (unsigned int k = start; k < indexCount; ++k)
                        static_cast<unsigned int*>(graph->nodeIndices.data)[k] = j;
                    indexCount = start;
                }
            }
        }
    }
}
}   // namespace f4m_140031d60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
