// src/f4staging/f4blk_141c40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c4b070
namespace f4m_141c4b070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4b070(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4b070

// @f4 0x141c4b3b0
namespace f4m_141c4b3b0 {
// Wrapper that evaluates a cubic blend from two float vectors and writes the
// result through the caller's out pointer.

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

float FUN_141c56cb0(float scale, float a, float b, float c, float d);

float FUN_141c4b3b0(float scale, const Float4 *a, const Float4 *b, float *out)
{
    float y = a->y;
    float w = a->w;
    float v = b->y;
    float z = b->z;
    return *out = FUN_141c56cb0(scale, y, w, v, z);
}
}   // namespace f4m_141c4b3b0

// @f4 0x141c4b450
namespace f4m_141c4b450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c4b450()
{
}
}   // namespace f4m_141c4b450

// @f4 0x141c4b470
namespace f4m_141c4b470 {
extern int DAT_145c0bc30;
int FUN_141c4abc0(void*);

void* FUN_141c4b470(void* apArg1)
{
    DAT_145c0bc30 = FUN_141c4abc0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4b470

// @f4 0x141c4b4a0
namespace f4m_141c4b4a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c4b4a0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c4b4a0

// @f4 0x141c4b570
namespace f4m_141c4b570 {
typedef void (*ObjectCallback)();
void FUN_141c4b6d0();
void FUN_141c4b810();
void DAT_141c4b8c0();
void FUN_141c4b930();
void FUN_141c4b9d0();
void FUN_141c4bf10();
void DAT_141c4c140();
void FUN_141c4c1c0();
void FUN_141c4c260();
void FUN_141c4c2e0();
void FUN_141c4c370();
void FUN_141c4ba30();

extern bool DAT_145c0bc3d;
extern uint8_t DAT_145c0b7e8;
extern ObjectCallback DAT_145c0aaa0;
extern ObjectCallback DAT_145c0b5e0;
extern ObjectCallback DAT_145c0b160;
extern ObjectCallback DAT_145c0b280;
extern ObjectCallback DAT_145c0b3a0;
extern ObjectCallback DAT_145c0abc0;
extern ObjectCallback DAT_145c0ace0;
extern ObjectCallback DAT_145c0ae00;
extern ObjectCallback DAT_145c0af20;
extern ObjectCallback DAT_145c0b040;
extern ObjectCallback DAT_145c0b700;
extern ObjectCallback DAT_145c0b4c0;

int FUN_141c4b570()
{
    if (DAT_145c0bc3d)
        return 0;

    DAT_145c0bc3d = true;
    DAT_145c0b7e8 = 0x40;
    DAT_145c0aaa0 = FUN_141c4b6d0;
    DAT_145c0b5e0 = FUN_141c4b810;
    DAT_145c0b160 = DAT_141c4b8c0;
    DAT_145c0b280 = FUN_141c4b930;
    DAT_145c0b3a0 = FUN_141c4b9d0;
    DAT_145c0abc0 = FUN_141c4bf10;
    DAT_145c0ace0 = DAT_141c4c140;
    DAT_145c0ae00 = FUN_141c4c1c0;
    DAT_145c0af20 = FUN_141c4c260;
    DAT_145c0b040 = FUN_141c4c2e0;
    DAT_145c0b700 = FUN_141c4c370;
    DAT_145c0b4c0 = FUN_141c4ba30;
    return 1;
}
}   // namespace f4m_141c4b570

// @f4 0x141c4b640
namespace f4m_141c4b640 {
extern void* DAT_145c0ab80[];
extern void* DAT_145c0aca0[];
extern char DAT_141c4c140[];
extern void* DAT_145c0adc0[];
extern void* DAT_145c0aee0[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0b6c0[];
extern void* DAT_145c0b480[];
void FUN_141c4bf10();
void FUN_141c4c1c0();
void FUN_141c4c260();
void FUN_141c4c2e0();
void FUN_141c4c370();
void FUN_141c4ba30();

void FUN_141c4b640(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4bf10;
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c4c140;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4c1c0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4c260;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4c2e0;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4c370;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c4ba30;
}
}   // namespace f4m_141c4b640

// @f4 0x141c4b7d0
namespace f4m_141c4b7d0 {
struct Object;

struct Member10_Object
{
	char data[0xc];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member1c_Object k1c;
};

void FUN_141c2e5f0();
void FUN_141b8f960(void*, unsigned __int64);

void FUN_141c4b7d0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c2e5f0();
	FUN_141b8f960(&apThis->k10, auiArg1);
	FUN_141b8f960(&apThis->k1c, auiArg1);
}
}   // namespace f4m_141c4b7d0

// @f4 0x141c4b810
namespace f4m_141c4b810 {
class NiStream;

// One 0x40-byte record of the streamed array; only the fields this function touches.
struct StreamedRecord {
    uint8_t header[0x10];
    NiPoint3 first;
    NiPoint3 second;
    uint8_t tail[0x18];
};

void FUN_141c2e640(NiStream* stream, StreamedRecord* record);
void FUN_141b8f9f0(NiPoint3* point, NiStream* stream);

// src: reasoned name (streams each record's header and two points through the NiStream)
void StreamRecordArray(NiStream* stream, StreamedRecord* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        FUN_141c2e640(stream, &records[i]);
        FUN_141b8f9f0(&records[i].first, stream);
        FUN_141b8f9f0(&records[i].second, stream);
    }
}
}   // namespace f4m_141c4b810

// @f4 0x141c4b880
namespace f4m_141c4b880 {
struct Arg1;

struct Member10_Arg1
{
	char data[0xc];
};

struct Member1c_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	Member1c_Arg1 k1c;
};

void FUN_141c2e640();
void FUN_141b8f9f0(void*, unsigned __int64);

void FUN_141c4b880(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_141c2e640();
	FUN_141b8f9f0(&apArg1->k10, auiArg0);
	FUN_141b8f9f0(&apArg1->k1c, auiArg0);
}
}   // namespace f4m_141c4b880

