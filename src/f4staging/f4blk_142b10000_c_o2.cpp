// src/f4staging/f4blk_142b10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b1c020
namespace f4m_142b1c020 {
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
    void FUN_142228d90();
};

extern void (PmfOwner::*DAT_14657f210)();

// stores a pointer to member
void FUN_142b1c020()
{
    DAT_14657f210 = &PmfOwner::FUN_142228d90;
}
}   // namespace f4m_142b1c020

// @f4 0x142b1c050
namespace f4m_142b1c050 {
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
    void FUN_1422266b0();
};

extern void (PmfOwner::*DAT_14657f220)();

// stores a pointer to member
void FUN_142b1c050()
{
    DAT_14657f220 = &PmfOwner::FUN_1422266b0;
}
}   // namespace f4m_142b1c050

// @f4 0x142b1c080
namespace f4m_142b1c080 {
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
    void FUN_14222adf0();
};

extern void (PmfOwner::*DAT_14657f230)();

// stores a pointer to member
void FUN_142b1c080()
{
    DAT_14657f230 = &PmfOwner::FUN_14222adf0;
}
}   // namespace f4m_142b1c080

// @f4 0x142b1c0b0
namespace f4m_142b1c0b0 {
struct StaticDispatchReceiver_142b1c0b0State {};
struct StaticDispatchReceiver_142b1c0b0Target {};
class StaticDispatchReceiver_142b1c0b0 : public StaticDispatchReceiver_142b1c0b0State, public StaticDispatchReceiver_142b1c0b0Target {
public:
    void FUN_14222d150(void* event);
};

extern void (StaticDispatchReceiver_142b1c0b0::*DAT_14657f240)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c0b0() {
    DAT_14657f240 = &StaticDispatchReceiver_142b1c0b0::FUN_14222d150;
}
}   // namespace f4m_142b1c0b0

// @f4 0x142b1c0e0
namespace f4m_142b1c0e0 {
struct StaticDispatchReceiver_142b1c0e0State {};
struct StaticDispatchReceiver_142b1c0e0Target {};
class StaticDispatchReceiver_142b1c0e0 : public StaticDispatchReceiver_142b1c0e0State, public StaticDispatchReceiver_142b1c0e0Target {
public:
    void FUN_142226eb0(void* event);
};

extern void (StaticDispatchReceiver_142b1c0e0::*DAT_14657f160)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c0e0() {
    DAT_14657f160 = &StaticDispatchReceiver_142b1c0e0::FUN_142226eb0;
}
}   // namespace f4m_142b1c0e0

// @f4 0x142b1c110
namespace f4m_142b1c110 {
struct StaticDispatchReceiver_142b1c110State {};
struct StaticDispatchReceiver_142b1c110Target {};
class StaticDispatchReceiver_142b1c110 : public StaticDispatchReceiver_142b1c110State, public StaticDispatchReceiver_142b1c110Target {
public:
    void FUN_142228070(void* event);
};

extern void (StaticDispatchReceiver_142b1c110::*DAT_14657f180)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c110() {
    DAT_14657f180 = &StaticDispatchReceiver_142b1c110::FUN_142228070;
}
}   // namespace f4m_142b1c110

// @f4 0x142b1c140
namespace f4m_142b1c140 {
// A callback entry: the function and the value pair it carries.  src: reasoned name
struct CallbackEntry {
    void* fn;       // 0x00
    int32_t value;  // 0x08
    int32_t kind;   // 0x0c
};

extern "C" CallbackEntry DAT_14657f1a0;
extern "C" void DAT_142228180();

// Builds the entry and installs it.  src: reasoned name
void InitCallbackEntry()
{
    CallbackEntry entry;
    entry.value = 0;
    entry.fn = (void*)&DAT_142228180;
    DAT_14657f1a0 = entry;
}
}   // namespace f4m_142b1c140

// @f4 0x142b1c170
namespace f4m_142b1c170 {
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
    void FUN_142226760();
};

extern void (PmfOwner::*DAT_14657f270)();

// stores a pointer to member
void FUN_142b1c170()
{
    DAT_14657f270 = &PmfOwner::FUN_142226760;
}
}   // namespace f4m_142b1c170

// @f4 0x142b1c1a0
namespace f4m_142b1c1a0 {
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
    void FUN_14222b2b0();
};

extern void (PmfOwner::*DAT_14657f280)();

// stores a pointer to member
void FUN_142b1c1a0()
{
    DAT_14657f280 = &PmfOwner::FUN_14222b2b0;
}
}   // namespace f4m_142b1c1a0

// @f4 0x142b1c1d0
namespace f4m_142b1c1d0 {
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
    void FUN_142227ac0();
};

extern void (PmfOwner::*DAT_14657f250)();

// stores a pointer to member
void FUN_142b1c1d0()
{
    DAT_14657f250 = &PmfOwner::FUN_142227ac0;
}
}   // namespace f4m_142b1c1d0

// @f4 0x142b1c200
namespace f4m_142b1c200 {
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
    void FUN_142228fc0();
};

extern void (PmfOwner::*DAT_14657f5f0)();

// stores a pointer to member
void FUN_142b1c200()
{
    DAT_14657f5f0 = &PmfOwner::FUN_142228fc0;
}
}   // namespace f4m_142b1c200

// @f4 0x142b1c230
namespace f4m_142b1c230 {
struct StaticDispatchReceiver_142b1c230State {};
struct StaticDispatchReceiver_142b1c230Target {};
class StaticDispatchReceiver_142b1c230 : public StaticDispatchReceiver_142b1c230State, public StaticDispatchReceiver_142b1c230Target {
public:
    void FUN_142229040(void* event);
};

extern void (StaticDispatchReceiver_142b1c230::*DAT_14657f610)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c230() {
    DAT_14657f610 = &StaticDispatchReceiver_142b1c230::FUN_142229040;
}
}   // namespace f4m_142b1c230

