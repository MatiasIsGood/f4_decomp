// src/f4staging/f4blk_142b20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b22020
namespace f4m_142b22020 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b22020()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b22020

// @f4 0x142b22060
namespace f4m_142b22060 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aaba0();
};

extern void (PmfOwner::*DAT_146580fe0)();

// stores a pointer to member
void FUN_142b22060()
{
    DAT_146580fe0 = &PmfOwner::FUN_1422aaba0;
}
}   // namespace f4m_142b22060

// @f4 0x142b22090
namespace f4m_142b22090 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422ab480();
};

extern void (PmfOwner::*DAT_146580fb0)();

// stores a pointer to member
void FUN_142b22090()
{
    DAT_146580fb0 = &PmfOwner::FUN_1422ab480;
}
}   // namespace f4m_142b22090

// @f4 0x142b220c0
namespace f4m_142b220c0 {
struct CallbackBaseFirst142b220c0 { int firstBase; };
struct CallbackBaseSecond142b220c0 { int secondBase; };
class CallbackOwner142b220c0 : public CallbackBaseFirst142b220c0, public CallbackBaseSecond142b220c0 {
public:
    void FUN_1422ab090();
};
extern void (CallbackOwner142b220c0::*DAT_146581000)();

void FUN_142b220c0()
{
    DAT_146581000 = &CallbackOwner142b220c0::FUN_1422ab090;
}
}   // namespace f4m_142b220c0

// @f4 0x142b220f0
namespace f4m_142b220f0 {
struct CallbackBaseFirst142b220f0 { int firstBase; };
struct CallbackBaseSecond142b220f0 { int secondBase; };
class CallbackOwner142b220f0 : public CallbackBaseFirst142b220f0, public CallbackBaseSecond142b220f0 {
public:
    void FUN_1422ab0d0();
};
extern void (CallbackOwner142b220f0::*DAT_146581010)();

void FUN_142b220f0()
{
    DAT_146581010 = &CallbackOwner142b220f0::FUN_1422ab0d0;
}
}   // namespace f4m_142b220f0

// @f4 0x142b22120
namespace f4m_142b22120 {
struct CallbackBaseFirst142b22120 { int firstBase; };
struct CallbackBaseSecond142b22120 { int secondBase; };
class CallbackOwner142b22120 : public CallbackBaseFirst142b22120, public CallbackBaseSecond142b22120 {
public:
    void FUN_1422ab0a0();
};
extern void (CallbackOwner142b22120::*DAT_146581020)();

void FUN_142b22120()
{
    DAT_146581020 = &CallbackOwner142b22120::FUN_1422ab0a0;
}
}   // namespace f4m_142b22120

// @f4 0x142b22150
namespace f4m_142b22150 {
void FUN_1422ab1c0();

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    void (*invoke)();
    CallbackState state;
};

extern CallbackBinding DAT_146581030;

void FUN_142b22150()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = FUN_1422ab1c0;
    DAT_146581030 = binding;
}
}   // namespace f4m_142b22150

// @f4 0x142b22180
namespace f4m_142b22180 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422ab1f0();
};

extern void (PmfOwner::*DAT_146581040)();

// stores a pointer to member
void FUN_142b22180()
{
    DAT_146581040 = &PmfOwner::FUN_1422ab1f0;
}
}   // namespace f4m_142b22180

// @f4 0x142b221b0
namespace f4m_142b221b0 {
struct CallbackBaseFirst142b221b0 { int firstBase; };
struct CallbackBaseSecond142b221b0 { int secondBase; };
class CallbackOwner142b221b0 : public CallbackBaseFirst142b221b0, public CallbackBaseSecond142b221b0 {
public:
    void FUN_1422ab250();
};
extern void (CallbackOwner142b221b0::*DAT_146581050)();

void FUN_142b221b0()
{
    DAT_146581050 = &CallbackOwner142b221b0::FUN_1422ab250;
}
}   // namespace f4m_142b221b0

// @f4 0x142b221e0
namespace f4m_142b221e0 {
struct StaticDispatchReceiver_142b221e0State {};
struct StaticDispatchReceiver_142b221e0Target {};
class StaticDispatchReceiver_142b221e0 : public StaticDispatchReceiver_142b221e0State, public StaticDispatchReceiver_142b221e0Target {
public:
    void FUN_1422ab280(void* event);
};

extern void (StaticDispatchReceiver_142b221e0::*DAT_146581060)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b221e0() {
    DAT_146581060 = &StaticDispatchReceiver_142b221e0::FUN_1422ab280;
}
}   // namespace f4m_142b221e0

// @f4 0x142b22210
namespace f4m_142b22210 {
struct CallbackBaseFirst142b22210 { int firstBase; };
struct CallbackBaseSecond142b22210 { int secondBase; };
class CallbackOwner142b22210 : public CallbackBaseFirst142b22210, public CallbackBaseSecond142b22210 {
public:
    void FUN_1422ab290();
};
extern void (CallbackOwner142b22210::*DAT_146581070)();

void FUN_142b22210()
{
    DAT_146581070 = &CallbackOwner142b22210::FUN_1422ab290;
}
}   // namespace f4m_142b22210

