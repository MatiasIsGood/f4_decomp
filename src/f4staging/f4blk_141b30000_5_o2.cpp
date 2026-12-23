// src/f4staging/f4blk_141b30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x141b35040
namespace f4m_141b35040 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// src: Windows import (timeGetTime); the time in milliseconds times 1000 (microseconds). Name unknown.
unsigned long long FUN_141b35040()
{
    return (unsigned long long)timeGetTime() * 1000;
}
}   // namespace f4m_141b35040

// @f4 0x141b35060
namespace f4m_141b35060 {
unsigned int FUN_141b35060(const unsigned char* buf, int pos, int count, bool signExtend) {
    unsigned int result = 0;
    unsigned int bit = 0;
    int i = 0;
    for (; i < count; ++i) {
        bit = (buf[pos / 8] >> (pos % 8)) & 1;
        ++pos;
        result |= bit << i;
    }
    if (signExtend && bit) {
        for (; i < 32; ++i) result |= 1 << i;
    }
    return result;
}
}   // namespace f4m_141b35060

// @f4 0x141b35120
namespace f4m_141b35120 {
// src: reasoned (layout from the disassembly; libpad device state)
struct PadState {
    unsigned char pad00[0xC];
    unsigned int mode;        // +0x0C
    unsigned char pad10[0x38];
    unsigned int field48;     // +0x48
    unsigned char pad4C[0x2364];
};

struct PadSlot {
    PadState state;           // +0x0000
    unsigned char report[8];  // +0x23B0
};

extern unsigned char DAT_145b5f1b0[];
extern unsigned char DAT_145b68090[];

extern "C" void FUN_141b351c0(PadState* state);

// src: PDB 1.10.155 (_libpadInitializeAllDevice)
extern "C" void _libpadInitializeAllDevice()
{
    unsigned char* p = DAT_145b5f1b0;
    do
    {
        PadSlot* slot = (PadSlot*)(p - offsetof(PadSlot, report));
        if (slot != 0)
        {
            int mode = slot->state.mode;
            slot->state.field48 = 9;
            if (mode != 0)
            switch (mode)
            {
            case 1:
                slot->report[0] = 0;
                slot->report[1] = 0;
                slot->report[2] = 0x40;
                break;
            case 2:
                slot->report[0] = 0x40;
                slot->report[1] = 0;
                slot->report[2] = 0;
                break;
            case 3:
                slot->report[0] = 0;
                slot->report[1] = 0x40;
                slot->report[2] = 0;
                break;
            case 4:
                slot->report[0] = 0x20;
                slot->report[1] = 0;
                slot->report[2] = 0x20;
                break;
            }
            FUN_141b351c0(&slot->state);
        }
        p += 0x23B8;
    } while ((intptr_t)p < (intptr_t)DAT_145b68090);
}
}   // namespace f4m_141b35120

// @f4 0x141b35280
namespace f4m_141b35280 {
extern "C" void FUN_141b35680(void* self);
extern "C" void FUN_141b351c0(void* self);

struct Obj_141b35280 {
    uint8_t unk00[0x48];
    uint32_t type;
};

extern "C" void FUN_141b35280(Obj_141b35280* self)
{
    if (self == nullptr) {
        return;
    }
    self->type = 9;
    FUN_141b35680(self);
    FUN_141b351c0(self);
}
}   // namespace f4m_141b35280

// @f4 0x141b35480
namespace f4m_141b35480 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x7];
    uint32_t unknown008;
    uint8_t unknown00c[0x23ac];
};

extern unsigned char DAT_145b5ce00[];
extern unsigned char DAT_145b65ce0[];

void* FUN_141b35480(uint32_t value)
{
    Entry* current = (Entry*)DAT_145b5ce00;
    Entry* end = (Entry*)DAT_145b65ce0;
    do
    {
        if (current->unknown000 != 0 && current->unknown008 == value)
            return current;
        ++current;
    } while ((intptr_t)current < (intptr_t)end);
    return NULL;
}
}   // namespace f4m_141b35480

