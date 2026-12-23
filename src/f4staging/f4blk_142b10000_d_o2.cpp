// src/f4staging/f4blk_142b10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142b1d010
namespace f4m_142b1d010 {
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
    void FUN_142228420();
};

extern void (PmfOwner::*DAT_14657f490)();

// stores a pointer to member
void FUN_142b1d010()
{
    DAT_14657f490 = &PmfOwner::FUN_142228420;
}
}   // namespace f4m_142b1d010

// @f4 0x142b1d040
namespace f4m_142b1d040 {
struct StaticDispatchReceiver_142b1d040State {};
struct StaticDispatchReceiver_142b1d040Target {};
class StaticDispatchReceiver_142b1d040 : public StaticDispatchReceiver_142b1d040State, public StaticDispatchReceiver_142b1d040Target {
public:
    void FUN_142228a80(void* event);
};

extern void (StaticDispatchReceiver_142b1d040::*DAT_14657f4b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d040() {
    DAT_14657f4b0 = &StaticDispatchReceiver_142b1d040::FUN_142228a80;
}
}   // namespace f4m_142b1d040

// @f4 0x142b1d070
namespace f4m_142b1d070 {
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
    void FUN_142229110();
};

extern void (PmfOwner::*DAT_14657ef50)();

// stores a pointer to member
void FUN_142b1d070()
{
    DAT_14657ef50 = &PmfOwner::FUN_142229110;
}
}   // namespace f4m_142b1d070