// @f4 0x142b22240
namespace f4m_142b22240 {
struct CallbackBaseFirst142b22240 { int firstBase; };
struct CallbackBaseSecond142b22240 { int secondBase; };
class CallbackOwner142b22240 : public CallbackBaseFirst142b22240, public CallbackBaseSecond142b22240 {
public:
    void FUN_1422ab2a0();
};
extern void (CallbackOwner142b22240::*DAT_146581080)();

void FUN_142b22240()
{
    DAT_146581080 = &CallbackOwner142b22240::FUN_1422ab2a0;
}
}   // namespace f4m_142b22240

// @f4 0x142b22270
namespace f4m_142b22270 {
struct CallbackBaseFirst142b22270 { int firstBase; };
struct CallbackBaseSecond142b22270 { int secondBase; };
class CallbackOwner142b22270 : public CallbackBaseFirst142b22270, public CallbackBaseSecond142b22270 {
public:
    void FUN_1422ab2b0();
};
extern void (CallbackOwner142b22270::*DAT_146581090)();

void FUN_142b22270()
{
    DAT_146581090 = &CallbackOwner142b22270::FUN_1422ab2b0;
}
}   // namespace f4m_142b22270

// @f4 0x142b222a0
namespace f4m_142b222a0 {
struct CallbackBaseFirst142b222a0 { int firstBase; };
struct CallbackBaseSecond142b222a0 { int secondBase; };
class CallbackOwner142b222a0 : public CallbackBaseFirst142b222a0, public CallbackBaseSecond142b222a0 {
public:
    void FUN_1422aaa00();
};
extern void (CallbackOwner142b222a0::*DAT_146580ff0)();

void FUN_142b222a0()
{
    DAT_146580ff0 = &CallbackOwner142b222a0::FUN_1422aaa00;
}
}   // namespace f4m_142b222a0

// @f4 0x142b222d0
namespace f4m_142b222d0 {
struct CallbackBaseFirst142b222d0 { int firstBase; };
struct CallbackBaseSecond142b222d0 { int secondBase; };
class CallbackOwner142b222d0 : public CallbackBaseFirst142b222d0, public CallbackBaseSecond142b222d0 {
public:
    void FUN_1422ab3e0();
};
extern void (CallbackOwner142b222d0::*DAT_1465810f0)();

void FUN_142b222d0()
{
    DAT_1465810f0 = &CallbackOwner142b222d0::FUN_1422ab3e0;
}
}   // namespace f4m_142b222d0

// @f4 0x142b22300
namespace f4m_142b22300 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* FUN_1422ab3f0();

extern HavokCreateEntry DAT_146581100;

// src: reasoned name (static initializer storing a create function and cleared flags)
void FUN_142b22300()
{
    HavokCreateEntry entry = {FUN_1422ab3f0, HavokCreateFlags()};
    DAT_146581100 = entry;
}
}   // namespace f4m_142b22300

// @f4 0x142b22330
namespace f4m_142b22330 {
struct CallbackBaseFirst142b22330 { int firstBase; };
struct CallbackBaseSecond142b22330 { int secondBase; };
class CallbackOwner142b22330 : public CallbackBaseFirst142b22330, public CallbackBaseSecond142b22330 {
public:
    void FUN_1422ab470();
};
extern void (CallbackOwner142b22330::*DAT_146581110)();

void FUN_142b22330()
{
    DAT_146581110 = &CallbackOwner142b22330::FUN_1422ab470;
}
}   // namespace f4m_142b22330

// @f4 0x142b22360
namespace f4m_142b22360 {
struct CallbackBaseFirst142b22360 { int firstBase; };
struct CallbackBaseSecond142b22360 { int secondBase; };
class CallbackOwner142b22360 : public CallbackBaseFirst142b22360, public CallbackBaseSecond142b22360 {
public:
    void FUN_1422ab5e0();
};
extern void (CallbackOwner142b22360::*DAT_146581120)();

void FUN_142b22360()
{
    DAT_146581120 = &CallbackOwner142b22360::FUN_1422ab5e0;
}
}   // namespace f4m_142b22360

// @f4 0x142b22390
namespace f4m_142b22390 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422ab610();
};

extern void (PmfOwner::*DAT_146581130)();

// stores a pointer to member
void FUN_142b22390()
{
    DAT_146581130 = &PmfOwner::FUN_1422ab610;
}
}   // namespace f4m_142b22390

// @f4 0x142b223c0
namespace f4m_142b223c0 {
struct CallbackBaseFirst142b223c0 { int firstBase; };
struct CallbackBaseSecond142b223c0 { int secondBase; };
class CallbackOwner142b223c0 : public CallbackBaseFirst142b223c0, public CallbackBaseSecond142b223c0 {
public:
    void FUN_1422ab6b0();
};
extern void (CallbackOwner142b223c0::*DAT_146581140)();

void FUN_142b223c0()
{
    DAT_146581140 = &CallbackOwner142b223c0::FUN_1422ab6b0;
}
}   // namespace f4m_142b223c0

// @f4 0x142b223f0
namespace f4m_142b223f0 {
struct CallbackBaseFirst142b223f0 { int firstBase; };
struct CallbackBaseSecond142b223f0 { int secondBase; };
class CallbackOwner142b223f0 : public CallbackBaseFirst142b223f0, public CallbackBaseSecond142b223f0 {
public:
    void FUN_1422ab6e0();
};
extern void (CallbackOwner142b223f0::*DAT_146581150)();

void FUN_142b223f0()
{
    DAT_146581150 = &CallbackOwner142b223f0::FUN_1422ab6e0;
}
}   // namespace f4m_142b223f0

