// src/f4staging/f4blk_140750000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14075ce50
namespace f4m_14075ce50 {
// src: PC_PDB_2019 0x14075ce50

class bhkNPCollisionObject;

struct hkVector4f
{
    __m128 m_quad;

    hkVector4f operator-(const hkVector4f& akOther) const
    {
        hkVector4f kResult;
        kResult.m_quad = _mm_sub_ps(m_quad, akOther.m_quad);
        return kResult;
    }
};

struct hkMatrix3
{
    hkVector4f m_row[3];   // +0x00
};

struct hkAabb
{
    hkVector4f m_min;      // +0x00
    hkVector4f m_max;      // +0x10
};

class BSNavmeshObstacleData
{
public:
    void* m_vtable;                            // +0x000
    uint32_t m_refCount;                       // +0x008
    uint32_t m_unk00C;                         // +0x00C
    bhkNPCollisionObject* m_pCollisionObject;  // +0x010
    uint64_t m_unk018;                         // +0x018
    hkVector4f m_position;                     // +0x020
    hkVector4f m_rotation;                     // +0x030
    hkMatrix3 m_matrix40;                      // +0x040
    hkMatrix3 m_matrix70;                      // +0x070
    hkVector4f m_unk0A0;                       // +0x0A0
    hkVector4f m_unk0B0;                       // +0x0B0
    hkAabb m_localAabb;                        // +0x0C0
    hkAabb m_worldAabb;                        // +0x0E0
    uint64_t m_unk100;                         // +0x100
    uint64_t m_unk108;                         // +0x108
    uint64_t m_unk110;                         // +0x110
    uint32_t m_unk118;                         // +0x118
    float m_unk11C;                            // +0x11C
    bool m_bActive;                            // +0x120
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;   // +0x00
};

class NavMeshObstacleManager
{
private:
    static void UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle);
};

extern float DAT_1437442f8;
extern float DAT_143744310;

void NavMeshObstacleManager::UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData>& aspObstacle)
{
    BSNavmeshObstacleData* pObstacle = aspObstacle;
    const float fMinHeight = DAT_1437442f8;
    const float fMinWidth = DAT_143744310;
    hkVector4f kSize = pObstacle->m_worldAabb.m_max - pObstacle->m_worldAabb.m_min;

    if (kSize.m_quad.m128_f32[2] >= fMinHeight * 2.0f
        || (kSize.m_quad.m128_f32[2] >= fMinHeight
            && (kSize.m_quad.m128_f32[0] >= fMinWidth || kSize.m_quad.m128_f32[1] >= fMinWidth)))
    {
        pObstacle->m_bActive = true;
    }
    else
    {
        pObstacle->m_bActive = false;
    }
}
}   // namespace f4m_14075ce50

// @f4 0x14075ced0
namespace f4m_14075ced0 {
struct TargetState_14075ced0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10a];
    uint8_t flag122;
};

void FUN_1407615c0(void* context, void** slot);

bool FUN_14075ced0(void* context, TargetState_14075ced0* target)
{
    void* slot = target;
    FUN_1407615c0(context, &slot);
    if (target->unk10 != 0 || target->flag122 != 0)
        return true;
    return false;
}
}   // namespace f4m_14075ced0

// @f4 0x14075cf30
namespace f4m_14075cf30 {
struct ScatterTable_14075cf30 {
    uint64_t unk00;                            
};

extern uint8_t DAT_14075e4e0;
void FUN_14075f670(ScatterTable_14075cf30* table, const void* callback);

struct Object_14075cf30 {
    uint64_t unk00;                            
};

struct Object5_14075cf30;
struct Object2_14075cf30;

struct Object4_14075cf30 {
    uint8_t unk00[0x40];                       
    uint8_t flag40;                            
    uint8_t unk41[0x87];                       
    Object5_14075cf30* world;            

