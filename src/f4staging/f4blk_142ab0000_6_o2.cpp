// src/f4staging/f4blk_142ab0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ab61c0
namespace f4m_142ab61c0 {
extern float DAT_145ad6f00;
extern float DAT_145ad6f08;

void FUN_142ab61c0()
{
    DAT_145ad6f08 = DAT_145ad6f00;
}
}   // namespace f4m_142ab61c0

// @f4 0x142ab61e0
namespace f4m_142ab61e0 {
extern float DAT_145ad6f00;
extern float DAT_145ad6f0c;

void FUN_142ab61e0()
{
    DAT_145ad6f0c = DAT_145ad6f00;
}
}   // namespace f4m_142ab61e0

// @f4 0x142ab6200
namespace f4m_142ab6200 {
extern float DAT_145ad6ef8;
extern float DAT_145ad6f60;
extern float DAT_145ad6f64;
extern float DAT_145ad6f68;

// Fills three global settings from one at startup.
void FUN_142ab6200()
{
    DAT_145ad6f60 = DAT_145ad6ef8;
    DAT_145ad6f64 = DAT_145ad6ef8;
    DAT_145ad6f68 = DAT_145ad6ef8;
}
}   // namespace f4m_142ab6200

// @f4 0x142ab6230
namespace f4m_142ab6230 {
extern const float DAT_1437b2ee0;
extern float DAT_145ad6f50[3];

// Fills a static three-float vector with the same value in every component.
void FUN_142ab6230()
{
    DAT_145ad6f50[0] = DAT_1437b2ee0;
    DAT_145ad6f50[1] = DAT_1437b2ee0;
    DAT_145ad6f50[2] = DAT_1437b2ee0;
}
}   // namespace f4m_142ab6230

// @f4 0x142ab6260
namespace f4m_142ab6260 {
extern unsigned char DAT_1438cd038[];
void FUN_142be9180();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab6260() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be9180);
}
}   // namespace f4m_142ab6260

// @f4 0x142ab6290
namespace f4m_142ab6290 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab6290()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab6290

// @f4 0x142ab62a0
namespace f4m_142ab62a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ab62a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ab62a0

// @f4 0x142ab62f0
namespace f4m_142ab62f0 {
void FUN_142936bcc(void (*)());
void FUN_142be91e0();

void FUN_142ab62f0()
{
    FUN_142936bcc(FUN_142be91e0);
}
}   // namespace f4m_142ab62f0

// @f4 0x142ab6300
namespace f4m_142ab6300 {
void FUN_142936bcc(void (*)());
void FUN_142be91f0();

void FUN_142ab6300()
{
    FUN_142936bcc(FUN_142be91f0);
}
}   // namespace f4m_142ab6300

// @f4 0x142ab6310
namespace f4m_142ab6310 {
void FUN_142936bcc(void (*)());
void FUN_142be9200();

void FUN_142ab6310()
{
    FUN_142936bcc(FUN_142be9200);
}
}   // namespace f4m_142ab6310

// @f4 0x142ab6320
namespace f4m_142ab6320 {
void FUN_142936bcc(void (*)());
void FUN_142be9210();

void FUN_142ab6320()
{
    FUN_142936bcc(FUN_142be9210);
}
}   // namespace f4m_142ab6320

// @f4 0x142ab6330
namespace f4m_142ab6330 {
void FUN_142936bcc(void (*)());
void FUN_142be9220();

void FUN_142ab6330()
{
    FUN_142936bcc(FUN_142be9220);
}
}   // namespace f4m_142ab6330

// @f4 0x142ab6340
namespace f4m_142ab6340 {
void FUN_142936bcc(void (*)());
void FUN_142be9230();

void FUN_142ab6340()
{
    FUN_142936bcc(FUN_142be9230);
}
}   // namespace f4m_142ab6340

// @f4 0x142ab6350
namespace f4m_142ab6350 {
void FUN_142936bcc(void (*)());
void FUN_142be9240();

void FUN_142ab6350()
{
    FUN_142936bcc(FUN_142be9240);
}
}   // namespace f4m_142ab6350