// @f4 0x142b22420
namespace f4m_142b22420 {
struct CallbackBaseFirst142b22420 { int firstBase; };
struct CallbackBaseSecond142b22420 { int secondBase; };
class CallbackOwner142b22420 : public CallbackBaseFirst142b22420, public CallbackBaseSecond142b22420 {
public:
    void FUN_1422ab710();
};
extern void (CallbackOwner142b22420::*DAT_146581160)();

void FUN_142b22420()
{
    DAT_146581160 = &CallbackOwner142b22420::FUN_1422ab710;
}
}   // namespace f4m_142b22420

// @f4 0x142b22450
namespace f4m_142b22450 {
struct CallbackBaseFirst142b22450 { int firstBase; };
struct CallbackBaseSecond142b22450 { int secondBase; };
class CallbackOwner142b22450 : public CallbackBaseFirst142b22450, public CallbackBaseSecond142b22450 {
public:
    void FUN_1422ab740();
};
extern void (CallbackOwner142b22450::*DAT_146581170)();

void FUN_142b22450()
{
    DAT_146581170 = &CallbackOwner142b22450::FUN_1422ab740;
}
}   // namespace f4m_142b22450

// @f4 0x142b22480
namespace f4m_142b22480 {
struct CallbackBaseFirst142b22480 { int firstBase; };
struct CallbackBaseSecond142b22480 { int secondBase; };
class CallbackOwner142b22480 : public CallbackBaseFirst142b22480, public CallbackBaseSecond142b22480 {
public:
    void FUN_1422ab770();
};
extern void (CallbackOwner142b22480::*DAT_146581180)();

void FUN_142b22480()
{
    DAT_146581180 = &CallbackOwner142b22480::FUN_1422ab770;
}
}   // namespace f4m_142b22480

// @f4 0x142b224b0
namespace f4m_142b224b0 {
struct CallbackBaseFirst142b224b0 { int firstBase; };
struct CallbackBaseSecond142b224b0 { int secondBase; };
class CallbackOwner142b224b0 : public CallbackBaseFirst142b224b0, public CallbackBaseSecond142b224b0 {
public:
    void FUN_1422ab9b0();
};
extern void (CallbackOwner142b224b0::*DAT_146581190)();

void FUN_142b224b0()
{
    DAT_146581190 = &CallbackOwner142b224b0::FUN_1422ab9b0;
}
}   // namespace f4m_142b224b0

// @f4 0x142b224e0
namespace f4m_142b224e0 {
struct CallbackBaseFirst142b224e0 { int firstBase; };
struct CallbackBaseSecond142b224e0 { int secondBase; };
class CallbackOwner142b224e0 : public CallbackBaseFirst142b224e0, public CallbackBaseSecond142b224e0 {
public:
    void FUN_1422ab2e0();
};
extern void (CallbackOwner142b224e0::*DAT_1465810a0)();

void FUN_142b224e0()
{
    DAT_1465810a0 = &CallbackOwner142b224e0::FUN_1422ab2e0;
}
}   // namespace f4m_142b224e0

// @f4 0x142b22510
namespace f4m_142b22510 {
struct CallbackBaseFirst142b22510 { int firstBase; };
struct CallbackBaseSecond142b22510 { int secondBase; };
class CallbackOwner142b22510 : public CallbackBaseFirst142b22510, public CallbackBaseSecond142b22510 {
public:
    void FUN_1422ab310();
};
extern void (CallbackOwner142b22510::*DAT_1465810b0)();

void FUN_142b22510()
{
    DAT_1465810b0 = &CallbackOwner142b22510::FUN_1422ab310;
}
}   // namespace f4m_142b22510

// @f4 0x142b22540
namespace f4m_142b22540 {
struct CallbackBaseFirst142b22540 { int firstBase; };
struct CallbackBaseSecond142b22540 { int secondBase; };
class CallbackOwner142b22540 : public CallbackBaseFirst142b22540, public CallbackBaseSecond142b22540 {
public:
    void FUN_1422ab340();
};
extern void (CallbackOwner142b22540::*DAT_1465810c0)();

void FUN_142b22540()
{
    DAT_1465810c0 = &CallbackOwner142b22540::FUN_1422ab340;
}
}   // namespace f4m_142b22540

// @f4 0x142b22570
namespace f4m_142b22570 {
struct CallbackBaseFirst142b22570 { int firstBase; };
struct CallbackBaseSecond142b22570 { int secondBase; };
class CallbackOwner142b22570 : public CallbackBaseFirst142b22570, public CallbackBaseSecond142b22570 {
public:
    void FUN_1422ab3a0();
};
extern void (CallbackOwner142b22570::*DAT_1465810d0)();

void FUN_142b22570()
{
    DAT_1465810d0 = &CallbackOwner142b22570::FUN_1422ab3a0;
}
}   // namespace f4m_142b22570

// @f4 0x142b225a0
namespace f4m_142b225a0 {
struct CallbackBaseFirst142b225a0 { int firstBase; };
struct CallbackBaseSecond142b225a0 { int secondBase; };
class CallbackOwner142b225a0 : public CallbackBaseFirst142b225a0, public CallbackBaseSecond142b225a0 {
public:
    void FUN_1422ab3b0();
};
extern void (CallbackOwner142b225a0::*DAT_1465810e0)();

void FUN_142b225a0()
{
    DAT_1465810e0 = &CallbackOwner142b225a0::FUN_1422ab3b0;
}
}   // namespace f4m_142b225a0

