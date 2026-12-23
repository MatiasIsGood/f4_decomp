// src/f4staging/f4blk_142b30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b34020
namespace f4m_142b34020 {
struct StaticDispatchReceiver_142b34020State {};
struct StaticDispatchReceiver_142b34020Target {};
class StaticDispatchReceiver_142b34020 : public StaticDispatchReceiver_142b34020State, public StaticDispatchReceiver_142b34020Target {
public:
    void FUN_1423d07e0(void* event);
};

extern void (StaticDispatchReceiver_142b34020::*DAT_146592d50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34020() {
    DAT_146592d50 = &StaticDispatchReceiver_142b34020::FUN_1423d07e0;
}
}   // namespace f4m_142b34020

// @f4 0x142b34050
namespace f4m_142b34050 {
struct StaticDispatchReceiver_142b34050State {};
struct StaticDispatchReceiver_142b34050Target {};
class StaticDispatchReceiver_142b34050 : public StaticDispatchReceiver_142b34050State, public StaticDispatchReceiver_142b34050Target {
public:
    void FUN_1423d3c30(void* event);
};

extern void (StaticDispatchReceiver_142b34050::*DAT_146592d80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34050() {
    DAT_146592d80 = &StaticDispatchReceiver_142b34050::FUN_1423d3c30;
}
}   // namespace f4m_142b34050

// @f4 0x142b34080
namespace f4m_142b34080 {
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
    void FUN_1423d5760();
};

extern void (PmfOwner::*DAT_146592d90)();

// stores a pointer to member
void FUN_142b34080()
{
    DAT_146592d90 = &PmfOwner::FUN_1423d5760;
}
}   // namespace f4m_142b34080

// @f4 0x142b340b0
namespace f4m_142b340b0 {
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
    void FUN_1423d5ff0();
};

extern void (PmfOwner::*DAT_146592ca0)();

// stores a pointer to member
void FUN_142b340b0()
{
    DAT_146592ca0 = &PmfOwner::FUN_1423d5ff0;
}
}   // namespace f4m_142b340b0

// @f4 0x142b340e0
namespace f4m_142b340e0 {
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
    void FUN_1423cd8a0();
};

extern void (PmfOwner::*DAT_146592cc0)();

// stores a pointer to member
void FUN_142b340e0()
{
    DAT_146592cc0 = &PmfOwner::FUN_1423cd8a0;
}
}   // namespace f4m_142b340e0

// @f4 0x142b34110
namespace f4m_142b34110 {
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
    void FUN_1423ce2b0();
};

extern void (PmfOwner::*DAT_146592dd0)();

// stores a pointer to member
void FUN_142b34110()
{
    DAT_146592dd0 = &PmfOwner::FUN_1423ce2b0;
}
}   // namespace f4m_142b34110

// @f4 0x142b34140
namespace f4m_142b34140 {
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
    void FUN_1423ce6f0();
};

extern void (PmfOwner::*DAT_146592de0)();

// stores a pointer to member
void FUN_142b34140()
{
    DAT_146592de0 = &PmfOwner::FUN_1423ce6f0;
}
}   // namespace f4m_142b34140

// @f4 0x142b34170
namespace f4m_142b34170 {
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
    void FUN_1423d0ec0();
};

extern void (PmfOwner::*DAT_146592df0)();

// stores a pointer to member
void FUN_142b34170()
{
    DAT_146592df0 = &PmfOwner::FUN_1423d0ec0;
}
}   // namespace f4m_142b34170

// @f4 0x142b341a0
namespace f4m_142b341a0 {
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
    void FUN_1423d08f0();
};

extern void (PmfOwner::*DAT_146592e10)();

// stores a pointer to member
void FUN_142b341a0()
{
    DAT_146592e10 = &PmfOwner::FUN_1423d08f0;
}
}   // namespace f4m_142b341a0

// @f4 0x142b341d0
namespace f4m_142b341d0 {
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
    void FUN_1423d1770();
};

extern void (PmfOwner::*DAT_146592e30)();