// @f4 0x141c4b8c0
namespace f4m_141c4b8c0 {
class NiAnimationKey;
struct BezierPositionKeyData
{
    BezierPositionKeyData& operator=(const BezierPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        inTangentX = other.inTangentX;
        inTangentY = other.inTangentY;
        inTangentZ = other.inTangentZ;
        firstCoefficientX = other.firstCoefficientX;
        firstCoefficientY = other.firstCoefficientY;
        firstCoefficientZ = other.firstCoefficientZ;
        secondCoefficientX = other.secondCoefficientX;
        secondCoefficientY = other.secondCoefficientY;
        secondCoefficientZ = other.secondCoefficientZ;
        thirdCoefficientX = other.thirdCoefficientX;
        thirdCoefficientY = other.thirdCoefficientY;
        thirdCoefficientZ = other.thirdCoefficientZ;
        return *this;
    }

    float time;     // 0x00
    float positionX;     // 0x04
    float positionY;     // 0x08
    float positionZ;     // 0x0c
    float inTangentX;     // 0x10
    float inTangentY;     // 0x14
    float inTangentZ;     // 0x18
    float firstCoefficientX;     // 0x1c
    float firstCoefficientY;     // 0x20
    float firstCoefficientZ;     // 0x24
    float secondCoefficientX;     // 0x28
    float secondCoefficientY;     // 0x2c
    float secondCoefficientZ;     // 0x30
    float thirdCoefficientX;     // 0x34
    float thirdCoefficientY;     // 0x38
    float thirdCoefficientZ;     // 0x3c
};

// Copy function in the table of the animation keys: assigns one cubic position key to another.
void FUN_141c4b8c0(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<BezierPositionKeyData*>(target) = *reinterpret_cast<const BezierPositionKeyData*>(source);
}
}   // namespace f4m_141c4b8c0

// @f4 0x141c4b9d0
namespace f4m_141c4b9d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4b9d0(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4b9d0
