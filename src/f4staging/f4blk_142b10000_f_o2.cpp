// src/f4staging/f4blk_142b10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b1f000
namespace f4m_142b1f000 {
struct StaticDispatchReceiver_142b1f000State {};
struct StaticDispatchReceiver_142b1f000Target {};
class StaticDispatchReceiver_142b1f000 : public StaticDispatchReceiver_142b1f000State, public StaticDispatchReceiver_142b1f000Target {
public:
    void FUN_142258db0(void* event);
};

extern void (StaticDispatchReceiver_142b1f000::*DAT_146580890)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f000() {
    DAT_146580890 = &StaticDispatchReceiver_142b1f000::FUN_142258db0;
}
}   // namespace f4m_142b1f000

// @f4 0x142b1f030
namespace f4m_142b1f030 {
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
    void FUN_14225b770();
};

extern void (PmfOwner::*DAT_1465808b0)();

// stores a pointer to member
void FUN_142b1f030()
{
    DAT_1465808b0 = &PmfOwner::FUN_14225b770;
}
}   // namespace f4m_142b1f030

// @f4 0x142b1f060
namespace f4m_142b1f060 {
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
    void FUN_14225bb40();
};

extern void (PmfOwner::*DAT_1465808d0)();

// stores a pointer to member
void FUN_142b1f060()
{
    DAT_1465808d0 = &PmfOwner::FUN_14225bb40;
}
}   // namespace f4m_142b1f060

// @f4 0x142b1f090
namespace f4m_142b1f090 {
struct StaticDispatchReceiver_142b1f090State {};
struct StaticDispatchReceiver_142b1f090Target {};
class StaticDispatchReceiver_142b1f090 : public StaticDispatchReceiver_142b1f090State, public StaticDispatchReceiver_142b1f090Target {
public:
    void FUN_14225bbe0(void* event);
};

extern void (StaticDispatchReceiver_142b1f090::*DAT_1465808f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f090() {
    DAT_1465808f0 = &StaticDispatchReceiver_142b1f090::FUN_14225bbe0;
}
}   // namespace f4m_142b1f090

// @f4 0x142b1f0c0
namespace f4m_142b1f0c0 {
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
    void FUN_142256b80();
};

extern void (PmfOwner::*DAT_146580850)();

// stores a pointer to member
void FUN_142b1f0c0()
{
    DAT_146580850 = &PmfOwner::FUN_142256b80;
}
}   // namespace f4m_142b1f0c0

// @f4 0x142b1f0f0
namespace f4m_142b1f0f0 {
struct StaticDispatchReceiver_142b1f0f0State {};
struct StaticDispatchReceiver_142b1f0f0Target {};
class StaticDispatchReceiver_142b1f0f0 : public StaticDispatchReceiver_142b1f0f0State, public StaticDispatchReceiver_142b1f0f0Target {
public:
    void FUN_1422607f0(void* event);
};

extern void (StaticDispatchReceiver_142b1f0f0::*DAT_146580950)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f0f0() {
    DAT_146580950 = &StaticDispatchReceiver_142b1f0f0::FUN_1422607f0;
}
}   // namespace f4m_142b1f0f0

// @f4 0x142b1f120
namespace f4m_142b1f120 {
struct StaticDispatchReceiver_142b1f120State {};
struct StaticDispatchReceiver_142b1f120Target {};
class StaticDispatchReceiver_142b1f120 : public StaticDispatchReceiver_142b1f120State, public StaticDispatchReceiver_142b1f120Target {
public:
    void FUN_142260bc0(void* event);
};

extern void (StaticDispatchReceiver_142b1f120::*DAT_146580970)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f120() {
    DAT_146580970 = &StaticDispatchReceiver_142b1f120::FUN_142260bc0;
}
}   // namespace f4m_142b1f120

// @f4 0x142b1f150
namespace f4m_142b1f150 {
struct StaticDispatchReceiver_142b1f150State {};
struct StaticDispatchReceiver_142b1f150Target {};
class StaticDispatchReceiver_142b1f150 : public StaticDispatchReceiver_142b1f150State, public StaticDispatchReceiver_142b1f150Target {
public:
    void FUN_142260e00(void* event);
};

extern void (StaticDispatchReceiver_142b1f150::*DAT_146580980)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f150() {
    DAT_146580980 = &StaticDispatchReceiver_142b1f150::FUN_142260e00;
}
}   // namespace f4m_142b1f150

// @f4 0x142b1f180
namespace f4m_142b1f180 {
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
    void FUN_142260ed0();
};

extern void (PmfOwner::*DAT_146580990)();

// stores a pointer to member
void FUN_142b1f180()
{
    DAT_146580990 = &PmfOwner::FUN_142260ed0;
}
}   // namespace f4m_142b1f180

// @f4 0x142b1f1b0
namespace f4m_142b1f1b0 {
struct StaticDispatchReceiver_142b1f1b0State {};
struct StaticDispatchReceiver_142b1f1b0Target {};
class StaticDispatchReceiver_142b1f1b0 : public StaticDispatchReceiver_142b1f1b0State, public StaticDispatchReceiver_142b1f1b0Target {
public:
    void FUN_142261cb0(void* event);
};

extern void (StaticDispatchReceiver_142b1f1b0::*DAT_1465809a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f1b0() {
    DAT_1465809a0 = &StaticDispatchReceiver_142b1f1b0::FUN_142261cb0;
}
}   // namespace f4m_142b1f1b0

// @f4 0x142b1f1e0
namespace f4m_142b1f1e0 {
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
    void FUN_142262750();
};

extern void (PmfOwner::*DAT_1465809c0)();

// stores a pointer to member
void FUN_142b1f1e0()
{
    DAT_1465809c0 = &PmfOwner::FUN_142262750;
}
}   // namespace f4m_142b1f1e0