// @f4 0x142b1c260
namespace f4m_142b1c260 {
struct StaticDispatchReceiver_142b1c260State {};
struct StaticDispatchReceiver_142b1c260Target {};
class StaticDispatchReceiver_142b1c260 : public StaticDispatchReceiver_142b1c260State, public StaticDispatchReceiver_142b1c260Target {
public:
    void FUN_142229060(void* event);
};

extern void (StaticDispatchReceiver_142b1c260::*DAT_14657f620)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c260() {
    DAT_14657f620 = &StaticDispatchReceiver_142b1c260::FUN_142229060;
}
}   // namespace f4m_142b1c260

// @f4 0x142b1c290
namespace f4m_142b1c290 {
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
    void FUN_142226810();
};

extern void (PmfOwner::*DAT_14657f630)();

// stores a pointer to member
void FUN_142b1c290()
{
    DAT_14657f630 = &PmfOwner::FUN_142226810;
}
}   // namespace f4m_142b1c290

// @f4 0x142b1c2c0
namespace f4m_142b1c2c0 {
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
    void FUN_14222b530();
};

extern void (PmfOwner::*DAT_14657f640)();

// stores a pointer to member
void FUN_142b1c2c0()
{
    DAT_14657f640 = &PmfOwner::FUN_14222b530;
}
}   // namespace f4m_142b1c2c0

// @f4 0x142b1c2f0
namespace f4m_142b1c2f0 {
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
    void FUN_142228f40();
};

extern void (PmfOwner::*DAT_14657f5d0)();

// stores a pointer to member
void FUN_142b1c2f0()
{
    DAT_14657f5d0 = &PmfOwner::FUN_142228f40;
}
}   // namespace f4m_142b1c2f0

// @f4 0x142b1c320
namespace f4m_142b1c320 {
struct StaticDispatchReceiver_142b1c320State {};
struct StaticDispatchReceiver_142b1c320Target {};
class StaticDispatchReceiver_142b1c320 : public StaticDispatchReceiver_142b1c320State, public StaticDispatchReceiver_142b1c320Target {
public:
    void FUN_142225f30(void* event);
};

extern void (StaticDispatchReceiver_142b1c320::*DAT_14657f2b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c320() {
    DAT_14657f2b0 = &StaticDispatchReceiver_142b1c320::FUN_142225f30;
}
}   // namespace f4m_142b1c320

// @f4 0x142b1c350
namespace f4m_142b1c350 {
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
    void FUN_1422268c0();
};

extern void (PmfOwner::*DAT_14657f2d0)();

// stores a pointer to member
void FUN_142b1c350()
{
    DAT_14657f2d0 = &PmfOwner::FUN_1422268c0;
}
}   // namespace f4m_142b1c350

// @f4 0x142b1c380
namespace f4m_142b1c380 {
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
    void FUN_14222b9e0();
};

extern void (PmfOwner::*DAT_14657f2e0)();

// stores a pointer to member
void FUN_142b1c380()
{
    DAT_14657f2e0 = &PmfOwner::FUN_14222b9e0;
}
}   // namespace f4m_142b1c380

// @f4 0x142b1c3b0
namespace f4m_142b1c3b0 {
struct StaticDispatchReceiver_142b1c3b0State {};
struct StaticDispatchReceiver_142b1c3b0Target {};
class StaticDispatchReceiver_142b1c3b0 : public StaticDispatchReceiver_142b1c3b0State, public StaticDispatchReceiver_142b1c3b0Target {
public:
    void FUN_142225ed0(void* event);
};

extern void (StaticDispatchReceiver_142b1c3b0::*DAT_14657f290)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c3b0() {
    DAT_14657f290 = &StaticDispatchReceiver_142b1c3b0::FUN_142225ed0;
}
}   // namespace f4m_142b1c3b0

// @f4 0x142b1c3e0
namespace f4m_142b1c3e0 {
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
    void FUN_142225e30();
};

extern void (PmfOwner::*DAT_14657f8a0)();

// stores a pointer to member
void FUN_142b1c3e0()
{
    DAT_14657f8a0 = &PmfOwner::FUN_142225e30;
}
}   // namespace f4m_142b1c3e0

// @f4 0x142b1c410
namespace f4m_142b1c410 {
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
    void FUN_142226970();
};

extern void (PmfOwner::*DAT_14657f8b0)();

// stores a pointer to member
void FUN_142b1c410()
{
    DAT_14657f8b0 = &PmfOwner::FUN_142226970;
}
}   // namespace f4m_142b1c410

// @f4 0x142b1c440
namespace f4m_142b1c440 {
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
    void FUN_14222bca0();
};

extern void (PmfOwner::*DAT_14657f8c0)();

// stores a pointer to member
void FUN_142b1c440()
{
    DAT_14657f8c0 = &PmfOwner::FUN_14222bca0;
}
}   // namespace f4m_142b1c440

// @f4 0x142b1c470
namespace f4m_142b1c470 {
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
    void FUN_142225d30();
};

extern void (PmfOwner::*DAT_14657f890)();

// stores a pointer to member
void FUN_142b1c470()
{
    DAT_14657f890 = &PmfOwner::FUN_142225d30;
}
}   // namespace f4m_142b1c470

// @f4 0x142b1c4a0
namespace f4m_142b1c4a0 {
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
    void FUN_142227fc0();
};