// stores a pointer to member
void FUN_142b341d0()
{
    DAT_146592e30 = &PmfOwner::FUN_1423d1770;
}
}   // namespace f4m_142b341d0

// @f4 0x142b34200
namespace f4m_142b34200 {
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
    void FUN_1423d1d70();
};

extern void (PmfOwner::*DAT_146592e50)();

// stores a pointer to member
void FUN_142b34200()
{
    DAT_146592e50 = &PmfOwner::FUN_1423d1d70;
}
}   // namespace f4m_142b34200

// @f4 0x142b34230
namespace f4m_142b34230 {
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
    void FUN_1423cdb70();
};

extern void (PmfOwner::*DAT_146592db0)();

// stores a pointer to member
void FUN_142b34230()
{
    DAT_146592db0 = &PmfOwner::FUN_1423cdb70;
}
}   // namespace f4m_142b34230

// @f4 0x142b34260
namespace f4m_142b34260 {
struct StaticDispatchReceiver_142b34260State {};
struct StaticDispatchReceiver_142b34260Target {};
class StaticDispatchReceiver_142b34260 : public StaticDispatchReceiver_142b34260State, public StaticDispatchReceiver_142b34260Target {
public:
    void FUN_1423d08a0(void* event);
};

extern void (StaticDispatchReceiver_142b34260::*DAT_1465926e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34260() {
    DAT_1465926e0 = &StaticDispatchReceiver_142b34260::FUN_1423d08a0;
}
}   // namespace f4m_142b34260

// @f4 0x142b34290
namespace f4m_142b34290 {
struct StaticDispatchReceiver_142b34290State {};
struct StaticDispatchReceiver_142b34290Target {};
class StaticDispatchReceiver_142b34290 : public StaticDispatchReceiver_142b34290State, public StaticDispatchReceiver_142b34290Target {
public:
    void FUN_1423d72c0(void* event);
};

extern void (StaticDispatchReceiver_142b34290::*DAT_146592700)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34290() {
    DAT_146592700 = &StaticDispatchReceiver_142b34290::FUN_1423d72c0;
}
}   // namespace f4m_142b34290

// @f4 0x142b342c0
namespace f4m_142b342c0 {
struct StaticDispatchReceiver_142b342c0State {};
struct StaticDispatchReceiver_142b342c0Target {};
class StaticDispatchReceiver_142b342c0 : public StaticDispatchReceiver_142b342c0State, public StaticDispatchReceiver_142b342c0Target {
public:
    void FUN_1423d72e0(void* event);
};

extern void (StaticDispatchReceiver_142b342c0::*DAT_146592720)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b342c0() {
    DAT_146592720 = &StaticDispatchReceiver_142b342c0::FUN_1423d72e0;
}
}   // namespace f4m_142b342c0

// @f4 0x142b342f0
namespace f4m_142b342f0 {
struct StaticDispatchReceiver_142b342f0State {};
struct StaticDispatchReceiver_142b342f0Target {};
class StaticDispatchReceiver_142b342f0 : public StaticDispatchReceiver_142b342f0State, public StaticDispatchReceiver_142b342f0Target {
public:
    void FUN_1423d7300(void* event);
};

extern void (StaticDispatchReceiver_142b342f0::*DAT_146592740)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b342f0() {
    DAT_146592740 = &StaticDispatchReceiver_142b342f0::FUN_1423d7300;
}
}   // namespace f4m_142b342f0

// @f4 0x142b34320
namespace f4m_142b34320 {
struct StaticDispatchReceiver_142b34320State {};
struct StaticDispatchReceiver_142b34320Target {};
class StaticDispatchReceiver_142b34320 : public StaticDispatchReceiver_142b34320State, public StaticDispatchReceiver_142b34320Target {
public:
    void FUN_1423d72a0(void* event);
};

extern void (StaticDispatchReceiver_142b34320::*DAT_146592760)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34320() {
    DAT_146592760 = &StaticDispatchReceiver_142b34320::FUN_1423d72a0;
}
}   // namespace f4m_142b34320

// @f4 0x142b34350
namespace f4m_142b34350 {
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
    void FUN_1423d0860();
};

extern void (PmfOwner::*DAT_1465926d0)();

// stores a pointer to member
void FUN_142b34350()
{
    DAT_1465926d0 = &PmfOwner::FUN_1423d0860;
}
}   // namespace f4m_142b34350

