// src/f4staging/f4blk_1424c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424cc000
namespace f4m_1424cc000 {
float FUN_1424cc000()
{
    return 0.0f;
}
}   // namespace f4m_1424cc000

// @f4 0x1424cc010
namespace f4m_1424cc010 {
float FUN_1424cc010()
{
    return 0.0f;
}
}   // namespace f4m_1424cc010

// @f4 0x1424cc020
namespace f4m_1424cc020 {
// Always returns zero.
float FUN_1424cc020()
{
    return 0.0f;
}
}   // namespace f4m_1424cc020

// @f4 0x1424cc030
namespace f4m_1424cc030 {
class NullMovementState;

bool FUN_1424cc030(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc030

// @f4 0x1424cc040
namespace f4m_1424cc040 {
extern int DAT_146593f10;
extern int DAT_146593f18;
extern int DAT_146593f1c;
extern int DAT_146593f20;
extern int DAT_146593f24;
extern int DAT_146593f28;
extern int DAT_146593f2c;
extern int DAT_146593f30;
extern int DAT_146593f38;
extern unsigned char DAT_142c4ad08[];
extern void* DAT_146593f08;
void* FUN_142936bcc(void (*)());
void FUN_142c021c0();

void* FUN_1424cc040()
{
    if ((DAT_146593f38 & 1) == 0)
    {
        DAT_146593f10 = 0;
        DAT_146593f38 = DAT_146593f38 | 1;
        DAT_146593f18 = 0x3f800000;
        DAT_146593f1c = 0x3f800000;
        DAT_146593f20 = 0x3f800000;
        DAT_146593f24 = 0x3f800000;
        DAT_146593f08 = DAT_142c4ad08;
        DAT_146593f28 = 0x3f800000;
        DAT_146593f2c = 0x3f800000;
        DAT_146593f30 = 0x3f800000;
        FUN_142936bcc(FUN_142c021c0);
    }
    return &DAT_146593f08;
}
}   // namespace f4m_1424cc040

// @f4 0x1424cc0e0
namespace f4m_1424cc0e0 {
float FUN_1424cc0e0()
{
    return 0.0f;
}
}   // namespace f4m_1424cc0e0

// @f4 0x1424cc0f0
namespace f4m_1424cc0f0 {
class NullMovementState;

int FUN_1424cc0f0(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cc0f0

// @f4 0x1424cc100
namespace f4m_1424cc100 {
class NullMovementState;

bool FUN_1424cc100(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc100

// @f4 0x1424cc110
namespace f4m_1424cc110 {
class NullMovementState;

int FUN_1424cc110(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cc110

// @f4 0x1424cc120
namespace f4m_1424cc120 {
class NullMovementState;

bool FUN_1424cc120(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc120

// @f4 0x1424cc130
namespace f4m_1424cc130 {
class NullMovementState;

bool FUN_1424cc130(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc130

// @f4 0x1424cc140
namespace f4m_1424cc140 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const
{
}
}   // namespace f4m_1424cc140

// @f4 0x1424cc150
namespace f4m_1424cc150 {
class NullMovementState;

bool FUN_1424cc150(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc150

// @f4 0x1424cc160
namespace f4m_1424cc160 {
class NullMovementState;

bool FUN_1424cc160(const NullMovementState*)
{
    return true;
}
}   // namespace f4m_1424cc160

// @f4 0x1424cc170
namespace f4m_1424cc170 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetMaxAngles(NiPoint3& maxAngles) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetMaxAngles(NiPoint3& maxAngles) const
{
}
}   // namespace f4m_1424cc170

// @f4 0x1424cc180
namespace f4m_1424cc180 {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetLookingLocation(NiPoint3& location) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetLookingLocation(NiPoint3& location) const
{
}
}   // namespace f4m_1424cc180

// @f4 0x1424cc190
namespace f4m_1424cc190 {
class NullMovementState;

bool FUN_1424cc190(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc190

// @f4 0x1424cc1a0
namespace f4m_1424cc1a0 {
class NullMovementState;

bool FUN_1424cc1a0(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cc1a0

// @f4 0x1424cc1b0
namespace f4m_1424cc1b0 {
struct MovementStateTarget_1424cc1b0;

struct MovementStateTarget_1424cc1b0 {
    virtual void Unused0();
    virtual void Forward();
};

struct MovementState_1424cc1b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc1b0* GetTarget();
};

// src: RTTI (slot 1 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 1 of the object the state's virtual
// function 33 returns.
void FUN_1424cc1b0(MovementState_1424cc1b0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc1b0

// @f4 0x1424cc1e0
namespace f4m_1424cc1e0 {
struct MovementStateTarget_1424cc1e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Forward(void* argument);
};

struct MovementState_1424cc1e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc1e0* GetTarget();
};

// src: RTTI (slot 10 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 10 of the object the
// state's virtual function 33 returns.
void FUN_1424cc1e0(MovementState_1424cc1e0* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc1e0

// @f4 0x1424cc210
namespace f4m_1424cc210 {
struct MovementStateTarget_1424cc210;

struct MovementStateTarget_1424cc210 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Forward();
};

struct MovementState_1424cc210 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc210* GetTarget();
};

// src: RTTI (slot 11 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 11 of the object the state's virtual
// function 33 returns.
void FUN_1424cc210(MovementState_1424cc210* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc210

// @f4 0x1424cc240
namespace f4m_1424cc240 {
struct MovementStateTarget_1424cc240;

struct MovementStateTarget_1424cc240 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Forward();
};

struct MovementState_1424cc240 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc240* GetTarget();
};

// src: RTTI (slot 12 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 12 of the object the state's virtual
// function 33 returns.
void FUN_1424cc240(MovementState_1424cc240* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc240

// @f4 0x1424cc270
namespace f4m_1424cc270 {
struct MovementStateTarget_1424cc270;

struct MovementStateTarget_1424cc270 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Forward();
};

struct MovementState_1424cc270 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc270* GetTarget();
};

// src: RTTI (slot 13 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 13 of the object the state's virtual
// function 33 returns.
void FUN_1424cc270(MovementState_1424cc270* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc270

// @f4 0x1424cc2a0
namespace f4m_1424cc2a0 {
struct MovementStateTarget_1424cc2a0;

struct MovementStateTarget_1424cc2a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Forward();
};

struct MovementState_1424cc2a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc2a0* GetTarget();
};

// src: RTTI (slot 14 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 14 of the object the state's virtual
// function 33 returns.
void FUN_1424cc2a0(MovementState_1424cc2a0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc2a0

// @f4 0x1424cc2d0
namespace f4m_1424cc2d0 {
struct MovementStateTarget_1424cc2d0;

struct MovementStateTarget_1424cc2d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Forward();
};

struct MovementState_1424cc2d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc2d0* GetTarget();
};

// src: RTTI (slot 15 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 15 of the object the state's virtual
// function 33 returns.
void FUN_1424cc2d0(MovementState_1424cc2d0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc2d0

// @f4 0x1424cc300
namespace f4m_1424cc300 {
struct MovementStateTarget_1424cc300 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Forward();
};

struct MovementState_1424cc300 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc300* GetTarget();
};

// src: RTTI (slot 16 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 16 of the object the state's virtual
// function 33 returns.
void FUN_1424cc300(MovementState_1424cc300* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc300

// @f4 0x1424cc330
namespace f4m_1424cc330 {
struct Result_1424cc330 {
	virtual void R0();
	virtual void R1();
	virtual void R2();
	virtual void R3();
	virtual void R4();
	virtual void R5();
	virtual void R6();
	virtual void R7();
	virtual void R8();
	virtual void R9();
	virtual void R10();
	virtual void R11();
	virtual void R12();
	virtual void R13();
	virtual void R14();
	virtual void R15();
	virtual void R16();
	virtual void* Forward();
};

struct Target_1424cc330 {
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void* V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual Result_1424cc330* V33();

	void* FUN_1424cc330();
};

void* Target_1424cc330::FUN_1424cc330()
{
	Result_1424cc330* r = V33();
	return r->Forward();
}
}   // namespace f4m_1424cc330

// @f4 0x1424cc360
namespace f4m_1424cc360 {
struct MovementStateTarget_1424cc360 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Forward(void* argument);
};

struct MovementState_1424cc360 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc360* GetTarget();
};

// src: RTTI (slot 18 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 18 of the object the
// state's virtual function 33 returns.
void FUN_1424cc360(MovementState_1424cc360* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc360

// @f4 0x1424cc390
namespace f4m_1424cc390 {
struct MovementStateTarget_1424cc390 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Forward();
};

struct MovementState_1424cc390 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc390* GetTarget();
};

// src: RTTI (slot 19 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 19 of the object the state's virtual
// function 33 returns.
void FUN_1424cc390(MovementState_1424cc390* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc390

// @f4 0x1424cc3c0
namespace f4m_1424cc3c0 {
struct MovementStateTarget_1424cc3c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Forward();
};

struct MovementState_1424cc3c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc3c0* GetTarget();
};

// src: RTTI (slot 20 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 20 of the object the state's virtual
// function 33 returns.
void FUN_1424cc3c0(MovementState_1424cc3c0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc3c0

// @f4 0x1424cc3f0
namespace f4m_1424cc3f0 {
struct MovementStateTarget_1424cc3f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Forward();
};

struct MovementState_1424cc3f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc3f0* GetTarget();
};

// src: RTTI (slot 21 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 21 of the object the state's virtual
// function 33 returns.
void FUN_1424cc3f0(MovementState_1424cc3f0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc3f0

// @f4 0x1424cc420
namespace f4m_1424cc420 {
struct MovementStateTarget_1424cc420 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Forward();
};

struct MovementState_1424cc420 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc420* GetTarget();
};

// src: RTTI (slot 22 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 22 of the object the state's virtual
// function 33 returns.
void FUN_1424cc420(MovementState_1424cc420* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc420

// @f4 0x1424cc450
namespace f4m_1424cc450 {
struct Position {
    float x;
    float y;
    float z;
};

struct Location;
struct SpatialObject;

struct LocationProvider {
    virtual void Destroy();
    virtual void Reset();
    virtual void Describe(Location* location);
};

struct SpatialDispatch {
    void* objectMethods[3];
    void (*readPosition)(SpatialObject*, Position*);
    void* geometryMethods[29];
    LocationProvider* (*getLocationProvider)(SpatialObject*);
};

struct SpatialObject {
    const SpatialDispatch* dispatch;
};

void FUN_1424892e0(Location*, const Position*);

void FUN_1424cc450(SpatialObject* object, Location* location)
{
    LocationProvider* provider = object->dispatch->getLocationProvider(object);
    provider->Describe(location);
    Position position;
    object->dispatch->readPosition(object, &position);
    FUN_1424892e0(location, &position);
}
}   // namespace f4m_1424cc450

// @f4 0x1424cc4b0
namespace f4m_1424cc4b0 {
struct MovementStateTarget_1424cc4b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Forward();
};

struct MovementState_1424cc4b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc4b0* GetTarget();
};

// src: RTTI (slot 23 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 23 of the object the state's virtual
// function 33 returns.
void FUN_1424cc4b0(MovementState_1424cc4b0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc4b0

// @f4 0x1424cc4e0
namespace f4m_1424cc4e0 {
struct MovementStateTarget_1424cc4e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Forward();
};

struct MovementState_1424cc4e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc4e0* GetTarget();
};

// src: RTTI (slot 24 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 24 of the object the state's virtual
// function 33 returns.
void FUN_1424cc4e0(MovementState_1424cc4e0* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc4e0

// @f4 0x1424cc510
namespace f4m_1424cc510 {
struct MovementStateTarget_1424cc510 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Forward(void* argument);
};

struct MovementState_1424cc510 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc510* GetTarget();
};

// src: RTTI (slot 25 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 25 of the object the
// state's virtual function 33 returns.
void FUN_1424cc510(MovementState_1424cc510* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc510

// @f4 0x1424cc540
namespace f4m_1424cc540 {
struct MovementStateTarget_1424cc540 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Forward(void* first, void* second);
};

struct MovementState_1424cc540 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc540* GetTarget();
};

// src: RTTI (slot 26 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its two arguments to virtual function 26 of the object the
// state's virtual function 33 returns.
void FUN_1424cc540(MovementState_1424cc540* state, void* first, void* second)
{
    state->GetTarget()->Forward(first, second);
}
}   // namespace f4m_1424cc540

// @f4 0x1424cc580
namespace f4m_1424cc580 {
struct MovementStateTarget_1424cc580 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Forward();
};

struct MovementState_1424cc580 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc580* GetTarget();
};

// src: RTTI (slot 27 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 27 of the object the state's virtual
// function 33 returns.
void FUN_1424cc580(MovementState_1424cc580* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc580

// @f4 0x1424cc5b0
namespace f4m_1424cc5b0 {
struct MovementStateTarget_1424cc5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Forward(float value, void* argument);
};

struct MovementState_1424cc5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc5b0* GetTarget();
};

// src: RTTI (slot 28 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call with its float and pointer arguments to virtual function 28 of
// the object the state's virtual function 33 returns.
void FUN_1424cc5b0(MovementState_1424cc5b0* state, float value, void* argument)
{
    state->GetTarget()->Forward(value, argument);
}
}   // namespace f4m_1424cc5b0

// @f4 0x1424cc5f0
namespace f4m_1424cc5f0 {
struct MovementStateTarget_1424cc5f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Forward(void* argument);
};

struct MovementState_1424cc5f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc5f0* GetTarget();
};

// src: RTTI (slot 29 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 29 of the object the
// state's virtual function 33 returns.
void FUN_1424cc5f0(MovementState_1424cc5f0* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc5f0

// @f4 0x1424cc620
namespace f4m_1424cc620 {
struct MovementStateTarget_1424cc620 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Forward(void* argument);
};

struct MovementState_1424cc620 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc620* GetTarget();
};

// src: RTTI (slot 30 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 30 of the object the
// state's virtual function 33 returns.
void FUN_1424cc620(MovementState_1424cc620* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace f4m_1424cc620

// @f4 0x1424cc650
namespace f4m_1424cc650 {
struct MovementStateTarget_1424cc650 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Forward();
};

struct MovementState_1424cc650 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc650* GetTarget();
};

// src: RTTI (slot 31 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 31 of the object the state's virtual
// function 33 returns.
void FUN_1424cc650(MovementState_1424cc650* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc650

// @f4 0x1424cc680
namespace f4m_1424cc680 {
struct MovementStateTarget_1424cc680 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Forward();
};

struct MovementState_1424cc680 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget_1424cc680* GetTarget();
};

// src: RTTI (slot 32 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 32 of the object the state's virtual
// function 33 returns.
void FUN_1424cc680(MovementState_1424cc680* state)
{
    state->GetTarget()->Forward();
}
}   // namespace f4m_1424cc680

// @f4 0x1424cc740
namespace f4m_1424cc740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1a8];
    void* m1b0; // +0x1b0
    void* m1b8; // +0x1b8
    unsigned short m1c0; // +0x1c0
    uint8_t pad1c2[0x6];
    float m1c8; // +0x1c8
    float m1cc; // +0x1cc
    float m1d0; // +0x1d0
    uint8_t pad1d4[0x4];
    void* m1d8; // +0x1d8
    unsigned short m1e0; // +0x1e0
    uint8_t pad1e2[0x6];
    float m1e8; // +0x1e8
    float m1ec; // +0x1ec
    float m1f0; // +0x1f0
    uint8_t pad1f4[0x4];
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    void* m208; // +0x208
    void* m210; // +0x210
    void* m218; // +0x218
    void* m220; // +0x220
    void* m228; // +0x228
    void* m230; // +0x230
    int m238; // +0x238
    uint8_t pad23c[0x4];
    unsigned char m240; // +0x240
    uint8_t pad241[0x7];
    void* m248; // +0x248
    void* m250; // +0x250
    int m258; // +0x258
    uint8_t pad25c[0x4];
    unsigned char m260; // +0x260
    uint8_t pad261[0x7];
    void* m268; // +0x268
    void* m270; // +0x270
    int m278; // +0x278
    uint8_t pad27c[0x4];
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    void* m288; // +0x288
    void* m290; // +0x290
    int m298; // +0x298
    uint8_t pad29c[0x4];
    unsigned char m2a0; // +0x2a0
    uint8_t pad2a1[0x7];
    void* m2a8; // +0x2a8
    void* m2b0; // +0x2b0
    int m2b8; // +0x2b8
    uint8_t pad2bc[0x4];
    unsigned char m2c0; // +0x2c0
    uint8_t pad2c1[0x7];
    void* m2c8; // +0x2c8
    void* m2d0; // +0x2d0
    int m2d8; // +0x2d8
    uint8_t pad2dc[0x4];
    unsigned char m2e0; // +0x2e0
    uint8_t pad2e1[0x7];
    void* m2e8; // +0x2e8
    void* m2f0; // +0x2f0
    void* m2f8; // +0x2f8
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_14302e7d0[];
void FUN_141b10d00(void*);
void FUN_1424d3030(void*, void*, void*, void*);

void* FUN_1424cc740(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, void* apArg8)
{
    FUN_1424d3030(apArg1, apArg2, apArg3, apArg4);
    apArg1->m1b0 = apArg2;
    apArg1->m0 = DAT_14302e7d0;
    apArg1->m1b8 = 0;
    apArg1->m1c0 = 0xffff;
    apArg1->m1c8 = DAT_145c08da0;
    apArg1->m1cc = DAT_145c08da4;
    (&apArg1->m1d0)[0] = DAT_145c08da8;
    apArg1->m1e0 = 0xffff;
    apArg1->m1d8 = 0;
    apArg1->m1e8 = DAT_145c08da0;
    apArg1->m1ec = DAT_145c08da4;
    (&apArg1->m1f0)[0] = DAT_145c08da8;
    apArg1->m1f8 = apArg6;
    apArg1->m210 = apArg4;
    apArg1->m200 = apArg7;
    apArg1->m220 = apArg3;
    apArg1->m208 = apArg8;
    (&apArg1->m218)[0] = apArg5;
    apArg1->m228 = 0;
    apArg1->m230 = 0;
    apArg1->m238 = 0;
    FUN_141b10d00(&apArg1->m240);
    apArg1->m248 = 0;
    apArg1->m250 = 0;
    apArg1->m258 = 0;
    FUN_141b10d00(&apArg1->m260);
    apArg1->m268 = 0;
    apArg1->m270 = 0;
    apArg1->m278 = 0;
    FUN_141b10d00(&apArg1->m280);
    apArg1->m288 = 0;
    apArg1->m290 = 0;
    apArg1->m298 = 0;
    FUN_141b10d00(&apArg1->m2a0);
    apArg1->m2a8 = 0;
    apArg1->m2b0 = 0;
    apArg1->m2b8 = 0;
    FUN_141b10d00(&apArg1->m2c0);
    apArg1->m2c8 = 0;
    apArg1->m2d0 = 0;
    apArg1->m2d8 = 0;
    FUN_141b10d00(&apArg1->m2e0);
    apArg1->m2e8 = 0;
    apArg1->m2f0 = 0;
    apArg1->m2f8 = 0;
    return apArg1;
}
}   // namespace f4m_1424cc740

// @f4 0x1424cce60
namespace f4m_1424cce60 {
// src: PC_PDB_2019 0x1424cce60

struct BSPathSmootherPOV
{
    int32_t ePovType;   // 0x00
};

struct BSPathSmootherPOVLink
{
    char unk00[0x60];
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOV* pPov;   // 0x00
    char unk08[8];             // 0x08
};

template <class Node, class Link>
class AStarNode
{
public:
    float fCost;        // 0x00
    float fHeuristic;   // 0x04
    Node NodeData;      // 0x08
};

template <class T>
class BSScrapArray
{
public:
    T* data;             // 0x00
    uint32_t size;       // 0x08
    uint32_t capacity;   // 0x0c
    char unk10[16];      // 0x10
};

template <class T, int N>
class BSTSmallArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    T inlineData[N];
};

class BSPathSmootherPOVSearch
{
public:
    virtual bool GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

private:
    bool CheckAndAddNodeConnection(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                   const BSPathSmootherPOV& aPov,
                                   BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);
    void CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV*>& aPovs,
                                    const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

    char unk08[0x220];                                            // 0x08
    BSScrapArray<BSPathSmootherPOV*> LeftPOVs;                    // 0x228
    BSScrapArray<BSPathSmootherPOV*> RightPOVs;                   // 0x248
    BSScrapArray<BSPathSmootherPOV*> AvoidNodePOVs;               // 0x268
    BSScrapArray<BSPathSmootherPOV*> StartEdgeHelperPOVs;         // 0x288
    BSScrapArray<BSPathSmootherPOV*> GoalEdgeHelperPOVs;          // 0x2a8
    BSScrapArray<BSPathSmootherPOV*> AvoidNodeHelpers;            // 0x2c8
    char unk2e8[8];                                               // 0x2e8
    BSPathSmootherPOV* pGoalPov;                                  // 0x2f0
};

bool BSPathSmootherPOVSearch::GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                                 BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes)
{
    CheckAndAddNodeConnection(apNode, *pGoalPov, arRetNodes);

    int32_t ePovType = apNode->NodeData.pPov->ePovType;
    if (ePovType == 0)
    {
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 1)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 2)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(StartEdgeHelperPOVs, apNode, arRetNodes);
    }
    else
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }

    CheckAndAddNodeConnections(AvoidNodePOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(GoalEdgeHelperPOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(AvoidNodeHelpers, apNode, arRetNodes);
    return true;
}
}   // namespace f4m_1424cce60

// @f4 0x1424ccf70
namespace f4m_1424ccf70 {
class BSPathSmootherPOVSearch;

// src: RTTI (slot 2 of BSPathSmootherPOVSearch's vtable); the function's name is not known. Answers whether the state
// record the argument points to (its pointer at +0x8) has the value 3 in its first field.
bool FUN_1424ccf70(BSPathSmootherPOVSearch* object, void** argument)
{
    return *static_cast<int*>(argument[1]) == 3;
}
}   // namespace f4m_1424ccf70

// @f4 0x1424ccf90
namespace f4m_1424ccf90 {
void FUN_1424cd0e0(void*);
void FUN_1424cd1e0(void*);
void FUN_1424cd990(void*);
void FUN_1424ce180(void*);
void FUN_1424ce500(void*);
void FUN_1424ce600(void*);

void FUN_1424ccf90(void* apArg1)
{
    FUN_1424cd0e0(apArg1);
    FUN_1424cd1e0(apArg1);
    FUN_1424ce500(apArg1);
    FUN_1424cd990(apArg1);
    FUN_1424ce180(apArg1);
    FUN_1424ce600(apArg1);
}
}   // namespace f4m_1424ccf90

// @f4 0x1424ccfe0
namespace f4m_1424ccfe0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1424d1bb0(uint64_t, uint8_t);
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);
void FUN_141b14580(uint64_t, uint64_t);

void FUN_1424ccfe0(int64_t argument1)

{
  uint64_t value1;
  uint64_t value2;
  
  FUN_1424d1bb0((uint64_t)(argument1 + 0x228),(uint8_t)(1));
  FUN_1424d1bb0((uint64_t)(argument1 + 0x248),(uint8_t)(1));
  FUN_1424d1bb0((uint64_t)(argument1 + 0x268),(uint8_t)(1));
  FUN_1424d1bb0((uint64_t)(argument1 + 0x288),(uint8_t)(1));
  FUN_1424d1bb0((uint64_t)(argument1 + 0x2a8),(uint8_t)(1));
  FUN_1424d1bb0((uint64_t)(argument1 + 0x2c8),(uint8_t)(1));
  value1 = *(uint64_t *)(argument1 + 0x2e8);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  FUN_141b14580((uint64_t)(value2),(uint64_t)(value1));
  value1 = *(uint64_t *)(argument1 + 0x2f0);
  *(uint64_t *)(argument1 + 0x2e8) = 0;
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  FUN_141b14580((uint64_t)(value2),(uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x2f0) = 0;
  return;
}
}   // namespace f4m_1424ccfe0
