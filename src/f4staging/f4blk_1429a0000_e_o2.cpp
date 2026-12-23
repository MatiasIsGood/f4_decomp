// src/f4staging/f4blk_1429a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1429ae030
namespace f4m_1429ae030 {
extern unsigned char DAT_1436d8768[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b58dc0();

void FUN_1429ae030()
{
    FUN_14072e470(2, DAT_1436d8768);
    FUN_142936bcc(FUN_142b58dc0);
}
}   // namespace f4m_1429ae030

// @f4 0x1429ae060
namespace f4m_1429ae060 {
extern "C" float DAT_1458d45d0;
extern "C" float DAT_1458d4640;
extern "C" float DAT_1458d4644;
extern "C" float DAT_1458d4648;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ae060()
{
    float v = DAT_1458d45d0;
    DAT_1458d4640 = v;
    DAT_1458d4644 = v;
    DAT_1458d4648 = v;
}
}   // namespace f4m_1429ae060

// @f4 0x1429ae090
namespace f4m_1429ae090 {
extern "C" float DAT_1436d86c8;
extern "C" float DAT_1458d4630;
extern "C" float DAT_1458d4634;
extern "C" float DAT_1458d4638;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ae090()
{
    float v = DAT_1436d86c8;
    DAT_1458d4630 = v;
    DAT_1458d4634 = v;
    DAT_1458d4638 = v;
}
}   // namespace f4m_1429ae090

// @f4 0x1429ae0c0
namespace f4m_1429ae0c0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1458d4668;
extern uint8_t DAT_145c08ec0;
}

// src: string BGSDecalNode; registers this Gamebryo type.
void RegisterType_BGSDecalNode()
{
    FUN_141ba6400(&DAT_1458d4668, "BGSDecalNode", &DAT_145c08ec0);
}
}   // namespace f4m_1429ae0c0

// @f4 0x1429ae0e0
namespace f4m_1429ae0e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b58df0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ae0e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b58df0);
}
}   // namespace f4m_1429ae0e0

