// src/f4staging/f4blk_141b30000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141b341c0
namespace f4m_141b341c0 {
struct PadDeviceSlot {
    uint64_t unk00;
    uint32_t deviceId;
};

struct PadCommandPacket {
    uint8_t command;
    uint8_t reserved;
    uint8_t param;
    uint8_t unk03;
    uint32_t unk04;
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

PadDeviceSlot* FUN_141b354b0(uint32_t handle, bool requireOpen);
int FUN_141b38080(uint32_t deviceId, const void* data, uint32_t size);

// src: reasoned name 0x141b341c0
uint32_t FUN_141b341c0(uint32_t handle, uint32_t param) {
    PadDeviceSlot* slot = FUN_141b354b0(handle, true);
    if (!slot) {
        return 0x80920007u;
    }

    PadCommandPacket packet;
    uint64_t* head = (uint64_t*)&packet;
    *head = 0;
    packet.command = 0xe0;
    packet.reserved = 0;
    packet.param = static_cast<uint8_t>(param);
    packet.unk08 = 0;
    packet.unk10 = 0;
    packet.unk18 = 0;
    packet.unk20 = 0;
    packet.unk28 = 0;
    packet.unk30 = 0;
    packet.unk38 = 0;

    int res = FUN_141b38080(slot->deviceId, &packet, 3);
    if (res != 0) {
        res = static_cast<int>(0x809200ffu);
    }
    return static_cast<uint32_t>(res);
}
}   // namespace f4m_141b341c0

// @f4 0x141b34260
namespace f4m_141b34260 {
// A paired device's address and its 128-bit key, as handed to FUN_141b34260.  src: reasoned name
struct DeviceKeyRecord
{
    uint8_t address[6];    // 00 (most significant byte first)
    uint64_t key[2];       // 08
};

// The open connection FUN_141b354b0 returns.  src: reasoned name
struct DeviceConnection
{
    void* pOwner;          // 00
    uint32_t uiHandle;     // 08
};

struct DeviceManager;

DeviceConnection* FUN_141b354b0(DeviceManager* apManager, bool abOpen);
int FUN_141b38080(uint32_t auiHandle, const uint8_t* apCommand, uint32_t auiSize);

// src: reasoned name (unbound): sends command 0x13 (address in reverse byte order, then the key); returns 0 or an
// HRESULT-style error (0x80920007 = no connection, 0x809200ff = the send failed).
int FUN_141b34260(DeviceManager* apManager, const DeviceKeyRecord* apRecord)
{
    DeviceConnection* pConnection = FUN_141b354b0(apManager, true);
    if (!pConnection)
        return 0x80920007;

    uint8_t command[64];
    memset(command, 0, sizeof(command));
    command[0] = 0x13;
    command[6] = apRecord->address[0];
    command[5] = apRecord->address[1];
    command[4] = apRecord->address[2];
    command[3] = apRecord->address[3];
    command[2] = apRecord->address[4];
    command[1] = apRecord->address[5];
    memcpy(&command[7], apRecord->key, sizeof(apRecord->key));
    int iResult = FUN_141b38080(pConnection->uiHandle, command, 0x17);
    if (iResult)
        iResult = 0x809200ff;
    return iResult;
}
}   // namespace f4m_141b34260

// @f4 0x141b34b50
namespace f4m_141b34b50 {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
struct MotionDeviceInfo {
    unsigned char identification[0x22];
    unsigned short firmware;
    unsigned char capabilities[0x0c];
};
struct Indicator { unsigned char red, green, blue, reserved; };
struct MotionDevice {
    unsigned char active, generation;
    int moveHandle, padHandle, userIndex, version;
    MotionDeviceInfo info;
    int connection, portInfo;
    unsigned char calibration[0x38];
    unsigned char tracker[0x94];
    unsigned char filter[0x10];
    int samples, mode, timing;
    unsigned char inputChannel, outputChannel;
    unsigned char transferState[0x227a];
    Indicator indicator;
    int reserved;
};
extern MotionDevice DAT_145b5ce00[4];
extern int FUN_141b357e0();
extern void FUN_141b35810();
extern void FUN_141b351c0(MotionDevice*);
extern void InitializeFieldsCAnd0And8(unsigned char*);
extern int ApplyMotionCalibration(MotionDevice&, MotionCalibrationReport&);
extern void FUN_141b3d300(unsigned char*);
extern void FUN_141b3d360(unsigned char*, short*);

// src: device table registration and motion calibration
int FUN_141b34b50(int padHandle, int version, const char*, const MotionDeviceInfo* info,
                  int connection, MotionCalibrationReport* report, unsigned char calibrate)
{
    if (FUN_141b357e0())
        return 0x80010001;
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (device.active == 1 && device.padHandle == padHandle) {
            device.version = version;
            device.connection = connection;
            FUN_141b351c0(&device);
            FUN_141b35810();
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (!device.active) {
            Indicator indicator = device.indicator;
            unsigned char generation = device.generation;
            int portInfo = device.portInfo;
            int moveHandle = device.moveHandle;
            int userIndex = device.userIndex;
            memset(&device, 0, sizeof(device));
            device.padHandle = padHandle;
            device.version = version;
            memcpy_s(&device.info, sizeof(device.info), info, sizeof(*info));
            device.connection = connection;
            if (calibrate == 1) {
                InitializeFieldsCAnd0And8(device.filter);
                device.samples = 0;
                ApplyMotionCalibration(device, *report);
                FUN_141b3d300(device.tracker);
                short calibration[8] = {};
                calibration[0] = report->gyroBias[0];
                calibration[1] = report->gyroBias[1];
                calibration[2] = report->gyroBias[2];
                calibration[3] = report->gyroLimits[0][0];
                calibration[4] = report->gyroLimits[1][0];
                calibration[5] = report->gyroLimits[2][0];
                calibration[6] = report->referenceSpeed[0];
                calibration[7] = report->referenceSpeed[1];
                FUN_141b3d360(device.tracker, calibration);
            }
            if (device.info.firmware >= 0x2250) {
                device.mode = 0x1186;
                device.timing = 0x3ae0780;
            } else {
                device.mode = 0x107c;
                device.timing = 0x2f20780;
            }
            device.inputChannel = 13;
            device.outputChannel = 13;
            device.indicator = indicator;
            device.portInfo = portInfo;
            device.userIndex = userIndex;
            device.generation = generation + 1;
            device.moveHandle = moveHandle;
            device.active = 1;
            FUN_141b351c0(&device);
            FUN_141b35810();
            return 0;
        }
    }
    FUN_141b35810();
    return 0x8001002d;
}
}   // namespace f4m_141b34b50