// @f4 0x142b225d0
namespace f4m_142b225d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aaa30();
};

extern void (PmfOwner::*DAT_1465811b0)();

// stores a pointer to member
void FUN_142b225d0()
{
    DAT_1465811b0 = &PmfOwner::FUN_1422aaa30;
}
}   // namespace f4m_142b225d0

// @f4 0x142b22600
namespace f4m_142b22600 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aace0();
};

extern void (PmfOwner::*DAT_1465811c0)();

// stores a pointer to member
void FUN_142b22600()
{
    DAT_1465811c0 = &PmfOwner::FUN_1422aace0;
}
}   // namespace f4m_142b22600

// @f4 0x142b22630
namespace f4m_142b22630 {
struct CallbackBaseFirst142b22630 { int firstBase; };
struct CallbackBaseSecond142b22630 { int secondBase; };
class CallbackOwner142b22630 : public CallbackBaseFirst142b22630, public CallbackBaseSecond142b22630 {
public:
    void FUN_1422aacb0();
};
extern void (CallbackOwner142b22630::*DAT_1465811e0)();

void FUN_142b22630()
{
    DAT_1465811e0 = &CallbackOwner142b22630::FUN_1422aacb0;
}
}   // namespace f4m_142b22630

// @f4 0x142b22660
namespace f4m_142b22660 {
struct CallbackBaseFirst142b22660 { int firstBase; };
struct CallbackBaseSecond142b22660 { int secondBase; };
class CallbackOwner142b22660 : public CallbackBaseFirst142b22660, public CallbackBaseSecond142b22660 {
public:
    void FUN_1422aac80();
};
extern void (CallbackOwner142b22660::*DAT_146581200)();

void FUN_142b22660()
{
    DAT_146581200 = &CallbackOwner142b22660::FUN_1422aac80;
}
}   // namespace f4m_142b22660

// @f4 0x142b22690
namespace f4m_142b22690 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422ab800();
};

extern void (PmfOwner::*DAT_146581220)();

// stores a pointer to member
void FUN_142b22690()
{
    DAT_146581220 = &PmfOwner::FUN_1422ab800;
}
}   // namespace f4m_142b22690

// @f4 0x142b226c0
namespace f4m_142b226c0 {
struct CallbackBaseFirst142b226c0 { int firstBase; };
struct CallbackBaseSecond142b226c0 { int secondBase; };
class CallbackOwner142b226c0 : public CallbackBaseFirst142b226c0, public CallbackBaseSecond142b226c0 {
public:
    void FUN_1422aaf40();
};
extern void (CallbackOwner142b226c0::*DAT_146581240)();

void FUN_142b226c0()
{
    DAT_146581240 = &CallbackOwner142b226c0::FUN_1422aaf40;
}
}   // namespace f4m_142b226c0

// @f4 0x142b226f0
namespace f4m_142b226f0 {
struct CallbackBaseFirst142b226f0 { int firstBase; };
struct CallbackBaseSecond142b226f0 { int secondBase; };
class CallbackOwner142b226f0 : public CallbackBaseFirst142b226f0, public CallbackBaseSecond142b226f0 {
public:
    void FUN_1422ab5b0();
};
extern void (CallbackOwner142b226f0::*DAT_146581250)();

void FUN_142b226f0()
{
    DAT_146581250 = &CallbackOwner142b226f0::FUN_1422ab5b0;
}
}   // namespace f4m_142b226f0

// @f4 0x142b22720
namespace f4m_142b22720 {
struct CallbackBaseFirst142b22720 { int firstBase; };
struct CallbackBaseSecond142b22720 { int secondBase; };
class CallbackOwner142b22720 : public CallbackBaseFirst142b22720, public CallbackBaseSecond142b22720 {
public:
    void FUN_1422ab680();
};
extern void (CallbackOwner142b22720::*DAT_146581260)();

void FUN_142b22720()
{
    DAT_146581260 = &CallbackOwner142b22720::FUN_1422ab680;
}
}   // namespace f4m_142b22720

// @f4 0x142b22750
namespace f4m_142b22750 {
struct CallbackBaseFirst142b22750 { int firstBase; };
struct CallbackBaseSecond142b22750 { int secondBase; };
class CallbackOwner142b22750 : public CallbackBaseFirst142b22750, public CallbackBaseSecond142b22750 {
public:
    void FUN_1422ab370();
};
extern void (CallbackOwner142b22750::*DAT_146581210)();

void FUN_142b22750()
{
    DAT_146581210 = &CallbackOwner142b22750::FUN_1422ab370;
}
}   // namespace f4m_142b22750

// @f4 0x142b22780
namespace f4m_142b22780 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aaf60();
};

extern void (PmfOwner::*DAT_146580fc0)();

// stores a pointer to member
void FUN_142b22780()
{
    DAT_146580fc0 = &PmfOwner::FUN_1422aaf60;
}
}   // namespace f4m_142b22780

// @f4 0x142b227b0
namespace f4m_142b227b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422ab100();
};

extern void (PmfOwner::*DAT_146580fd0)();

// stores a pointer to member
void FUN_142b227b0()
{
    DAT_146580fd0 = &PmfOwner::FUN_1422ab100;
}
}   // namespace f4m_142b227b0

