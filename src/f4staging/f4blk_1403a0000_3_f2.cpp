// src/f4staging/f4blk_1403a0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403a3ab0
namespace f4m_1403a3ab0 {
class NiPoint2
{
public:
    NiPoint2() throw() {}
    float x;
    float y;
};

class TESWorldSpace
{
public:
    float GetDefaultLandHeight() throw();
};

class TESObjectCELL
{
public:
    char pad00[0x40];
    uint32_t flags;                     // 0x40
    char pad44[0xc8 - 0x44];
    TESWorldSpace* pWorldSpace;         // 0xc8
};

class LoadedLandData
{
public:
    char pad00[0x20];
    float fHeights[16 * 0x121];         // 0x20
    char pad_after[0x6568 - 0x20 - 16 * 0x121 * 4];
    float fOffset;                      // 0x6568
};

extern const float DAT_142c56184;

class TESObjectLAND
{
public:
    NiPoint2 GetMinMaxBlockHeight(int iblock);

    char pad00[0x30];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x1403a3ab0
NiPoint2 TESObjectLAND::GetMinMaxBlockHeight(int iblock)
{
    NiPoint2 result;
    result.x = 3.402823466e+38f;
    result.y = -3.402823466e+38f;
    if (iblock < 16)
    {
        for (int64_t i = 0; i < 0x121; ++i)
        {
            float fHeight;
            LoadedLandData* pData = pLoadedData;
            if (!pData)
            {
                fHeight = DAT_142c56184;
                TESObjectCELL* pCell = pParentCell;
                if (pCell && !(pCell->flags & 1) && pCell->pWorldSpace)
                    fHeight = pCell->pWorldSpace->GetDefaultLandHeight();
            }
            else
            {
                fHeight = pData->fHeights[iblock * 0x121 + i] + pData->fOffset;
            }
            if (result.x > fHeight)
                result.x = fHeight;
            if (fHeight > result.y)
                result.y = fHeight;
        }
    }
    return result;
}
}   // namespace f4m_1403a3ab0

// @f4 0x1403a3b70
namespace f4m_1403a3b70 {
struct FloatPair_1403a3b70 {
    float min;                          
    float max;                          
};

struct Bounds_1403a3b70 {
    uint8_t unk00[0x63b8];              
    FloatPair_1403a3b70 extent;         
};

struct Child_1403a3b70 {
    uint8_t unk00[0x40];                
    uint8_t flags;                      
    uint8_t unk41[0x87];                
    void* unkc8;                        
};

struct Object_1403a3b70 {
    uint8_t unk00[0x28];                
    uint8_t flags;                      
    uint8_t unk29[7];                   
    Child_1403a3b70* child;             
    uint8_t unk38[8];                   
    Bounds_1403a3b70* bounds;           
};

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;
extern float DAT_142c56184;

void FUN_1403a3ab0(Object_1403a3b70* obj, FloatPair_1403a3b70* out, int index);
float FUN_1404933b0(void* arg);

FloatPair_1403a3b70* FUN_1403a3b70(Object_1403a3b70* obj, FloatPair_1403a3b70* out)
{
    if (!obj->bounds)
    {
        out->min = 3.4028234663852886e38f;
        out->max = -3.4028234663852886e38f;
        return out;
    }
    if (DAT_142c48d68 == obj->bounds->extent.min || DAT_142c4b1f4 == obj->bounds->extent.max)
    {
        if (obj->flags & 1)
        {
            for (int i = 0; i < 4; ++i)
            {
                FloatPair_1403a3b70 local;
                FUN_1403a3ab0(obj, &local, i);
                if (local.min < obj->bounds->extent.min)
                    obj->bounds->extent.min = local.min;
                if (local.max > obj->bounds->extent.max)
                    obj->bounds->extent.max = local.max;
            }
        }
        else
        {
            float first = DAT_142c56184;
            Child_1403a3b70* firstChild = obj->child;
            if (firstChild && !(firstChild->flags & 1) && firstChild->unkc8)
                first = FUN_1404933b0(firstChild->unkc8);
            float second = DAT_142c56184;
            Child_1403a3b70* secondChild = obj->child;
            if (secondChild && !(secondChild->flags & 1) && secondChild->unkc8)
                second = FUN_1404933b0(secondChild->unkc8);
            FloatPair_1403a3b70 local;
            local.max = first;
            local.min = second;
            obj->bounds->extent = local;
        }
    }
    *out = obj->bounds->extent;
    return out;
}
}   // namespace f4m_1403a3b70
