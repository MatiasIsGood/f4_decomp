// src/f4staging/f4blk_141c20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2d030
namespace f4m_141c2d030 {
extern void* DAT_145c0aca0[];
extern char DAT_141c2d160[];
extern unsigned __int64 DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern unsigned __int64 DAT_145c0adc0[];
extern unsigned __int64 DAT_145c0aee0[];
extern unsigned __int64 DAT_145c0b480[];
extern void* DAT_145c0b6c0[];
extern char DAT_141c2d460[];
void FUN_141c2d170();

void FUN_141c2d030(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2d160;
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c2d170;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2d460;
}
}   // namespace f4m_141c2d030

// @f4 0x141c2d0a0
namespace f4m_141c2d0a0 {
int FUN_141c2d0a0()
{
    return 0;
}
}   // namespace f4m_141c2d0a0

// @f4 0x141c2d0b0
namespace f4m_141c2d0b0 {
uint64_t FUN_141c2bf90();
class DispatchInterface141c2d0b0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c2d0b0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2bf90();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c2d0b0_2c*>(value2)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c2d0b0

// @f4 0x141c2d100
namespace f4m_141c2d100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d100()
{
}
}   // namespace f4m_141c2d100

// @f4 0x141c2d110
namespace f4m_141c2d110 {
uint64_t FUN_141c2bfd0();
class DispatchInterface141c2d110_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c2d110(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2bfd0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c2d110_2c*>(value2)->Invoke(arg2 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace f4m_141c2d110

// @f4 0x141c2d160
namespace f4m_141c2d160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d160()
{
}
}   // namespace f4m_141c2d160

// @f4 0x141c2d410
namespace f4m_141c2d410 {
int FUN_141c2cf70(void* object);
extern int DAT_145c0b82c;

void* FUN_141c2d410(void* object)
{
    DAT_145c0b82c = FUN_141c2cf70(object);
    return object;
}
}   // namespace f4m_141c2d410

// @f4 0x141c2d430
namespace f4m_141c2d430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d430()
{
}
}   // namespace f4m_141c2d430

// @f4 0x141c2d440
namespace f4m_141c2d440 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141c2d440()
{
    return 0;
}
}   // namespace f4m_141c2d440

// @f4 0x141c2d450
namespace f4m_141c2d450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d450()
{
}
}   // namespace f4m_141c2d450

// @f4 0x141c2d460
namespace f4m_141c2d460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d460()
{
}
}   // namespace f4m_141c2d460