// @f4 0x142ab6360
namespace f4m_142ab6360 {
extern bool DAT_145ad70d9;
extern bool DAT_145ad70bc;
extern void* DAT_145ad7088;
extern void* DAT_145ad7090;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142c4b1f0;
extern void* DAT_145ad7068;
extern uint64_t DAT_145ad70d0;
extern uint16_t DAT_145ad70d8;
extern float DAT_145ad70c0;
extern float DAT_145ad70c4;
extern float DAT_145ad70c8;
extern float DAT_145ad70cc;
extern __m128 DAT_142d59040;
extern __m128 DAT_145ad70a0;
extern void* DAT_145ad7070;
extern uint64_t DAT_145ad7098;
extern uint32_t DAT_145ad70b0;
extern float DAT_142c48d68;
extern float DAT_145ad70b4;
extern uint64_t DAT_145ad7058;
extern uint64_t DAT_145ad7060;
extern uint32_t DAT_145ad70b8;
extern bool DAT_145ad70be;
extern uint32_t DAT_145ad7080;
extern void* DAT_145ad7078;

void FUN_1412be320(const char* text);
void FUN_1402bfcd0(void* object);
void FUN_1404a3510(void* object);
void FUN_140396340(void* object);
void FUN_142be9250();
void FUN_142936bcc(void (*callback)());

// Resets the VATS camera state: plays the camera-out sound if needed, releases the held objects and
// restores the default values, then registers the exit handler.
void FUN_142ab6360()
{
    if (DAT_145ad70d9) {
        DAT_145ad70d9 = false;
        FUN_1412be320("UIVATSCameraOut");
    }

    void* object = DAT_145ad7088;
    DAT_145ad70bc = false;
    if (object) {
        DAT_145ad7088 = 0;
        FUN_1402bfcd0(object);
    }

    object = DAT_145ad7090;
    if (object) {
        DAT_145ad7090 = 0;
        FUN_1402bfcd0(object);
    }

    void* camera = DAT_145ad7068;
    DAT_145ad70d0 = 0;
    DAT_145ad70d8 = 0;
    DAT_145ad70c0 = DAT_145c08da0;
    DAT_145ad70c4 = DAT_145c08da4;
    DAT_145ad70c8 = DAT_145c08da8;
    DAT_145ad70cc = DAT_142c4b1f0;
    if (camera) {
        FUN_1404a3510(camera);
    }

    DAT_145ad70a0 = DAT_142d59040;
    object = DAT_145ad7070;
    DAT_145ad7068 = 0;
    DAT_145ad7098 = 0;
    DAT_145ad70b0 = 0;
    DAT_145ad70b4 = DAT_142c48d68;
    DAT_145ad7058 = 0;
    DAT_145ad7060 = 0;
    DAT_145ad70b8 = 0;
    DAT_145ad70be = true;
    DAT_145ad7080 = 0;
    if (object) {
        FUN_140396340(object);
    }

    object = DAT_145ad7078;
    DAT_145ad7070 = 0;
    if (object) {
        FUN_140396340(object);
    }
    DAT_145ad7078 = 0;
    FUN_142936bcc(FUN_142be9250);
}
}   // namespace f4m_142ab6360

// @f4 0x142ab64b0
namespace f4m_142ab64b0 {
extern float DAT_145ad702c;
extern float DAT_145ad7028;

// Derives one global setting from another at startup.
void FUN_142ab64b0()
{
    DAT_145ad7028 = DAT_145ad702c * 15.0f;
}
}   // namespace f4m_142ab64b0

// @f4 0x142ab64d0
namespace f4m_142ab64d0 {
extern float DAT_1437b302c;
extern float DAT_145ad702c;

void FUN_142ab64d0()
{
    DAT_145ad702c = DAT_1437b302c;
}
}   // namespace f4m_142ab64d0

// @f4 0x142ab64f0
namespace f4m_142ab64f0 {
void FUN_142936bcc(void (*)());
void FUN_142be92e0();

void FUN_142ab64f0()
{
    FUN_142936bcc(FUN_142be92e0);
}
}   // namespace f4m_142ab64f0

// @f4 0x142ab6500
namespace f4m_142ab6500 {
extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float DAT_145ad70f8;
extern float DAT_145ad70fc;
extern float DAT_145ad7100;

void FUN_142ab6500()
{
    DAT_145ad70f8 = DAT_1438487e0;
    DAT_145ad70fc = DAT_1438487e4;
    DAT_145ad7100 = DAT_1438487e8;
}
}   // namespace f4m_142ab6500

// @f4 0x142ab6540
namespace f4m_142ab6540 {
extern unsigned char DAT_145ad7038[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab6540()
{
	FUN_1414a5bf0(DAT_145ad7038, 0);
}
}   // namespace f4m_142ab6540

// @f4 0x142ab6550
namespace f4m_142ab6550 {
class BSFixedString;

extern BSFixedString DAT_145ad7048;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be9330();

// src: The initializer's string literal supplies the name.
void InitializeVATSFillCritFixedString()
{
    FUN_141b41d40(&DAT_145ad7048, "VATSFillCrit");
    FUN_142936bcc(FUN_142be9330);
}
}   // namespace f4m_142ab6550

// @f4 0x142ab68e0
namespace f4m_142ab68e0 {
extern float DAT_1437b3034;
extern float DAT_145ad7024;

// Derives one global setting from another at startup.
void FUN_142ab68e0()
{
    DAT_145ad7024 = 1.0f / DAT_1437b3034;
}
}   // namespace f4m_142ab68e0

// @f4 0x142ab6900
namespace f4m_142ab6900 {
extern float DAT_145ad7028;
extern float DAT_145ad7044;

void FUN_142ab6900()
{
    DAT_145ad7044 = DAT_145ad7028;
}
}   // namespace f4m_142ab6900

// @f4 0x142ab6920
namespace f4m_142ab6920 {
extern float DAT_145ad7028;
extern float DAT_145ad7030;

void FUN_142ab6920()
{
    DAT_145ad7030 = DAT_145ad7028;
}
}   // namespace f4m_142ab6920

// @f4 0x142ab6940
namespace f4m_142ab6940 {
extern float DAT_145ad702c;
extern float DAT_145ad7034;

void FUN_142ab6940()
{
    DAT_145ad7034 = DAT_145ad702c;
}
}   // namespace f4m_142ab6940

// @f4 0x142ab6960
namespace f4m_142ab6960 {
extern float DAT_145ad702c;
extern float DAT_145ad7040;

void FUN_142ab6960()
{
    DAT_145ad7040 = DAT_145ad702c;
}
}   // namespace f4m_142ab6960