extern void (PmfOwner::*DAT_14657f310)();

// stores a pointer to member
void FUN_142b1c4a0()
{
    DAT_14657f310 = &PmfOwner::FUN_142227fc0;
}
}   // namespace f4m_142b1c4a0

// @f4 0x142b1c4d0
namespace f4m_142b1c4d0 {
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
    void FUN_142226a20();
};

extern void (PmfOwner::*DAT_14657f330)();

// stores a pointer to member
void FUN_142b1c4d0()
{
    DAT_14657f330 = &PmfOwner::FUN_142226a20;
}
}   // namespace f4m_142b1c4d0

// @f4 0x142b1c500
namespace f4m_142b1c500 {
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
    void FUN_14222bf20();
};

extern void (PmfOwner::*DAT_14657f340)();

// stores a pointer to member
void FUN_142b1c500()
{
    DAT_14657f340 = &PmfOwner::FUN_14222bf20;
}
}   // namespace f4m_142b1c500

// @f4 0x142b1c530
namespace f4m_142b1c530 {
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
    void FUN_142226cb0();
};

extern void (PmfOwner::*DAT_14657f2f0)();

// stores a pointer to member
void FUN_142b1c530()
{
    DAT_14657f2f0 = &PmfOwner::FUN_142226cb0;
}
}   // namespace f4m_142b1c530

// @f4 0x142b1c560
namespace f4m_142b1c560 {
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
    void FUN_142226ad0();
};

extern void (PmfOwner::*DAT_14657f370)();

// stores a pointer to member
void FUN_142b1c560()
{
    DAT_14657f370 = &PmfOwner::FUN_142226ad0;
}
}   // namespace f4m_142b1c560

// @f4 0x142b1c590
namespace f4m_142b1c590 {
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
    void FUN_14222c1e0();
};

extern void (PmfOwner::*DAT_14657f380)();

// stores a pointer to member
void FUN_142b1c590()
{
    DAT_14657f380 = &PmfOwner::FUN_14222c1e0;
}
}   // namespace f4m_142b1c590

// @f4 0x142b1c5c0
namespace f4m_142b1c5c0 {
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
    void FUN_1422290d0();
};

extern void (PmfOwner::*DAT_14657f350)();

// stores a pointer to member
void FUN_142b1c5c0()
{
    DAT_14657f350 = &PmfOwner::FUN_1422290d0;
}
}   // namespace f4m_142b1c5c0