// @f4 0x142b227e0
namespace f4m_142b227e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aad40();
};

extern void (PmfOwner::*DAT_1465811d0)();

// stores a pointer to member
void FUN_142b227e0()
{
    DAT_1465811d0 = &PmfOwner::FUN_1422aad40;
}
}   // namespace f4m_142b227e0

// @f4 0x142b22810
namespace f4m_142b22810 {
struct CallbackBaseFirst142b22810 { int firstBase; };
struct CallbackBaseSecond142b22810 { int secondBase; };
class CallbackOwner142b22810 : public CallbackBaseFirst142b22810, public CallbackBaseSecond142b22810 {
public:
    void FUN_1422ab7d0();
};
extern void (CallbackOwner142b22810::*DAT_1465811f0)();

void FUN_142b22810()
{
    DAT_1465811f0 = &CallbackOwner142b22810::FUN_1422ab7d0;
}
}   // namespace f4m_142b22810

// @f4 0x142b22840
namespace f4m_142b22840 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422aaab0();
};

extern void (PmfOwner::*DAT_1465811a0)();

// stores a pointer to member
void FUN_142b22840()
{
    DAT_1465811a0 = &PmfOwner::FUN_1422aaab0;
}
}   // namespace f4m_142b22840

// @f4 0x142b22870
namespace f4m_142b22870 {
struct CallbackBaseFirst142b22870 { int firstBase; };
struct CallbackBaseSecond142b22870 { int secondBase; };
class CallbackOwner142b22870 : public CallbackBaseFirst142b22870, public CallbackBaseSecond142b22870 {
public:
    void FUN_1422aaf10();
};
extern void (CallbackOwner142b22870::*DAT_146581230)();

void FUN_142b22870()
{
    DAT_146581230 = &CallbackOwner142b22870::FUN_1422aaf10;
}
}   // namespace f4m_142b22870

// @f4 0x142b228a0
namespace f4m_142b228a0 {
struct CallbackBaseFirst142b228a0 { int firstBase; };
struct CallbackBaseSecond142b228a0 { int secondBase; };
class CallbackOwner142b228a0 : public CallbackBaseFirst142b228a0, public CallbackBaseSecond142b228a0 {
public:
    void FUN_1422ab7a0();
};
extern void (CallbackOwner142b228a0::*DAT_146581270)();

void FUN_142b228a0()
{
    DAT_146581270 = &CallbackOwner142b228a0::FUN_1422ab7a0;
}
}   // namespace f4m_142b228a0

// @f4 0x142b228d0
namespace f4m_142b228d0 {
struct CallbackBaseFirst142b228d0 { int firstBase; };
struct CallbackBaseSecond142b228d0 { int secondBase; };
class CallbackOwner142b228d0 : public CallbackBaseFirst142b228d0, public CallbackBaseSecond142b228d0 {
public:
    void FUN_1422cfaa0();
};
extern void (CallbackOwner142b228d0::*DAT_146581870)();

void FUN_142b228d0()
{
    DAT_146581870 = &CallbackOwner142b228d0::FUN_1422cfaa0;
}
}   // namespace f4m_142b228d0

// @f4 0x142b22900
namespace f4m_142b22900 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be480();
};

extern void (PmfOwner::*DAT_146581880)();

// stores a pointer to member
void FUN_142b22900()
{
    DAT_146581880 = &PmfOwner::FUN_1422be480;
}
}   // namespace f4m_142b22900

// @f4 0x142b22930
namespace f4m_142b22930 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be2a0();
};

extern void (PmfOwner::*DAT_146581890)();

// stores a pointer to member
void FUN_142b22930()
{
    DAT_146581890 = &PmfOwner::FUN_1422be2a0;
}
}   // namespace f4m_142b22930

// @f4 0x142b22960
namespace f4m_142b22960 {
struct CallbackBaseFirst142b22960 { int firstBase; };
struct CallbackBaseSecond142b22960 { int secondBase; };
class CallbackOwner142b22960 : public CallbackBaseFirst142b22960, public CallbackBaseSecond142b22960 {
public:
    void FUN_1422cfb40();
};
extern void (CallbackOwner142b22960::*DAT_146581840)();

void FUN_142b22960()
{
    DAT_146581840 = &CallbackOwner142b22960::FUN_1422cfb40;
}
}   // namespace f4m_142b22960

// @f4 0x142b22990
namespace f4m_142b22990 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422bde70();
};

extern void (PmfOwner::*DAT_146581940)();

// stores a pointer to member
void FUN_142b22990()
{
    DAT_146581940 = &PmfOwner::FUN_1422bde70;
}
}   // namespace f4m_142b22990

// @f4 0x142b229c0
namespace f4m_142b229c0 {
struct CallbackBaseFirst142b229c0 { int firstBase; };
struct CallbackBaseSecond142b229c0 { int secondBase; };
class CallbackOwner142b229c0 : public CallbackBaseFirst142b229c0, public CallbackBaseSecond142b229c0 {
public:
    void FUN_1422bdfd0();
};
extern void (CallbackOwner142b229c0::*DAT_146581950)();

void FUN_142b229c0()
{
    DAT_146581950 = &CallbackOwner142b229c0::FUN_1422bdfd0;
}
}   // namespace f4m_142b229c0