// @f4 0x142b1d0a0
namespace f4m_142b1d0a0 {
struct StaticDispatchReceiver_142b1d0a0State {};
struct StaticDispatchReceiver_142b1d0a0Target {};
class StaticDispatchReceiver_142b1d0a0 : public StaticDispatchReceiver_142b1d0a0State, public StaticDispatchReceiver_142b1d0a0Target {
public:
    void FUN_142225de0(void* event);
};

extern void (StaticDispatchReceiver_142b1d0a0::*DAT_14657ef90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d0a0() {
    DAT_14657ef90 = &StaticDispatchReceiver_142b1d0a0::FUN_142225de0;
}
}   // namespace f4m_142b1d0a0

// @f4 0x142b1d0d0
namespace f4m_142b1d0d0 {
struct StaticDispatchReceiver_142b1d0d0State {};
struct StaticDispatchReceiver_142b1d0d0Target {};
class StaticDispatchReceiver_142b1d0d0 : public StaticDispatchReceiver_142b1d0d0State, public StaticDispatchReceiver_142b1d0d0Target {
public:
    void FUN_142225fb0(void* event);
};

extern void (StaticDispatchReceiver_142b1d0d0::*DAT_14657efb0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d0d0() {
    DAT_14657efb0 = &StaticDispatchReceiver_142b1d0d0::FUN_142225fb0;
}
}   // namespace f4m_142b1d0d0

// @f4 0x142b1d100
namespace f4m_142b1d100 {
struct StaticDispatchReceiver_142b1d100State {};
struct StaticDispatchReceiver_142b1d100Target {};
class StaticDispatchReceiver_142b1d100 : public StaticDispatchReceiver_142b1d100State, public StaticDispatchReceiver_142b1d100Target {
public:
    void FUN_142226d70(void* event);
};

extern void (StaticDispatchReceiver_142b1d100::*DAT_14657efd0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d100() {
    DAT_14657efd0 = &StaticDispatchReceiver_142b1d100::FUN_142226d70;
}
}   // namespace f4m_142b1d100

// @f4 0x142b1d130
namespace f4m_142b1d130 {
struct StaticDispatchReceiver_142b1d130State {};
struct StaticDispatchReceiver_142b1d130Target {};
class StaticDispatchReceiver_142b1d130 : public StaticDispatchReceiver_142b1d130State, public StaticDispatchReceiver_142b1d130Target {
public:
    void FUN_142226df0(void* event);
};

extern void (StaticDispatchReceiver_142b1d130::*DAT_14657eff0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d130() {
    DAT_14657eff0 = &StaticDispatchReceiver_142b1d130::FUN_142226df0;
}
}   // namespace f4m_142b1d130

// @f4 0x142b1d160
namespace f4m_142b1d160 {
struct StaticDispatchReceiver_142b1d160State {};
struct StaticDispatchReceiver_142b1d160Target {};
class StaticDispatchReceiver_142b1d160 : public StaticDispatchReceiver_142b1d160State, public StaticDispatchReceiver_142b1d160Target {
public:
    void FUN_142226e70(void* event);
};

extern void (StaticDispatchReceiver_142b1d160::*DAT_14657f010)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d160() {
    DAT_14657f010 = &StaticDispatchReceiver_142b1d160::FUN_142226e70;
}
}   // namespace f4m_142b1d160

// @f4 0x142b1d190
namespace f4m_142b1d190 {
struct StaticDispatchReceiver_142b1d190State {};
struct StaticDispatchReceiver_142b1d190Target {};
class StaticDispatchReceiver_142b1d190 : public StaticDispatchReceiver_142b1d190State, public StaticDispatchReceiver_142b1d190Target {
public:
    void FUN_142227f50(void* event);
};

extern void (StaticDispatchReceiver_142b1d190::*DAT_14657f030)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d190() {
    DAT_14657f030 = &StaticDispatchReceiver_142b1d190::FUN_142227f50;
}
}   // namespace f4m_142b1d190

// @f4 0x142b1d1c0
namespace f4m_142b1d1c0 {
struct StaticDispatchReceiver_142b1d1c0State {};
struct StaticDispatchReceiver_142b1d1c0Target {};
class StaticDispatchReceiver_142b1d1c0 : public StaticDispatchReceiver_142b1d1c0State, public StaticDispatchReceiver_142b1d1c0Target {
public:
    void FUN_142227f90(void* event);
};

extern void (StaticDispatchReceiver_142b1d1c0::*DAT_14657f050)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d1c0() {
    DAT_14657f050 = &StaticDispatchReceiver_142b1d1c0::FUN_142227f90;
}
}   // namespace f4m_142b1d1c0

// @f4 0x142b1d1f0
namespace f4m_142b1d1f0 {
struct StaticDispatchReceiver_142b1d1f0State {};
struct StaticDispatchReceiver_142b1d1f0Target {};
class StaticDispatchReceiver_142b1d1f0 : public StaticDispatchReceiver_142b1d1f0State, public StaticDispatchReceiver_142b1d1f0Target {
public:
    void FUN_142228a90(void* event);
};

extern void (StaticDispatchReceiver_142b1d1f0::*DAT_14657f070)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d1f0() {
    DAT_14657f070 = &StaticDispatchReceiver_142b1d1f0::FUN_142228a90;
}
}   // namespace f4m_142b1d1f0

// @f4 0x142b1d220
namespace f4m_142b1d220 {
struct StaticDispatchReceiver_142b1d220State {};
struct StaticDispatchReceiver_142b1d220Target {};
class StaticDispatchReceiver_142b1d220 : public StaticDispatchReceiver_142b1d220State, public StaticDispatchReceiver_142b1d220Target {
public:
    void FUN_142225df0(void* event);
};

extern void (StaticDispatchReceiver_142b1d220::*DAT_14657f0c0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d220() {
    DAT_14657f0c0 = &StaticDispatchReceiver_142b1d220::FUN_142225df0;
}
}   // namespace f4m_142b1d220

// @f4 0x142b1d250
namespace f4m_142b1d250 {
struct StaticDispatchReceiver_142b1d250State {};
struct StaticDispatchReceiver_142b1d250Target {};
class StaticDispatchReceiver_142b1d250 : public StaticDispatchReceiver_142b1d250State, public StaticDispatchReceiver_142b1d250Target {
public:
    void FUN_142225eb0(void* event);
};

extern void (StaticDispatchReceiver_142b1d250::*DAT_14657f0e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d250() {
    DAT_14657f0e0 = &StaticDispatchReceiver_142b1d250::FUN_142225eb0;
}
}   // namespace f4m_142b1d250

// @f4 0x142b1d280
namespace f4m_142b1d280 {
struct StaticDispatchReceiver_142b1d280State {};
struct StaticDispatchReceiver_142b1d280Target {};
class StaticDispatchReceiver_142b1d280 : public StaticDispatchReceiver_142b1d280State, public StaticDispatchReceiver_142b1d280Target {
public:
    void FUN_142226d80(void* event);
};

extern void (StaticDispatchReceiver_142b1d280::*DAT_14657f110)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d280() {
    DAT_14657f110 = &StaticDispatchReceiver_142b1d280::FUN_142226d80;
}
}   // namespace f4m_142b1d280

// @f4 0x142b1d2b0
namespace f4m_142b1d2b0 {
struct StaticDispatchReceiver_142b1d2b0State {};
struct StaticDispatchReceiver_142b1d2b0Target {};
class StaticDispatchReceiver_142b1d2b0 : public StaticDispatchReceiver_142b1d2b0State, public StaticDispatchReceiver_142b1d2b0Target {
public:
    void FUN_142226e00(void* event);
};

extern void (StaticDispatchReceiver_142b1d2b0::*DAT_14657f130)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d2b0() {
    DAT_14657f130 = &StaticDispatchReceiver_142b1d2b0::FUN_142226e00;
}
}   // namespace f4m_142b1d2b0

// @f4 0x142b1d2e0
namespace f4m_142b1d2e0 {
struct StaticDispatchReceiver_142b1d2e0State {};
struct StaticDispatchReceiver_142b1d2e0Target {};
class StaticDispatchReceiver_142b1d2e0 : public StaticDispatchReceiver_142b1d2e0State, public StaticDispatchReceiver_142b1d2e0Target {
public:
    void FUN_142226e80(void* event);
};

extern void (StaticDispatchReceiver_142b1d2e0::*DAT_14657f150)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1d2e0() {
    DAT_14657f150 = &StaticDispatchReceiver_142b1d2e0::FUN_142226e80;
}
}   // namespace f4m_142b1d2e0

// @f4 0x142b1d310
namespace f4m_142b1d310 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228210();
};

extern void (Handler::*DAT_14657f1b0)();

void FUN_142b1d310()
{
    DAT_14657f1b0 = &Handler::FUN_142228210;
}
}   // namespace f4m_142b1d310

// @f4 0x142b1d340
namespace f4m_142b1d340 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228730();
};

extern void (Handler::*DAT_14657f1d0)();

void FUN_142b1d340()
{
    DAT_14657f1d0 = &Handler::FUN_142228730;
}
}   // namespace f4m_142b1d340

// @f4 0x142b1d370
namespace f4m_142b1d370 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228aa0();
};

extern void (Handler::*DAT_14657f1f0)();

void FUN_142b1d370()
{
    DAT_14657f1f0 = &Handler::FUN_142228aa0;
}
}   // namespace f4m_142b1d370