// @f4 0x1429ae110
namespace f4m_1429ae110 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ae110(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ae110

// @f4 0x1429ae120
namespace f4m_1429ae120 {
extern uint8_t DAT_142b58e50;
void* FUN_142936bcc(void*);

void* FUN_1429ae120(void) {
    return FUN_142936bcc(&DAT_142b58e50);
}
}   // namespace f4m_1429ae120

// @f4 0x1429ae130
namespace f4m_1429ae130 {
extern uint8_t DAT_142b58e60;
void* FUN_142936bcc(void*);

void* FUN_1429ae130(void) {
    return FUN_142936bcc(&DAT_142b58e60);
}
}   // namespace f4m_1429ae130

// @f4 0x1429ae140
namespace f4m_1429ae140 {
extern uint8_t DAT_142b58e70;
void* FUN_142936bcc(void*);

void* FUN_1429ae140(void) {
    return FUN_142936bcc(&DAT_142b58e70);
}
}   // namespace f4m_1429ae140

// @f4 0x1429ae150
namespace f4m_1429ae150 {
extern uint8_t DAT_142b58e80;
void* FUN_142936bcc(void*);

void* FUN_1429ae150(void) {
    return FUN_142936bcc(&DAT_142b58e80);
}
}   // namespace f4m_1429ae150

// @f4 0x1429ae160
namespace f4m_1429ae160 {
extern uint8_t DAT_142b58e90;
void* FUN_142936bcc(void*);

void* FUN_1429ae160(void) {
    return FUN_142936bcc(&DAT_142b58e90);
}
}   // namespace f4m_1429ae160

// @f4 0x1429ae170
namespace f4m_1429ae170 {
extern uint8_t DAT_142b58ea0;
void* FUN_142936bcc(void*);

void* FUN_1429ae170(void) {
    return FUN_142936bcc(&DAT_142b58ea0);
}
}   // namespace f4m_1429ae170

// @f4 0x1429ae180
namespace f4m_1429ae180 {
extern float DAT_1458d46b0;
extern float DAT_1458d46bc;

// Derives one global setting from another at startup.
void FUN_1429ae180()
{
    DAT_1458d46bc = DAT_1458d46b0 * 15.0f;
}
}   // namespace f4m_1429ae180

// @f4 0x1429ae1a0
namespace f4m_1429ae1a0 {
extern float DAT_1436d8a60;
extern float DAT_1458d46b0;

void FUN_1429ae1a0()
{
    DAT_1458d46b0 = DAT_1436d8a60;
}
}   // namespace f4m_1429ae1a0

// @f4 0x1429ae1c0
namespace f4m_1429ae1c0 {
struct Object_1429ae1c0;

void FUN_1414a5bf0(Object_1429ae1c0* object, bool flag); // constructor

extern Object_1429ae1c0 DAT_1458d46a8;

// Static initialiser: constructs the object with the flag cleared.
void FUN_1429ae1c0()
{
    FUN_1414a5bf0(&DAT_1458d46a8, false);
}
}   // namespace f4m_1429ae1c0

// @f4 0x1429ae1d0
namespace f4m_1429ae1d0 {
extern uint32_t DAT_1458d46d4;

void FUN_1429ae1d0()
{
    DAT_1458d46d4 = 0;
}
}   // namespace f4m_1429ae1d0

// @f4 0x1429ae1e0
namespace f4m_1429ae1e0 {
extern unsigned char DAT_1458d46d8[];
extern unsigned char DAT_1458d46e8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b58eb0();

void FUN_1429ae1e0()
{
    FUN_141b10fd0(DAT_1458d46d8);
    FUN_141b10d00(DAT_1458d46e8);
    FUN_142936bcc(FUN_142b58eb0);
}
}   // namespace f4m_1429ae1e0

// @f4 0x1429ae210
namespace f4m_1429ae210 {
extern float DAT_1436d8a94;
extern float DAT_1458d46c4;

// Derives one global setting from another at startup.
void FUN_1429ae210()
{
    DAT_1458d46c4 = 1.0f / DAT_1436d8a94;
}
}   // namespace f4m_1429ae210

// @f4 0x1429ae230
namespace f4m_1429ae230 {
extern float DAT_1458d46bc;
extern float DAT_1458d46c0;

void FUN_1429ae230()
{
    DAT_1458d46c0 = DAT_1458d46bc;
}
}   // namespace f4m_1429ae230

// @f4 0x1429ae250
namespace f4m_1429ae250 {
extern float DAT_1458d46bc;
extern float DAT_1458d46c8;

void FUN_1429ae250()
{
    DAT_1458d46c8 = DAT_1458d46bc;
}
}   // namespace f4m_1429ae250

// @f4 0x1429ae270
namespace f4m_1429ae270 {
extern float DAT_1458d46b0;
extern float DAT_1458d46b4;

void FUN_1429ae270()
{
    DAT_1458d46b4 = DAT_1458d46b0;
}
}   // namespace f4m_1429ae270

// @f4 0x1429ae290
namespace f4m_1429ae290 {
extern float DAT_1458d46b0;
extern float DAT_1458d46b8;

void FUN_1429ae290()
{
    DAT_1458d46b8 = DAT_1458d46b0;
}
}   // namespace f4m_1429ae290

// @f4 0x1429ae2b0
namespace f4m_1429ae2b0 {
extern "C" float DAT_1458d46c4;
extern "C" float DAT_1458d4700;
extern "C" float DAT_1458d4704;
extern "C" float DAT_1458d4708;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ae2b0()
{
    float v = DAT_1458d46c4;
    DAT_1458d4700 = v;
    DAT_1458d4704 = v;
    DAT_1458d4708 = v;
}
}   // namespace f4m_1429ae2b0

// @f4 0x1429ae2e0
namespace f4m_1429ae2e0 {
extern "C" float DAT_1436d8a94;
extern "C" float DAT_1458d46f0;
extern "C" float DAT_1458d46f4;
extern "C" float DAT_1458d46f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ae2e0()
{
    float v = DAT_1436d8a94;
    DAT_1458d46f0 = v;
    DAT_1458d46f4 = v;
    DAT_1458d46f8 = v;
}
}   // namespace f4m_1429ae2e0

// @f4 0x1429ae310
namespace f4m_1429ae310 {
extern unsigned char DAT_1438cd038[];
void FUN_142b58f10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ae310() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b58f10);
}
}   // namespace f4m_1429ae310