// @f4 0x142b229f0
namespace f4m_142b229f0 {
struct CallbackBaseFirst142b229f0 { int firstBase; };
struct CallbackBaseSecond142b229f0 { int secondBase; };
class CallbackOwner142b229f0 : public CallbackBaseFirst142b229f0, public CallbackBaseSecond142b229f0 {
public:
    void FUN_1422bdb40();
};
extern void (CallbackOwner142b229f0::*DAT_146581930)();

void FUN_142b229f0()
{
    DAT_146581930 = &CallbackOwner142b229f0::FUN_1422bdb40;
}
}   // namespace f4m_142b229f0

// @f4 0x142b22a20
namespace f4m_142b22a20 {
struct CallbackBaseFirst142b22a20 { int firstBase; };
struct CallbackBaseSecond142b22a20 { int secondBase; };
class CallbackOwner142b22a20 : public CallbackBaseFirst142b22a20, public CallbackBaseSecond142b22a20 {
public:
    void FUN_1422cfab0();
};
extern void (CallbackOwner142b22a20::*DAT_146581700)();

void FUN_142b22a20()
{
    DAT_146581700 = &CallbackOwner142b22a20::FUN_1422cfab0;
}
}   // namespace f4m_142b22a20

// @f4 0x142b22a50
namespace f4m_142b22a50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be4e0();
};

extern void (PmfOwner::*DAT_146581710)();

// stores a pointer to member
void FUN_142b22a50()
{
    DAT_146581710 = &PmfOwner::FUN_1422be4e0;
}
}   // namespace f4m_142b22a50

// @f4 0x142b22a80
namespace f4m_142b22a80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be300();
};

extern void (PmfOwner::*DAT_146581720)();

// stores a pointer to member
void FUN_142b22a80()
{
    DAT_146581720 = &PmfOwner::FUN_1422be300;
}
}   // namespace f4m_142b22a80

// @f4 0x142b22ab0
namespace f4m_142b22ab0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422cfb50();
};

extern void (PmfOwner::*DAT_1465816d0)();

// stores a pointer to member
void FUN_142b22ab0()
{
    DAT_1465816d0 = &PmfOwner::FUN_1422cfb50;
}
}   // namespace f4m_142b22ab0

// @f4 0x142b22ae0
namespace f4m_142b22ae0 {
struct CallbackBaseFirst142b22ae0 { int firstBase; };
struct CallbackBaseSecond142b22ae0 { int secondBase; };
class CallbackOwner142b22ae0 : public CallbackBaseFirst142b22ae0, public CallbackBaseSecond142b22ae0 {
public:
    void FUN_1422bdea0();
};
extern void (CallbackOwner142b22ae0::*DAT_1465817d0)();

void FUN_142b22ae0()
{
    DAT_1465817d0 = &CallbackOwner142b22ae0::FUN_1422bdea0;
}
}   // namespace f4m_142b22ae0

// @f4 0x142b22b10
namespace f4m_142b22b10 {
struct CallbackBaseFirst142b22b10 { int firstBase; };
struct CallbackBaseSecond142b22b10 { int secondBase; };
class CallbackOwner142b22b10 : public CallbackBaseFirst142b22b10, public CallbackBaseSecond142b22b10 {
public:
    void FUN_1422bdfe0();
};
extern void (CallbackOwner142b22b10::*DAT_1465817e0)();

void FUN_142b22b10()
{
    DAT_1465817e0 = &CallbackOwner142b22b10::FUN_1422bdfe0;
}
}   // namespace f4m_142b22b10

// @f4 0x142b22b40
namespace f4m_142b22b40 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100, 1,611 copies).
// The 16-byte MSVC pointer-to-member {function, this-adjustment} needs a
// multiple-inheritance stand-in; two int bases reproduce the frame and the
// two-qword store exactly.
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422bdb50();
};

extern void (Handler::*DAT_1465817c0)();

void FUN_142b22b40()
{
    DAT_1465817c0 = &Handler::FUN_1422bdb50;
}
}   // namespace f4m_142b22b40

// @f4 0x142b22b70
namespace f4m_142b22b70 {
struct CallbackBaseFirst142b22b70 { int firstBase; };
struct CallbackBaseSecond142b22b70 { int secondBase; };
class CallbackOwner142b22b70 : public CallbackBaseFirst142b22b70, public CallbackBaseSecond142b22b70 {
public:
    void FUN_1422cfac0();
};
extern void (CallbackOwner142b22b70::*DAT_146581420)();

void FUN_142b22b70()
{
    DAT_146581420 = &CallbackOwner142b22b70::FUN_1422cfac0;
}
}   // namespace f4m_142b22b70

// @f4 0x142b22ba0
namespace f4m_142b22ba0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be540();
};

extern void (PmfOwner::*DAT_146581430)();

// stores a pointer to member
void FUN_142b22ba0()
{
    DAT_146581430 = &PmfOwner::FUN_1422be540;
}
}   // namespace f4m_142b22ba0

// @f4 0x142b22bd0
namespace f4m_142b22bd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be360();
};

extern void (PmfOwner::*DAT_146581440)();

// stores a pointer to member
void FUN_142b22bd0()
{
    DAT_146581440 = &PmfOwner::FUN_1422be360;
}
}   // namespace f4m_142b22bd0

// @f4 0x142b22c00
namespace f4m_142b22c00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422cfb60();
};

extern void (PmfOwner::*DAT_1465813f0)();