// @f4 0x142b1f210
namespace f4m_142b1f210 {
struct StaticDispatchReceiver_142b1f210State {};
struct StaticDispatchReceiver_142b1f210Target {};
class StaticDispatchReceiver_142b1f210 : public StaticDispatchReceiver_142b1f210State, public StaticDispatchReceiver_142b1f210Target {
public:
    void FUN_142263500(void* event);
};

extern void (StaticDispatchReceiver_142b1f210::*DAT_1465809e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f210() {
    DAT_1465809e0 = &StaticDispatchReceiver_142b1f210::FUN_142263500;
}
}   // namespace f4m_142b1f210

// @f4 0x142b1f240
namespace f4m_142b1f240 {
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
    void FUN_1422636d0();
};

extern void (PmfOwner::*DAT_146580a00)();

// stores a pointer to member
void FUN_142b1f240()
{
    DAT_146580a00 = &PmfOwner::FUN_1422636d0;
}
}   // namespace f4m_142b1f240

// @f4 0x142b1f270
namespace f4m_142b1f270 {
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
    void FUN_142263840();
};

extern void (PmfOwner::*DAT_146580a20)();

// stores a pointer to member
void FUN_142b1f270()
{
    DAT_146580a20 = &PmfOwner::FUN_142263840;
}
}   // namespace f4m_142b1f270

// @f4 0x142b1f2a0
namespace f4m_142b1f2a0 {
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
    void FUN_1422638d0();
};

extern void (PmfOwner::*DAT_146580a40)();

// stores a pointer to member
void FUN_142b1f2a0()
{
    DAT_146580a40 = &PmfOwner::FUN_1422638d0;
}
}   // namespace f4m_142b1f2a0

// @f4 0x142b1f2d0
namespace f4m_142b1f2d0 {
struct StaticDispatchReceiver_142b1f2d0State {};
struct StaticDispatchReceiver_142b1f2d0Target {};
class StaticDispatchReceiver_142b1f2d0 : public StaticDispatchReceiver_142b1f2d0State, public StaticDispatchReceiver_142b1f2d0Target {
public:
    void FUN_142263dc0(void* event);
};

extern void (StaticDispatchReceiver_142b1f2d0::*DAT_146580a60)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f2d0() {
    DAT_146580a60 = &StaticDispatchReceiver_142b1f2d0::FUN_142263dc0;
}
}   // namespace f4m_142b1f2d0

// @f4 0x142b1f300
namespace f4m_142b1f300 {
struct StaticDispatchReceiver_142b1f300State {};
struct StaticDispatchReceiver_142b1f300Target {};
class StaticDispatchReceiver_142b1f300 : public StaticDispatchReceiver_142b1f300State, public StaticDispatchReceiver_142b1f300Target {
public:
    void FUN_142264230(void* event);
};

extern void (StaticDispatchReceiver_142b1f300::*DAT_146580a80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f300() {
    DAT_146580a80 = &StaticDispatchReceiver_142b1f300::FUN_142264230;
}
}   // namespace f4m_142b1f300

// @f4 0x142b1f330
namespace f4m_142b1f330 {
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
    void FUN_142264e40();
};

extern void (PmfOwner::*DAT_146580a90)();

// stores a pointer to member
void FUN_142b1f330()
{
    DAT_146580a90 = &PmfOwner::FUN_142264e40;
}
}   // namespace f4m_142b1f330