// @f4 0x142b34380
namespace f4m_142b34380 {
struct StaticDispatchReceiver_142b34380State {};
struct StaticDispatchReceiver_142b34380Target {};
class StaticDispatchReceiver_142b34380 : public StaticDispatchReceiver_142b34380State, public StaticDispatchReceiver_142b34380Target {
public:
    void FUN_1423d1520(void* event);
};

extern void (StaticDispatchReceiver_142b34380::*DAT_1465927f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34380() {
    DAT_1465927f0 = &StaticDispatchReceiver_142b34380::FUN_1423d1520;
}
}   // namespace f4m_142b34380

// @f4 0x142b343b0
namespace f4m_142b343b0 {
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
    void FUN_1423d1610();
};

extern void (PmfOwner::*DAT_146592800)();

// stores a pointer to member
void FUN_142b343b0()
{
    DAT_146592800 = &PmfOwner::FUN_1423d1610;
}
}   // namespace f4m_142b343b0

// @f4 0x142b343e0
namespace f4m_142b343e0 {
struct StaticDispatchReceiver_142b343e0State {};
struct StaticDispatchReceiver_142b343e0Target {};
class StaticDispatchReceiver_142b343e0 : public StaticDispatchReceiver_142b343e0State, public StaticDispatchReceiver_142b343e0Target {
public:
    void FUN_1423d31f0(void* event);
};

extern void (StaticDispatchReceiver_142b343e0::*DAT_146592810)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b343e0() {
    DAT_146592810 = &StaticDispatchReceiver_142b343e0::FUN_1423d31f0;
}
}   // namespace f4m_142b343e0

// @f4 0x142b34410
namespace f4m_142b34410 {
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
    void FUN_1423d5c80();
};

extern void (PmfOwner::*DAT_146592840)();

// stores a pointer to member
void FUN_142b34410()
{
    DAT_146592840 = &PmfOwner::FUN_1423d5c80;
}
}   // namespace f4m_142b34410

// @f4 0x142b34440
namespace f4m_142b34440 {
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
    void FUN_1423cd9b0();
};

extern void (PmfOwner::*DAT_146592780)();

// stores a pointer to member
void FUN_142b34440()
{
    DAT_146592780 = &PmfOwner::FUN_1423cd9b0;
}
}   // namespace f4m_142b34440

// @f4 0x142b34470
namespace f4m_142b34470 {
struct StaticDispatchReceiver_142b34470State {};
struct StaticDispatchReceiver_142b34470Target {};
class StaticDispatchReceiver_142b34470 : public StaticDispatchReceiver_142b34470State, public StaticDispatchReceiver_142b34470Target {
public:
    void FUN_1423cdaf0(void* event);
};

extern void (StaticDispatchReceiver_142b34470::*DAT_1465926a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34470() {
    DAT_1465926a0 = &StaticDispatchReceiver_142b34470::FUN_1423cdaf0;
}
}   // namespace f4m_142b34470

// @f4 0x142b344a0
namespace f4m_142b344a0 {
struct StaticDispatchReceiver_142b344a0State {};
struct StaticDispatchReceiver_142b344a0Target {};
class StaticDispatchReceiver_142b344a0 : public StaticDispatchReceiver_142b344a0State, public StaticDispatchReceiver_142b344a0Target {
public:
    void FUN_1423ce080(void* event);
};

extern void (StaticDispatchReceiver_142b344a0::*DAT_1465926b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b344a0() {
    DAT_1465926b0 = &StaticDispatchReceiver_142b344a0::FUN_1423ce080;
}
}   // namespace f4m_142b344a0

// @f4 0x142b344d0
namespace f4m_142b344d0 {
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
    void FUN_1423d2710();
};

extern void (PmfOwner::*DAT_146592890)();

// stores a pointer to member
void FUN_142b344d0()
{
    DAT_146592890 = &PmfOwner::FUN_1423d2710;
}
}   // namespace f4m_142b344d0

// @f4 0x142b34500
namespace f4m_142b34500 {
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
    void FUN_1423d37b0();
};

extern void (PmfOwner::*DAT_1465928b0)();

// stores a pointer to member
void FUN_142b34500()
{
    DAT_1465928b0 = &PmfOwner::FUN_1423d37b0;
}
}   // namespace f4m_142b34500