// @f4 0x142b1d3a0
namespace f4m_142b1d3a0 {
struct HandlerBase
{
    virtual void HandleEvent();
};

struct EventReceiver
{
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver
{
    void FUN_142226ec0();
};

typedef void (CallbackTarget::*EventCallback)();
extern EventCallback DAT_14657f170;

void FUN_142b1d3a0()
{
    DAT_14657f170 = &CallbackTarget::FUN_142226ec0;
}
}   // namespace f4m_142b1d3a0

// @f4 0x142b1d3d0
namespace f4m_142b1d3d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228100();
};

extern void (Handler::*DAT_14657f190)();

void FUN_142b1d3d0()
{
    DAT_14657f190 = &Handler::FUN_142228100;
}
}   // namespace f4m_142b1d3d0

// @f4 0x142b1d400
namespace f4m_142b1d400 {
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
    void FUN_142227c70();
};

extern void (PmfOwner::*DAT_14657f260)();

// stores a pointer to member
void FUN_142b1d400()
{
    DAT_14657f260 = &PmfOwner::FUN_142227c70;
}
}   // namespace f4m_142b1d400

// @f4 0x142b1d430
namespace f4m_142b1d430 {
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
    void FUN_142228f80();
};

extern void (PmfOwner::*DAT_14657f5e0)();

// stores a pointer to member
void FUN_142b1d430()
{
    DAT_14657f5e0 = &PmfOwner::FUN_142228f80;
}
}   // namespace f4m_142b1d430

// @f4 0x142b1d460
namespace f4m_142b1d460 {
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
    void FUN_142229000();
};

extern void (PmfOwner::*DAT_14657f600)();