// @f4 0x142b1f360
namespace f4m_142b1f360 {
struct StaticDispatchReceiver_142b1f360State {};
struct StaticDispatchReceiver_142b1f360Target {};
class StaticDispatchReceiver_142b1f360 : public StaticDispatchReceiver_142b1f360State, public StaticDispatchReceiver_142b1f360Target {
public:
    void FUN_14225f290(void* event);
};

extern void (StaticDispatchReceiver_142b1f360::*DAT_146580b10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f360() {
    DAT_146580b10 = &StaticDispatchReceiver_142b1f360::FUN_14225f290;
}
}   // namespace f4m_142b1f360

// @f4 0x142b1f390
namespace f4m_142b1f390 {
struct StaticDispatchReceiver_142b1f390State {};
struct StaticDispatchReceiver_142b1f390Target {};
class StaticDispatchReceiver_142b1f390 : public StaticDispatchReceiver_142b1f390State, public StaticDispatchReceiver_142b1f390Target {
public:
    void FUN_14225f2b0(void* event);
};

extern void (StaticDispatchReceiver_142b1f390::*DAT_146580b20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f390() {
    DAT_146580b20 = &StaticDispatchReceiver_142b1f390::FUN_14225f2b0;
}
}   // namespace f4m_142b1f390

// @f4 0x142b1f3c0
namespace f4m_142b1f3c0 {
struct StaticDispatchReceiver_142b1f3c0State {};
struct StaticDispatchReceiver_142b1f3c0Target {};
class StaticDispatchReceiver_142b1f3c0 : public StaticDispatchReceiver_142b1f3c0State, public StaticDispatchReceiver_142b1f3c0Target {
public:
    void FUN_14225bc50(void* event);
};

extern void (StaticDispatchReceiver_142b1f3c0::*DAT_146580900)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f3c0() {
    DAT_146580900 = &StaticDispatchReceiver_142b1f3c0::FUN_14225bc50;
}
}   // namespace f4m_142b1f3c0

// @f4 0x142b1f3f0
namespace f4m_142b1f3f0 {
struct StaticDispatchReceiver_142b1f3f0State {};
struct StaticDispatchReceiver_142b1f3f0Target {};
class StaticDispatchReceiver_142b1f3f0 : public StaticDispatchReceiver_142b1f3f0State, public StaticDispatchReceiver_142b1f3f0Target {
public:
    void FUN_14225bcb0(void* event);
};

extern void (StaticDispatchReceiver_142b1f3f0::*DAT_146580920)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f3f0() {
    DAT_146580920 = &StaticDispatchReceiver_142b1f3f0::FUN_14225bcb0;
}
}   // namespace f4m_142b1f3f0

// @f4 0x142b1f420
namespace f4m_142b1f420 {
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
    void FUN_14225dfe0();
};

extern void (PmfOwner::*DAT_146580930)();

// stores a pointer to member
void FUN_142b1f420()
{
    DAT_146580930 = &PmfOwner::FUN_14225dfe0;
}
}   // namespace f4m_142b1f420

// @f4 0x142b1f450
namespace f4m_142b1f450 {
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
    void FUN_1422574a0();
};

extern void (PmfOwner::*DAT_14657f8e0)();

// stores a pointer to member
void FUN_142b1f450()
{
    DAT_14657f8e0 = &PmfOwner::FUN_1422574a0;
}
}   // namespace f4m_142b1f450

// @f4 0x142b1f480
namespace f4m_142b1f480 {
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
    void FUN_142261b50();
};

extern void (PmfOwner::*DAT_14657f900)();

// stores a pointer to member
void FUN_142b1f480()
{
    DAT_14657f900 = &PmfOwner::FUN_142261b50;
}
}   // namespace f4m_142b1f480

// @f4 0x142b1f4b0
namespace f4m_142b1f4b0 {
struct StaticDispatchReceiver_142b1f4b0State {};
struct StaticDispatchReceiver_142b1f4b0Target {};
class StaticDispatchReceiver_142b1f4b0 : public StaticDispatchReceiver_142b1f4b0State, public StaticDispatchReceiver_142b1f4b0Target {
public:
    void FUN_142263570(void* event);
};

extern void (StaticDispatchReceiver_142b1f4b0::*DAT_14657f920)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f4b0() {
    DAT_14657f920 = &StaticDispatchReceiver_142b1f4b0::FUN_142263570;
}
}   // namespace f4m_142b1f4b0

// @f4 0x142b1f4e0
namespace f4m_142b1f4e0 {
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
    void FUN_142257bb0();
};

extern void (PmfOwner::*DAT_14657f9a0)();

// stores a pointer to member
void FUN_142b1f4e0()
{
    DAT_14657f9a0 = &PmfOwner::FUN_142257bb0;
}
}   // namespace f4m_142b1f4e0

// @f4 0x142b1f510
namespace f4m_142b1f510 {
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
    void FUN_14225ced0();
};

extern void (PmfOwner::*DAT_14657fa50)();

// stores a pointer to member
void FUN_142b1f510()
{
    DAT_14657fa50 = &PmfOwner::FUN_14225ced0;
}
}   // namespace f4m_142b1f510

// @f4 0x142b1f540
namespace f4m_142b1f540 {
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
    void FUN_14225d420();
};

extern void (PmfOwner::*DAT_14657fa60)();

// stores a pointer to member
void FUN_142b1f540()
{
    DAT_14657fa60 = &PmfOwner::FUN_14225d420;
}
}   // namespace f4m_142b1f540

// @f4 0x142b1f570
namespace f4m_142b1f570 {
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
    void FUN_14225e0b0();
};

extern void (PmfOwner::*DAT_14657fa80)();

// stores a pointer to member
void FUN_142b1f570()
{
    DAT_14657fa80 = &PmfOwner::FUN_14225e0b0;
}
}   // namespace f4m_142b1f570

