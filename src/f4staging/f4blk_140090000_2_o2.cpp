// src/f4staging/f4blk_140090000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140092210
namespace f4m_140092210 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092210(void* self)
{
    void* p = FUN_1400436a0(self, 0x59);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace f4m_140092210

// @f4 0x140092430
namespace f4m_140092430 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092430(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x18);
    return 0.0f;
}
}   // namespace f4m_140092430

// @f4 0x140092660
namespace f4m_140092660 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092660(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x1c);
    return 0.0f;
}
}   // namespace f4m_140092660

// @f4 0x140092890
namespace f4m_140092890 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092890(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x20);
    return 0.0f;
}
}   // namespace f4m_140092890

// @f4 0x140092ac0
namespace f4m_140092ac0 {
extern float DAT_142c48d60;
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092ac0(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x24);
    return DAT_142c48d60;
}
}   // namespace f4m_140092ac0

// @f4 0x140092cf0
namespace f4m_140092cf0 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092cf0(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x28);
    return 0.0f;
}
}   // namespace f4m_140092cf0

// @f4 0x140092f20
namespace f4m_140092f20 {
void* FUN_1400436a0(void*, uint8_t);
float FUN_140092f20(void* self)
{
    void* p = FUN_1400436a0(self, 0x91);
    if (p)
        return *(float*)((char*)p + 0x2c);
    return 0.0f;
}
}   // namespace f4m_140092f20

// @f4 0x140092f50
namespace f4m_140092f50 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140092f50(void* a)
{
    void* r = FUN_1400436a0(a, 0x61);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140092f50

// @f4 0x140092f80
namespace f4m_140092f80 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_140092f80(void* a)
{
    void* r = FUN_1400436a0(a, 0x62);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_140092f80