// stores a pointer to member
void FUN_142b1d460()
{
    DAT_14657f600 = &PmfOwner::FUN_142229000;
}
}   // namespace f4m_142b1d460

// @f4 0x142b1d490
namespace f4m_142b1d490 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225ef0();
};

extern void (Handler::*DAT_14657f2a0)();

void FUN_142b1d490()
{
    DAT_14657f2a0 = &Handler::FUN_142225ef0;
}
}   // namespace f4m_142b1d490

// @f4 0x142b1d4c0
namespace f4m_142b1d4c0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225f50();
};

extern void (Handler::*DAT_14657f2c0)();

void FUN_142b1d4c0()
{
    DAT_14657f2c0 = &Handler::FUN_142225f50;
}
}   // namespace f4m_142b1d4c0

// @f4 0x142b1d4f0
namespace f4m_142b1d4f0 {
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
    void FUN_142226cf0();
};

extern void (PmfOwner::*DAT_14657f300)();

// stores a pointer to member
void FUN_142b1d4f0()
{
    DAT_14657f300 = &PmfOwner::FUN_142226cf0;
}
}   // namespace f4m_142b1d4f0

// @f4 0x142b1d520
namespace f4m_142b1d520 {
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
    void FUN_142228000();
};

extern void (PmfOwner::*DAT_14657f320)();

// stores a pointer to member
void FUN_142b1d520()
{
    DAT_14657f320 = &PmfOwner::FUN_142228000;
}
}   // namespace f4m_142b1d520

// @f4 0x142b1d550
namespace f4m_142b1d550 {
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
    void FUN_142229140();
};

extern void (PmfOwner::*DAT_14657f360)();

// stores a pointer to member
void FUN_142b1d550()
{
    DAT_14657f360 = &PmfOwner::FUN_142229140;
}
}   // namespace f4m_142b1d550

// @f4 0x142b1d580
namespace f4m_142b1d580 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142225e00();
};

extern void (Handler::*DAT_14657f660)();

void FUN_142b1d580()
{
    DAT_14657f660 = &Handler::FUN_142225e00;
}
}   // namespace f4m_142b1d580

// @f4 0x142b1d5b0
namespace f4m_142b1d5b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142226d90();
};

extern void (Handler::*DAT_14657f680)();

void FUN_142b1d5b0()
{
    DAT_14657f680 = &Handler::FUN_142226d90;
}
}   // namespace f4m_142b1d5b0

// @f4 0x142b1d5e0
namespace f4m_142b1d5e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142226e10();
};

extern void (Handler::*DAT_14657f6a0)();

void FUN_142b1d5e0()
{
    DAT_14657f6a0 = &Handler::FUN_142226e10;
}
}   // namespace f4m_142b1d5e0

// @f4 0x142b1d610
namespace f4m_142b1d610 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142226e90();
};

extern void (Handler::*DAT_14657f6c0)();

void FUN_142b1d610()
{
    DAT_14657f6c0 = &Handler::FUN_142226e90;
}
}   // namespace f4m_142b1d610

// @f4 0x142b1d640
namespace f4m_142b1d640 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142227ef0();
};

extern void (Handler::*DAT_14657f6e0)();

void FUN_142b1d640()
{
    DAT_14657f6e0 = &Handler::FUN_142227ef0;
}
}   // namespace f4m_142b1d640

// @f4 0x142b1d670
namespace f4m_142b1d670 {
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
    void FUN_142228520();
};

extern void (PmfOwner::*DAT_14657f760)();

// stores a pointer to member
void FUN_142b1d670()
{
    DAT_14657f760 = &PmfOwner::FUN_142228520;
}
}   // namespace f4m_142b1d670

// @f4 0x142b1d6a0
namespace f4m_142b1d6a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228740();
};

extern void (Handler::*DAT_14657f780)();

void FUN_142b1d6a0()
{
    DAT_14657f780 = &Handler::FUN_142228740;
}
}   // namespace f4m_142b1d6a0

// @f4 0x142b1d6d0
namespace f4m_142b1d6d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228ab0();
};

extern void (Handler::*DAT_14657f7a0)();

void FUN_142b1d6d0()
{
    DAT_14657f7a0 = &Handler::FUN_142228ab0;
}
}   // namespace f4m_142b1d6d0