// @f4 0x142b1f5a0
namespace f4m_142b1f5a0 {
struct StaticDispatchReceiver_142b1f5a0State {};
struct StaticDispatchReceiver_142b1f5a0Target {};
class StaticDispatchReceiver_142b1f5a0 : public StaticDispatchReceiver_142b1f5a0State, public StaticDispatchReceiver_142b1f5a0Target {
public:
    void FUN_1422649f0(void* event);
};

extern void (StaticDispatchReceiver_142b1f5a0::*DAT_14657fb50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f5a0() {
    DAT_14657fb50 = &StaticDispatchReceiver_142b1f5a0::FUN_1422649f0;
}
}   // namespace f4m_142b1f5a0

// @f4 0x142b1f5d0
namespace f4m_142b1f5d0 {
struct StaticDispatchReceiver_142b1f5d0State {};
struct StaticDispatchReceiver_142b1f5d0Target {};
class StaticDispatchReceiver_142b1f5d0 : public StaticDispatchReceiver_142b1f5d0State, public StaticDispatchReceiver_142b1f5d0Target {
public:
    void FUN_142256520(void* event);
};

extern void (StaticDispatchReceiver_142b1f5d0::*DAT_14657fb70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f5d0() {
    DAT_14657fb70 = &StaticDispatchReceiver_142b1f5d0::FUN_142256520;
}
}   // namespace f4m_142b1f5d0

// @f4 0x142b1f600
namespace f4m_142b1f600 {
struct StaticDispatchReceiver_142b1f600State {};
struct StaticDispatchReceiver_142b1f600Target {};
class StaticDispatchReceiver_142b1f600 : public StaticDispatchReceiver_142b1f600State, public StaticDispatchReceiver_142b1f600Target {
public:
    void FUN_142256e00(void* event);
};

extern void (StaticDispatchReceiver_142b1f600::*DAT_14657fb90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f600() {
    DAT_14657fb90 = &StaticDispatchReceiver_142b1f600::FUN_142256e00;
}
}   // namespace f4m_142b1f600

// @f4 0x142b1f630
namespace f4m_142b1f630 {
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
    void FUN_1422576a0();
};

extern void (PmfOwner::*DAT_14657fbb0)();

// stores a pointer to member
void FUN_142b1f630()
{
    DAT_14657fbb0 = &PmfOwner::FUN_1422576a0;
}
}   // namespace f4m_142b1f630

// @f4 0x142b1f660
namespace f4m_142b1f660 {
struct StaticDispatchReceiver_142b1f660State {};
struct StaticDispatchReceiver_142b1f660Target {};
class StaticDispatchReceiver_142b1f660 : public StaticDispatchReceiver_142b1f660State, public StaticDispatchReceiver_142b1f660Target {
public:
    void FUN_142257890(void* event);
};

extern void (StaticDispatchReceiver_142b1f660::*DAT_14657fbd0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f660() {
    DAT_14657fbd0 = &StaticDispatchReceiver_142b1f660::FUN_142257890;
}
}   // namespace f4m_142b1f660

// @f4 0x142b1f690
namespace f4m_142b1f690 {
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
    void FUN_14225b4e0();
};

extern void (PmfOwner::*DAT_14657fbf0)();

// stores a pointer to member
void FUN_142b1f690()
{
    DAT_14657fbf0 = &PmfOwner::FUN_14225b4e0;
}
}   // namespace f4m_142b1f690

// @f4 0x142b1f6c0
namespace f4m_142b1f6c0 {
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
    void FUN_142260b40();
};

extern void (PmfOwner::*DAT_14657fc80)();

// stores a pointer to member
void FUN_142b1f6c0()
{
    DAT_14657fc80 = &PmfOwner::FUN_142260b40;
}
}   // namespace f4m_142b1f6c0

// @f4 0x142b1f6f0
namespace f4m_142b1f6f0 {
struct StaticDispatchReceiver_142b1f6f0State {};
struct StaticDispatchReceiver_142b1f6f0Target {};
class StaticDispatchReceiver_142b1f6f0 : public StaticDispatchReceiver_142b1f6f0State, public StaticDispatchReceiver_142b1f6f0Target {
public:
    void FUN_142260e80(void* event);
};

extern void (StaticDispatchReceiver_142b1f6f0::*DAT_14657fca0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f6f0() {
    DAT_14657fca0 = &StaticDispatchReceiver_142b1f6f0::FUN_142260e80;
}
}   // namespace f4m_142b1f6f0

// @f4 0x142b1f720
namespace f4m_142b1f720 {
struct StaticDispatchReceiver_142b1f720State {};
struct StaticDispatchReceiver_142b1f720Target {};
class StaticDispatchReceiver_142b1f720 : public StaticDispatchReceiver_142b1f720State, public StaticDispatchReceiver_142b1f720Target {
public:
    void FUN_142262390(void* event);
};

extern void (StaticDispatchReceiver_142b1f720::*DAT_14657fce0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f720() {
    DAT_14657fce0 = &StaticDispatchReceiver_142b1f720::FUN_142262390;
}
}   // namespace f4m_142b1f720

// @f4 0x142b1f750
namespace f4m_142b1f750 {
struct StaticDispatchReceiver_142b1f750State {};
struct StaticDispatchReceiver_142b1f750Target {};
class StaticDispatchReceiver_142b1f750 : public StaticDispatchReceiver_142b1f750State, public StaticDispatchReceiver_142b1f750Target {
public:
    void FUN_1422623d0(void* event);
};

extern void (StaticDispatchReceiver_142b1f750::*DAT_14657fd00)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f750() {
    DAT_14657fd00 = &StaticDispatchReceiver_142b1f750::FUN_1422623d0;
}
}   // namespace f4m_142b1f750

// @f4 0x142b1f780
namespace f4m_142b1f780 {
struct StaticDispatchReceiver_142b1f780State {};
struct StaticDispatchReceiver_142b1f780Target {};
class StaticDispatchReceiver_142b1f780 : public StaticDispatchReceiver_142b1f780State, public StaticDispatchReceiver_142b1f780Target {
public:
    void FUN_142262410(void* event);
};

extern void (StaticDispatchReceiver_142b1f780::*DAT_14657fd20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f780() {
    DAT_14657fd20 = &StaticDispatchReceiver_142b1f780::FUN_142262410;
}
}   // namespace f4m_142b1f780

// @f4 0x142b1f7b0
namespace f4m_142b1f7b0 {
struct StaticDispatchReceiver_142b1f7b0State {};
struct StaticDispatchReceiver_142b1f7b0Target {};
class StaticDispatchReceiver_142b1f7b0 : public StaticDispatchReceiver_142b1f7b0State, public StaticDispatchReceiver_142b1f7b0Target {
public:
    void FUN_142262450(void* event);
};

extern void (StaticDispatchReceiver_142b1f7b0::*DAT_14657fd40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f7b0() {
    DAT_14657fd40 = &StaticDispatchReceiver_142b1f7b0::FUN_142262450;
}
}   // namespace f4m_142b1f7b0

// @f4 0x142b1f7e0
namespace f4m_142b1f7e0 {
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
    void FUN_1422626a0();
};

extern void (PmfOwner::*DAT_14657fd60)();

// stores a pointer to member
void FUN_142b1f7e0()
{
    DAT_14657fd60 = &PmfOwner::FUN_1422626a0;
}
}   // namespace f4m_142b1f7e0

// @f4 0x142b1f810
namespace f4m_142b1f810 {
struct StaticDispatchReceiver_142b1f810State {};
struct StaticDispatchReceiver_142b1f810Target {};
class StaticDispatchReceiver_142b1f810 : public StaticDispatchReceiver_142b1f810State, public StaticDispatchReceiver_142b1f810Target {
public:
    void FUN_1422628e0(void* event);
};

extern void (StaticDispatchReceiver_142b1f810::*DAT_14657fd80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f810() {
    DAT_14657fd80 = &StaticDispatchReceiver_142b1f810::FUN_1422628e0;
}
}   // namespace f4m_142b1f810

// @f4 0x142b1f840
namespace f4m_142b1f840 {
struct StaticDispatchReceiver_142b1f840State {};
struct StaticDispatchReceiver_142b1f840Target {};
class StaticDispatchReceiver_142b1f840 : public StaticDispatchReceiver_142b1f840State, public StaticDispatchReceiver_142b1f840Target {
public:
    void FUN_142262930(void* event);
};

extern void (StaticDispatchReceiver_142b1f840::*DAT_14657fda0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f840() {
    DAT_14657fda0 = &StaticDispatchReceiver_142b1f840::FUN_142262930;
}
}   // namespace f4m_142b1f840

// @f4 0x142b1f870
namespace f4m_142b1f870 {
struct StaticDispatchReceiver_142b1f870State {};
struct StaticDispatchReceiver_142b1f870Target {};
class StaticDispatchReceiver_142b1f870 : public StaticDispatchReceiver_142b1f870State, public StaticDispatchReceiver_142b1f870Target {
public:
    void FUN_142262980(void* event);
};

extern void (StaticDispatchReceiver_142b1f870::*DAT_14657fdc0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f870() {
    DAT_14657fdc0 = &StaticDispatchReceiver_142b1f870::FUN_142262980;
}
}   // namespace f4m_142b1f870

// @f4 0x142b1f8a0
namespace f4m_142b1f8a0 {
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
    void FUN_142262f20();
};

extern void (PmfOwner::*DAT_14657fde0)();

// stores a pointer to member
void FUN_142b1f8a0()
{
    DAT_14657fde0 = &PmfOwner::FUN_142262f20;
}
}   // namespace f4m_142b1f8a0

// @f4 0x142b1f8d0
namespace f4m_142b1f8d0 {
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
    void FUN_1422647a0();
};

extern void (PmfOwner::*DAT_14657fe10)();

// stores a pointer to member
void FUN_142b1f8d0()
{
    DAT_14657fe10 = &PmfOwner::FUN_1422647a0;
}
}   // namespace f4m_142b1f8d0

// @f4 0x142b1f900
namespace f4m_142b1f900 {
struct StaticDispatchReceiver_142b1f900State {};
struct StaticDispatchReceiver_142b1f900Target {};
class StaticDispatchReceiver_142b1f900 : public StaticDispatchReceiver_142b1f900State, public StaticDispatchReceiver_142b1f900Target {
public:
    void FUN_142264c80(void* event);
};

extern void (StaticDispatchReceiver_142b1f900::*DAT_14657fe30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f900() {
    DAT_14657fe30 = &StaticDispatchReceiver_142b1f900::FUN_142264c80;
}
}   // namespace f4m_142b1f900

// @f4 0x142b1f930
namespace f4m_142b1f930 {
struct StaticDispatchReceiver_142b1f930State {};
struct StaticDispatchReceiver_142b1f930Target {};
class StaticDispatchReceiver_142b1f930 : public StaticDispatchReceiver_142b1f930State, public StaticDispatchReceiver_142b1f930Target {
public:
    void FUN_142264ec0(void* event);
};

extern void (StaticDispatchReceiver_142b1f930::*DAT_14657fe50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f930() {
    DAT_14657fe50 = &StaticDispatchReceiver_142b1f930::FUN_142264ec0;
}
}   // namespace f4m_142b1f930

// @f4 0x142b1f960
namespace f4m_142b1f960 {
struct StaticDispatchReceiver_142b1f960State {};
struct StaticDispatchReceiver_142b1f960Target {};
class StaticDispatchReceiver_142b1f960 : public StaticDispatchReceiver_142b1f960State, public StaticDispatchReceiver_142b1f960Target {
public:
    void FUN_142265070(void* event);
};

extern void (StaticDispatchReceiver_142b1f960::*DAT_14657fe70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f960() {
    DAT_14657fe70 = &StaticDispatchReceiver_142b1f960::FUN_142265070;
}
}   // namespace f4m_142b1f960

// @f4 0x142b1f990
namespace f4m_142b1f990 {
struct StaticDispatchReceiver_142b1f990State {};
struct StaticDispatchReceiver_142b1f990Target {};
class StaticDispatchReceiver_142b1f990 : public StaticDispatchReceiver_142b1f990State, public StaticDispatchReceiver_142b1f990Target {
public:
    void FUN_1422650b0(void* event);
};

extern void (StaticDispatchReceiver_142b1f990::*DAT_14657fe90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f990() {
    DAT_14657fe90 = &StaticDispatchReceiver_142b1f990::FUN_1422650b0;
}
}   // namespace f4m_142b1f990

// @f4 0x142b1f9c0
namespace f4m_142b1f9c0 {
struct StaticDispatchReceiver_142b1f9c0State {};
struct StaticDispatchReceiver_142b1f9c0Target {};
class StaticDispatchReceiver_142b1f9c0 : public StaticDispatchReceiver_142b1f9c0State, public StaticDispatchReceiver_142b1f9c0Target {
public:
    void FUN_142265100(void* event);
};

extern void (StaticDispatchReceiver_142b1f9c0::*DAT_14657feb0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1f9c0() {
    DAT_14657feb0 = &StaticDispatchReceiver_142b1f9c0::FUN_142265100;
}
}   // namespace f4m_142b1f9c0

// @f4 0x142b1f9f0
namespace f4m_142b1f9f0 {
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
    void FUN_14225c040();
};

extern void (PmfOwner::*DAT_14657fec0)();

// stores a pointer to member
void FUN_142b1f9f0()
{
    DAT_14657fec0 = &PmfOwner::FUN_14225c040;
}
}   // namespace f4m_142b1f9f0

// @f4 0x142b1fa20
namespace f4m_142b1fa20 {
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
    void FUN_14225d0d0();
};

extern void (PmfOwner::*DAT_14657fed0)();

// stores a pointer to member
void FUN_142b1fa20()
{
    DAT_14657fed0 = &PmfOwner::FUN_14225d0d0;
}
}   // namespace f4m_142b1fa20

// @f4 0x142b1fa50
namespace f4m_142b1fa50 {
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
    void FUN_14225d810();
};

extern void (PmfOwner::*DAT_14657fee0)();

// stores a pointer to member
void FUN_142b1fa50()
{
    DAT_14657fee0 = &PmfOwner::FUN_14225d810;
}
}   // namespace f4m_142b1fa50

// @f4 0x142b1fa80
namespace f4m_142b1fa80 {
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
    void FUN_14225d640();
};

extern void (PmfOwner::*DAT_14657fef0)();

// stores a pointer to member
void FUN_142b1fa80()
{
    DAT_14657fef0 = &PmfOwner::FUN_14225d640;
}
}   // namespace f4m_142b1fa80

// @f4 0x142b1fab0
namespace f4m_142b1fab0 {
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
    void FUN_14225ea10();
};

extern void (PmfOwner::*DAT_14657ff00)();

// stores a pointer to member
void FUN_142b1fab0()
{
    DAT_14657ff00 = &PmfOwner::FUN_14225ea10;
}
}   // namespace f4m_142b1fab0

// @f4 0x142b1fae0
namespace f4m_142b1fae0 {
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
    void FUN_1422603a0();
};

extern void (PmfOwner::*DAT_14657ff20)();

// stores a pointer to member
void FUN_142b1fae0()
{
    DAT_14657ff20 = &PmfOwner::FUN_1422603a0;
}
}   // namespace f4m_142b1fae0

// @f4 0x142b1fb10
namespace f4m_142b1fb10 {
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
    void FUN_142260200();
};

extern void (PmfOwner::*DAT_14657ff30)();

// stores a pointer to member
void FUN_142b1fb10()
{
    DAT_14657ff30 = &PmfOwner::FUN_142260200;
}
}   // namespace f4m_142b1fb10

// @f4 0x142b1fb40
namespace f4m_142b1fb40 {
struct StaticDispatchReceiver_142b1fb40State {};
struct StaticDispatchReceiver_142b1fb40Target {};
class StaticDispatchReceiver_142b1fb40 : public StaticDispatchReceiver_142b1fb40State, public StaticDispatchReceiver_142b1fb40Target {
public:
    void FUN_14225e060(void* event);
};

extern void (StaticDispatchReceiver_142b1fb40::*DAT_14657fc10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1fb40() {
    DAT_14657fc10 = &StaticDispatchReceiver_142b1fb40::FUN_14225e060;
}
}   // namespace f4m_142b1fb40

// @f4 0x142b1fb70
namespace f4m_142b1fb70 {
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
    void FUN_1422605c0();
};

extern void (PmfOwner::*DAT_14657fc40)();

// stores a pointer to member
void FUN_142b1fb70()
{
    DAT_14657fc40 = &PmfOwner::FUN_1422605c0;
}
}   // namespace f4m_142b1fb70

// @f4 0x142b1fba0
namespace f4m_142b1fba0 {
struct StaticDispatchReceiver_142b1fba0State {};
struct StaticDispatchReceiver_142b1fba0Target {};
class StaticDispatchReceiver_142b1fba0 : public StaticDispatchReceiver_142b1fba0State, public StaticDispatchReceiver_142b1fba0Target {
public:
    void FUN_142260810(void* event);
};

extern void (StaticDispatchReceiver_142b1fba0::*DAT_14657ff50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1fba0() {
    DAT_14657ff50 = &StaticDispatchReceiver_142b1fba0::FUN_142260810;
}
}   // namespace f4m_142b1fba0

// @f4 0x142b1fbd0
namespace f4m_142b1fbd0 {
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
    void FUN_142263df0();
};

extern void (PmfOwner::*DAT_14657ff80)();

// stores a pointer to member
void FUN_142b1fbd0()
{
    DAT_14657ff80 = &PmfOwner::FUN_142263df0;
}
}   // namespace f4m_142b1fbd0

// @f4 0x142b1fc00
namespace f4m_142b1fc00 {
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
    void FUN_142256580();
};

extern void (PmfOwner::*DAT_14657ffa0)();

// stores a pointer to member
void FUN_142b1fc00()
{
    DAT_14657ffa0 = &PmfOwner::FUN_142256580;
}
}   // namespace f4m_142b1fc00

// @f4 0x142b1fc30
namespace f4m_142b1fc30 {
struct StaticDispatchReceiver_142b1fc30State {};
struct StaticDispatchReceiver_142b1fc30Target {};
class StaticDispatchReceiver_142b1fc30 : public StaticDispatchReceiver_142b1fc30State, public StaticDispatchReceiver_142b1fc30Target {
public:
    void FUN_1422571a0(void* event);
};

extern void (StaticDispatchReceiver_142b1fc30::*DAT_14657ffc0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1fc30() {
    DAT_14657ffc0 = &StaticDispatchReceiver_142b1fc30::FUN_1422571a0;
}
}   // namespace f4m_142b1fc30

// @f4 0x142b1fc60
namespace f4m_142b1fc60 {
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
    void FUN_142257e00();
};

extern void (PmfOwner::*DAT_14657ffd0)();

// stores a pointer to member
void FUN_142b1fc60()
{
    DAT_14657ffd0 = &PmfOwner::FUN_142257e00;
}
}   // namespace f4m_142b1fc60

// @f4 0x142b1fc90
namespace f4m_142b1fc90 {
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
    void FUN_14225c390();
};

extern void (PmfOwner::*DAT_14657ffe0)();

// stores a pointer to member
void FUN_142b1fc90()
{
    DAT_14657ffe0 = &PmfOwner::FUN_14225c390;
}
}   // namespace f4m_142b1fc90

// @f4 0x142b1fcc0
namespace f4m_142b1fcc0 {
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
    void FUN_14225c4c0();
};

extern void (PmfOwner::*DAT_14657fff0)();

// stores a pointer to member
void FUN_142b1fcc0()
{
    DAT_14657fff0 = &PmfOwner::FUN_14225c4c0;
}
}   // namespace f4m_142b1fcc0