// @f4 0x141c2d620
namespace f4m_141c2d620 {
extern uint8_t DAT_145c0b850;
extern unsigned char DAT_141c2d740[];
extern uint64_t DAT_145c0aaf0;
extern unsigned char DAT_141c2d790[];
extern uint8_t DAT_145c0b7f2;
extern uint64_t DAT_145c0b630;
extern unsigned char DAT_141c2db80[];
extern uint64_t DAT_145c0ac10;
extern uint64_t DAT_145c0b1b0;
extern unsigned char DAT_141c2db90[];
extern uint64_t DAT_145c0ae50;
extern uint64_t DAT_145c0b2d0;
extern unsigned char DAT_141c2dba0[];
extern uint64_t DAT_145c0af70;
extern uint64_t DAT_145c0b3f0;
extern unsigned char DAT_141c2dbc0[];
extern uint64_t DAT_145c0b750;
extern uint64_t DAT_145c0ad30;
extern unsigned char DAT_141c2d7e0[];
extern uint64_t DAT_145c0b510;
extern uint64_t DAT_145c0b090;

uint32_t FUN_141c2d620()
{
    const uint8_t value1 = DAT_145c0b850;
    if (!(value1 == 0)) {
        return 0;
    }
    DAT_145c0b850 = 1;
    DAT_145c0aaf0 = reinterpret_cast<uintptr_t>(DAT_141c2d740);
    DAT_145c0b7f2 = 0x14;
    DAT_145c0b630 = reinterpret_cast<uintptr_t>(DAT_141c2d790);
    DAT_145c0ac10 = static_cast<uint64_t>(0);
    DAT_145c0b1b0 = reinterpret_cast<uintptr_t>(DAT_141c2db80);
    DAT_145c0ae50 = static_cast<uint64_t>(0);
    DAT_145c0b2d0 = reinterpret_cast<uintptr_t>(DAT_141c2db90);
    DAT_145c0af70 = static_cast<uint64_t>(0);
    DAT_145c0b3f0 = reinterpret_cast<uintptr_t>(DAT_141c2dba0);
    DAT_145c0b750 = static_cast<uint64_t>(0);
    DAT_145c0ad30 = reinterpret_cast<uintptr_t>(DAT_141c2dbc0);
    DAT_145c0b510 = static_cast<uint64_t>(0);
    DAT_145c0b090 = reinterpret_cast<uintptr_t>(DAT_141c2d7e0);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2d620

// @f4 0x141c2d6d0
namespace f4m_141c2d6d0 {
typedef void (*Handler)();
typedef Handler HandlerTable[6][6];

extern HandlerTable DAT_145c0aca0;
extern HandlerTable DAT_145c0ab80;
extern HandlerTable DAT_145c0adc0;
extern HandlerTable DAT_145c0aee0;
extern HandlerTable DAT_145c0b6c0;
extern HandlerTable DAT_145c0b000;
extern HandlerTable DAT_145c0b480;

void DAT_141c2dbc0();
void FUN_141c2d7e0();

void FUN_141c2d6d0(int32_t row, int32_t column)
{
    DAT_145c0aca0[row][column] = DAT_141c2dbc0;
    DAT_145c0ab80[row][column] = nullptr;
    DAT_145c0adc0[row][column] = nullptr;
    DAT_145c0aee0[row][column] = nullptr;
    DAT_145c0b6c0[row][column] = nullptr;
    DAT_145c0b000[row][column] = FUN_141c2d7e0;
    DAT_145c0b480[row][column] = nullptr;
}
}   // namespace f4m_141c2d6d0

// @f4 0x141c2d740
namespace f4m_141c2d740 {
// Returns zero.
int FUN_141c2d740()
{
    return 0;
}
}   // namespace f4m_141c2d740

// @f4 0x141c2d750
namespace f4m_141c2d750 {
struct Object;

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
};

void FUN_141c2bf90();
void FUN_141ba9bc0(void*, unsigned __int64);

void FUN_141c2d750(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c2bf90();
	FUN_141ba9bc0(&apThis->k4, auiArg1);
}
}   // namespace f4m_141c2d750

// @f4 0x141c2d790
namespace f4m_141c2d790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2d790()
{
}
}   // namespace f4m_141c2d790