// @f4 0x142b1c5f0
namespace f4m_142b1c5f0 {
struct StaticDispatchReceiver_142b1c5f0State {};
struct StaticDispatchReceiver_142b1c5f0Target {};
class StaticDispatchReceiver_142b1c5f0 : public StaticDispatchReceiver_142b1c5f0State, public StaticDispatchReceiver_142b1c5f0Target {
public:
    void FUN_14222c460(void* event);
};

extern void (StaticDispatchReceiver_142b1c5f0::*DAT_14657f3a0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c5f0() {
    DAT_14657f3a0 = &StaticDispatchReceiver_142b1c5f0::FUN_14222c460;
}
}   // namespace f4m_142b1c5f0

// @f4 0x142b1c620
namespace f4m_142b1c620 {
struct StaticDispatchReceiver_142b1c620State {};
struct StaticDispatchReceiver_142b1c620Target {};
class StaticDispatchReceiver_142b1c620 : public StaticDispatchReceiver_142b1c620State, public StaticDispatchReceiver_142b1c620Target {
public:
    void FUN_14222d180(void* event);
};

extern void (StaticDispatchReceiver_142b1c620::*DAT_14657f3b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c620() {
    DAT_14657f3b0 = &StaticDispatchReceiver_142b1c620::FUN_14222d180;
}
}   // namespace f4m_142b1c620

// @f4 0x142b1c650
namespace f4m_142b1c650 {
struct StaticDispatchReceiver_142b1c650State {};
struct StaticDispatchReceiver_142b1c650Target {};
class StaticDispatchReceiver_142b1c650 : public StaticDispatchReceiver_142b1c650State, public StaticDispatchReceiver_142b1c650Target {
public:
    void FUN_142226b40(void* event);
};

extern void (StaticDispatchReceiver_142b1c650::*DAT_14657f390)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c650() {
    DAT_14657f390 = &StaticDispatchReceiver_142b1c650::FUN_142226b40;
}
}   // namespace f4m_142b1c650

// @f4 0x142b1c680
namespace f4m_142b1c680 {
struct StaticDispatchReceiver_142b1c680State {};
struct StaticDispatchReceiver_142b1c680Target {};
class StaticDispatchReceiver_142b1c680 : public StaticDispatchReceiver_142b1c680State, public StaticDispatchReceiver_142b1c680Target {
public:
    void FUN_142226d50(void* event);
};

extern void (StaticDispatchReceiver_142b1c680::*DAT_14657f670)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c680() {
    DAT_14657f670 = &StaticDispatchReceiver_142b1c680::FUN_142226d50;
}
}   // namespace f4m_142b1c680

// @f4 0x142b1c6b0
namespace f4m_142b1c6b0 {
struct StaticDispatchReceiver_142b1c6b0State {};
struct StaticDispatchReceiver_142b1c6b0Target {};
class StaticDispatchReceiver_142b1c6b0 : public StaticDispatchReceiver_142b1c6b0State, public StaticDispatchReceiver_142b1c6b0Target {
public:
    void FUN_142226dd0(void* event);
};

extern void (StaticDispatchReceiver_142b1c6b0::*DAT_14657f690)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c6b0() {
    DAT_14657f690 = &StaticDispatchReceiver_142b1c6b0::FUN_142226dd0;
}
}   // namespace f4m_142b1c6b0

// @f4 0x142b1c6e0
namespace f4m_142b1c6e0 {
struct StaticDispatchReceiver_142b1c6e0State {};
struct StaticDispatchReceiver_142b1c6e0Target {};
class StaticDispatchReceiver_142b1c6e0 : public StaticDispatchReceiver_142b1c6e0State, public StaticDispatchReceiver_142b1c6e0Target {
public:
    void FUN_142226e50(void* event);
};

extern void (StaticDispatchReceiver_142b1c6e0::*DAT_14657f6b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c6e0() {
    DAT_14657f6b0 = &StaticDispatchReceiver_142b1c6e0::FUN_142226e50;
}
}   // namespace f4m_142b1c6e0

// @f4 0x142b1c710
namespace f4m_142b1c710 {
struct StaticDispatchReceiver_142b1c710State {};
struct StaticDispatchReceiver_142b1c710Target {};
class StaticDispatchReceiver_142b1c710 : public StaticDispatchReceiver_142b1c710State, public StaticDispatchReceiver_142b1c710Target {
public:
    void FUN_142227ee0(void* event);
};

extern void (StaticDispatchReceiver_142b1c710::*DAT_14657f6d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c710() {
    DAT_14657f6d0 = &StaticDispatchReceiver_142b1c710::FUN_142227ee0;
}
}   // namespace f4m_142b1c710

// @f4 0x142b1c740
namespace f4m_142b1c740 {
struct StaticDispatchReceiver_142b1c740State {};
struct StaticDispatchReceiver_142b1c740Target {};
class StaticDispatchReceiver_142b1c740 : public StaticDispatchReceiver_142b1c740State, public StaticDispatchReceiver_142b1c740Target {
public:
    void FUN_142227f00(void* event);
};

extern void (StaticDispatchReceiver_142b1c740::*DAT_14657f6f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c740() {
    DAT_14657f6f0 = &StaticDispatchReceiver_142b1c740::FUN_142227f00;
}
}   // namespace f4m_142b1c740

// @f4 0x142b1c770
namespace f4m_142b1c770 {
struct StaticDispatchReceiver_142b1c770State {};
struct StaticDispatchReceiver_142b1c770Target {};
class StaticDispatchReceiver_142b1c770 : public StaticDispatchReceiver_142b1c770State, public StaticDispatchReceiver_142b1c770Target {
public:
    void FUN_142225dc0(void* event);
};

extern void (StaticDispatchReceiver_142b1c770::*DAT_14657f650)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c770() {
    DAT_14657f650 = &StaticDispatchReceiver_142b1c770::FUN_142225dc0;
}
}   // namespace f4m_142b1c770

// @f4 0x142b1c7a0
namespace f4m_142b1c7a0 {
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
    void FUN_142228510();
};

extern void (PmfOwner::*DAT_14657f750)();

// stores a pointer to member
void FUN_142b1c7a0()
{
    DAT_14657f750 = &PmfOwner::FUN_142228510;
}
}   // namespace f4m_142b1c7a0

// @f4 0x142b1c7d0
namespace f4m_142b1c7d0 {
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
    void FUN_1422286a0();
};

extern void (PmfOwner::*DAT_14657f770)();

// stores a pointer to member
void FUN_142b1c7d0()
{
    DAT_14657f770 = &PmfOwner::FUN_1422286a0;
}
}   // namespace f4m_142b1c7d0

// @f4 0x142b1c800
namespace f4m_142b1c800 {
struct StaticDispatchReceiver_142b1c800State {};
struct StaticDispatchReceiver_142b1c800Target {};
class StaticDispatchReceiver_142b1c800 : public StaticDispatchReceiver_142b1c800State, public StaticDispatchReceiver_142b1c800Target {
public:
    void FUN_142228a60(void* event);
};

extern void (StaticDispatchReceiver_142b1c800::*DAT_14657f790)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c800() {
    DAT_14657f790 = &StaticDispatchReceiver_142b1c800::FUN_142228a60;
}
}   // namespace f4m_142b1c800

// @f4 0x142b1c830
namespace f4m_142b1c830 {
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
    void FUN_142228ac0();
};

extern void (PmfOwner::*DAT_14657f7b0)();

// stores a pointer to member
void FUN_142b1c830()
{
    DAT_14657f7b0 = &PmfOwner::FUN_142228ac0;
}
}   // namespace f4m_142b1c830

// @f4 0x142b1c860
namespace f4m_142b1c860 {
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
    void FUN_142228b40();
};

extern void (PmfOwner::*DAT_14657f7d0)();

// stores a pointer to member
void FUN_142b1c860()
{
    DAT_14657f7d0 = &PmfOwner::FUN_142228b40;
}
}   // namespace f4m_142b1c860

// @f4 0x142b1c890
namespace f4m_142b1c890 {
struct StaticDispatchReceiver_142b1c890State {};
struct StaticDispatchReceiver_142b1c890Target {};
class StaticDispatchReceiver_142b1c890 : public StaticDispatchReceiver_142b1c890State, public StaticDispatchReceiver_142b1c890Target {
public:
    void FUN_142228d50(void* event);
};

extern void (StaticDispatchReceiver_142b1c890::*DAT_14657f7f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c890() {
    DAT_14657f7f0 = &StaticDispatchReceiver_142b1c890::FUN_142228d50;
}
}   // namespace f4m_142b1c890

// @f4 0x142b1c8c0
namespace f4m_142b1c8c0 {
struct StaticDispatchReceiver_142b1c8c0State {};
struct StaticDispatchReceiver_142b1c8c0Target {};
class StaticDispatchReceiver_142b1c8c0 : public StaticDispatchReceiver_142b1c8c0State, public StaticDispatchReceiver_142b1c8c0Target {
public:
    void FUN_142228ee0(void* event);
};

extern void (StaticDispatchReceiver_142b1c8c0::*DAT_14657f800)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c8c0() {
    DAT_14657f800 = &StaticDispatchReceiver_142b1c8c0::FUN_142228ee0;
}
}   // namespace f4m_142b1c8c0

// @f4 0x142b1c8f0
namespace f4m_142b1c8f0 {
struct StaticDispatchReceiver_142b1c8f0State {};
struct StaticDispatchReceiver_142b1c8f0Target {};
class StaticDispatchReceiver_142b1c8f0 : public StaticDispatchReceiver_142b1c8f0State, public StaticDispatchReceiver_142b1c8f0Target {
public:
    void FUN_14222d090(void* event);
};

extern void (StaticDispatchReceiver_142b1c8f0::*DAT_14657f810)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c8f0() {
    DAT_14657f810 = &StaticDispatchReceiver_142b1c8f0::FUN_14222d090;
}
}   // namespace f4m_142b1c8f0

// @f4 0x142b1c920
namespace f4m_142b1c920 {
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
    void FUN_142226bb0();
};

extern void (PmfOwner::*DAT_14657f830)();

// stores a pointer to member
void FUN_142b1c920()
{
    DAT_14657f830 = &PmfOwner::FUN_142226bb0;
}
}   // namespace f4m_142b1c920

// @f4 0x142b1c950
namespace f4m_142b1c950 {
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
    void FUN_14222c470();
};

extern void (PmfOwner::*DAT_14657f840)();

// stores a pointer to member
void FUN_142b1c950()
{
    DAT_14657f840 = &PmfOwner::FUN_14222c470;
}
}   // namespace f4m_142b1c950