// @f4 0x142b1fcf0
namespace f4m_142b1fcf0 {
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
    void FUN_14225c5c0();
};

extern void (PmfOwner::*DAT_146580000)();

// stores a pointer to member
void FUN_142b1fcf0()
{
    DAT_146580000 = &PmfOwner::FUN_14225c5c0;
}
}   // namespace f4m_142b1fcf0

// @f4 0x142b1fd20
namespace f4m_142b1fd20 {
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
    void FUN_14225c9f0();
};

extern void (PmfOwner::*DAT_146580010)();

// stores a pointer to member
void FUN_142b1fd20()
{
    DAT_146580010 = &PmfOwner::FUN_14225c9f0;
}
}   // namespace f4m_142b1fd20

// @f4 0x142b1fd50
namespace f4m_142b1fd50 {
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
    void FUN_142262000();
};

extern void (PmfOwner::*DAT_146580030)();

// stores a pointer to member
void FUN_142b1fd50()
{
    DAT_146580030 = &PmfOwner::FUN_142262000;
}
}   // namespace f4m_142b1fd50

// @f4 0x142b1fd80
namespace f4m_142b1fd80 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422599d0();
};

extern void (Handler::*DAT_146580110)();

void FUN_142b1fd80()
{
    DAT_146580110 = &Handler::FUN_1422599d0;
}
}   // namespace f4m_142b1fd80