// @f4 0x1429ae340
namespace f4m_1429ae340 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429ae340(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429ae340

// @f4 0x1429ae350
namespace f4m_1429ae350 {
extern uint8_t DAT_142b58f70;
void* FUN_142936bcc(void*);

void* FUN_1429ae350(void) {
    return FUN_142936bcc(&DAT_142b58f70);
}
}   // namespace f4m_1429ae350

// @f4 0x1429ae360
namespace f4m_1429ae360 {
extern uint8_t DAT_142b58f80;
void* FUN_142936bcc(void*);

void* FUN_1429ae360(void) {
    return FUN_142936bcc(&DAT_142b58f80);
}
}   // namespace f4m_1429ae360

// @f4 0x1429ae370
namespace f4m_1429ae370 {
extern uint8_t DAT_142b58f90;
void* FUN_142936bcc(void*);

void* FUN_1429ae370(void) {
    return FUN_142936bcc(&DAT_142b58f90);
}
}   // namespace f4m_1429ae370

// @f4 0x1429ae380
namespace f4m_1429ae380 {
extern uint8_t DAT_142b58fa0;
void* FUN_142936bcc(void*);

void* FUN_1429ae380(void) {
    return FUN_142936bcc(&DAT_142b58fa0);
}
}   // namespace f4m_1429ae380

// @f4 0x1429ae390
namespace f4m_1429ae390 {
extern uint8_t DAT_142b58fb0;
void* FUN_142936bcc(void*);

void* FUN_1429ae390(void) {
    return FUN_142936bcc(&DAT_142b58fb0);
}
}   // namespace f4m_1429ae390

// @f4 0x1429ae3a0
namespace f4m_1429ae3a0 {
extern uint8_t DAT_142b58fc0;
void* FUN_142936bcc(void*);

void* FUN_1429ae3a0(void) {
    return FUN_142936bcc(&DAT_142b58fc0);
}
}   // namespace f4m_1429ae3a0

// @f4 0x1429ae3b0
namespace f4m_1429ae3b0 {
// src: reasoned name

extern unsigned char DAT_1458d4720[];
void* FUN_141b6f0e0(void*, void*);

void* FUN_1429ae3b0()
{
    return FUN_141b6f0e0(DAT_1458d4720, "meshes\\landscape\\cellgrass\\");
}
}   // namespace f4m_1429ae3b0

// @f4 0x1429ae3d0
namespace f4m_1429ae3d0 {
extern unsigned char DAT_1458d4718[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ae3d0()
{
	FUN_1414a5bf0(DAT_1458d4718, 0);
}
}   // namespace f4m_1429ae3d0

// @f4 0x1429ae780
namespace f4m_1429ae780 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145b5be58;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_1436d8b38;
extern float DAT_1436d8b68;
extern unsigned char DAT_1436d8b60[];
void FUN_14010a0a0(float);
void FUN_142936bcc(void (*)());
void FUN_142b59220();

void FUN_1429ae780()
{
    DAT_1436d8b68 = DAT_1436d8b38;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0(DAT_1436d8b38);
    DAT_145b5be58->vf1(DAT_1436d8b60);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142b59220);
}
}   // namespace f4m_1429ae780

// @f4 0x1429aea40
namespace f4m_1429aea40 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1458d48b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59420();

void FUN_1429aea40()
{
    FUN_1402d1b70(DAT_1458d48b8, "CutNavmeshWhenLandedKeyword_DO", 4, "Keyword used to indicate that a flying actor should cut the navmesh when landed on the ground (not in perches)");
    FUN_142936bcc(FUN_142b59420);
}
}   // namespace f4m_1429aea40

// @f4 0x1429aea80
namespace f4m_1429aea80 {
extern float DAT_1458d4750;
extern float DAT_1458d475c;

// Derives one global setting from another at startup.
void FUN_1429aea80()
{
    DAT_1458d475c = DAT_1458d4750 * 15.0f;
}
}   // namespace f4m_1429aea80

// @f4 0x1429aeaa0
namespace f4m_1429aeaa0 {
extern float DAT_1436d8d44;
extern float DAT_1458d4750;

void FUN_1429aeaa0()
{
    DAT_1458d4750 = DAT_1436d8d44;
}
}   // namespace f4m_1429aeaa0