// @f4 0x142b34530
namespace f4m_142b34530 {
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
    void FUN_1423cc980();
};

extern void (PmfOwner::*DAT_1465928c0)();

// stores a pointer to member
void FUN_142b34530()
{
    DAT_1465928c0 = &PmfOwner::FUN_1423cc980;
}
}   // namespace f4m_142b34530

// @f4 0x142b34560
namespace f4m_142b34560 {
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
    void FUN_1423cf090();
};

extern void (PmfOwner::*DAT_146592910)();

// stores a pointer to member
void FUN_142b34560()
{
    DAT_146592910 = &PmfOwner::FUN_1423cf090;
}
}   // namespace f4m_142b34560

// @f4 0x142b34590
namespace f4m_142b34590 {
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
    void FUN_1423d28b0();
};

extern void (PmfOwner::*DAT_146592980)();

// stores a pointer to member
void FUN_142b34590()
{
    DAT_146592980 = &PmfOwner::FUN_1423d28b0;
}
}   // namespace f4m_142b34590

// @f4 0x142b345c0
namespace f4m_142b345c0 {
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
    void FUN_1423d62e0();
};

extern void (PmfOwner::*DAT_1465929d0)();

// stores a pointer to member
void FUN_142b345c0()
{
    DAT_1465929d0 = &PmfOwner::FUN_1423d62e0;
}
}   // namespace f4m_142b345c0

// @f4 0x142b345f0
namespace f4m_142b345f0 {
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
    void FUN_1423cf2e0();
};

extern void (PmfOwner::*DAT_146592920)();

// stores a pointer to member
void FUN_142b345f0()
{
    DAT_146592920 = &PmfOwner::FUN_1423cf2e0;
}
}   // namespace f4m_142b345f0

// @f4 0x142b34620
namespace f4m_142b34620 {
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
    void FUN_1423ce110();
};

extern void (PmfOwner::*DAT_146592a10)();

// stores a pointer to member
void FUN_142b34620()
{
    DAT_146592a10 = &PmfOwner::FUN_1423ce110;
}
}   // namespace f4m_142b34620

// @f4 0x142b34650
namespace f4m_142b34650 {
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
    void FUN_1423cf190();
};

extern void (PmfOwner::*DAT_146592a40)();

// stores a pointer to member
void FUN_142b34650()
{
    DAT_146592a40 = &PmfOwner::FUN_1423cf190;
}
}   // namespace f4m_142b34650

// @f4 0x142b34680
namespace f4m_142b34680 {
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
    void FUN_1423d3ad0();
};

extern void (PmfOwner::*DAT_146592a70)();

// stores a pointer to member
void FUN_142b34680()
{
    DAT_146592a70 = &PmfOwner::FUN_1423d3ad0;
}
}   // namespace f4m_142b34680

// @f4 0x142b346b0
namespace f4m_142b346b0 {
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
    void FUN_1423d6180();
};

extern void (PmfOwner::*DAT_146592aa0)();

// stores a pointer to member
void FUN_142b346b0()
{
    DAT_146592aa0 = &PmfOwner::FUN_1423d6180;
}
}   // namespace f4m_142b346b0

// @f4 0x142b346e0
namespace f4m_142b346e0 {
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
    void FUN_1423d3340();
};

extern void (PmfOwner::*DAT_146592ad0)();

// stores a pointer to member
void FUN_142b346e0()
{
    DAT_146592ad0 = &PmfOwner::FUN_1423d3340;
}
}   // namespace f4m_142b346e0