// @f4 0x142b1fdb0
namespace f4m_142b1fdb0 {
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
    void FUN_142264f60();
};

extern void (PmfOwner::*DAT_1465801c0)();

// stores a pointer to member
void FUN_142b1fdb0()
{
    DAT_1465801c0 = &PmfOwner::FUN_142264f60;
}
}   // namespace f4m_142b1fdb0

// @f4 0x142b1fde0
namespace f4m_142b1fde0 {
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
    void FUN_142258190();
};

extern void (PmfOwner::*DAT_146580240)();

// stores a pointer to member
void FUN_142b1fde0()
{
    DAT_146580240 = &PmfOwner::FUN_142258190;
}
}   // namespace f4m_142b1fde0

// @f4 0x142b1fe10
namespace f4m_142b1fe10 {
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
    void FUN_142258ea0();
};

extern void (PmfOwner::*DAT_146580260)();

// stores a pointer to member
void FUN_142b1fe10()
{
    DAT_146580260 = &PmfOwner::FUN_142258ea0;
}
}   // namespace f4m_142b1fe10

// @f4 0x142b1fe40
namespace f4m_142b1fe40 {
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
    void FUN_14225b950();
};

extern void (PmfOwner::*DAT_146580280)();

// stores a pointer to member
void FUN_142b1fe40()
{
    DAT_146580280 = &PmfOwner::FUN_14225b950;
}
}   // namespace f4m_142b1fe40