// @f4 0x1429aeac0
namespace f4m_1429aeac0 {
extern unsigned char DAT_1458d4748[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aeac0()
{
	FUN_1414a5bf0(DAT_1458d4748, 0);
}
}   // namespace f4m_1429aeac0

// @f4 0x1429aead0
namespace f4m_1429aead0 {
extern unsigned char DAT_1458d4880[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59430();

void FUN_1429aead0()
{
    FUN_1402d1b70(DAT_1458d4880, "FurnitureAllowEnterThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the enter anim being blocked.  Use only for one-off furniture where it is intended that the animations pass through world geometry");
    FUN_142936bcc(FUN_142b59430);
}
}   // namespace f4m_1429aead0

// @f4 0x1429aeb10
namespace f4m_1429aeb10 {
extern unsigned char DAT_1458d4848[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59440();

void FUN_1429aeb10()
{
    FUN_1402d1b70(DAT_1458d4848, "FurnitureAllowExitThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the exit anim being blocked.  Mainly for ambush furniture.");
    FUN_142936bcc(FUN_142b59440);
}
}   // namespace f4m_1429aeb10

// @f4 0x1429aeb50
namespace f4m_1429aeb50 {
extern unsigned char DAT_1458d47a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59450();

void FUN_1429aeb50()
{
    FUN_1402d1b70(DAT_1458d47a0, "GunnerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount acctor where the gunner goes");
    FUN_142936bcc(FUN_142b59450);
}
}   // namespace f4m_1429aeb50

// @f4 0x1429aeb90
namespace f4m_1429aeb90 {
extern unsigned char DAT_1458d4768[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59460();

void FUN_1429aeb90()
{
    FUN_1402d1b70(DAT_1458d4768, "PassengerMountKeyword_DO", 4, "Keyword used to flag things that can have passengers");
    FUN_142936bcc(FUN_142b59460);
}
}   // namespace f4m_1429aeb90

// @f4 0x1429aebd0
namespace f4m_1429aebd0 {
extern unsigned char DAT_1458d47d8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59470();

void FUN_1429aebd0()
{
    FUN_1402d1b70(DAT_1458d47d8, "PassengerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount actor where the passenger goes");
    FUN_142936bcc(FUN_142b59470);
}
}   // namespace f4m_1429aebd0

// @f4 0x1429aec10
namespace f4m_1429aec10 {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject DAT_1458d48f0;

void FUN_1402d1b70(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int FUN_142936bcc(void (*function)());
void DAT_142b59480();

// Dynamic initializer: registers the "StayInFurnitureOnDeathKeyword_DO" keyword slot and its release at exit.
void FUN_1429aec10()
{
    FUN_1402d1b70(&DAT_1458d48f0, "StayInFurnitureOnDeathKeyword_DO", 4, "Keyword used on an actor to indicate that they shouldn't be forced out of their furniture when they die");
    FUN_142936bcc(DAT_142b59480);
}
}   // namespace f4m_1429aec10

// @f4 0x1429aec50
namespace f4m_1429aec50 {
extern unsigned char DAT_1458d4810[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b59490();

void FUN_1429aec50()
{
    FUN_1402d1b70(DAT_1458d4810, "VehicleLinkedRefKeyword_DO", 4, "Keyword used when a linked ref is the vehicle an actor should get onto/into if they desire to ride one");
    FUN_142936bcc(FUN_142b59490);
}
}   // namespace f4m_1429aec50

// @f4 0x1429aec90
namespace f4m_1429aec90 {
extern float DAT_1436d8d4c;
extern float DAT_1458d4744;

// Derives one global setting from another at startup.
void FUN_1429aec90()
{
    DAT_1458d4744 = 1.0f / DAT_1436d8d4c;
}
}   // namespace f4m_1429aec90

// @f4 0x1429aed90
namespace f4m_1429aed90 {
extern float DAT_1458d475c;
extern float DAT_1458d4760;

void FUN_1429aed90()
{
    DAT_1458d4760 = DAT_1458d475c;
}
}   // namespace f4m_1429aed90

// @f4 0x1429aedb0
namespace f4m_1429aedb0 {
extern float DAT_1458d4750;
extern float DAT_1458d4754;

void FUN_1429aedb0()
{
    DAT_1458d4754 = DAT_1458d4750;
}
}   // namespace f4m_1429aedb0

// @f4 0x1429aedd0
namespace f4m_1429aedd0 {
extern float DAT_1458d4750;
extern float DAT_1458d4758;

void FUN_1429aedd0()
{
    DAT_1458d4758 = DAT_1458d4750;
}
}   // namespace f4m_1429aedd0

// @f4 0x1429aedf0
namespace f4m_1429aedf0 {
extern "C" float DAT_1458d4744;
extern "C" float DAT_1458d4940;
extern "C" float DAT_1458d4944;
extern "C" float DAT_1458d4948;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aedf0()
{
    float v = DAT_1458d4744;
    DAT_1458d4940 = v;
    DAT_1458d4944 = v;
    DAT_1458d4948 = v;
}
}   // namespace f4m_1429aedf0

// @f4 0x1429aee20
namespace f4m_1429aee20 {
extern "C" float DAT_1436d8d4c;
extern "C" float DAT_1458d4930;
extern "C" float DAT_1458d4934;
extern "C" float DAT_1458d4938;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429aee20()
{
    float v = DAT_1436d8d4c;
    DAT_1458d4930 = v;
    DAT_1458d4934 = v;
    DAT_1458d4938 = v;
}
}   // namespace f4m_1429aee20

// @f4 0x1429aee50
namespace f4m_1429aee50 {
extern unsigned char DAT_1438cd038[];
void FUN_142b59520();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429aee50() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b59520);
}
}   // namespace f4m_1429aee50

// @f4 0x1429aee80
namespace f4m_1429aee80 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429aee80(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429aee80

// @f4 0x1429aee90
namespace f4m_1429aee90 {
extern uint8_t DAT_142b59580;
void* FUN_142936bcc(void*);

void* FUN_1429aee90(void) {
    return FUN_142936bcc(&DAT_142b59580);
}
}   // namespace f4m_1429aee90

// @f4 0x1429aeea0
namespace f4m_1429aeea0 {
extern uint8_t DAT_142b59590;
void* FUN_142936bcc(void*);

void* FUN_1429aeea0(void) {
    return FUN_142936bcc(&DAT_142b59590);
}
}   // namespace f4m_1429aeea0

// @f4 0x1429aeeb0
namespace f4m_1429aeeb0 {
extern uint8_t DAT_142b595a0;
void* FUN_142936bcc(void*);

void* FUN_1429aeeb0(void) {
    return FUN_142936bcc(&DAT_142b595a0);
}
}   // namespace f4m_1429aeeb0

// @f4 0x1429aeec0
namespace f4m_1429aeec0 {
extern unsigned char DAT_1458d4950[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aeec0()
{
	FUN_1414a5bf0(DAT_1458d4950, 0);
}
}   // namespace f4m_1429aeec0

// @f4 0x1429aeed0
namespace f4m_1429aeed0 {
extern unsigned char DAT_1458d4958[];
extern unsigned char DAT_142b595b0[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429aeed0()
{
    InitializeCriticalSection(&DAT_1458d4958);
    FUN_142936bcc((void (*)())&DAT_142b595b0);
}
}   // namespace f4m_1429aeed0

// @f4 0x1429aef40
namespace f4m_1429aef40 {
extern unsigned char DAT_1458d49b0[];
extern unsigned char DAT_142b59620[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429aef40()
{
    InitializeCriticalSection(&DAT_1458d49b0);
    FUN_142936bcc((void (*)())&DAT_142b59620);
}
}   // namespace f4m_1429aef40

// @f4 0x1429aefb0
namespace f4m_1429aefb0 {
extern float DAT_1458d4998;
extern float DAT_1458d49a4;

// Derives one global setting from another at startup.
void FUN_1429aefb0()
{
    DAT_1458d49a4 = DAT_1458d4998 * 15.0f;
}
}   // namespace f4m_1429aefb0

// @f4 0x1429aefd0
namespace f4m_1429aefd0 {
extern float DAT_1436d9070;
extern float DAT_1458d4998;

void FUN_1429aefd0()
{
    DAT_1458d4998 = DAT_1436d9070;
}
}   // namespace f4m_1429aefd0

// @f4 0x1429aeff0
namespace f4m_1429aeff0 {
extern unsigned char DAT_1458d4990[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429aeff0()
{
	FUN_1414a5bf0(DAT_1458d4990, 0);
}
}   // namespace f4m_1429aeff0
