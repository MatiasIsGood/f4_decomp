// src/f4staging/f4blk_142ac0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac3200
namespace f4m_142ac3200 {
extern float DAT_143804710;
extern float DAT_145adaf0c;

float FUN_142ac3200()
{
    DAT_145adaf0c = 1.0f / DAT_143804710;
    return 1.0f / DAT_143804710;
}
}   // namespace f4m_142ac3200

// @f4 0x142ac3290
namespace f4m_142ac3290 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145edb528;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_143804768;
extern float DAT_145adaf14;
extern unsigned char DAT_143804760[];
void FUN_140024120(float);
void FUN_142936bcc(void (*)());
void FUN_142beea70();

void FUN_142ac3290()
{
    DAT_143804768 = DAT_145adaf14;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120(DAT_145adaf14);
    DAT_145edb528->vf1(DAT_143804760);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142beea70);
}
}   // namespace f4m_142ac3290

// @f4 0x142ac3460
namespace f4m_142ac3460 {
extern float DAT_145adaf04;
extern float DAT_145adaf08;

void FUN_142ac3460()
{
    DAT_145adaf08 = DAT_145adaf04;
}
}   // namespace f4m_142ac3460

// @f4 0x142ac3480
namespace f4m_142ac3480 {
extern float DAT_145adaf04;
extern float DAT_145adaf10;

void FUN_142ac3480()
{
    DAT_145adaf10 = DAT_145adaf04;
}
}   // namespace f4m_142ac3480

// @f4 0x142ac34a0
namespace f4m_142ac34a0 {
extern float DAT_145adaef8;
extern float DAT_145adaefc;

void FUN_142ac34a0()
{
    DAT_145adaefc = DAT_145adaef8;
}
}   // namespace f4m_142ac34a0

// @f4 0x142ac34c0
namespace f4m_142ac34c0 {
extern float DAT_145adaef8;
extern float DAT_145adaf00;

void FUN_142ac34c0()
{
    DAT_145adaf00 = DAT_145adaef8;
}
}   // namespace f4m_142ac34c0

// @f4 0x142ac3550
namespace f4m_142ac3550 {
class BSFixedString;

extern BSFixedString DAT_145adaf18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142beebb0();

// src: The initializer's string literal supplies the name.
void InitializePitchOffsetFixedString()
{
    FUN_141b41d40(&DAT_145adaf18, "PitchOffset");
    FUN_142936bcc(FUN_142beebb0);
}
}   // namespace f4m_142ac3550

// @f4 0x142ac3580
namespace f4m_142ac3580 {
extern float DAT_145adaf0c;
extern float DAT_145adaf30;
extern float DAT_145adaf34;
extern float DAT_145adaf38;

void FUN_142ac3580()
{
	DAT_145adaf30 = DAT_145adaf0c;
	DAT_145adaf34 = DAT_145adaf0c;
	DAT_145adaf38 = DAT_145adaf0c;
}
}   // namespace f4m_142ac3580

// @f4 0x142ac35b0
namespace f4m_142ac35b0 {
extern float DAT_143804710;
extern float DAT_145adaf20;
extern float DAT_145adaf24;
extern float DAT_145adaf28;

void FUN_142ac35b0()
{
	DAT_145adaf20 = DAT_143804710;
	DAT_145adaf24 = DAT_143804710;
	DAT_145adaf28 = DAT_143804710;
}
}   // namespace f4m_142ac35b0

// @f4 0x142ac35e0
namespace f4m_142ac35e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac35e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac35e0

// @f4 0x142ac37f0
namespace f4m_142ac37f0 {
class BSFixedString;

extern BSFixedString DAT_145adaf50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142beecc0();

// src: The initializer's string literal supplies the name.
void InitializeCameraZDownFixedString()
{
    FUN_141b41d40(&DAT_145adaf50, "CameraZDown");
    FUN_142936bcc(FUN_142beecc0);
}
}   // namespace f4m_142ac37f0

// @f4 0x142ac3820
namespace f4m_142ac3820 {
class BSFixedString;

extern BSFixedString DAT_145adaf48;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142beecd0();

// src: The initializer's string literal supplies the name.
void InitializeCameraZUpFixedString()
{
    FUN_141b41d40(&DAT_145adaf48, "CameraZUp");
    FUN_142936bcc(FUN_142beecd0);
}
}   // namespace f4m_142ac3820

// @f4 0x142ac3850
namespace f4m_142ac3850 {
class BSFixedString;

extern BSFixedString DAT_145adaf68;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142beece0();

// src: The initializer's string literal supplies the name.
void InitializeLockToZPlaneFixedString()
{
    FUN_141b41d40(&DAT_145adaf68, "LockToZPlane");
    FUN_142936bcc(FUN_142beece0);
}
}   // namespace f4m_142ac3850

// @f4 0x142ac3880
namespace f4m_142ac3880 {
class BSFixedString;

extern BSFixedString DAT_145adaf60;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142beecf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac3880()
{
    FUN_141b41d40(&DAT_145adaf60, "WorldZDown");
    FUN_142936bcc(FUN_142beecf0);
}
}   // namespace f4m_142ac3880

// @f4 0x142ac38b0
namespace f4m_142ac38b0 {
class BSFixedString;

extern BSFixedString DAT_145adaf58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142beed00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac38b0()
{
    FUN_141b41d40(&DAT_145adaf58, "WorldZUp");
    FUN_142936bcc(FUN_142beed00);
}
}   // namespace f4m_142ac38b0

// @f4 0x142ac3950
namespace f4m_142ac3950 {
extern float DAT_145adaf78;
extern float DAT_142c494e8;
extern float DAT_145adaf84;

void FUN_142ac3950()
{
	DAT_145adaf84 = DAT_142c494e8 * DAT_145adaf78;
}
}   // namespace f4m_142ac3950