// @f4 0x142b1fe70
namespace f4m_142b1fe70 {
struct StaticDispatchReceiver_142b1fe70State {};
struct StaticDispatchReceiver_142b1fe70Target {};
class StaticDispatchReceiver_142b1fe70 : public StaticDispatchReceiver_142b1fe70State, public StaticDispatchReceiver_142b1fe70Target {
public:
    void FUN_142260880(void* event);
};

extern void (StaticDispatchReceiver_142b1fe70::*DAT_1465802a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1fe70() {
    DAT_1465802a0 = &StaticDispatchReceiver_142b1fe70::FUN_142260880;
}
}   // namespace f4m_142b1fe70

// @f4 0x142b1fea0
namespace f4m_142b1fea0 {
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
    void FUN_142263f00();
};

extern void (PmfOwner::*DAT_1465802c0)();

// stores a pointer to member
void FUN_142b1fea0()
{
    DAT_1465802c0 = &PmfOwner::FUN_142263f00;
}
}   // namespace f4m_142b1fea0

// @f4 0x142b1fed0
namespace f4m_142b1fed0 {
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
    void FUN_142263fd0();
};

extern void (PmfOwner::*DAT_1465802e0)();

// stores a pointer to member
void FUN_142b1fed0()
{
    DAT_1465802e0 = &PmfOwner::FUN_142263fd0;
}
}   // namespace f4m_142b1fed0

