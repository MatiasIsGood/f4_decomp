// src/f4staging/f4blk_142b90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b9e1b0
namespace f4m_142b9e1b0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

// One entry of the handle table.
struct HandleEntry_142b9e1b0
{
    ~HandleEntry_142b9e1b0()
    {
        BSHandleRefObject* released = object;
        if (released && ((_InterlockedExchangeAdd(&released->refCount, -1) - 1) & 0x3FF) == 0)
        {
            released->DeleteThis();
        }
    }

    BSHandleRefObject* object; // 0x00
    uint64_t           unk08;
};

extern HandleEntry_142b9e1b0 DAT_1438cd038[0x200000];

// Static destructor: releases every entry of the handle table, last to first.
void FUN_142b9e1b0()
{
    int32_t i = 0x1FFFFF;
    HandleEntry_142b9e1b0* entry = DAT_1438cd038 + 0x200000;
    do
    {
        --entry;
        entry->~HandleEntry_142b9e1b0();
    } while (--i >= 0);
}
}   // namespace f4m_142b9e1b0

// @f4 0x142b9e210
namespace f4m_142b9e210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e210()
{
}
}   // namespace f4m_142b9e210

// @f4 0x142b9e220
namespace f4m_142b9e220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e220()
{
}
}   // namespace f4m_142b9e220

// @f4 0x142b9e230
namespace f4m_142b9e230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e230()
{
}
}   // namespace f4m_142b9e230

// @f4 0x142b9e240
namespace f4m_142b9e240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e240()
{
}
}   // namespace f4m_142b9e240

// @f4 0x142b9e250
namespace f4m_142b9e250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e250()
{
}
}   // namespace f4m_142b9e250

// @f4 0x142b9e260
namespace f4m_142b9e260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b9e260()
{
}
}   // namespace f4m_142b9e260
