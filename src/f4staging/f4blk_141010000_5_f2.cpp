// src/f4staging/f4blk_141010000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141015300
namespace f4m_141015300 {
extern "C" float DAT_143720630;

// src: PDB 1.10.155
struct CoverQueryResult {
    uint64_t handle;  // +0
    float value;      // +8
};

// src: PDB 1.10.155
struct CoverQueryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

unsigned int FUN_141015300(const CoverQueryArray* arArray, const float* arValue,
                           unsigned int aiStartIndex, const void* arFunctor)
{
    unsigned int iSize = arArray->size;
    unsigned int result = 0xFFFFFFFFu;
    uint64_t index = aiStartIndex;
    if (aiStartIndex >= iSize)
        goto done;

    float fThreshold = DAT_143720630;

    if ((int)(iSize - aiStartIndex) < 4)
        goto scalar;

    uint64_t byteOffset = 16 * index;

unrolled_top:
    if (result != 0xFFFFFFFFu)
        goto done;
    {
        const char* items = (const char*)arArray->data;
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 8)))
            goto u2;
        result = aiStartIndex;
        if (aiStartIndex != 0xFFFFFFFFu)
            goto done;
u2:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 24)))
            goto u3;
        result = aiStartIndex + 1;
        if (result != 0xFFFFFFFFu)
            goto done;
u3:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 40)))
            goto u4;
        result = aiStartIndex + 2;
        if (result != 0xFFFFFFFFu)
            goto done;
u4:
        if (*arValue - fThreshold <= *(const float*)(items + byteOffset + 56))
            result = aiStartIndex + 3;
    }
    index += 4;
    byteOffset += 64;
    aiStartIndex += 4;
    if (aiStartIndex < iSize - 3)
        goto unrolled_top;

scalar:
    if (aiStartIndex >= iSize)
        goto done;
    {
        uint64_t scalarIndex = index;
scalar_top:
        if (result != 0xFFFFFFFFu)
            goto done;
        const CoverQueryResult* items = (const CoverQueryResult*)arArray->data;
        if (*arValue - fThreshold <= items[scalarIndex].value)
            result = aiStartIndex;
        ++aiStartIndex;
        ++scalarIndex;
        if (aiStartIndex < iSize)
            goto scalar_top;
    }

done:
    return result;
}
}   // namespace f4m_141015300

// @f4 0x141015490
namespace f4m_141015490 {
// src: PC_PDB_2019 0x141015490

struct CoverSearchData_141015490
{
    uint32_t unk00;              
    uint32_t flags;              

};

struct CoverEntry_141015490
{
    uint8_t grade;               
    float weight;                
};

struct CoverData_141015490
{
    uint32_t mode;                          
    CoverEntry_141015490* table;            
    uint8_t unk10[0x1F8];                   
    uint32_t count;                         
    uint8_t unk20C[4];                      
    uint8_t unk210;                         
    uint8_t unk211;                         
};

struct GradeFilter_141015490
{
    uint8_t minGrade;            
    uint8_t maxGrade;            
};

struct FloatRange_141015490
{
    float min;                   
    float max;                   
};

extern "C" uint8_t FUN_141009ac0(CoverSearchData_141015490* search, int coverType);
extern "C" void FUN_1410144b0(void* output, uint16_t first, uint16_t last,
                   int coverType, uint8_t minGrade, uint8_t maxGrade);

void FUN_141015490(CoverSearchData_141015490* search, CoverData_141015490* source,
                   int coverType, uint16_t offset,
                   const GradeFilter_141015490* filter,
                   const FloatRange_141015490* range, void* output)
{
    if (FUN_141009ac0(search, coverType) >= 0xff)
        return;

    uint32_t flags = search->flags;
    uint16_t index = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);

    unsigned int supported = 1u;
    if ((mode & 1) != 0) {
        supported = (unsigned int)(coverType >= 6);
    } else if ((flags & 5) == 0) {
        if (coverType < 3) return;
    }
    if (supported == 0) return;

    if (source->unk210 > filter->maxGrade || source->unk211 < filter->minGrade)
        return;

    float sum = 0.0f;
    uint16_t bestIndex = 0xffff;
    uint8_t minGrade = 0xff;
    uint8_t maxGrade = 0;

    for (; static_cast<uint32_t>(index) < source->count + 1; ++index)
    {
        if (static_cast<uint32_t>(index) < source->count)
        {
            uint32_t indirect = source->mode >> 31;
            CoverEntry_141015490* entries = reinterpret_cast<CoverEntry_141015490*>(&source->table);
            if (!indirect)
                entries = source->table;

            uint8_t grade = entries[index].grade;
            if (grade != 0 && grade >= filter->minGrade && grade <= filter->maxGrade)
            {
                bestIndex = (bestIndex < index) ? bestIndex : index;
                minGrade = (minGrade < grade) ? minGrade : grade;
                maxGrade = (maxGrade > grade) ? maxGrade : grade;

                CoverEntry_141015490* weights = reinterpret_cast<CoverEntry_141015490*>(&source->table);
                if (!indirect)
                    weights = source->table;
                sum += weights[index].weight;
                continue;
            }
        }

        if (bestIndex != 0xffff)
        {
            if (range->min <= sum && sum <= range->max)
            {
                FUN_1410144b0(output, offset + bestIndex,
                              offset + static_cast<uint16_t>(index - 1),
                              coverType, minGrade, maxGrade);
            }
            bestIndex = 0xffff;
            minGrade = 0xff;
            maxGrade = 0;
            sum = 0.0f;
        }
    }
}
}   // namespace f4m_141015490
