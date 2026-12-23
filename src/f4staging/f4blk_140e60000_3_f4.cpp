// src/f4staging/f4blk_140e60000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e63060
namespace f4m_140e63060 {
class Resource_140e63060
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

struct Object_140e63060
{
    char pad[0x10];
    uint32_t flags;
    char pad2[0x20 - 0x14];
    Resource_140e63060 inner;     // 0x20
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct TargetPtr_140e63060
{
    Object_140e63060* sp;
    TargetPtr_140e63060() : sp(0) {}
    ~TargetPtr_140e63060()
    {
        if (sp)
        {
            Resource_140e63060* r = &sp->inner;
            if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
                r->Destroy();
        }
    }
};

struct HighProcessData_140e63060
{
    char pad[0x234];
    uint32_t HeadTrackingTargets[6];
    bool HeadTrackingTargetFlags[6];
};

void FUN_14000ab60(uint32_t* handle, TargetPtr_140e63060* out);
void FUN_140e62b60(HighProcessData_140e63060* data, void* mhData, void* actor, void* faceAnim);

void FUN_140e63060(HighProcessData_140e63060* arData, void* arMHData, void* apForActor, void* apFaceAnimData)
{
    bool changed = false;
    for (int i = 5; i >= 0; --i)
    {
        TargetPtr_140e63060 sptarg;
        FUN_14000ab60(&arData->HeadTrackingTargets[i], &sptarg);
        if (arData->HeadTrackingTargetFlags[i])
        {
            if (!sptarg.sp || sptarg.sp->IsDeleted())
            {
                arData->HeadTrackingTargetFlags[i] = false;
                changed = true;
                arData->HeadTrackingTargets[i] = 0;
            }
        }
    }
    if (changed)
        FUN_140e62b60(arData, arMHData, apForActor, apFaceAnimData);
}
}   // namespace f4m_140e63060