// @f4 0x142b34710
namespace f4m_142b34710 {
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
    void FUN_1423cf970();
};

extern void (PmfOwner::*DAT_146592af0)();

// stores a pointer to member
void FUN_142b34710()
{
    DAT_146592af0 = &PmfOwner::FUN_1423cf970;
}
}   // namespace f4m_142b34710

// @f4 0x142b34740
namespace f4m_142b34740 {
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
    void FUN_1423cf880();
};

extern void (PmfOwner::*DAT_146592b10)();

// stores a pointer to member
void FUN_142b34740()
{
    DAT_146592b10 = &PmfOwner::FUN_1423cf880;
}
}   // namespace f4m_142b34740

// @f4 0x142b34770
namespace f4m_142b34770 {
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
    void FUN_1423cc640();
};

extern void (PmfOwner::*DAT_146592b40)();

// stores a pointer to member
void FUN_142b34770()
{
    DAT_146592b40 = &PmfOwner::FUN_1423cc640;
}
}   // namespace f4m_142b34770

// @f4 0x142b347a0
namespace f4m_142b347a0 {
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
    void FUN_1423cf690();
};

extern void (PmfOwner::*DAT_146592b60)();

// stores a pointer to member
void FUN_142b347a0()
{
    DAT_146592b60 = &PmfOwner::FUN_1423cf690;
}
}   // namespace f4m_142b347a0

// @f4 0x142b347d0
namespace f4m_142b347d0 {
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
    void FUN_1423d1560();
};

extern void (PmfOwner::*DAT_146592b70)();

// stores a pointer to member
void FUN_142b347d0()
{
    DAT_146592b70 = &PmfOwner::FUN_1423d1560;
}
}   // namespace f4m_142b347d0

// @f4 0x142b34800
namespace f4m_142b34800 {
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
    void FUN_1423d3d90();
};

extern void (PmfOwner::*DAT_146592b90)();

// stores a pointer to member
void FUN_142b34800()
{
    DAT_146592b90 = &PmfOwner::FUN_1423d3d90;
}
}   // namespace f4m_142b34800

// @f4 0x142b34830
namespace f4m_142b34830 {
struct StaticDispatchReceiver_142b34830State {};
struct StaticDispatchReceiver_142b34830Target {};
class StaticDispatchReceiver_142b34830 : public StaticDispatchReceiver_142b34830State, public StaticDispatchReceiver_142b34830Target {
public:
    void FUN_1423cd530(void* event);
};

extern void (StaticDispatchReceiver_142b34830::*DAT_146592bf0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b34830() {
    DAT_146592bf0 = &StaticDispatchReceiver_142b34830::FUN_1423cd530;
}
}   // namespace f4m_142b34830

// @f4 0x142b34860
namespace f4m_142b34860 {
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
    void FUN_1423cd4b0();
};

extern void (PmfOwner::*DAT_146592c10)();

// stores a pointer to member
void FUN_142b34860()
{
    DAT_146592c10 = &PmfOwner::FUN_1423cd4b0;
}
}   // namespace f4m_142b34860

// @f4 0x142b34890
namespace f4m_142b34890 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void FUN_1423d0810();
};

extern void (Owner::*DAT_146592c30)();

void FUN_142b34890()
{
	DAT_146592c30 = &Owner::FUN_1423d0810;
}
}   // namespace f4m_142b34890

// @f4 0x142b348c0
namespace f4m_142b348c0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void FUN_1423d3ac0();
};

extern void (Owner::*DAT_146592c50)();

void FUN_142b348c0()
{
	DAT_146592c50 = &Owner::FUN_1423d3ac0;
}
}   // namespace f4m_142b348c0

// @f4 0x142b348f0
namespace f4m_142b348f0 {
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
    void FUN_1423d3d20();
};

extern void (PmfOwner::*DAT_146592c70)();

// stores a pointer to member
void FUN_142b348f0()
{
    DAT_146592c70 = &PmfOwner::FUN_1423d3d20;
}
}   // namespace f4m_142b348f0