// @f4 0x142ac3970
namespace f4m_142ac3970 {
extern float DAT_143804948;
extern float DAT_145adaf78;

void FUN_142ac3970()
{
    DAT_145adaf78 = DAT_143804948;
}
}   // namespace f4m_142ac3970

// @f4 0x142ac3990
namespace f4m_142ac3990 {
extern float DAT_145adaf78;
extern float DAT_142c66a6c;
extern float DAT_145adaf90;

void FUN_142ac3990()
{
	DAT_145adaf90 = DAT_142c66a6c * DAT_145adaf78;
}
}   // namespace f4m_142ac3990

// @f4 0x142ac39b0
namespace f4m_142ac39b0 {
extern unsigned char DAT_145adaf70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac39b0()
{
	FUN_1414a5bf0(DAT_145adaf70, 0);
}
}   // namespace f4m_142ac39b0

// @f4 0x142ac39c0
namespace f4m_142ac39c0 {
extern float DAT_14380497c;
extern float DAT_145adaf8c;

float FUN_142ac39c0()
{
    DAT_145adaf8c = 1.0f / DAT_14380497c;
    return 1.0f / DAT_14380497c;
}
}   // namespace f4m_142ac39c0

// @f4 0x142ac3ac0
namespace f4m_142ac3ac0 {
extern float DAT_145adaf84;
extern float DAT_145adaf88;

void FUN_142ac3ac0()
{
    DAT_145adaf88 = DAT_145adaf84;
}
}   // namespace f4m_142ac3ac0

// @f4 0x142ac3ae0
namespace f4m_142ac3ae0 {
extern float DAT_145adaf78;
extern float DAT_145adaf7c;

void FUN_142ac3ae0()
{
    DAT_145adaf7c = DAT_145adaf78;
}
}   // namespace f4m_142ac3ae0

// @f4 0x142ac3b00
namespace f4m_142ac3b00 {
extern float DAT_145adaf78;
extern float DAT_145adaf80;

void FUN_142ac3b00()
{
    DAT_145adaf80 = DAT_145adaf78;
}
}   // namespace f4m_142ac3b00

// @f4 0x142ac3dc0
namespace f4m_142ac3dc0 {
extern float DAT_145adaf8c;
extern float DAT_145adafb0;
extern float DAT_145adafb4;
extern float DAT_145adafb8;

void FUN_142ac3dc0()
{
	DAT_145adafb0 = DAT_145adaf8c;
	DAT_145adafb4 = DAT_145adaf8c;
	DAT_145adafb8 = DAT_145adaf8c;
}
}   // namespace f4m_142ac3dc0

// @f4 0x142ac3df0
namespace f4m_142ac3df0 {
extern float DAT_14380497c;
extern float DAT_145adafa0[3];

// src: reasoned name (static initializer filling a global float triple from a shared constant)
void InitPoint142ac3df0()
{
    DAT_145adafa0[0] = DAT_14380497c;
    DAT_145adafa0[1] = DAT_14380497c;
    DAT_145adafa0[2] = DAT_14380497c;
}
}   // namespace f4m_142ac3df0

// @f4 0x142ac3e20
namespace f4m_142ac3e20 {
extern unsigned char DAT_1438cd038[];
void FUN_142beefb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac3e20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beefb0);
}
}   // namespace f4m_142ac3e20

// @f4 0x142ac3e50
namespace f4m_142ac3e50 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac3e50()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac3e50

// @f4 0x142ac3e60
namespace f4m_142ac3e60 {
void FUN_142bef010();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac3e60()
{
    FUN_142936bcc(FUN_142bef010);
}
}   // namespace f4m_142ac3e60

// @f4 0x142ac3e70
namespace f4m_142ac3e70 {
void FUN_142bef020();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac3e70()
{
    FUN_142936bcc(FUN_142bef020);
}
}   // namespace f4m_142ac3e70

// @f4 0x142ac3e80
namespace f4m_142ac3e80 {
void FUN_142bef030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac3e80()
{
    FUN_142936bcc(FUN_142bef030);
}
}   // namespace f4m_142ac3e80

// @f4 0x142ac3e90
namespace f4m_142ac3e90 {
extern float DAT_145adafd8;
extern float DAT_142c494e8;
extern float DAT_145adafe4;

void FUN_142ac3e90()
{
	DAT_145adafe4 = DAT_142c494e8 * DAT_145adafd8;
}
}   // namespace f4m_142ac3e90

// @f4 0x142ac3eb0
namespace f4m_142ac3eb0 {
extern float DAT_143804a48;
extern float DAT_145adafd8;

void FUN_142ac3eb0()
{
    DAT_145adafd8 = DAT_143804a48;
}
}   // namespace f4m_142ac3eb0

// @f4 0x142ac3ed0
namespace f4m_142ac3ed0 {
extern unsigned char DAT_145adafd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac3ed0()
{
	FUN_1414a5bf0(DAT_145adafd0, 0);
}
}   // namespace f4m_142ac3ed0

// @f4 0x142ac3ee0
namespace f4m_142ac3ee0 {
extern float DAT_143804a7c;
extern float DAT_145adafec;

float FUN_142ac3ee0()
{
    DAT_145adafec = 1.0f / DAT_143804a7c;
    return 1.0f / DAT_143804a7c;
}
}   // namespace f4m_142ac3ee0

// @f4 0x142ac3f70
namespace f4m_142ac3f70 {
extern float DAT_143804b18;
extern float DAT_143804a48;
extern float DAT_145adaff0;

// src: REASONED; Initializes the static value with the product.
void FUN_142ac3f70() {
    DAT_145adaff0 = DAT_143804a48 * DAT_143804b18;
}
}   // namespace f4m_142ac3f70