    void FUN_1403b1080(int16_t* x, int16_t* y);
    Object2_14075cf30* FUN_1403b1690();
};

struct Object5_14075cf30 {
    uint64_t unk00;                            
    Object4_14075cf30* FUN_140066950(uint32_t key);
};

extern Object_14075cf30* DAT_145aa4288;
Object4_14075cf30* FUN_1400f5320(Object_14075cf30* tes);

struct RefObject_14075cf30 {
    virtual void unk00();                      
    virtual void unk08();                      
    long refCount;                             
};

struct Task_14075cf30 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    uint32_t kind;                             
    uint32_t unk14;                            
    RefObject_14075cf30* target;               
};

struct NavMeshObstacle_14075cf30 {
    virtual void unk00(uint32_t flags);        
    uint64_t unk08;                            
    uint64_t unk10;                            
    uint64_t unk18;                            
    uint64_t unk20;                            
    uint64_t unk28;                            
    long refCount;                             
    uint8_t unk34[0xf4];                       
    Task_14075cf30** tasks;                    
    uint64_t unk130;                           
    uint32_t taskCount;                        
};

struct Object2_14075cf30 {
    NavMeshObstacle_14075cf30** items;         
    uint64_t unk08;                            
    uint32_t count;                            
};

struct Object3_14075cf30 {
    uint64_t unk00;                            
};

extern Object3_14075cf30 DAT_145a05fd0;
void FUN_141b10930(Object3_14075cf30* lock);
void FUN_141b10bf0(Object3_14075cf30* lock);

struct Object6_14075cf30 {
    uint64_t unk00;                            
    uint64_t unk08;                            
    ScatterTable_14075cf30 table;              
};

void FUN_14075cf30(Object6_14075cf30* manager)
{
    FUN_14075f670(&manager->table, &DAT_14075e4e0);

    int16_t xValue;
    int16_t yValue;
    Object4_14075cf30* cell = FUN_1400f5320(DAT_145aa4288);
    cell->FUN_1403b1080(&xValue, &yValue);
    int16_t x = xValue;
    int16_t y = yValue;

    Object4_14075cf30* current = FUN_1400f5320(DAT_145aa4288);
    if ((current->flag40 & 1) != 0)
        return;
    Object5_14075cf30* world = current->world;
    if (!world)
        return;

    for (int16_t cx = static_cast<int16_t>(x - 1); cx <= x + 1; ++cx)
    {
        for (int16_t cy = static_cast<int16_t>(y - 1); cy <= y + 1; ++cy)
        {
            uint32_t key = (static_cast<uint32_t>(cx) << 16) | static_cast<uint16_t>(cy);
            Object4_14075cf30* targetCell = world->FUN_140066950(key);
            if (!targetCell)
                continue;
            Object2_14075cf30* nav = targetCell->FUN_1403b1690();
            if (!nav)
                continue;
            for (uint32_t i = 0; i < nav->count; ++i)
            {
                FUN_141b10930(&DAT_145a05fd0);
                NavMeshObstacle_14075cf30* obstacle;
                if (i >= nav->count)
                    obstacle = 0;
                else
                {
                    obstacle = nav->items[i];
                    if (obstacle)
                        _InterlockedIncrement(&obstacle->refCount);
                }
                FUN_141b10bf0(&DAT_145a05fd0);

                for (uint32_t t = 0; t < obstacle->taskCount; ++t)
                {
                    Task_14075cf30* task = obstacle->tasks[t];
                    if (task->kind == 1 && task->target)
                    {
                        RefObject_14075cf30* ref = task->target;
                        _InterlockedIncrement(&ref->refCount);
                        long refRemaining = _InterlockedDecrement(&ref->refCount);
                        if (refRemaining == 0)
                            ref->unk08();
                    }
                }
                long obstacleRemaining = _InterlockedDecrement(&obstacle->refCount);
                if (obstacleRemaining == 0)
                    obstacle->unk00(1);
            }
        }
    }
}
}   // namespace f4m_14075cf30