// @f4 0x142b34920
namespace f4m_142b34920 {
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
    void FUN_1423ceab0();
};

extern void (PmfOwner::*DAT_146592ce0)();

// stores a pointer to member
void FUN_142b34920()
{
    DAT_146592ce0 = &PmfOwner::FUN_1423ceab0;
}
}   // namespace f4m_142b34920

// @f4 0x142b34950
namespace f4m_142b34950 {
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
    void FUN_1423ceb60();
};

extern void (PmfOwner::*DAT_146592cf0)();

// stores a pointer to member
void FUN_142b34950()
{
    DAT_146592cf0 = &PmfOwner::FUN_1423ceb60;
}
}   // namespace f4m_142b34950

// @f4 0x142b34980
namespace f4m_142b34980 {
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
    void FUN_1423cf720();
};

extern void (PmfOwner::*DAT_146592d00)();

// stores a pointer to member
void FUN_142b34980()
{
    DAT_146592d00 = &PmfOwner::FUN_1423cf720;
}
}   // namespace f4m_142b34980

// @f4 0x142b349b0
namespace f4m_142b349b0 {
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
    void FUN_1423cffe0();
};

extern void (PmfOwner::*DAT_146592d20)();

// stores a pointer to member
void FUN_142b349b0()
{
    DAT_146592d20 = &PmfOwner::FUN_1423cffe0;
}
}   // namespace f4m_142b349b0

// @f4 0x142b349e0
namespace f4m_142b349e0 {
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
    void FUN_1423d0200();
};

extern void (PmfOwner::*DAT_146592d30)();

// stores a pointer to member
void FUN_142b349e0()
{
    DAT_146592d30 = &PmfOwner::FUN_1423d0200;
}
}   // namespace f4m_142b349e0

// @f4 0x142b34a10
namespace f4m_142b34a10 {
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
    void FUN_1423d0470();
};

extern void (PmfOwner::*DAT_146592d40)();

// stores a pointer to member
void FUN_142b34a10()
{
    DAT_146592d40 = &PmfOwner::FUN_1423d0470;
}
}   // namespace f4m_142b34a10

// @f4 0x142b34a40
namespace f4m_142b34a40 {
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
    void FUN_1423d16d0();
};

extern void (PmfOwner::*DAT_146592d70)();

// stores a pointer to member
void FUN_142b34a40()
{
    DAT_146592d70 = &PmfOwner::FUN_1423d16d0;
}
}   // namespace f4m_142b34a40

// @f4 0x142b34a70
namespace f4m_142b34a70 {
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
    void FUN_1423d6f10();
};

extern void (PmfOwner::*DAT_146592da0)();

// stores a pointer to member
void FUN_142b34a70()
{
    DAT_146592da0 = &PmfOwner::FUN_1423d6f10;
}
}   // namespace f4m_142b34a70

// @f4 0x142b34aa0
namespace f4m_142b34aa0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void FUN_1423d6140();
};

extern void (Owner::*DAT_146592c90)();

void FUN_142b34aa0()
{
	DAT_146592c90 = &Owner::FUN_1423d6140;
}
}   // namespace f4m_142b34aa0

// @f4 0x142b34ad0
namespace f4m_142b34ad0 {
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
    void FUN_1423d60b0();
};

extern void (PmfOwner::*DAT_146592cb0)();

// stores a pointer to member
void FUN_142b34ad0()
{
    DAT_146592cb0 = &PmfOwner::FUN_1423d60b0;
}
}   // namespace f4m_142b34ad0

// @f4 0x142b34b00
namespace f4m_142b34b00 {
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
    void FUN_1423cdf60();
};

extern void (PmfOwner::*DAT_146592dc0)();

// stores a pointer to member
void FUN_142b34b00()
{
    DAT_146592dc0 = &PmfOwner::FUN_1423cdf60;
}
}   // namespace f4m_142b34b00

// @f4 0x142b34b30
namespace f4m_142b34b30 {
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
    void FUN_1423d1230();
};