// stores a pointer to member
void FUN_142b22c00()
{
    DAT_1465813f0 = &PmfOwner::FUN_1422cfb60;
}
}   // namespace f4m_142b22c00

// @f4 0x142b22c30
namespace f4m_142b22c30 {
struct CallbackBaseFirst142b22c30 { int firstBase; };
struct CallbackBaseSecond142b22c30 { int secondBase; };
class CallbackOwner142b22c30 : public CallbackBaseFirst142b22c30, public CallbackBaseSecond142b22c30 {
public:
    void FUN_1422bdf00();
};
extern void (CallbackOwner142b22c30::*DAT_1465814f0)();

void FUN_142b22c30()
{
    DAT_1465814f0 = &CallbackOwner142b22c30::FUN_1422bdf00;
}
}   // namespace f4m_142b22c30

// @f4 0x142b22c60
namespace f4m_142b22c60 {
struct CallbackBaseFirst142b22c60 { int firstBase; };
struct CallbackBaseSecond142b22c60 { int secondBase; };
class CallbackOwner142b22c60 : public CallbackBaseFirst142b22c60, public CallbackBaseSecond142b22c60 {
public:
    void FUN_1422bdff0();
};
extern void (CallbackOwner142b22c60::*DAT_146581500)();

void FUN_142b22c60()
{
    DAT_146581500 = &CallbackOwner142b22c60::FUN_1422bdff0;
}
}   // namespace f4m_142b22c60

// @f4 0x142b22c90
namespace f4m_142b22c90 {
struct CallbackBaseFirst142b22c90 { int firstBase; };
struct CallbackBaseSecond142b22c90 { int secondBase; };
class CallbackOwner142b22c90 : public CallbackBaseFirst142b22c90, public CallbackBaseSecond142b22c90 {
public:
    void FUN_1422bdb60();
};
extern void (CallbackOwner142b22c90::*DAT_1465814e0)();

void FUN_142b22c90()
{
    DAT_1465814e0 = &CallbackOwner142b22c90::FUN_1422bdb60;
}
}   // namespace f4m_142b22c90

// @f4 0x142b22cc0
namespace f4m_142b22cc0 {
struct CallbackBaseFirst142b22cc0 { int firstBase; };
struct CallbackBaseSecond142b22cc0 { int secondBase; };
class CallbackOwner142b22cc0 : public CallbackBaseFirst142b22cc0, public CallbackBaseSecond142b22cc0 {
public:
    void FUN_1422cfad0();
};
extern void (CallbackOwner142b22cc0::*DAT_1465812b0)();

void FUN_142b22cc0()
{
    DAT_1465812b0 = &CallbackOwner142b22cc0::FUN_1422cfad0;
}
}   // namespace f4m_142b22cc0

// @f4 0x142b22cf0
namespace f4m_142b22cf0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be5a0();
};

extern void (PmfOwner::*DAT_1465812c0)();

// stores a pointer to member
void FUN_142b22cf0()
{
    DAT_1465812c0 = &PmfOwner::FUN_1422be5a0;
}
}   // namespace f4m_142b22cf0

// @f4 0x142b22d20
namespace f4m_142b22d20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be3c0();
};

extern void (PmfOwner::*DAT_1465812d0)();

// stores a pointer to member
void FUN_142b22d20()
{
    DAT_1465812d0 = &PmfOwner::FUN_1422be3c0;
}
}   // namespace f4m_142b22d20

// @f4 0x142b22d50
namespace f4m_142b22d50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422cfb70();
};

extern void (PmfOwner::*DAT_146581280)();

// stores a pointer to member
void FUN_142b22d50()
{
    DAT_146581280 = &PmfOwner::FUN_1422cfb70;
}
}   // namespace f4m_142b22d50

// @f4 0x142b22d80
namespace f4m_142b22d80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422bdf50();
};

extern void (PmfOwner::*DAT_146581380)();

// stores a pointer to member
void FUN_142b22d80()
{
    DAT_146581380 = &PmfOwner::FUN_1422bdf50;
}
}   // namespace f4m_142b22d80

// @f4 0x142b22db0
namespace f4m_142b22db0 {
struct CallbackBaseFirst142b22db0 { int firstBase; };
struct CallbackBaseSecond142b22db0 { int secondBase; };
class CallbackOwner142b22db0 : public CallbackBaseFirst142b22db0, public CallbackBaseSecond142b22db0 {
public:
    void FUN_1422be000();
};
extern void (CallbackOwner142b22db0::*DAT_146581390)();

void FUN_142b22db0()
{
    DAT_146581390 = &CallbackOwner142b22db0::FUN_1422be000;
}
}   // namespace f4m_142b22db0

// @f4 0x142b22de0
namespace f4m_142b22de0 {
struct CallbackBaseFirst142b22de0 { int firstBase; };
struct CallbackBaseSecond142b22de0 { int secondBase; };
class CallbackOwner142b22de0 : public CallbackBaseFirst142b22de0, public CallbackBaseSecond142b22de0 {
public:
    void FUN_1422bdb70();
};
extern void (CallbackOwner142b22de0::*DAT_146581370)();

void FUN_142b22de0()
{
    DAT_146581370 = &CallbackOwner142b22de0::FUN_1422bdb70;
}
}   // namespace f4m_142b22de0