// @f4 0x142b1c980
namespace f4m_142b1c980 {
struct StaticDispatchReceiver_142b1c980State {};
struct StaticDispatchReceiver_142b1c980Target {};
class StaticDispatchReceiver_142b1c980 : public StaticDispatchReceiver_142b1c980State, public StaticDispatchReceiver_142b1c980Target {
public:
    void FUN_14222d1b0(void* event);
};

extern void (StaticDispatchReceiver_142b1c980::*DAT_14657f850)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1c980() {
    DAT_14657f850 = &StaticDispatchReceiver_142b1c980::FUN_14222d1b0;
}
}   // namespace f4m_142b1c980

// @f4 0x142b1c9b0
namespace f4m_142b1c9b0 {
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
    void FUN_142228090();
};

extern void (PmfOwner::*DAT_14657f710)();

// stores a pointer to member
void FUN_142b1c9b0()
{
    DAT_14657f710 = &PmfOwner::FUN_142228090;
}
}   // namespace f4m_142b1c9b0

// @f4 0x142b1c9e0
namespace f4m_142b1c9e0 {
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
    void FUN_1422281a0();
};

extern void (PmfOwner::*DAT_14657f730)();

// stores a pointer to member
void FUN_142b1c9e0()
{
    DAT_14657f730 = &PmfOwner::FUN_1422281a0;
}
}   // namespace f4m_142b1c9e0

// @f4 0x142b1ca10
namespace f4m_142b1ca10 {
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
    void FUN_1422282f0();
};

extern void (PmfOwner::*DAT_14657f530)();

// stores a pointer to member
void FUN_142b1ca10()
{
    DAT_14657f530 = &PmfOwner::FUN_1422282f0;
}
}   // namespace f4m_142b1ca10

// @f4 0x142b1ca40
namespace f4m_142b1ca40 {
struct StaticDispatchReceiver_142b1ca40State {};
struct StaticDispatchReceiver_142b1ca40Target {};
class StaticDispatchReceiver_142b1ca40 : public StaticDispatchReceiver_142b1ca40State, public StaticDispatchReceiver_142b1ca40Target {
public:
    void FUN_142228870(void* event);
};

extern void (StaticDispatchReceiver_142b1ca40::*DAT_14657f550)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ca40() {
    DAT_14657f550 = &StaticDispatchReceiver_142b1ca40::FUN_142228870;
}
}   // namespace f4m_142b1ca40

// @f4 0x142b1ca70
namespace f4m_142b1ca70 {
struct StaticDispatchReceiver_142b1ca70State {};
struct StaticDispatchReceiver_142b1ca70Target {};
class StaticDispatchReceiver_142b1ca70 : public StaticDispatchReceiver_142b1ca70State, public StaticDispatchReceiver_142b1ca70Target {
public:
    void FUN_142228890(void* event);
};

extern void (StaticDispatchReceiver_142b1ca70::*DAT_14657f570)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ca70() {
    DAT_14657f570 = &StaticDispatchReceiver_142b1ca70::FUN_142228890;
}
}   // namespace f4m_142b1ca70

// @f4 0x142b1caa0
namespace f4m_142b1caa0 {
struct StaticDispatchReceiver_142b1caa0State {};
struct StaticDispatchReceiver_142b1caa0Target {};
class StaticDispatchReceiver_142b1caa0 : public StaticDispatchReceiver_142b1caa0State, public StaticDispatchReceiver_142b1caa0Target {
public:
    void FUN_1422288b0(void* event);
};

extern void (StaticDispatchReceiver_142b1caa0::*DAT_14657f590)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1caa0() {
    DAT_14657f590 = &StaticDispatchReceiver_142b1caa0::FUN_1422288b0;
}
}   // namespace f4m_142b1caa0

