// src/f4staging/f4blk_141b30000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b351c0
namespace f4m_141b351c0 {
void FUN_141b38280(uint32_t handle, const void* msg, uint32_t size);

struct MsgPacket {
    uint8_t f0;
    uint8_t f1;
    uint16_t f2;
    uint8_t f4;
    uint8_t f5;
    uint8_t data[26];
};

struct MsgStruct {
    uint8_t kind;
    uint8_t pad01[0x07];
    uint32_t handle;
    uint32_t flag;
    uint8_t pad10[0x23a0];
    uint8_t data[3];
};

// src: unknown
void FUN_141b351c0(MsgStruct* self) {
    if (self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 1;
        pkt.f4 = 0;
        pkt.f5 = 0;
        FUN_141b38280(self->handle, &pkt, sizeof(pkt));
    }
    if (self->flag != 0 && self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 2;
        pkt.data[0] = self->data[0];
        pkt.data[1] = self->data[1];
        pkt.data[2] = self->data[2];
        FUN_141b38280(self->handle, &pkt, sizeof(pkt));
    }
}
}   // namespace f4m_141b351c0

// @f4 0x141b352b0
namespace f4m_141b352b0 {
// Sends a fixed output report to the pad when it is in state 1.


struct PadDevice
{
    uint8_t state;          // 0x00
    uint8_t reserved[7];    // 0x01
    int32_t padIndex;       // 0x08
};

int FUN_141b38280(int padIndex, unsigned char* report, unsigned short length);

void FUN_141b352b0(PadDevice* device)
{
    if (device->state == 1)
    {
        int padIndex = device->padIndex;
        unsigned char report[32] = {};
        report[0] = 5;
        report[2] = 3;
        FUN_141b38280(padIndex, report, sizeof(report));
    }
}
}   // namespace f4m_141b352b0

// @f4 0x141b35350
namespace f4m_141b35350 {
// One slot of a HID device table (devices are written through HidD_* output reports) (4 slots of 0x23b8 bytes at DAT_145b5ce00).
struct HidDeviceSlot
{
    unsigned char state;      // 00 1 = connected
    __declspec(align(8)) unsigned int deviceId;    // 08 id the output routine looks the device up by
    char data[0x23b8 - 0x0c];    // rest of the slot, not used here
};

extern HidDeviceSlot DAT_145b5ce00[4];

// Writes an output report of the given length to the HID device with this id.
int FUN_141b38280(unsigned int deviceId, const unsigned char* report, unsigned short length);

// Sends report 5 / command 3 to every connected device of the table.
void FUN_141b35350()
{
    for (int i = 0; i < 4; ++i) {
        HidDeviceSlot* slot = &DAT_145b5ce00[i];
        if (slot && slot->state == 1) {
            unsigned char report[32] = {};
            report[0] = 5;
            report[2] = 3;
            FUN_141b38280(slot->deviceId, report, sizeof(report));
        }
    }
}
}   // namespace f4m_141b35350

// @f4 0x141b353e0
namespace f4m_141b353e0 {
struct TargetRecord
{
    bool flag;
    unsigned char pad01[7];
    int code;
    unsigned char pad0c[4];
};

struct LocalPayload
{
    unsigned char bytes[0x20];
};

void FUN_141b38280(int code, const LocalPayload* payload, unsigned int size);

// src: PC_PDB_2019 0x141b353e0
void FUN_141b353e0(const TargetRecord* record)
{
    if (!record)
        return;

    if (record->flag == true)
    {
        LocalPayload payload = {};
        payload.bytes[0] = 5;
        payload.bytes[2] = 3;
        FUN_141b38280(record->code, &payload, 0x20);
    }
}
}   // namespace f4m_141b353e0

// @f4 0x141b35a90
namespace f4m_141b35a90 {
struct Vec2 {
    float x, y;
};

struct PacketSource {
    unsigned int header0, header1, header2, header3, header4;
    unsigned short reserved14;
    unsigned short frame;
    unsigned char mode;
    unsigned char reserved19;
    short posX, posY, posZ;
    short rotA, rotB, rotC;
};

struct PacketSink {
    unsigned int header[20];
    unsigned short frame;
    unsigned short reserved52;
    float posX, posY, posZ, rotA, rotB, rotC;
    unsigned char mode;
    unsigned char reserved6d[3];
    Vec2 extraXY;
    float extraZ, extraW;
};

struct PositionCodec {
    unsigned int header[18];
    unsigned int flags;
    unsigned int reserved4C;
    float baseX, baseY, baseZ;
    float scaleX, scaleY, scaleZ;
    float baseA, baseB, baseC;
    float scaleA, scaleB, scaleC;
    unsigned int reserved80;
    unsigned int table[37];
    float resetX, resetY, resetZ, resetW;
    unsigned int resetCount;
};

int FUN_141b3d4b0(void* table, unsigned short a, unsigned short b, unsigned short c, float* out1, float* out2);

// FUN_141b35a90
void FUN_141b35a90(PositionCodec* codec, PacketSink* sink, const PacketSource* src)
{
    bool ready = codec->resetCount >= 10;
    if ((codec->flags & 1) && ready) {
        float result[4];
        float extra[4];
        if (FUN_141b3d4b0(codec->table, src->posX, src->posY, src->posZ, result, extra)) {
            codec->baseX = result[0];
            codec->baseY = result[1];
            codec->baseZ = result[2];
        }
    }
    sink->frame = src->frame;
    sink->mode = src->mode;
    if (ready) {
        float rotA = ((float)src->rotA - codec->baseA) * codec->scaleA;
        float rotB = ((float)src->rotB - codec->baseB) * codec->scaleB;
        float rotC = ((float)src->rotC - codec->baseC) * codec->scaleC;
        float posX = ((float)src->posX - codec->baseX) * codec->scaleX;
        float posY = ((float)src->posY - codec->baseY) * codec->scaleY;
        float posZ = ((float)src->posZ - codec->baseZ) * codec->scaleZ;
        sink->rotA = rotA;
        sink->rotB = rotB;
        sink->rotC = rotC;
        sink->posX = posX;
        sink->posY = posY;
        sink->posZ = posZ;
    } else {
        sink->rotB = 1.0f;
        sink->rotC = 0.0f;
        sink->posX = 0.0f;
        sink->posY = 0.0f;
        sink->posZ = 0.0f;
        sink->rotA = 0.0f;
        codec->resetX = 0.0f;
        codec->resetY = 0.0f;
        codec->resetZ = 0.0f;
        codec->resetW = 1.0f;
        Vec2& xy = sink->extraXY;
        xy.x = 0.0f;
        xy.y = 0.0f;
        sink->extraZ = 0.0f;
        sink->extraW = 1.0f;
        codec->resetCount++;
    }
}
}   // namespace f4m_141b35a90