// @f4 0x141c2d7a0
namespace f4m_141c2d7a0 {
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void FUN_141c2bfd0();
void FUN_141ba9c70(void*, unsigned __int64);

void FUN_141c2d7a0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_141c2bfd0();
	FUN_141ba9c70(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2d7a0

// @f4 0x141c2db60
namespace f4m_141c2db60 {
extern int DAT_145c0b838;
int FUN_141c2d620(void*);

void* FUN_141c2db60(void* apArg1)
{
    DAT_145c0b838 = FUN_141c2d620(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2db60

// @f4 0x141c2db80
namespace f4m_141c2db80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2db80()
{
}
}   // namespace f4m_141c2db80

// @f4 0x141c2db90
namespace f4m_141c2db90 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141c2db90()
{
    return 0;
}
}   // namespace f4m_141c2db90

// @f4 0x141c2dba0
namespace f4m_141c2dba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2dba0()
{
}
}   // namespace f4m_141c2dba0

// @f4 0x141c2dbc0
namespace f4m_141c2dbc0 {
struct NiColorA
{
    float r, g, b, a;
};
extern const NiColorA DAT_143848cb0;    // black with full alpha

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiColorKey : public NiAnimationKey
{
protected:
    NiColorA color;     // 0x04
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiColorKey::Interpolate(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiColorA*>(result) = DAT_143848cb0;
}
}   // namespace f4m_141c2dbc0

// @f4 0x141c2dbf0
namespace f4m_141c2dbf0 {
extern void (*DAT_145c0aac0)();
extern void* DAT_145c0abe0;
extern void (*DAT_145c0ad00)();
extern void* DAT_145c0ae20;
extern void* DAT_145c0af40;
extern void (*DAT_145c0b060)();
extern void (*DAT_145c0b180)();
extern void (*DAT_145c0b2a0)();
extern void (*DAT_145c0b3c0)();
extern void* DAT_145c0b4e0;
extern void (*DAT_145c0b600)();
extern void (*DAT_145c0b720)();
extern uint8_t DAT_145c0b7ec;
extern bool DAT_145c0b878;

void FUN_141c2dd20();
void FUN_141c2dd70();
void FUN_141c2ddc0();
void FUN_141c2de10();
void FUN_141c2de90();
void FUN_141c2e440();
void FUN_141c2e450();
void FUN_141c2e460();

int FUN_141c2dbf0()
{
    if (DAT_145c0b878) {
        return 0;
    }
    DAT_145c0b878 = true;
    DAT_145c0aac0 = FUN_141c2dd20;
    DAT_145c0b7ec = 20;
    DAT_145c0b600 = FUN_141c2dd70;
    DAT_145c0abe0 = 0;
    DAT_145c0b180 = FUN_141c2e440;
    DAT_145c0ae20 = 0;
    DAT_145c0b2a0 = FUN_141c2e450;
    DAT_145c0af40 = 0;
    DAT_145c0b3c0 = FUN_141c2e460;
    DAT_145c0b4e0 = 0;
    DAT_145c0ad00 = FUN_141c2ddc0;
    DAT_145c0b060 = FUN_141c2de10;
    DAT_145c0b720 = FUN_141c2de90;
    return 1;
}
}   // namespace f4m_141c2dbf0

// @f4 0x141c2dcb0
namespace f4m_141c2dcb0 {
extern void* DAT_145c0aca0[];
extern unsigned __int64 DAT_145c0ab80[];
extern void* DAT_145c0b000[];
extern unsigned __int64 DAT_145c0adc0[];
extern unsigned __int64 DAT_145c0aee0[];
extern unsigned __int64 DAT_145c0b480[];
extern void* DAT_145c0b6c0[];
void FUN_141c2ddc0();
void FUN_141c2de10();
void FUN_141c2de90();

void FUN_141c2dcb0(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c2ddc0;
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c2de10;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c2de90;
}
}   // namespace f4m_141c2dcb0

// @f4 0x141c2dd20
namespace f4m_141c2dd20 {
// Reports that no special handling is requested.
int FUN_141c2dd20()
{
    return 0;
}
}   // namespace f4m_141c2dd20

// @f4 0x141c2dd30
namespace f4m_141c2dd30 {
// The two halves of the object updated here.  src: reasoned name
struct UpdateState {
    uint32_t m_uiField0;        // 0x00
    uint32_t m_uiField4;        // 0x04
};

extern "C" void FUN_141c2bf90(UpdateState* state, void* argument);
extern "C" void FUN_141ba96e0(void* part, void* argument);

// Updates both halves of the state from the same argument.  src: reasoned name
void FUN_141c2dd30(UpdateState* state, void* argument)
{
    FUN_141c2bf90(state, argument);
    FUN_141ba96e0((char*)state + 4, argument);
}
}   // namespace f4m_141c2dd30

// @f4 0x141c2dd70
namespace f4m_141c2dd70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2dd70()
{
}
}   // namespace f4m_141c2dd70

// @f4 0x141c2dd80
namespace f4m_141c2dd80 {
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void FUN_141c2bfd0();
void FUN_141ba9790(void*, unsigned __int64);

void FUN_141c2dd80(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_141c2bfd0();
	FUN_141ba9790(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2dd80

// @f4 0x141c2ddc0
namespace f4m_141c2ddc0 {
// src: PC_PDB_2019 0x141c2ddc0

extern float DAT_142c48d60;

class NiQuaternion
{
public:
    float m_fw;
    float m_fx;
    float m_fy;
    float m_fz;

    NiQuaternion(float fw, float fx, float fy, float fz);
};

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiRotKey
{
protected:
    // src: PC_PDB_2019 0x141c2ddc0
    static void Interpolate(float fTime, const NiAnimationKey* pKey0,
                            const NiAnimationKey* pKey1, void* pResult);
};

void NiRotKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
                           const NiAnimationKey* pKey1, void* pResult)
{
    *static_cast<NiQuaternion*>(pResult) = NiQuaternion(DAT_142c48d60, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141c2ddc0