// @f4 0x141b354b0
namespace f4m_141b354b0 {
// One record of the static table; the entries are 0x23B8 bytes apart.
// src: reasoned name
struct TableEntry
{
    unsigned char m_bEnabled;  // +0x0000
    char pad01[3];             // +0x0001
    int m_iId;                 // +0x0004
};

// The table's first and one-past-last entries.  src: reasoned name
extern "C" char DAT_145b5ce00[];
extern "C" char DAT_145b65ce0[];

// Finds the entry with the id, optionally only among the enabled ones.
// src: reasoned name
TableEntry* FUN_141b354b0(int aId, bool aOnlyEnabled)
{
    TableEntry* entry = (TableEntry*)DAT_145b5ce00;
    TableEntry* stop = (TableEntry*)DAT_145b65ce0;
    do
    {
        if (!(aOnlyEnabled && entry->m_bEnabled == 0) && entry->m_iId == aId)
            return entry;
    } while ((long long)(entry = (TableEntry*)((char*)entry + 0x23B8)) < (long long)stop);
    return NULL;
}
}   // namespace f4m_141b354b0

// @f4 0x141b354e0
namespace f4m_141b354e0 {
// src: reasoned color lookup
extern const unsigned char DAT_142e0ead0[][3];
int FUN_141b354e0(int kind, unsigned char* r, unsigned char* g, unsigned char* b)
{
  int i;
  switch (kind) {
  case 1: i = 0; break;
  case 2: i = 1; break;
  case 3: i = 2; break;
  case 4: i = 3; break;
  case 5: i = 4; break;
  default: return -1;
  }
  *r = DAT_142e0ead0[i][0];
  *g = DAT_142e0ead0[i][1];
  *b = DAT_142e0ead0[i][2];
  return 0;
}
}   // namespace f4m_141b354e0

// @f4 0x141b35540
namespace f4m_141b35540 {
extern "C" uint8_t FUN_141b35540(uint16_t a, uint16_t b)
{
    uint16_t v = 0x54c;
    uint8_t result = 0;
    if (v == a) {
        uint16_t w = 0xba0;
        uint8_t flag = 1;
        if (w == b) {
            result = flag;
        }
    }
    return result;
}
}   // namespace f4m_141b35540

// @f4 0x141b35570
namespace f4m_141b35570 {
struct FUN_141b35570_Slot
{
    int32_t id;
    uint8_t unk04[0x23b4];
};

extern FUN_141b35570_Slot DAT_145b5ce0c[4];

// Reasoned: whether any of the four slots has the id.
bool FUN_141b35570(int32_t id)
{
    for (int32_t i = 0; i < 4; ++i)
    {
        if (DAT_145b5ce0c[i].id == id)
            return true;
    }
    return false;
}
}   // namespace f4m_141b35570