// @f4 0x142b1cad0
namespace f4m_142b1cad0 {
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
    void FUN_142226c60();
};

extern void (PmfOwner::*DAT_14657f5b0)();

// stores a pointer to member
void FUN_142b1cad0()
{
    DAT_14657f5b0 = &PmfOwner::FUN_142226c60;
}
}   // namespace f4m_142b1cad0

// @f4 0x142b1cb00
namespace f4m_142b1cb00 {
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
    void FUN_142228270();
};

extern void (PmfOwner::*DAT_14657f510)();

// stores a pointer to member
void FUN_142b1cb00()
{
    DAT_14657f510 = &PmfOwner::FUN_142228270;
}
}   // namespace f4m_142b1cb00

// @f4 0x142b1cb30
namespace f4m_142b1cb30 {
// One slot of the static dispatch table: a target function and the offset
// that its caller adds to the this pointer before calling it.
struct DispatchEntry {
    void (*target)();
    int32_t thisOffset;
};

extern DispatchEntry DAT_14657f5c0;
extern "C" void FUN_14222ca80();

// Initialize the dispatch slot for the TransformGestureEvent handler.
// src: reasoned name - the installed function reads "TransformGestureEvent"
void InitTransformGestureEventDispatchEntry()
{
    DispatchEntry entry;
    entry.thisOffset = 0;
    entry.target = &FUN_14222ca80;
    DAT_14657f5c0 = entry;
}
}   // namespace f4m_142b1cb30

