// src/f4staging/f4blk_141b30000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x141b3c880
namespace f4m_141b3c880 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

int FUN_141b35790(); // _libpadDeviceLock
void FUN_141b357c0(); // _libpadDeviceUnlock

struct PadDevice
{
    wchar_t* name;
    uint32_t deviceId;
    uint32_t unknown00c;
    void* handle;
    uint64_t unknown018;
    uint16_t unknown020;
    uint16_t unknown022;
    uint32_t unknown024;
    uint8_t unknown028;
    uint8_t unknown029[7];
    uint8_t unknown030[0x80];
    uint8_t unknown0b0;
    uint8_t unknown0b1[0x81];
    uint8_t unknown132[0x81];
    uint8_t unknown1b3[0x35];
};

PadDevice* FUN_141b378e0(const wchar_t* name, bool value, uint32_t deviceId);
extern void (*DAT_145b67280)(void*);

// src: unknown (no PDB)
PadDevice* FUN_141b3c880(PadDevice* device, const wchar_t* name, void* handle)
{
    if (FUN_141b35790() != 0) {
        return 0;
    }
    if (device == 0) {
        return 0;
    }
    uint32_t deviceId = device->deviceId;
    if (deviceId >= 1 && deviceId <= 8) {
        uint8_t savedBuf[0x1e8];
        PadDevice& saved = *reinterpret_cast<PadDevice*>(savedBuf);
        saved.handle = handle;
        saved.unknown020 = device->unknown020;
        saved.unknown022 = device->unknown022;
        saved.unknown024 = device->unknown024;
        saved.unknown028 = 0;
        saved.unknown029[0] = device->unknown029[0];
        saved.unknown029[1] = device->unknown029[1];
        saved.unknown029[6] = 0;
        for (int i = 2; i < 6; ++i) {
            saved.unknown029[i] = device->unknown029[i];
        }
        memcpy(saved.unknown030, device->unknown030, sizeof(saved.unknown030));
        saved.unknown0b0 = device->unknown0b0;
        memcpy(savedBuf + 0xb1, device->unknown0b1, 0x81);
        memcpy(savedBuf + 0x132, device->unknown132, 0x81);

        if (device->unknown028 == 0) {
            CloseHandle(device->handle);
        }
        if (DAT_145b67280 != 0) {
            DAT_145b67280(device->name);
        } else {
            free(device->name);
        }
        memset(device, 0, sizeof(PadDevice));

        PadDevice* result = FUN_141b378e0(name, true, deviceId);
        if (result != 0) {
            result->handle = saved.handle;
            result->unknown020 = saved.unknown020;
            result->unknown022 = saved.unknown022;
            result->unknown024 = saved.unknown024;
            result->unknown028 = saved.unknown028;
            result->unknown029[6] = saved.unknown029[6];
            memcpy(result->unknown029, saved.unknown029, 6);
            uint8_t* dst30 = result->unknown030;
            memcpy(dst30, saved.unknown030, 0x80);
            result->unknown0b0 = saved.unknown0b0;
            memcpy(result->unknown0b1, savedBuf + 0xb1, 0x81);
            memcpy(result->unknown132, saved.unknown132, sizeof(result->unknown132));
        }
        FUN_141b357c0();
        return result;
    }
    return 0;
}
}   // namespace f4m_141b3c880