// @f4 0x142b1d700
namespace f4m_142b1d700 {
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
    void FUN_142228b00();
};

extern void (PmfOwner::*DAT_14657f7c0)();

// stores a pointer to member
void FUN_142b1d700()
{
    DAT_14657f7c0 = &PmfOwner::FUN_142228b00;
}
}   // namespace f4m_142b1d700

// @f4 0x142b1d730
namespace f4m_142b1d730 {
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
    void FUN_142228b80();
};

extern void (PmfOwner::*DAT_14657f7e0)();

// stores a pointer to member
void FUN_142b1d730()
{
    DAT_14657f7e0 = &PmfOwner::FUN_142228b80;
}
}   // namespace f4m_142b1d730

// @f4 0x142b1d760
namespace f4m_142b1d760 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_14222d0a0();
};

extern void (Handler::*DAT_14657f820)();

void FUN_142b1d760()
{
    DAT_14657f820 = &Handler::FUN_14222d0a0;
}
}   // namespace f4m_142b1d760

// @f4 0x142b1d790
namespace f4m_142b1d790 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142227f10();
};

extern void (Handler::*DAT_14657f700)();

void FUN_142b1d790()
{
    DAT_14657f700 = &Handler::FUN_142227f10;
}
}   // namespace f4m_142b1d790

// @f4 0x142b1d7c0
namespace f4m_142b1d7c0 {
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
    void FUN_142228110();
};

extern void (PmfOwner::*DAT_14657f720)();

// stores a pointer to member
void FUN_142b1d7c0()
{
    DAT_14657f720 = &PmfOwner::FUN_142228110;
}
}   // namespace f4m_142b1d7c0

// @f4 0x142b1d7f0
namespace f4m_142b1d7f0 {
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
    void FUN_142228220();
};

extern void (PmfOwner::*DAT_14657f740)();

// stores a pointer to member
void FUN_142b1d7f0()
{
    DAT_14657f740 = &PmfOwner::FUN_142228220;
}
}   // namespace f4m_142b1d7f0

// @f4 0x142b1d820
namespace f4m_142b1d820 {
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
    void FUN_1422282b0();
};

extern void (PmfOwner::*DAT_14657f520)();

// stores a pointer to member
void FUN_142b1d820()
{
    DAT_14657f520 = &PmfOwner::FUN_1422282b0;
}
}   // namespace f4m_142b1d820

// @f4 0x142b1d850
namespace f4m_142b1d850 {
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
    void FUN_142228330();
};

extern void (PmfOwner::*DAT_14657f540)();

// stores a pointer to member
void FUN_142b1d850()
{
    DAT_14657f540 = &PmfOwner::FUN_142228330;
}
}   // namespace f4m_142b1d850

// @f4 0x142b1d880
namespace f4m_142b1d880 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142228880();
};

extern void (Handler::*DAT_14657f560)();

void FUN_142b1d880()
{
    DAT_14657f560 = &Handler::FUN_142228880;
}
}   // namespace f4m_142b1d880

// @f4 0x142b1d8b0
namespace f4m_142b1d8b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422288a0();
};

extern void (Handler::*DAT_14657f580)();

void FUN_142b1d8b0()
{
    DAT_14657f580 = &Handler::FUN_1422288a0;
}
}   // namespace f4m_142b1d8b0

// @f4 0x142b1d8e0
namespace f4m_142b1d8e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422288c0();
};

extern void (Handler::*DAT_14657f5a0)();

void FUN_142b1d8e0()
{
    DAT_14657f5a0 = &Handler::FUN_1422288c0;
}
}   // namespace f4m_142b1d8e0

// @f4 0x142b1d910
namespace f4m_142b1d910 {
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
    void FUN_1422273f0();
};

extern void (PmfOwner::*DAT_14657ecb0)();

// stores a pointer to member
void FUN_142b1d910()
{
    DAT_14657ecb0 = &PmfOwner::FUN_1422273f0;
}
}   // namespace f4m_142b1d910

// @f4 0x142b1d940
namespace f4m_142b1d940 {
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
    void FUN_142228750();
};

extern void (PmfOwner::*DAT_14657ed40)();

// stores a pointer to member
void FUN_142b1d940()
{
    DAT_14657ed40 = &PmfOwner::FUN_142228750;
}
}   // namespace f4m_142b1d940