// @f4 0x142b1ff00
namespace f4m_142b1ff00 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422649c0();
};

extern void (Handler::*DAT_146580350)();

void FUN_142b1ff00()
{
    DAT_146580350 = &Handler::FUN_1422649c0;
}
}   // namespace f4m_142b1ff00

// @f4 0x142b1ff30
namespace f4m_142b1ff30 {
struct StaticDispatchReceiver_142b1ff30State {};
struct StaticDispatchReceiver_142b1ff30Target {};
class StaticDispatchReceiver_142b1ff30 : public StaticDispatchReceiver_142b1ff30State, public StaticDispatchReceiver_142b1ff30Target {
public:
    void FUN_14225c9a0(void* event);
};

extern void (StaticDispatchReceiver_142b1ff30::*DAT_1465804d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ff30() {
    DAT_1465804d0 = &StaticDispatchReceiver_142b1ff30::FUN_14225c9a0;
}
}   // namespace f4m_142b1ff30

// @f4 0x142b1ff60
namespace f4m_142b1ff60 {
struct StaticDispatchReceiver_142b1ff60State {};
struct StaticDispatchReceiver_142b1ff60Target {};
class StaticDispatchReceiver_142b1ff60 : public StaticDispatchReceiver_142b1ff60State, public StaticDispatchReceiver_142b1ff60Target {
public:
    void FUN_142257910(void* event);
};

extern void (StaticDispatchReceiver_142b1ff60::*DAT_1465803d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ff60() {
    DAT_1465803d0 = &StaticDispatchReceiver_142b1ff60::FUN_142257910;
}
}   // namespace f4m_142b1ff60

// @f4 0x142b1ff90
namespace f4m_142b1ff90 {
struct StaticDispatchReceiver_142b1ff90State {};
struct StaticDispatchReceiver_142b1ff90Target {};
class StaticDispatchReceiver_142b1ff90 : public StaticDispatchReceiver_142b1ff90State, public StaticDispatchReceiver_142b1ff90Target {
public:
    void FUN_142261450(void* event);
};

extern void (StaticDispatchReceiver_142b1ff90::*DAT_146580470)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ff90() {
    DAT_146580470 = &StaticDispatchReceiver_142b1ff90::FUN_142261450;
}
}   // namespace f4m_142b1ff90

// @f4 0x142b1ffc0
namespace f4m_142b1ffc0 {
struct StaticDispatchReceiver_142b1ffc0State {};
struct StaticDispatchReceiver_142b1ffc0Target {};
class StaticDispatchReceiver_142b1ffc0 : public StaticDispatchReceiver_142b1ffc0State, public StaticDispatchReceiver_142b1ffc0Target {
public:
    void FUN_14225b070(void* event);
};

extern void (StaticDispatchReceiver_142b1ffc0::*DAT_146580540)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ffc0() {
    DAT_146580540 = &StaticDispatchReceiver_142b1ffc0::FUN_14225b070;
}
}   // namespace f4m_142b1ffc0

// @f4 0x142b1fff0
namespace f4m_142b1fff0 {
struct StaticDispatchReceiver_142b1fff0State {};
struct StaticDispatchReceiver_142b1fff0Target {};
class StaticDispatchReceiver_142b1fff0 : public StaticDispatchReceiver_142b1fff0State, public StaticDispatchReceiver_142b1fff0Target {
public:
    void FUN_142264670(void* event);
};

extern void (StaticDispatchReceiver_142b1fff0::*DAT_146580590)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1fff0() {
    DAT_146580590 = &StaticDispatchReceiver_142b1fff0::FUN_142264670;
}
}   // namespace f4m_142b1fff0
