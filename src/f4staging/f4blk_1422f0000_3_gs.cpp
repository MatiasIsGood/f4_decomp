// src/f4staging/f4blk_1422f0000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f37e0
namespace f4m_1422f37e0 {
extern const unsigned char DAT_142ee8c30[];
extern const unsigned char DAT_142ee8cb0[];

namespace Scaleform { class SysAllocPaged; }
void FUN_1422f4500(void* alloc, Scaleform::SysAllocPaged* sysAlloc);

namespace Scaleform {

struct SysAllocPagedInfo {
    unsigned __int64 MinAlign;
    unsigned __int64 field_08;
    unsigned __int64 Granularity;
    unsigned __int64 field_18;
    unsigned __int64 field_20;
    unsigned __int64 field_28;
};

class SysAllocPaged {
public:
    virtual ~SysAllocPaged();
    virtual void fn1();
    virtual void fn2();
    virtual void GetInfo(SysAllocPagedInfo* info);
};

namespace HeapPT {

class SysAllocGranulator {
public:
    const unsigned char* vftable;
    void* pGranulator;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 field_18;
    unsigned __int64 MinAlign;
    unsigned __int64 MaxAlign;
    unsigned __int64 SysDirectFootprint;
    char reserved[0x100];
};

class SysAllocWrapper {
public:
    SysAllocWrapper(SysAllocPaged* sysAlloc); // src: PC_PDB_2019 0x1422f37e0
    const unsigned char* vftable;
    SysAllocGranulator Allocator;
    SysAllocPaged* pSrcAlloc;
    SysAllocPaged* pSysAlloc;
    unsigned __int64 SysGranularity;
    unsigned __int64 MinAlign;
    unsigned __int64 UsedSpace;
};

SysAllocWrapper::SysAllocWrapper(SysAllocPaged* sysAlloc) // src: PC_PDB_2019 0x1422f37e0
{
    SysAllocGranulator* pAllocator = &this->Allocator;
    this->vftable = DAT_142ee8cb0;
    pAllocator->vftable = DAT_142ee8c30;
    pAllocator->pGranulator = nullptr;
    pAllocator->SysDirectThreshold = 0;
    pAllocator->MinAlign = 0;
    pAllocator->MaxAlign = 0;
    pAllocator->SysDirectFootprint = 0;
    this->pSrcAlloc = sysAlloc;
    this->pSysAlloc = sysAlloc;
    this->SysGranularity = 0x1000;
    this->MinAlign = 1;
    this->UsedSpace = 0;

    SysAllocPagedInfo i;
    i.MinAlign = 0;
    i.field_08 = 0;
    i.Granularity = 0;
    i.field_18 = 0;
    i.field_20 = 0;
    i.field_28 = 0;
    sysAlloc->GetInfo(&i);

    if (i.Granularity != 0)
    {
        FUN_1422f4500(pAllocator, sysAlloc);
        this->pSysAlloc = reinterpret_cast<SysAllocPaged*>(pAllocator);
        this->SysGranularity = i.Granularity;
    }
    if (this->MinAlign < i.MinAlign)
        this->MinAlign = i.MinAlign;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f37e0