// @f4 0x142b1d970
namespace f4m_142b1d970 {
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
    void FUN_142225860();
};

extern void (PmfOwner::*DAT_14657ed10)();

// stores a pointer to member
void FUN_142b1d970()
{
    DAT_14657ed10 = &PmfOwner::FUN_142225860;
}
}   // namespace f4m_142b1d970

// @f4 0x142b1d9a0
namespace f4m_142b1d9a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the global matrix to identity.
void FUN_142b1d9a0()
{
    memset(&DAT_1458d0810, 0, sizeof(DAT_1458d0810));
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1d9a0

// @f4 0x142b1d9e0
namespace f4m_142b1d9e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142261b00();
};

extern void (Handler::*DAT_14657f8f0)();

void FUN_142b1d9e0()
{
    DAT_14657f8f0 = &Handler::FUN_142261b00;
}
}   // namespace f4m_142b1d9e0

// @f4 0x142b1da10
namespace f4m_142b1da10 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263560();
};

extern void (Handler::*DAT_14657f910)();

void FUN_142b1da10()
{
    DAT_14657f910 = &Handler::FUN_142263560;
}
}   // namespace f4m_142b1da10

// @f4 0x142b1da40
namespace f4m_142b1da40 {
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
    void FUN_142257420();
};

extern void (PmfOwner::*DAT_14657f8d0)();

// stores a pointer to member
void FUN_142b1da40()
{
    DAT_14657f8d0 = &PmfOwner::FUN_142257420;
}
}   // namespace f4m_142b1da40

// @f4 0x142b1da70
namespace f4m_142b1da70 {
struct Value_DAT_14657f948 {
    Value_DAT_14657f948() : value(0) {}
    uint32_t value;
    uint32_t unk04;
};

struct Entry_DAT_14657f940 {
    Entry_DAT_14657f940(void* fn) : fn(fn) {}
    void* fn;
    Value_DAT_14657f948 v;
};

void FUN_142261d50();
extern Entry_DAT_14657f940 DAT_14657f940;

void FUN_142b1da70()
{
    DAT_14657f940 = Entry_DAT_14657f940((void*)&FUN_142261d50);
}
}   // namespace f4m_142b1da70

// @f4 0x142b1daa0
namespace f4m_142b1daa0 {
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
    void FUN_142264930();
};

extern void (PmfOwner::*DAT_14657f950)();

// stores a pointer to member
void FUN_142b1daa0()
{
    DAT_14657f950 = &PmfOwner::FUN_142264930;
}
}   // namespace f4m_142b1daa0

// @f4 0x142b1dad0
namespace f4m_142b1dad0 {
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
    void FUN_142264d40();
};

extern void (PmfOwner::*DAT_14657f960)();

// stores a pointer to member
void FUN_142b1dad0()
{
    DAT_14657f960 = &PmfOwner::FUN_142264d40;
}
}   // namespace f4m_142b1dad0

// @f4 0x142b1db00
namespace f4m_142b1db00 {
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
    void FUN_142257990();
};

extern void (PmfOwner::*DAT_14657f980)();

// stores a pointer to member
void FUN_142b1db00()
{
    DAT_14657f980 = &PmfOwner::FUN_142257990;
}
}   // namespace f4m_142b1db00

// @f4 0x142b1db30
namespace f4m_142b1db30 {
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
    void FUN_142258e10();
};

extern void (PmfOwner::*DAT_14657f9d0)();

// stores a pointer to member
void FUN_142b1db30()
{
    DAT_14657f9d0 = &PmfOwner::FUN_142258e10;
}
}   // namespace f4m_142b1db30

// @f4 0x142b1db60
namespace f4m_142b1db60 {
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
    void FUN_14225dee0();
};

extern void (PmfOwner::*DAT_14657f930)();

// stores a pointer to member
void FUN_142b1db60()
{
    DAT_14657f930 = &PmfOwner::FUN_14225dee0;
}
}   // namespace f4m_142b1db60

// @f4 0x142b1db90
namespace f4m_142b1db90 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142260510();
};

extern void (Handler::*DAT_14657fa90)();

void FUN_142b1db90()
{
    DAT_14657fa90 = &Handler::FUN_142260510;
}
}   // namespace f4m_142b1db90