extern void (PmfOwner::*DAT_146592e00)();

// stores a pointer to member
void FUN_142b34b30()
{
    DAT_146592e00 = &PmfOwner::FUN_1423d1230;
}
}   // namespace f4m_142b34b30

// @f4 0x142b34b60
namespace f4m_142b34b60 {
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
    void FUN_1423d0be0();
};

extern void (PmfOwner::*DAT_146592e20)();

// stores a pointer to member
void FUN_142b34b60()
{
    DAT_146592e20 = &PmfOwner::FUN_1423d0be0;
}
}   // namespace f4m_142b34b60

// @f4 0x142b34b90
namespace f4m_142b34b90 {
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
    void FUN_1423d1ba0();
};

extern void (PmfOwner::*DAT_146592e40)();

// stores a pointer to member
void FUN_142b34b90()
{
    DAT_146592e40 = &PmfOwner::FUN_1423d1ba0;
}
}   // namespace f4m_142b34b90

// @f4 0x142b34bc0
namespace f4m_142b34bc0 {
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
    void FUN_1423cfa50();
};

extern void (PmfOwner::*DAT_146592e60)();

// stores a pointer to member
void FUN_142b34bc0()
{
    DAT_146592e60 = &PmfOwner::FUN_1423cfa50;
}
}   // namespace f4m_142b34bc0

// @f4 0x142b34bf0
namespace f4m_142b34bf0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void FUN_1423d72d0();
};

extern void (Owner::*DAT_1465926f0)();

void FUN_142b34bf0()
{
	DAT_1465926f0 = &Owner::FUN_1423d72d0;
}
}   // namespace f4m_142b34bf0

// @f4 0x142b34c20
namespace f4m_142b34c20 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void FUN_1423d72f0();
};

extern void (Owner::*DAT_146592710)();

void FUN_142b34c20()
{
	DAT_146592710 = &Owner::FUN_1423d72f0;
}
}   // namespace f4m_142b34c20

// @f4 0x142b34c50
namespace f4m_142b34c50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d7310();
};

extern void (MemberOwner::*DAT_146592730)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34c50()
{
	DAT_146592730 = &MemberOwner::FUN_1423d7310;
}
}   // namespace f4m_142b34c50

// @f4 0x142b34c80
namespace f4m_142b34c80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d72b0();
};

extern void (MemberOwner::*DAT_146592750)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34c80()
{
	DAT_146592750 = &MemberOwner::FUN_1423d72b0;
}
}   // namespace f4m_142b34c80

// @f4 0x142b34cb0
namespace f4m_142b34cb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cc760();
};

extern void (MemberOwner::*DAT_146592770)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34cb0()
{
	DAT_146592770 = &MemberOwner::FUN_1423cc760;
}
}   // namespace f4m_142b34cb0

// @f4 0x142b34ce0
namespace f4m_142b34ce0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cff00();
};

extern void (MemberOwner::*DAT_1465927d0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34ce0()
{
	DAT_1465927d0 = &MemberOwner::FUN_1423cff00;
}
}   // namespace f4m_142b34ce0

// @f4 0x142b34d10
namespace f4m_142b34d10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d3c00();
};

extern void (MemberOwner::*DAT_146592820)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34d10()
{
	DAT_146592820 = &MemberOwner::FUN_1423d3c00;
}
}   // namespace f4m_142b34d10

// @f4 0x142b34d40
namespace f4m_142b34d40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d3eb0();
};

extern void (MemberOwner::*DAT_146592830)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34d40()
{
	DAT_146592830 = &MemberOwner::FUN_1423d3eb0;
}
}   // namespace f4m_142b34d40

// @f4 0x142b34d70
namespace f4m_142b34d70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423ceed0();
};

extern void (MemberOwner::*DAT_146592790)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34d70()
{
	DAT_146592790 = &MemberOwner::FUN_1423ceed0;
}
}   // namespace f4m_142b34d70

// @f4 0x142b34da0
namespace f4m_142b34da0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cf0e0();
};

