// src/f4staging/f4blk_141b30000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b33e40
namespace f4m_141b33e40 {
struct Source_141b33e40
{
    void* unk00;
    uint32_t kind;
};

struct Buffer_141b33e40
{
    uint8_t b0;
    uint8_t rest[63];
};

void* FUN_141b354b0(void* context, uint8_t flag);
int FUN_141b37e50(uint32_t kind, void* out, uint32_t outSize);

uint32_t FUN_141b33e40(void* context, uint8_t* result)
{
    Source_141b33e40* source = (Source_141b33e40*)FUN_141b354b0(context, 1);
    if (source == 0)
        return 0x80920007;

    Buffer_141b33e40 buffer;
    memset(&buffer, 0, sizeof(buffer));
    (&buffer.b0)[0] = 0x12;

    if (FUN_141b37e50(source->kind, &buffer, 0x10) != 0)
        return 0x809200ff;

    memset(result, 0, 8);
    result[0] = buffer.rest[14];
    result[1] = buffer.rest[13];
    result[2] = buffer.rest[12];
    result[3] = buffer.rest[11];
    result[4] = buffer.rest[10];
    result[5] = buffer.rest[9];
    return 0;
}
}   // namespace f4m_141b33e40

// @f4 0x141b33f30
namespace f4m_141b33f30 {
struct HidDeviceContext
{
    uint64_t unk00;
};

struct HidDeviceHandle
{
    uint64_t unk00;
    uint32_t handle;
};

HidDeviceHandle* FUN_141b354b0(HidDeviceContext* context, bool flag);
int32_t FUN_141b37e50(uint32_t handle, uint8_t* reportBuffer, uint32_t reportSize);

int32_t FUN_141b33f30(HidDeviceContext* context, uint8_t* outAddress)
{
    HidDeviceHandle* device = FUN_141b354b0(context, true);
    if (device == 0)
    {
        return static_cast<int32_t>(0x80920007);
    }

    uint8_t report[64];
    memset(report, 0, sizeof(report));
    report[0] = 0x12;
    if (FUN_141b37e50(device->handle, report, 16) != 0)
    {
        return static_cast<int32_t>(0x809200ff);
    }

    memset(outAddress, 0, 8);
    outAddress[0] = report[6];
    outAddress[1] = report[5];
    outAddress[2] = report[4];
    outAddress[3] = report[3];
    outAddress[4] = report[2];
    outAddress[5] = report[1];
    return 0;
}
}   // namespace f4m_141b33f30