// @f4 0x142b22e10
namespace f4m_142b22e10 {
struct CallbackBaseFirst142b22e10 { int firstBase; };
struct CallbackBaseSecond142b22e10 { int secondBase; };
class CallbackOwner142b22e10 : public CallbackBaseFirst142b22e10, public CallbackBaseSecond142b22e10 {
public:
    void FUN_1422cfae0();
};
extern void (CallbackOwner142b22e10::*DAT_146581590)();

void FUN_142b22e10()
{
    DAT_146581590 = &CallbackOwner142b22e10::FUN_1422cfae0;
}
}   // namespace f4m_142b22e10

// @f4 0x142b22e40
namespace f4m_142b22e40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be600();
};

extern void (PmfOwner::*DAT_1465815a0)();

// stores a pointer to member
void FUN_142b22e40()
{
    DAT_1465815a0 = &PmfOwner::FUN_1422be600;
}
}   // namespace f4m_142b22e40

// @f4 0x142b22e70
namespace f4m_142b22e70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422be420();
};

extern void (PmfOwner::*DAT_1465815b0)();

// stores a pointer to member
void FUN_142b22e70()
{
    DAT_1465815b0 = &PmfOwner::FUN_1422be420;
}
}   // namespace f4m_142b22e70

// @f4 0x142b22ea0
namespace f4m_142b22ea0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422cfb80();
};

extern void (PmfOwner::*DAT_146581560)();

// stores a pointer to member
void FUN_142b22ea0()
{
    DAT_146581560 = &PmfOwner::FUN_1422cfb80;
}
}   // namespace f4m_142b22ea0

// @f4 0x142b22ed0
namespace f4m_142b22ed0 {
struct CallbackBaseFirst142b22ed0 { int firstBase; };
struct CallbackBaseSecond142b22ed0 { int secondBase; };
class CallbackOwner142b22ed0 : public CallbackBaseFirst142b22ed0, public CallbackBaseSecond142b22ed0 {
public:
    void FUN_1422bdf80();
};
extern void (CallbackOwner142b22ed0::*DAT_146581660)();

void FUN_142b22ed0()
{
    DAT_146581660 = &CallbackOwner142b22ed0::FUN_1422bdf80;
}
}   // namespace f4m_142b22ed0

// @f4 0x142b22f00
namespace f4m_142b22f00 {
struct CallbackBaseFirst142b22f00 { int firstBase; };
struct CallbackBaseSecond142b22f00 { int secondBase; };
class CallbackOwner142b22f00 : public CallbackBaseFirst142b22f00, public CallbackBaseSecond142b22f00 {
public:
    void FUN_1422be010();
};
extern void (CallbackOwner142b22f00::*DAT_146581670)();

void FUN_142b22f00()
{
    DAT_146581670 = &CallbackOwner142b22f00::FUN_1422be010;
}
}   // namespace f4m_142b22f00

// @f4 0x142b22f30
namespace f4m_142b22f30 {
struct CallbackBaseFirst142b22f30 { int firstBase; };
struct CallbackBaseSecond142b22f30 { int secondBase; };
class CallbackOwner142b22f30 : public CallbackBaseFirst142b22f30, public CallbackBaseSecond142b22f30 {
public:
    void FUN_1422bdb80();
};
extern void (CallbackOwner142b22f30::*DAT_146581650)();

void FUN_142b22f30()
{
    DAT_146581650 = &CallbackOwner142b22f30::FUN_1422bdb80;
}
}   // namespace f4m_142b22f30

// @f4 0x142b22f60
namespace f4m_142b22f60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422cfb90();
};

extern void (PmfOwner::*DAT_146581850)();

// stores a pointer to member
void FUN_142b22f60()
{
    DAT_146581850 = &PmfOwner::FUN_1422cfb90;
}
}   // namespace f4m_142b22f60

// @f4 0x142b22f90
namespace f4m_142b22f90 {
struct CallbackBaseFirst142b22f90 { int firstBase; };
struct CallbackBaseSecond142b22f90 { int secondBase; };
class CallbackOwner142b22f90 : public CallbackBaseFirst142b22f90, public CallbackBaseSecond142b22f90 {
public:
    void FUN_1422cfaf0();
};
extern void (CallbackOwner142b22f90::*DAT_146581860)();

void FUN_142b22f90()
{
    DAT_146581860 = &CallbackOwner142b22f90::FUN_1422cfaf0;
}
}   // namespace f4m_142b22f90

// @f4 0x142b22fc0
namespace f4m_142b22fc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1422bd790();
};

extern void (PmfOwner::*DAT_1465818a0)();

// stores a pointer to member
void FUN_142b22fc0()
{
    DAT_1465818a0 = &PmfOwner::FUN_1422bd790;
}
}   // namespace f4m_142b22fc0

// @f4 0x142b22ff0
namespace f4m_142b22ff0 {
struct CallbackBaseFirst142b22ff0 { int firstBase; };
struct CallbackBaseSecond142b22ff0 { int secondBase; };
class CallbackOwner142b22ff0 : public CallbackBaseFirst142b22ff0, public CallbackBaseSecond142b22ff0 {
public:
    void FUN_1422be1b0();
};
extern void (CallbackOwner142b22ff0::*DAT_146581970)();

void FUN_142b22ff0()
{
    DAT_146581970 = &CallbackOwner142b22ff0::FUN_1422be1b0;
}
}   // namespace f4m_142b22ff0