extern void (MemberOwner::*DAT_1465927a0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34da0()
{
	DAT_1465927a0 = &MemberOwner::FUN_1423cf0e0;
}
}   // namespace f4m_142b34da0

// @f4 0x142b34dd0
namespace f4m_142b34dd0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cf600();
};

extern void (MemberOwner::*DAT_1465927b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34dd0()
{
	DAT_1465927b0 = &MemberOwner::FUN_1423cf600;
}
}   // namespace f4m_142b34dd0

// @f4 0x142b34e00
namespace f4m_142b34e00 {
// Handler options; only the bit set is initialised.
struct HandlerFlags
{
    uint32_t bits;
    uint32_t reserved;

    HandlerFlags() : bits(0) {}
};

// Registered handler: the function and its options.
struct HandlerEntry
{
    void (*function)();
    HandlerFlags flags;  // 0x08

    explicit HandlerEntry(void (*f)()) : function(f) {}
};

extern HandlerEntry DAT_1465929c0;

void FUN_1423d3a60();

// Static initializer: registers the handler with default options.
void FUN_142b34e00()
{
    DAT_1465929c0 = HandlerEntry(FUN_1423d3a60);
}
}   // namespace f4m_142b34e00

// @f4 0x142b34e30
namespace f4m_142b34e30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d6490();
};

extern void (MemberOwner::*DAT_1465929e0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34e30()
{
	DAT_1465929e0 = &MemberOwner::FUN_1423d6490;
}
}   // namespace f4m_142b34e30

// @f4 0x142b34e60
namespace f4m_142b34e60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d01b0();
};

extern void (MemberOwner::*DAT_146592950)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34e60()
{
	DAT_146592950 = &MemberOwner::FUN_1423d01b0;
}
}   // namespace f4m_142b34e60

// @f4 0x142b34e90
namespace f4m_142b34e90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d3b80();
};

extern void (MemberOwner::*DAT_146592a80)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34e90()
{
	DAT_146592a80 = &MemberOwner::FUN_1423d3b80;
}
}   // namespace f4m_142b34e90

// @f4 0x142b34ec0
namespace f4m_142b34ec0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d6d60();
};

extern void (MemberOwner::*DAT_146592ab0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34ec0()
{
	DAT_146592ab0 = &MemberOwner::FUN_1423d6d60;
}
}   // namespace f4m_142b34ec0

// @f4 0x142b34ef0
namespace f4m_142b34ef0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d24a0();
};

extern void (MemberOwner::*DAT_146592bd0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34ef0()
{
	DAT_146592bd0 = &MemberOwner::FUN_1423d24a0;
}
}   // namespace f4m_142b34ef0

// @f4 0x142b34f20
namespace f4m_142b34f20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cf570();
};

extern void (MemberOwner::*DAT_146592bb0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34f20()
{
	DAT_146592bb0 = &MemberOwner::FUN_1423cf570;
}
}   // namespace f4m_142b34f20

// @f4 0x142b34f50
namespace f4m_142b34f50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d1690();
};

extern void (MemberOwner::*DAT_146592b80)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34f50()
{
	DAT_146592b80 = &MemberOwner::FUN_1423d1690;
}
}   // namespace f4m_142b34f50

// @f4 0x142b34f80
namespace f4m_142b34f80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cff90();
};

extern void (MemberOwner::*DAT_146592d10)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34f80()
{
	DAT_146592d10 = &MemberOwner::FUN_1423cff90;
}
}   // namespace f4m_142b34f80

// @f4 0x142b34fb0
namespace f4m_142b34fb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423d16b0();
};

extern void (MemberOwner::*DAT_146592d60)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34fb0()
{
	DAT_146592d60 = &MemberOwner::FUN_1423d16b0;
}
}   // namespace f4m_142b34fb0

// @f4 0x142b34fe0
namespace f4m_142b34fe0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1423cea70();
};

extern void (MemberOwner::*DAT_146592cd0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b34fe0()
{
	DAT_146592cd0 = &MemberOwner::FUN_1423cea70;
}
}   // namespace f4m_142b34fe0