// @f4 0x142b1dbc0
namespace f4m_142b1dbc0 {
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
    void FUN_142256dd0();
};

extern void (PmfOwner::*DAT_14657fb80)();

// stores a pointer to member
void FUN_142b1dbc0()
{
    DAT_14657fb80 = &PmfOwner::FUN_142256dd0;
}
}   // namespace f4m_142b1dbc0

// @f4 0x142b1dbf0
namespace f4m_142b1dbf0 {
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
    void FUN_1422574f0();
};

extern void (PmfOwner::*DAT_14657fba0)();

// stores a pointer to member
void FUN_142b1dbf0()
{
    DAT_14657fba0 = &PmfOwner::FUN_1422574f0;
}
}   // namespace f4m_142b1dbf0

// @f4 0x142b1dc20
namespace f4m_142b1dc20 {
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
    void FUN_142257860();
};

extern void (PmfOwner::*DAT_14657fbc0)();

// stores a pointer to member
void FUN_142b1dc20()
{
    DAT_14657fbc0 = &PmfOwner::FUN_142257860;
}
}   // namespace f4m_142b1dc20

// @f4 0x142b1dc50
namespace f4m_142b1dc50 {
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
    void FUN_14225b230();
};

extern void (PmfOwner::*DAT_14657fbe0)();

// stores a pointer to member
void FUN_142b1dc50()
{
    DAT_14657fbe0 = &PmfOwner::FUN_14225b230;
}
}   // namespace f4m_142b1dc50

// @f4 0x142b1dc80
namespace f4m_142b1dc80 {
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
    void FUN_14225df50();
};

extern void (PmfOwner::*DAT_14657fc00)();

// stores a pointer to member
void FUN_142b1dc80()
{
    DAT_14657fc00 = &PmfOwner::FUN_14225df50;
}
}   // namespace f4m_142b1dc80

// @f4 0x142b1dcb0
namespace f4m_142b1dcb0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422564f0();
};

extern void (Handler::*DAT_14657fb60)();

void FUN_142b1dcb0()
{
    DAT_14657fb60 = &Handler::FUN_1422564f0;
}
}   // namespace f4m_142b1dcb0

// @f4 0x142b1dce0
namespace f4m_142b1dce0 {
struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

// Handler class with two bases, so its member-function pointers carry a this adjustment.
struct DualBaseHandler : HandlerBaseA, HandlerBaseB
{
    void FUN_1422608e0();
};

typedef void (DualBaseHandler::*HandlerMethod)();

extern HandlerMethod DAT_14657fc60;

// Dynamic initializer: points the handler method at its implementation.
void FUN_142b1dce0()
{
    DAT_14657fc60 = &DualBaseHandler::FUN_1422608e0;
}
}   // namespace f4m_142b1dce0

// @f4 0x142b1dd10
namespace f4m_142b1dd10 {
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
    void FUN_142260a10();
};

extern void (PmfOwner::*DAT_14657fc70)();

// stores a pointer to member
void FUN_142b1dd10()
{
    DAT_14657fc70 = &PmfOwner::FUN_142260a10;
}
}   // namespace f4m_142b1dd10

// @f4 0x142b1dd40
namespace f4m_142b1dd40 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142260e50();
};

extern void (Handler::*DAT_14657fc90)();

void FUN_142b1dd40()
{
    DAT_14657fc90 = &Handler::FUN_142260e50;
}
}   // namespace f4m_142b1dd40

// @f4 0x142b1dd70
namespace f4m_142b1dd70 {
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
    void FUN_142261380();
};

extern void (PmfOwner::*DAT_14657fcb0)();

// stores a pointer to member
void FUN_142b1dd70()
{
    DAT_14657fcb0 = &PmfOwner::FUN_142261380;
}
}   // namespace f4m_142b1dd70

// @f4 0x142b1dda0
namespace f4m_142b1dda0 {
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
    void FUN_1422622b0();
};

extern void (PmfOwner::*DAT_14657fcc0)();

// stores a pointer to member
void FUN_142b1dda0()
{
    DAT_14657fcc0 = &PmfOwner::FUN_1422622b0;
}
}   // namespace f4m_142b1dda0

// @f4 0x142b1ddd0
namespace f4m_142b1ddd0 {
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
    void FUN_142262370();
};