// @f4 0x142b1cb60
namespace f4m_142b1cb60 {
struct StaticDispatchReceiver_142b1cb60State {};
struct StaticDispatchReceiver_142b1cb60Target {};
class StaticDispatchReceiver_142b1cb60 : public StaticDispatchReceiver_142b1cb60State, public StaticDispatchReceiver_142b1cb60Target {
public:
    void FUN_142225810(void* event);
};

extern void (StaticDispatchReceiver_142b1cb60::*DAT_14657eb80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cb60() {
    DAT_14657eb80 = &StaticDispatchReceiver_142b1cb60::FUN_142225810;
}
}   // namespace f4m_142b1cb60

// @f4 0x142b1cb90
namespace f4m_142b1cb90 {
struct StaticDispatchReceiver_142b1cb90State {};
struct StaticDispatchReceiver_142b1cb90Target {};
class StaticDispatchReceiver_142b1cb90 : public StaticDispatchReceiver_142b1cb90State, public StaticDispatchReceiver_142b1cb90Target {
public:
    void FUN_142225830(void* event);
};

extern void (StaticDispatchReceiver_142b1cb90::*DAT_14657eba0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cb90() {
    DAT_14657eba0 = &StaticDispatchReceiver_142b1cb90::FUN_142225830;
}
}   // namespace f4m_142b1cb90

// @f4 0x142b1cbc0
namespace f4m_142b1cbc0 {
struct StaticDispatchReceiver_142b1cbc0State {};
struct StaticDispatchReceiver_142b1cbc0Target {};
class StaticDispatchReceiver_142b1cbc0 : public StaticDispatchReceiver_142b1cbc0State, public StaticDispatchReceiver_142b1cbc0Target {
public:
    void FUN_142225850(void* event);
};

extern void (StaticDispatchReceiver_142b1cbc0::*DAT_14657ebc0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cbc0() {
    DAT_14657ebc0 = &StaticDispatchReceiver_142b1cbc0::FUN_142225850;
}
}   // namespace f4m_142b1cbc0

// @f4 0x142b1cbf0
namespace f4m_142b1cbf0 {
struct StaticDispatchReceiver_142b1cbf0State {};
struct StaticDispatchReceiver_142b1cbf0Target {};
class StaticDispatchReceiver_142b1cbf0 : public StaticDispatchReceiver_142b1cbf0State, public StaticDispatchReceiver_142b1cbf0Target {
public:
    void FUN_142229190(void* event);
};

extern void (StaticDispatchReceiver_142b1cbf0::*DAT_14657ebe0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cbf0() {
    DAT_14657ebe0 = &StaticDispatchReceiver_142b1cbf0::FUN_142229190;
}
}   // namespace f4m_142b1cbf0

// @f4 0x142b1cc20
namespace f4m_142b1cc20 {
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
    void FUN_142226f30();
};

extern void (PmfOwner::*DAT_14657ed20)();

// stores a pointer to member
void FUN_142b1cc20()
{
    DAT_14657ed20 = &PmfOwner::FUN_142226f30;
}
}   // namespace f4m_142b1cc20

// @f4 0x142b1cc50
namespace f4m_142b1cc50 {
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
    void FUN_1422278c0();
};

extern void (PmfOwner::*DAT_14657ed30)();

// stores a pointer to member
void FUN_142b1cc50()
{
    DAT_14657ed30 = &PmfOwner::FUN_1422278c0;
}
}   // namespace f4m_142b1cc50

// @f4 0x142b1cc80
namespace f4m_142b1cc80 {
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
    void FUN_14222d200();
};

extern void (PmfOwner::*DAT_14657ed50)();

// stores a pointer to member
void FUN_142b1cc80()
{
    DAT_14657ed50 = &PmfOwner::FUN_14222d200;
}
}   // namespace f4m_142b1cc80

// @f4 0x142b1ccb0
namespace f4m_142b1ccb0 {
struct StaticDispatchReceiver_142b1ccb0State {};
struct StaticDispatchReceiver_142b1ccb0Target {};
class StaticDispatchReceiver_142b1ccb0 : public StaticDispatchReceiver_142b1ccb0State, public StaticDispatchReceiver_142b1ccb0Target {
public:
    void FUN_142226f00(void* event);
};

extern void (StaticDispatchReceiver_142b1ccb0::*DAT_14657ed70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ccb0() {
    DAT_14657ed70 = &StaticDispatchReceiver_142b1ccb0::FUN_142226f00;
}
}   // namespace f4m_142b1ccb0

// @f4 0x142b1cce0
namespace f4m_142b1cce0 {
struct StaticDispatchReceiver_142b1cce0State {};
struct StaticDispatchReceiver_142b1cce0Target {};
class StaticDispatchReceiver_142b1cce0 : public StaticDispatchReceiver_142b1cce0State, public StaticDispatchReceiver_142b1cce0Target {
public:
    void FUN_142227f40(void* event);
};

extern void (StaticDispatchReceiver_142b1cce0::*DAT_14657ed90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cce0() {
    DAT_14657ed90 = &StaticDispatchReceiver_142b1cce0::FUN_142227f40;
}
}   // namespace f4m_142b1cce0

// @f4 0x142b1cd10
namespace f4m_142b1cd10 {
struct StaticDispatchReceiver_142b1cd10State {};
struct StaticDispatchReceiver_142b1cd10Target {};
class StaticDispatchReceiver_142b1cd10 : public StaticDispatchReceiver_142b1cd10State, public StaticDispatchReceiver_142b1cd10Target {
public:
    void FUN_142228720(void* event);
};

extern void (StaticDispatchReceiver_142b1cd10::*DAT_14657edb0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cd10() {
    DAT_14657edb0 = &StaticDispatchReceiver_142b1cd10::FUN_142228720;
}
}   // namespace f4m_142b1cd10

// @f4 0x142b1cd40
namespace f4m_142b1cd40 {
struct StaticDispatchReceiver_142b1cd40State {};
struct StaticDispatchReceiver_142b1cd40Target {};
class StaticDispatchReceiver_142b1cd40 : public StaticDispatchReceiver_142b1cd40State, public StaticDispatchReceiver_142b1cd40Target {
public:
    void FUN_142228a70(void* event);
};

extern void (StaticDispatchReceiver_142b1cd40::*DAT_14657edd0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cd40() {
    DAT_14657edd0 = &StaticDispatchReceiver_142b1cd40::FUN_142228a70;
}
}   // namespace f4m_142b1cd40

// @f4 0x142b1cd70
namespace f4m_142b1cd70 {
struct StaticDispatchReceiver_142b1cd70State {};
struct StaticDispatchReceiver_142b1cd70Target {};
class StaticDispatchReceiver_142b1cd70 : public StaticDispatchReceiver_142b1cd70State, public StaticDispatchReceiver_142b1cd70Target {
public:
    void FUN_142225e20(void* event);
};

extern void (StaticDispatchReceiver_142b1cd70::*DAT_14657ee10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cd70() {
    DAT_14657ee10 = &StaticDispatchReceiver_142b1cd70::FUN_142225e20;
}
}   // namespace f4m_142b1cd70

// @f4 0x142b1cda0
namespace f4m_142b1cda0 {
struct StaticDispatchReceiver_142b1cda0State {};
struct StaticDispatchReceiver_142b1cda0Target {};
class StaticDispatchReceiver_142b1cda0 : public StaticDispatchReceiver_142b1cda0State, public StaticDispatchReceiver_142b1cda0Target {
public:
    void FUN_142227a90(void* event);
};

extern void (StaticDispatchReceiver_142b1cda0::*DAT_14657ee30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cda0() {
    DAT_14657ee30 = &StaticDispatchReceiver_142b1cda0::FUN_142227a90;
}
}   // namespace f4m_142b1cda0

// @f4 0x142b1cdd0
namespace f4m_142b1cdd0 {
struct StaticDispatchReceiver_142b1cdd0State {};
struct StaticDispatchReceiver_142b1cdd0Target {};
class StaticDispatchReceiver_142b1cdd0 : public StaticDispatchReceiver_142b1cdd0State, public StaticDispatchReceiver_142b1cdd0Target {
public:
    void FUN_142227ab0(void* event);
};

extern void (StaticDispatchReceiver_142b1cdd0::*DAT_14657ee50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cdd0() {
    DAT_14657ee50 = &StaticDispatchReceiver_142b1cdd0::FUN_142227ab0;
}
}   // namespace f4m_142b1cdd0

// @f4 0x142b1ce00
namespace f4m_142b1ce00 {
struct StaticDispatchReceiver_142b1ce00State {};
struct StaticDispatchReceiver_142b1ce00Target {};
class StaticDispatchReceiver_142b1ce00 : public StaticDispatchReceiver_142b1ce00State, public StaticDispatchReceiver_142b1ce00Target {
public:
    void FUN_142227fb0(void* event);
};

extern void (StaticDispatchReceiver_142b1ce00::*DAT_14657ee70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ce00() {
    DAT_14657ee70 = &StaticDispatchReceiver_142b1ce00::FUN_142227fb0;
}
}   // namespace f4m_142b1ce00

// @f4 0x142b1ce30
namespace f4m_142b1ce30 {
struct StaticDispatchReceiver_142b1ce30State {};
struct StaticDispatchReceiver_142b1ce30Target {};
class StaticDispatchReceiver_142b1ce30 : public StaticDispatchReceiver_142b1ce30State, public StaticDispatchReceiver_142b1ce30Target {
public:
    void FUN_142228260(void* event);
};

extern void (StaticDispatchReceiver_142b1ce30::*DAT_14657ee90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ce30() {
    DAT_14657ee90 = &StaticDispatchReceiver_142b1ce30::FUN_142228260;
}
}   // namespace f4m_142b1ce30

// @f4 0x142b1ce60
namespace f4m_142b1ce60 {
struct StaticDispatchReceiver_142b1ce60State {};
struct StaticDispatchReceiver_142b1ce60Target {};
class StaticDispatchReceiver_142b1ce60 : public StaticDispatchReceiver_142b1ce60State, public StaticDispatchReceiver_142b1ce60Target {
public:
    void FUN_142228bd0(void* event);
};

extern void (StaticDispatchReceiver_142b1ce60::*DAT_14657eeb0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ce60() {
    DAT_14657eeb0 = &StaticDispatchReceiver_142b1ce60::FUN_142228bd0;
}
}   // namespace f4m_142b1ce60

// @f4 0x142b1ce90
namespace f4m_142b1ce90 {
struct StaticDispatchReceiver_142b1ce90State {};
struct StaticDispatchReceiver_142b1ce90Target {};
class StaticDispatchReceiver_142b1ce90 : public StaticDispatchReceiver_142b1ce90State, public StaticDispatchReceiver_142b1ce90Target {
public:
    void FUN_1422291a0(void* event);
};

extern void (StaticDispatchReceiver_142b1ce90::*DAT_14657eed0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ce90() {
    DAT_14657eed0 = &StaticDispatchReceiver_142b1ce90::FUN_1422291a0;
}
}   // namespace f4m_142b1ce90

// @f4 0x142b1cec0
namespace f4m_142b1cec0 {
struct StaticDispatchReceiver_142b1cec0State {};
struct StaticDispatchReceiver_142b1cec0Target {};
class StaticDispatchReceiver_142b1cec0 : public StaticDispatchReceiver_142b1cec0State, public StaticDispatchReceiver_142b1cec0Target {
public:
    void FUN_14222d1f0(void* event);
};

extern void (StaticDispatchReceiver_142b1cec0::*DAT_14657eef0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cec0() {
    DAT_14657eef0 = &StaticDispatchReceiver_142b1cec0::FUN_14222d1f0;
}
}   // namespace f4m_142b1cec0

// @f4 0x142b1cef0
namespace f4m_142b1cef0 {
struct StaticDispatchReceiver_142b1cef0State {};
struct StaticDispatchReceiver_142b1cef0Target {};
class StaticDispatchReceiver_142b1cef0 : public StaticDispatchReceiver_142b1cef0State, public StaticDispatchReceiver_142b1cef0Target {
public:
    void FUN_142225dd0(void* event);
};

extern void (StaticDispatchReceiver_142b1cef0::*DAT_14657f3d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cef0() {
    DAT_14657f3d0 = &StaticDispatchReceiver_142b1cef0::FUN_142225dd0;
}
}   // namespace f4m_142b1cef0

// @f4 0x142b1cf20
namespace f4m_142b1cf20 {
struct StaticDispatchReceiver_142b1cf20State {};
struct StaticDispatchReceiver_142b1cf20Target {};
class StaticDispatchReceiver_142b1cf20 : public StaticDispatchReceiver_142b1cf20State, public StaticDispatchReceiver_142b1cf20Target {
public:
    void FUN_142226d60(void* event);
};

extern void (StaticDispatchReceiver_142b1cf20::*DAT_14657f3f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cf20() {
    DAT_14657f3f0 = &StaticDispatchReceiver_142b1cf20::FUN_142226d60;
}
}   // namespace f4m_142b1cf20

// @f4 0x142b1cf50
namespace f4m_142b1cf50 {
struct StaticDispatchReceiver_142b1cf50State {};
struct StaticDispatchReceiver_142b1cf50Target {};
class StaticDispatchReceiver_142b1cf50 : public StaticDispatchReceiver_142b1cf50State, public StaticDispatchReceiver_142b1cf50Target {
public:
    void FUN_142226de0(void* event);
};

extern void (StaticDispatchReceiver_142b1cf50::*DAT_14657f410)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cf50() {
    DAT_14657f410 = &StaticDispatchReceiver_142b1cf50::FUN_142226de0;
}
}   // namespace f4m_142b1cf50

// @f4 0x142b1cf80
namespace f4m_142b1cf80 {
struct StaticDispatchReceiver_142b1cf80State {};
struct StaticDispatchReceiver_142b1cf80Target {};
class StaticDispatchReceiver_142b1cf80 : public StaticDispatchReceiver_142b1cf80State, public StaticDispatchReceiver_142b1cf80Target {
public:
    void FUN_142226e60(void* event);
};

extern void (StaticDispatchReceiver_142b1cf80::*DAT_14657f430)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1cf80() {
    DAT_14657f430 = &StaticDispatchReceiver_142b1cf80::FUN_142226e60;
}
}   // namespace f4m_142b1cf80

// @f4 0x142b1cfb0
namespace f4m_142b1cfb0 {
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
    void FUN_1422280d0();
};

extern void (PmfOwner::*DAT_14657f450)();

// stores a pointer to member
void FUN_142b1cfb0()
{
    DAT_14657f450 = &PmfOwner::FUN_1422280d0;
}
}   // namespace f4m_142b1cfb0

// @f4 0x142b1cfe0
namespace f4m_142b1cfe0 {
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
    void FUN_1422281e0();
};

extern void (PmfOwner::*DAT_14657f470)();

// stores a pointer to member
void FUN_142b1cfe0()
{
    DAT_14657f470 = &PmfOwner::FUN_1422281e0;
}
}   // namespace f4m_142b1cfe0
