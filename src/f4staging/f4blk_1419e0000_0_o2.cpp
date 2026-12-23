// src/f4staging/f4blk_1419e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1419e0750
namespace f4m_1419e0750 {
typedef __int64 (*Callback)(int);
extern __int64 DAT_142c175d0;
extern unsigned char DAT_142c630d0[];
extern unsigned char DAT_142dbb6f0[];
extern unsigned char DAT_142dbb748[];
extern int DAT_145b02f18;
extern int DAT_145b07bd4;
void FUN_1419e1820(__int64, __int64, int, int, int, __int64);

__int64 FUN_1419e0750(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr7;
    __int64 ptr8;
    __int64 value = ((Callback)DAT_142c175d0)((int)(unsigned int)DAT_145b07bd4);
    unsigned int value2 = DAT_145b02f18;
    __int64 value3 = value;
    __int64 ptr = ((Callback)DAT_142c175d0)((int)value2);
    __int64 ptr2 = ptr;
    if ((int)(unsigned int)value3 > 0) {
        ptr3 = *(__int64*)((char*)ptr + 8);
        if ((unsigned __int64)ptr3 < (unsigned __int64)*(__int64*)((char*)ptr + 0x18)) {
            *(__int64*)ptr3 = (__int64)DAT_142dbb6f0;
            *(int*)((char*)ptr3 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr3 + 16;
        }
        ptr4 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr4 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr4 = (__int64)DAT_142dbb748;
            *(int*)((char*)ptr4 + 8) = (unsigned int)__rdtsc();
            *(__int64*)((char*)ptr2 + 8) = ptr4 + 16;
        }
    }
    __int64 ptr5 = *(__int64*)((char*)obj + 0x10);
    FUN_1419e1820((__int64)(int)value3 * 992 + (*(__int64*)((char*)ptr5 + 0x10) + 16), ptr5, (unsigned int)*(unsigned char*)((char*)obj + 0x20), (unsigned int)*(unsigned char*)((char*)obj + 0x21), (int)value3, obj + 24);
    __int64 ptr6 = *(__int64*)((char*)obj + 0x10);
    unsigned int value4 = *(unsigned char*)((char*)obj + 0x21);
    __int64 result = (unsigned int)*(int*)((char*)*(__int64*)((char*)ptr6 + 0x28) + 0xbc) - 1;
    if (value4 == (unsigned int)result) {
        *(unsigned char*)((char*)obj + 0x20) += (unsigned char)1;
        *(unsigned char*)((char*)obj + 0x21) = 0;
    } else {
        *(unsigned char*)((char*)obj + 0x21) = (unsigned char)((unsigned char)value4 + 1);
    }
    if ((int)(unsigned int)value3 > 0) {
        ptr7 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr7 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr7 = (__int64)DAT_142c630d0;
            *(int*)((char*)ptr7 + 8) = (unsigned int)__rdtsc();
            result = ptr7 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
        ptr8 = *(__int64*)((char*)ptr2 + 8);
        if ((unsigned __int64)ptr8 < (unsigned __int64)*(__int64*)((char*)ptr2 + 0x18)) {
            *(__int64*)ptr8 = (__int64)DAT_142c630d0;
            *(int*)((char*)ptr8 + 8) = (unsigned int)__rdtsc();
            result = ptr8 + 16;
            *(__int64*)((char*)ptr2 + 8) = result;
        }
    }
    return result;
}
}   // namespace f4m_1419e0750

// @f4 0x1419e08a0
namespace f4m_1419e08a0 {
// src: PC_PDB_2019 0x1419e08a0
// virtual void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
// (Havok/Physics/Internal/Dynamics/Solver/Scheduler/hknpSolverScheduler.cpp): names the task for a dependency graph
// dump as "<code>(<a>,<b>)" from its task data, and gives the graph node's shape attributes.

// src: Havok (hkStringBuf)
class hkStringBuf
{
public:
    hkStringBuf& operator=(const char* s);
    void printf(const char* fmt, ...);
};

// src: Havok (hkTask, reduced)
class hkTask
{
public:
    virtual ~hkTask();

    char m_unk08[0x10 - 0x08];
};

struct hknpSolverStepInfo;

// src: PC_PDB_2019 (hknpSolverSchedulerTaskData; field names reasoned from their use in the task name)
struct hknpSolverSchedulerTaskData
{
    unsigned char m_stage;          // 00
    unsigned char m_stageType;      // 01
    unsigned char m_unk02;          // 02
    unsigned char m_firstIndex;     // 03
    unsigned char m_secondIndex;    // 04
};

// src: PC_PDB_2019 (hknpSolverSchedulerTask)
struct hknpSolverSchedulerTask : public hkTask
{
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const;

    hknpSolverStepInfo* m_solverStepInfo;       // 10
    hknpSolverSchedulerTaskData m_data;         // 18
};

void hknpSolverSchedulerTask::getName(hkStringBuf& nameOut, hkStringBuf* nodeAttributesOut) const
{
    const char* attributes = "shape=box";
    const char* name;
    switch (m_data.m_stage) {
    case 0:
        switch (m_data.m_stageType) {
        case 0:
            name = "JC";
            attributes = "shape=diamond,style=rounded";
            break;
        case 1:
            name = "MC";
            attributes = "shape=ellipse";
            break;
        case 2:
            name = "FC";
            attributes = "shape=ellipse";
            break;
        default:
            name = "?C";
            break;
        }
        break;
    case 1:
        name = "IN";
        break;
    case 2:
        name = "GC";
        break;
    case 3:
        name = "AB";
        break;
    default:
        name = "??";
        break;
    }
    nameOut.printf("%s(%d,%d)", name, m_data.m_firstIndex, m_data.m_secondIndex);
    if (nodeAttributesOut)
        *nodeAttributesOut = attributes;
}
}   // namespace f4m_1419e08a0