// @f4 0x141b355a0
namespace f4m_141b355a0 {
bool FUN_141b355a0(uint16_t a, uint16_t b, int32_t c)
{
    bool result = false;
    if (0x54c == a)
    {
        if (0x5c4 == b || 0x9cc == b)
        {
            if (c >= 0x17)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_141b355a0

// @f4 0x141b355e0
namespace f4m_141b355e0 {
// Validates an id triple: the two leading words must equal fixed markers, the third must be
// at least 0x3000 and its high nibble must not be one of the reserved type codes.
bool FUN_141b355e0(unsigned short marker1, unsigned short marker2, unsigned short type)
{
    bool result = false;
    if (0x54C == marker1 && 0x9CC == marker2)
    {
        if (type < 0x3000)
            return false;
        switch (type & 0xF000)
        {
        case 0x3000:
        case 0x4000:
        case 0x5000:
        case 0x8000:
        case 0x9000:
            return false;
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141b355e0

// @f4 0x141b35640
namespace f4m_141b35640 {
int32_t FUN_141b35640(int32_t value, int32_t lowerBound, int32_t upperBound, int32_t startValue, int32_t endValue)
{
    int32_t span = upperBound;
    int32_t one = 1;
    if (value < lowerBound)
        value = lowerBound;
    if (value > upperBound)
        value = upperBound;
    value -= lowerBound;
    int32_t delta = endValue - startValue;
    span -= lowerBound;
    if (span == 0)
        span = one;
    int32_t numerator = span / 2 + value * delta;
    return numerator / span + startValue;
}
}   // namespace f4m_141b35640

// @f4 0x141b35680
namespace f4m_141b35680 {
// FUN_141b35680 (116 bytes): sets a pair of adjacent fields on an object
// according to a small kind selector. No shared type in include/, so the
// layout is reconstructed locally (Q9 placeholder name, Q4 offsets).
typedef struct {
    unsigned char pad0[0xc];
    int  kind;
    unsigned char pad1[0x23a0];
} Obj;

unsigned int FUN_141b35680(Obj* obj)
{
    unsigned char* base = (unsigned char*)obj + 0x23b0;
    if (!obj || !obj->kind)
        return 0x8001002du;
    switch (obj->kind) {
        case 4:
            base[0] = 0x20; base[1] = 0;    base[2] = 0x20;
            break;
        case 3:
            base[0] = 0;    base[1] = 0x40; base[2] = 0;
            break;
        case 2:
            base[0] = 0x40; base[1] = 0;    base[2] = 0;
            break;
        case 1:
            base[0] = 0;    base[1] = 0;    base[2] = 0x40;
            break;
        default:
            return 0x80010002u;
    }
    return 0;
}
}   // namespace f4m_141b35680

// @f4 0x141b35700
namespace f4m_141b35700 {
extern uint32_t DAT_142e0eae0[256];

uint32_t FUN_141b35700(uint32_t crc, const uint8_t* data, int length)
{
    int remaining = length;
    const uint8_t* current = data;
    uint32_t result = crc;
    if (length > 0) {
        uint32_t* table = DAT_142e0eae0;
        do {
            uint64_t mixed = *current;
            uint32_t shifted = result;
            --remaining;
            mixed ^= shifted;
            shifted >>= 8;
            ++current;
            result = table[static_cast<uint8_t>(mixed)] ^ shifted;
        } while (remaining > 0);
    }
    return result;
}
}   // namespace f4m_141b35700

// @f4 0x141b35750
namespace f4m_141b35750 {
// The 256-entry CRC table.  src: reasoned name
extern "C" uint32_t DAT_142e0eae0[256];

// Updates the CRC over the byte range.  src: reasoned name
uint32_t FUN_141b35750(uint32_t crc, const uint8_t* data, int32_t count)
{
    while (count-- > 0)
    {
        crc = DAT_142e0eae0[(crc ^ *data++) & 0xff] ^ (crc >> 8);
    }
    return crc;
}
}   // namespace f4m_141b35750

// @f4 0x141b35790
namespace f4m_141b35790 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int FUN_141b35790()
{
    if (DAT_145b65ce8 != 0) {
        EnterCriticalSection(DAT_145b65d18);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace f4m_141b35790

// @f4 0x141b357c0
namespace f4m_141b357c0 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void FUN_141b357c0()
{
    if (DAT_145b65ce8 != 0) {
        LeaveCriticalSection(DAT_145b65d18);
    }
}
}   // namespace f4m_141b357c0

// @f4 0x141b357e0
namespace f4m_141b357e0 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int FUN_141b357e0()
{
    if (DAT_145b65ce8 != 0) {
        EnterCriticalSection(DAT_145b65cf0);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace f4m_141b357e0

// @f4 0x141b35810
namespace f4m_141b35810 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void FUN_141b35810()
{
    if (DAT_145b65ce8 != 0) {
        LeaveCriticalSection(DAT_145b65cf0);
    }
}
}   // namespace f4m_141b35810

// @f4 0x141b35830
namespace f4m_141b35830 {
extern bool DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_141b35830()
{
    if (!DAT_145b65ce8) {
        InitializeCriticalSection(DAT_145b65cf0);
        InitializeCriticalSection(DAT_145b65d18);
    }
    DAT_145b65ce8 = true;
}
}   // namespace f4m_141b35830

// @f4 0x141b35870
namespace f4m_141b35870 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void FUN_141b35870()
{
    DAT_145b65ce8 = 0;
    DeleteCriticalSection(DAT_145b65cf0);
    DeleteCriticalSection(DAT_145b65d18);
}
}   // namespace f4m_141b35870

// @f4 0x141b358a0
namespace f4m_141b358a0 {
extern const unsigned int DAT_142e0eae0[256];

// src: reasoned (byte-wise CRC with inverted initial/final value)
unsigned int FUN_141b358a0(uint8_t seed, const uint8_t* data, int size)
{
    unsigned int crc = DAT_142e0eae0[~(uint64_t)seed & 0xff] ^ 0xffffff;
    for (int count = size - 4; count > 0; count--)
    {
        unsigned int value = *data++;
        crc = DAT_142e0eae0[(value ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace f4m_141b358a0

// @f4 0x141b35900
namespace f4m_141b35900 {
extern uint32_t DAT_142e0eae0[256];

bool FUN_141b35900(uint8_t seed, const uint8_t* data, int size)
{
    const uint32_t* table = DAT_142e0eae0;
    uint32_t expected = *(const uint32_t*)(data + size - 4);
    int remaining = size - 4;
    const uint8_t* current = data;
    bool valid = true;

    uint32_t crc = table[(~(uint64_t)seed) & 0xFF] ^ 0x00FFFFFF;
    while (remaining > 0)
    {
        uint64_t byte = *current;
        --remaining;
        crc = table[(crc ^ byte) & 0xFF] ^ (crc >> 8);
        ++current;
    }

    if (expected == ~crc)
        valid = false;

    return valid;
}
}   // namespace f4m_141b35900

// @f4 0x141b359d0
namespace f4m_141b359d0 {
uint64_t FUN_141b354b0(uint64_t, uint32_t);

uint32_t FUN_141b359d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b354b0(arg1, 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x48);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return 0;
    }
    return 0x8001002du;
}
}   // namespace f4m_141b359d0

// @f4 0x141b35a00
namespace f4m_141b35a00 {
// Reasoned: resets an id, a scale of 1.0 and a count.
struct FUN_141b35a00_Object
{
    void FUN_141b35a00();

    uint32_t id;    // 0x00
    float    scale; // 0x04
    uint32_t count; // 0x08
};

void FUN_141b35a00_Object::FUN_141b35a00()
{
    scale = 1.0f;
    count = 0;
    id = 0;
}
}   // namespace f4m_141b35a00

// @f4 0x141b35a10
namespace f4m_141b35a10 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}
}   // namespace f4m_141b35a10

// @f4 0x141b35a20
namespace f4m_141b35a20 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsCAnd0And8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}
}   // namespace f4m_141b35a20

// @f4 0x141b35a30
namespace f4m_141b35a30 {
// One record of the engine's fixed-size record table.  src: reasoned name
struct Record {
    uint8_t pad00[0x48];
    int32_t field48; // +0x48
};

// Finds the record with the requested id.  src: reasoned name
extern "C" Record* FUN_141b354b0(uint32_t id, uint8_t onlyUsed);

// Stores a value in the record with the given id and reports whether the
// record exists.  src: reasoned name
int32_t SetRecordValue(uint32_t id, int32_t value)
{
    Record* record = FUN_141b354b0(id, 0);
    if (record != NULL) {
        record->field48 = value;
        return 0;
    }

    return (int32_t)0x8001002d;
}
}   // namespace f4m_141b35a30

// @f4 0x141b35a60
namespace f4m_141b35a60 {
struct Result0;

struct Result0
{
	char pad00[0x128];
	unsigned int u128;
};

Result0* FUN_141b354b0(unsigned __int64, unsigned int);

unsigned int FUN_141b35a60(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	Result0* r0 = FUN_141b354b0(auiArg0, 0);
	Result0* v0 = r0;
	if (v0)
	{
	v0->u128 = (unsigned int)auiArg1;
	return 0;
	}
	return 0x8001002d;
}
}   // namespace f4m_141b35a60

// @f4 0x141b35c30
namespace f4m_141b35c30 {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
struct MotionDevice {
    unsigned char deviceHeader[16];
    int version;
    unsigned char deviceInfo[0x38];
    bool calibrated;
    float gyroBias[3], gyroScale[3], accelBias[3], accelScale[3];
    float motionParameter;
};

// src: reasoned from the gyro and accelerometer calibration ranges
int ApplyMotionCalibration(MotionDevice &device, MotionCalibrationReport &report) {
    const int version = device.version;
    float biasX = report.gyroBias[0];
    float biasY = report.gyroBias[1];
    float biasZ = report.gyroBias[2];
    float gyroPlusX = report.gyroLimits[0][0];
    float gyroMinusX = report.gyroLimits[0][1];
    float gyroPlusY = report.gyroLimits[1][0];
    float gyroMinusY = report.gyroLimits[1][1];
    float gyroPlusZ = report.gyroLimits[2][0];
    float gyroMinusZ = report.gyroLimits[2][1];

    float positiveSpeed, negativeSpeed;
    if (version == 17) {
        report.referenceSpeed[0] = 540;
        report.referenceSpeed[1] = 540;
        positiveSpeed = 540.0f;
        negativeSpeed = 540.0f;
    } else {
        positiveSpeed = report.referenceSpeed[0];
        negativeSpeed = report.referenceSpeed[1];
    }

    float accelPlusX = report.accelLimits[0][0];
    float accelMinusX = report.accelLimits[0][1];
    float accelPlusY = report.accelLimits[1][0];
    float accelMinusY = report.accelLimits[1][1];
    float accelPlusZ = report.accelLimits[2][0];
    float accelMinusZ = report.accelLimits[2][1];

    float gyroRangeX = fabsf(gyroPlusX - biasX) + fabsf(gyroMinusX - biasX);
    float gyroRangeY = fabsf(gyroPlusY - biasY) + fabsf(gyroMinusY - biasY);
    float gyroRangeZ = fabsf(gyroPlusZ - biasZ) + fabsf(gyroMinusZ - biasZ);
    if (0.0f == gyroRangeX || 0.0f == gyroRangeY || 0.0f == gyroRangeZ)
        return static_cast<int>(0x80010002u);

    const float radiansPerDegree = 0.01745329252f;
    float speed = (positiveSpeed + negativeSpeed) * 0.5f * radiansPerDegree;
    device.gyroBias[0] = biasX;
    device.gyroBias[1] = biasY;
    device.gyroBias[2] = biasZ;
    device.gyroScale[0] = speed / (gyroRangeX * 0.5f);
    device.gyroScale[1] = speed / (gyroRangeY * 0.5f);
    device.gyroScale[2] = speed / (gyroRangeZ * 0.5f);

    float accelRangeX = fabsf(accelPlusX) + fabsf(accelMinusX);
    device.accelBias[0] = accelPlusX - accelRangeX * 0.5f;
    float accelRangeY = fabsf(accelPlusY) + fabsf(accelMinusY);
    device.accelBias[1] = accelPlusY - accelRangeY * 0.5f;
    float accelRangeZ = fabsf(accelPlusZ) + fabsf(accelMinusZ);
    device.accelBias[2] = accelPlusZ - accelRangeZ * 0.5f;
    device.accelScale[0] = 2.0f / accelRangeX;
    device.accelScale[1] = 2.0f / accelRangeY;
    device.accelScale[2] = 2.0f / accelRangeZ;
    if (version > 18)
        device.motionParameter = 5.33f;
    else
        device.motionParameter = 7.1f;
    device.calibrated = true;
    return 0;
}
}   // namespace f4m_141b35c30

// @f4 0x141b35ff0
namespace f4m_141b35ff0 {
struct Value_141b35ff0;
int FUN_141b39950(const Value_141b35ff0*, const Value_141b35ff0*);
bool FUN_141b35ff0(const Value_141b35ff0* left, const Value_141b35ff0* right)
{
    return FUN_141b39950(left, right) < 0;
}
}   // namespace f4m_141b35ff0