extern void (PmfOwner::*DAT_14657fcd0)();

// stores a pointer to member
void FUN_142b1ddd0()
{
    DAT_14657fcd0 = &PmfOwner::FUN_142262370;
}
}   // namespace f4m_142b1ddd0

// @f4 0x142b1de00
namespace f4m_142b1de00 {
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
    void FUN_1422623b0();
};

extern void (PmfOwner::*DAT_14657fcf0)();

// stores a pointer to member
void FUN_142b1de00()
{
    DAT_14657fcf0 = &PmfOwner::FUN_1422623b0;
}
}   // namespace f4m_142b1de00

// @f4 0x142b1de30
namespace f4m_142b1de30 {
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
    void FUN_1422623f0();
};

extern void (PmfOwner::*DAT_14657fd10)();

// stores a pointer to member
void FUN_142b1de30()
{
    DAT_14657fd10 = &PmfOwner::FUN_1422623f0;
}
}   // namespace f4m_142b1de30

// @f4 0x142b1de60
namespace f4m_142b1de60 {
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
    void FUN_142262430();
};

extern void (PmfOwner::*DAT_14657fd30)();

// stores a pointer to member
void FUN_142b1de60()
{
    DAT_14657fd30 = &PmfOwner::FUN_142262430;
}
}   // namespace f4m_142b1de60

// @f4 0x142b1de90
namespace f4m_142b1de90 {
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
    void FUN_1422624c0();
};

extern void (PmfOwner::*DAT_14657fd50)();

// stores a pointer to member
void FUN_142b1de90()
{
    DAT_14657fd50 = &PmfOwner::FUN_1422624c0;
}
}   // namespace f4m_142b1de90

// @f4 0x142b1dec0
namespace f4m_142b1dec0 {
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
    void FUN_1422628b0();
};

extern void (PmfOwner::*DAT_14657fd70)();

// stores a pointer to member
void FUN_142b1dec0()
{
    DAT_14657fd70 = &PmfOwner::FUN_1422628b0;
}
}   // namespace f4m_142b1dec0

// @f4 0x142b1def0
namespace f4m_142b1def0 {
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
    void FUN_142262900();
};

extern void (PmfOwner::*DAT_14657fd90)();

// stores a pointer to member
void FUN_142b1def0()
{
    DAT_14657fd90 = &PmfOwner::FUN_142262900;
}
}   // namespace f4m_142b1def0

// @f4 0x142b1df20
namespace f4m_142b1df20 {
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
    void FUN_142262950();
};

extern void (PmfOwner::*DAT_14657fdb0)();

// stores a pointer to member
void FUN_142b1df20()
{
    DAT_14657fdb0 = &PmfOwner::FUN_142262950;
}
}   // namespace f4m_142b1df20

// @f4 0x142b1df50
namespace f4m_142b1df50 {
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
    void FUN_142262d00();
};

extern void (PmfOwner::*DAT_14657fdd0)();

// stores a pointer to member
void FUN_142b1df50()
{
    DAT_14657fdd0 = &PmfOwner::FUN_142262d00;
}
}   // namespace f4m_142b1df50

// @f4 0x142b1df80
namespace f4m_142b1df80 {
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
    void FUN_142263740();
};

extern void (PmfOwner::*DAT_14657fdf0)();

// stores a pointer to member
void FUN_142b1df80()
{
    DAT_14657fdf0 = &PmfOwner::FUN_142263740;
}
}   // namespace f4m_142b1df80

// @f4 0x142b1dfb0
namespace f4m_142b1dfb0 {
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
    void FUN_1422646d0();
};

extern void (PmfOwner::*DAT_14657fe00)();

// stores a pointer to member
void FUN_142b1dfb0()
{
    DAT_14657fe00 = &PmfOwner::FUN_1422646d0;
}
}   // namespace f4m_142b1dfb0

// @f4 0x142b1dfe0
namespace f4m_142b1dfe0 {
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
    void FUN_142264c60();
};

extern void (PmfOwner::*DAT_14657fe20)();

// stores a pointer to member
void FUN_142b1dfe0()
{
    DAT_14657fe20 = &PmfOwner::FUN_142264c60;
}
}   // namespace f4m_142b1dfe0
