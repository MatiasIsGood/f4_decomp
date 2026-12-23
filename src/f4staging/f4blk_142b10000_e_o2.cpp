// src/f4staging/f4blk_142b10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b1e010
namespace f4m_142b1e010 {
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
    void FUN_142264db0();
};

extern void (PmfOwner::*DAT_14657fe40)();

// stores a pointer to member
void FUN_142b1e010()
{
    DAT_14657fe40 = &PmfOwner::FUN_142264db0;
}
}   // namespace f4m_142b1e010

// @f4 0x142b1e040
namespace f4m_142b1e040 {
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
    void FUN_142265050();
};

extern void (PmfOwner::*DAT_14657fe60)();

// stores a pointer to member
void FUN_142b1e040()
{
    DAT_14657fe60 = &PmfOwner::FUN_142265050;
}
}   // namespace f4m_142b1e040

// @f4 0x142b1e070
namespace f4m_142b1e070 {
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
    void FUN_142265090();
};

extern void (PmfOwner::*DAT_14657fe80)();

// stores a pointer to member
void FUN_142b1e070()
{
    DAT_14657fe80 = &PmfOwner::FUN_142265090;
}
}   // namespace f4m_142b1e070

// @f4 0x142b1e0a0
namespace f4m_142b1e0a0 {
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
    void FUN_1422650d0();
};

extern void (PmfOwner::*DAT_14657fea0)();

// stores a pointer to member
void FUN_142b1e0a0()
{
    DAT_14657fea0 = &PmfOwner::FUN_1422650d0;
}
}   // namespace f4m_142b1e0a0

// @f4 0x142b1e0d0
namespace f4m_142b1e0d0 {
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
    void FUN_142260090();
};

extern void (PmfOwner::*DAT_14657fc20)();

// stores a pointer to member
void FUN_142b1e0d0()
{
    DAT_14657fc20 = &PmfOwner::FUN_142260090;
}
}   // namespace f4m_142b1e0d0

// @f4 0x142b1e100
namespace f4m_142b1e100 {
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
    void FUN_142260520();
};

extern void (PmfOwner::*DAT_14657fc30)();

// stores a pointer to member
void FUN_142b1e100()
{
    DAT_14657fc30 = &PmfOwner::FUN_142260520;
}
}   // namespace f4m_142b1e100

// @f4 0x142b1e130
namespace f4m_142b1e130 {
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
    void FUN_1422608c0();
};

extern void (PmfOwner::*DAT_14657fc50)();

// stores a pointer to member
void FUN_142b1e130()
{
    DAT_14657fc50 = &PmfOwner::FUN_1422608c0;
}
}   // namespace f4m_142b1e130

// @f4 0x142b1e160
namespace f4m_142b1e160 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142260df0();
};

extern void (Handler::*DAT_14657ff60)();

void FUN_142b1e160()
{
    DAT_14657ff60 = &Handler::FUN_142260df0;
}
}   // namespace f4m_142b1e160

// @f4 0x142b1e190
namespace f4m_142b1e190 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263da0();
};

extern void (Handler::*DAT_14657ff70)();

void FUN_142b1e190()
{
    DAT_14657ff70 = &Handler::FUN_142263da0;
}
}   // namespace f4m_142b1e190

// @f4 0x142b1e1c0
namespace f4m_142b1e1c0 {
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
    void FUN_1422640a0();
};

extern void (PmfOwner::*DAT_14657ff90)();

// stores a pointer to member
void FUN_142b1e1c0()
{
    DAT_14657ff90 = &PmfOwner::FUN_1422640a0;
}
}   // namespace f4m_142b1e1c0

// @f4 0x142b1e1f0
namespace f4m_142b1e1f0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422607d0();
};

extern void (Handler::*DAT_14657ff40)();

void FUN_142b1e1f0()
{
    DAT_14657ff40 = &Handler::FUN_1422607d0;
}
}   // namespace f4m_142b1e1f0

// @f4 0x142b1e220
namespace f4m_142b1e220 {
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
    void FUN_142260a90();
};

extern void (PmfOwner::*DAT_146580090)();

// stores a pointer to member
void FUN_142b1e220()
{
    DAT_146580090 = &PmfOwner::FUN_142260a90;
}
}   // namespace f4m_142b1e220

// @f4 0x142b1e250
namespace f4m_142b1e250 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_14225bab0();
};

extern void (Handler::*DAT_146580080)();

void FUN_142b1e250()
{
    DAT_146580080 = &Handler::FUN_14225bab0;
}
}   // namespace f4m_142b1e250

// @f4 0x142b1e280
namespace f4m_142b1e280 {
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
    void FUN_142257940();
};

extern void (PmfOwner::*DAT_1465800d0)();

// stores a pointer to member
void FUN_142b1e280()
{
    DAT_1465800d0 = &PmfOwner::FUN_142257940;
}
}   // namespace f4m_142b1e280

// @f4 0x142b1e2b0
namespace f4m_142b1e2b0 {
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
    void FUN_14225b0b0();
};

extern void (PmfOwner::*DAT_146580160)();

// stores a pointer to member
void FUN_142b1e2b0()
{
    DAT_146580160 = &PmfOwner::FUN_14225b0b0;
}
}   // namespace f4m_142b1e2b0

// @f4 0x142b1e2e0
namespace f4m_142b1e2e0 {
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
    void FUN_142264f20();
};

extern void (PmfOwner::*DAT_1465801b0)();

// stores a pointer to member
void FUN_142b1e2e0()
{
    DAT_1465801b0 = &PmfOwner::FUN_142264f20;
}
}   // namespace f4m_142b1e2e0

// @f4 0x142b1e310
namespace f4m_142b1e310 {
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
    void FUN_142258e40();
};

extern void (PmfOwner::*DAT_146580250)();

// stores a pointer to member
void FUN_142b1e310()
{
    DAT_146580250 = &PmfOwner::FUN_142258e40;
}
}   // namespace f4m_142b1e310

// @f4 0x142b1e340
namespace f4m_142b1e340 {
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
    void FUN_14225b8a0();
};

extern void (PmfOwner::*DAT_146580270)();

// stores a pointer to member
void FUN_142b1e340()
{
    DAT_146580270 = &PmfOwner::FUN_14225b8a0;
}
}   // namespace f4m_142b1e340

// @f4 0x142b1e370
namespace f4m_142b1e370 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142260850();
};

extern void (Handler::*DAT_146580290)();

void FUN_142b1e370()
{
    DAT_146580290 = &Handler::FUN_142260850;
}
}   // namespace f4m_142b1e370

// @f4 0x142b1e3a0
namespace f4m_142b1e3a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263ee0();
};

extern void (Handler::*DAT_1465802b0)();

void FUN_142b1e3a0()
{
    DAT_1465802b0 = &Handler::FUN_142263ee0;
}
}   // namespace f4m_142b1e3a0

// @f4 0x142b1e3d0
namespace f4m_142b1e3d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263fc0();
};

extern void (Handler::*DAT_1465802d0)();

void FUN_142b1e3d0()
{
    DAT_1465802d0 = &Handler::FUN_142263fc0;
}
}   // namespace f4m_142b1e3d0

// @f4 0x142b1e400
namespace f4m_142b1e400 {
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
    void FUN_142258110();
};

extern void (PmfOwner::*DAT_146580230)();

// stores a pointer to member
void FUN_142b1e400()
{
    DAT_146580230 = &PmfOwner::FUN_142258110;
}
}   // namespace f4m_142b1e400

// @f4 0x142b1e430
namespace f4m_142b1e430 {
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
    void FUN_142257fc0();
};

extern void (PmfOwner::*DAT_146580300)();

// stores a pointer to member
void FUN_142b1e430()
{
    DAT_146580300 = &PmfOwner::FUN_142257fc0;
}
}   // namespace f4m_142b1e430

// @f4 0x142b1e460
namespace f4m_142b1e460 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142257a60();
};

extern void (Handler::*DAT_146580310)();

void FUN_142b1e460()
{
    DAT_146580310 = &Handler::FUN_142257a60;
}
}   // namespace f4m_142b1e460

// @f4 0x142b1e490
namespace f4m_142b1e490 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422649a0();
};

extern void (Handler::*DAT_146580340)();

void FUN_142b1e490()
{
    DAT_146580340 = &Handler::FUN_1422649a0;
}
}   // namespace f4m_142b1e490

// @f4 0x142b1e4c0
namespace f4m_142b1e4c0 {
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
    void FUN_142257e90();
};

extern void (PmfOwner::*DAT_1465802f0)();

// stores a pointer to member
void FUN_142b1e4c0()
{
    DAT_1465802f0 = &PmfOwner::FUN_142257e90;
}
}   // namespace f4m_142b1e4c0

// @f4 0x142b1e4f0
namespace f4m_142b1e4f0 {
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
    void FUN_142256e40();
};

extern void (PmfOwner::*DAT_146580370)();

// stores a pointer to member
void FUN_142b1e4f0()
{
    DAT_146580370 = &PmfOwner::FUN_142256e40;
}
}   // namespace f4m_142b1e4f0

// @f4 0x142b1e520
namespace f4m_142b1e520 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142257770();
};

extern void (Handler::*DAT_146580380)();

void FUN_142b1e520()
{
    DAT_146580380 = &Handler::FUN_142257770;
}
}   // namespace f4m_142b1e520

// @f4 0x142b1e550
namespace f4m_142b1e550 {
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
    void FUN_1422577a0();
};

extern void (PmfOwner::*DAT_146580390)();

// stores a pointer to member
void FUN_142b1e550()
{
    DAT_146580390 = &PmfOwner::FUN_1422577a0;
}
}   // namespace f4m_142b1e550

// @f4 0x142b1e580
namespace f4m_142b1e580 {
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
    void FUN_142257800();
};

extern void (PmfOwner::*DAT_1465803a0)();

// stores a pointer to member
void FUN_142b1e580()
{
    DAT_1465803a0 = &PmfOwner::FUN_142257800;
}
}   // namespace f4m_142b1e580

// @f4 0x142b1e5b0
namespace f4m_142b1e5b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422578b0();
};

extern void (Handler::*DAT_1465803b0)();

void FUN_142b1e5b0()
{
    DAT_1465803b0 = &Handler::FUN_1422578b0;
}
}   // namespace f4m_142b1e5b0

// @f4 0x142b1e5e0
namespace f4m_142b1e5e0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422578e0();
};

extern void (Handler::*DAT_1465803c0)();

void FUN_142b1e5e0()
{
    DAT_1465803c0 = &Handler::FUN_1422578e0;
}
}   // namespace f4m_142b1e5e0

// @f4 0x142b1e610
namespace f4m_142b1e610 {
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
    void FUN_142257f20();
};

extern void (PmfOwner::*DAT_1465803e0)();

// stores a pointer to member
void FUN_142b1e610()
{
    DAT_1465803e0 = &PmfOwner::FUN_142257f20;
}
}   // namespace f4m_142b1e610

// @f4 0x142b1e640
namespace f4m_142b1e640 {
struct CallbackReceiver
{
    virtual void OnEvent();
};

struct EventSource
{
    virtual void RegisterEvents();
};

struct EventArguments;

struct EventHandler : CallbackReceiver, EventSource
{
    void FUN_142258040(EventArguments& arguments);
};

typedef void (EventHandler::*EventCallback)(EventArguments&);
extern EventCallback DAT_1465803f0;

void FUN_142b1e640()
{
    DAT_1465803f0 = &EventHandler::FUN_142258040;
}
}   // namespace f4m_142b1e640

// @f4 0x142b1e670
namespace f4m_142b1e670 {
struct HandlerBase
{
    uint64_t baseData;
};

struct HandlerInterface
{
    uint64_t interfaceData;
};

// An event handler with two bases, so its member-function pointers carry a this-adjustment.
struct EventHandler : HandlerBase, HandlerInterface
{
    void FUN_14225bac0();
};

// The registered handler entry point.
extern void (EventHandler::*DAT_146580400)();

// Static initializer: binds the handler entry point.
void FUN_142b1e670()
{
    DAT_146580400 = &EventHandler::FUN_14225bac0;
}
}   // namespace f4m_142b1e670

// @f4 0x142b1e6a0
namespace f4m_142b1e6a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142256550();
};

extern void (Handler::*DAT_146580360)();

void FUN_142b1e6a0()
{
    DAT_146580360 = &Handler::FUN_142256550;
}
}   // namespace f4m_142b1e6a0

// @f4 0x142b1e6d0
namespace f4m_142b1e6d0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142261420();
};

extern void (Handler::*DAT_146580460)();

void FUN_142b1e6d0()
{
    DAT_146580460 = &Handler::FUN_142261420;
}
}   // namespace f4m_142b1e6d0

// @f4 0x142b1e700
namespace f4m_142b1e700 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142262470();
};

extern void (Handler::*DAT_146580480)();

void FUN_142b1e700()
{
    DAT_146580480 = &Handler::FUN_142262470;
}
}   // namespace f4m_142b1e700

// @f4 0x142b1e730
namespace f4m_142b1e730 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422634d0();
};

extern void (Handler::*DAT_146580490)();

void FUN_142b1e730()
{
    DAT_146580490 = &Handler::FUN_1422634d0;
}
}   // namespace f4m_142b1e730

// @f4 0x142b1e760
namespace f4m_142b1e760 {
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
    void FUN_142263d30();
};

extern void (PmfOwner::*DAT_1465804a0)();

// stores a pointer to member
void FUN_142b1e760()
{
    DAT_1465804a0 = &PmfOwner::FUN_142263d30;
}
}   // namespace f4m_142b1e760

// @f4 0x142b1e790
namespace f4m_142b1e790 {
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
    void FUN_142264af0();
};

extern void (PmfOwner::*DAT_1465804b0)();

// stores a pointer to member
void FUN_142b1e790()
{
    DAT_1465804b0 = &PmfOwner::FUN_142264af0;
}
}   // namespace f4m_142b1e790

// @f4 0x142b1e7c0
namespace f4m_142b1e7c0 {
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
    void FUN_142264dd0();
};

extern void (PmfOwner::*DAT_1465804c0)();

// stores a pointer to member
void FUN_142b1e7c0()
{
    DAT_1465804c0 = &PmfOwner::FUN_142264dd0;
}
}   // namespace f4m_142b1e7c0

// @f4 0x142b1e7f0
namespace f4m_142b1e7f0 {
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
    void FUN_14225df70();
};

extern void (PmfOwner::*DAT_146580410)();

// stores a pointer to member
void FUN_142b1e7f0()
{
    DAT_146580410 = &PmfOwner::FUN_14225df70;
}
}   // namespace f4m_142b1e7f0

// @f4 0x142b1e820
namespace f4m_142b1e820 {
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
    void FUN_14225fff0();
};

extern void (PmfOwner::*DAT_146580420)();

// stores a pointer to member
void FUN_142b1e820()
{
    DAT_146580420 = &PmfOwner::FUN_14225fff0;
}
}   // namespace f4m_142b1e820

// @f4 0x142b1e850
namespace f4m_142b1e850 {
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
    void FUN_142260140();
};

extern void (PmfOwner::*DAT_146580430)();

// stores a pointer to member
void FUN_142b1e850()
{
    DAT_146580430 = &PmfOwner::FUN_142260140;
}
}   // namespace f4m_142b1e850

// @f4 0x142b1e880
namespace f4m_142b1e880 {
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
    void FUN_1422612a0();
};

extern void (PmfOwner::*DAT_146580440)();

// stores a pointer to member
void FUN_142b1e880()
{
    DAT_146580440 = &PmfOwner::FUN_1422612a0;
}
}   // namespace f4m_142b1e880

// @f4 0x142b1e8b0
namespace f4m_142b1e8b0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142261330();
};

extern void (Handler::*DAT_146580450)();

void FUN_142b1e8b0()
{
    DAT_146580450 = &Handler::FUN_142261330;
}
}   // namespace f4m_142b1e8b0

// @f4 0x142b1e8e0
namespace f4m_142b1e8e0 {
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
    void FUN_1422586a0();
};

extern void (PmfOwner::*DAT_1465804f0)();

// stores a pointer to member
void FUN_142b1e8e0()
{
    DAT_1465804f0 = &PmfOwner::FUN_1422586a0;
}
}   // namespace f4m_142b1e8e0

// @f4 0x142b1e910
namespace f4m_142b1e910 {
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
    void FUN_142258770();
};

extern void (PmfOwner::*DAT_146580500)();

// stores a pointer to member
void FUN_142b1e910()
{
    DAT_146580500 = &PmfOwner::FUN_142258770;
}
}   // namespace f4m_142b1e910

// @f4 0x142b1e940
namespace f4m_142b1e940 {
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
    void FUN_142258860();
};

extern void (PmfOwner::*DAT_146580510)();

// stores a pointer to member
void FUN_142b1e940()
{
    DAT_146580510 = &PmfOwner::FUN_142258860;
}
}   // namespace f4m_142b1e940

// @f4 0x142b1e970
namespace f4m_142b1e970 {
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
    void FUN_142258920();
};

extern void (PmfOwner::*DAT_146580520)();

// stores a pointer to member
void FUN_142b1e970()
{
    DAT_146580520 = &PmfOwner::FUN_142258920;
}
}   // namespace f4m_142b1e970

// @f4 0x142b1e9a0
namespace f4m_142b1e9a0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_14225b030();
};

extern void (Handler::*DAT_146580530)();

void FUN_142b1e9a0()
{
    DAT_146580530 = &Handler::FUN_14225b030;
}
}   // namespace f4m_142b1e9a0

// @f4 0x142b1e9d0
namespace f4m_142b1e9d0 {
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
    void FUN_14225bbb0();
};

extern void (PmfOwner::*DAT_146580550)();

// stores a pointer to member
void FUN_142b1e9d0()
{
    DAT_146580550 = &PmfOwner::FUN_14225bbb0;
}
}   // namespace f4m_142b1e9d0

// @f4 0x142b1ea00
namespace f4m_142b1ea00 {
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
    void FUN_1422629c0();
};

extern void (PmfOwner::*DAT_146580560)();

// stores a pointer to member
void FUN_142b1ea00()
{
    DAT_146580560 = &PmfOwner::FUN_1422629c0;
}
}   // namespace f4m_142b1ea00

// @f4 0x142b1ea30
namespace f4m_142b1ea30 {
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
    void FUN_142264600();
};

extern void (PmfOwner::*DAT_146580570)();

// stores a pointer to member
void FUN_142b1ea30()
{
    DAT_146580570 = &PmfOwner::FUN_142264600;
}
}   // namespace f4m_142b1ea30

// @f4 0x142b1ea60
namespace f4m_142b1ea60 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142264630();
};

extern void (Handler::*DAT_146580580)();

void FUN_142b1ea60()
{
    DAT_146580580 = &Handler::FUN_142264630;
}
}   // namespace f4m_142b1ea60

// @f4 0x142b1ea90
namespace f4m_142b1ea90 {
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
    void FUN_142258670();
};

extern void (PmfOwner::*DAT_1465804e0)();

// stores a pointer to member
void FUN_142b1ea90()
{
    DAT_1465804e0 = &PmfOwner::FUN_142258670;
}
}   // namespace f4m_142b1ea90

// @f4 0x142b1eac0
namespace f4m_142b1eac0 {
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
    void FUN_142260c50();
};

extern void (PmfOwner::*DAT_1465805e0)();

// stores a pointer to member
void FUN_142b1eac0()
{
    DAT_1465805e0 = &PmfOwner::FUN_142260c50;
}
}   // namespace f4m_142b1eac0

// @f4 0x142b1eaf0
namespace f4m_142b1eaf0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142261b80();
};

extern void (Handler::*DAT_1465805f0)();

void FUN_142b1eaf0()
{
    DAT_1465805f0 = &Handler::FUN_142261b80;
}
}   // namespace f4m_142b1eaf0

// @f4 0x142b1eb20
namespace f4m_142b1eb20 {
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
    void FUN_142261b90();
};

extern void (PmfOwner::*DAT_146580600)();

// stores a pointer to member
void FUN_142b1eb20()
{
    DAT_146580600 = &PmfOwner::FUN_142261b90;
}
}   // namespace f4m_142b1eb20

// @f4 0x142b1eb50
namespace f4m_142b1eb50 {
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
    void FUN_142261be0();
};

extern void (PmfOwner::*DAT_146580610)();

// stores a pointer to member
void FUN_142b1eb50()
{
    DAT_146580610 = &PmfOwner::FUN_142261be0;
}
}   // namespace f4m_142b1eb50

// @f4 0x142b1eb80
namespace f4m_142b1eb80 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263af0();
};

extern void (Handler::*DAT_146580620)();

void FUN_142b1eb80()
{
    DAT_146580620 = &Handler::FUN_142263af0;
}
}   // namespace f4m_142b1eb80

// @f4 0x142b1ebb0
namespace f4m_142b1ebb0 {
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
    void FUN_142260bf0();
};

extern void (PmfOwner::*DAT_1465805d0)();

// stores a pointer to member
void FUN_142b1ebb0()
{
    DAT_1465805d0 = &PmfOwner::FUN_142260bf0;
}
}   // namespace f4m_142b1ebb0

// @f4 0x142b1ebe0
namespace f4m_142b1ebe0 {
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
    void FUN_142260ad0();
};

extern void (PmfOwner::*DAT_146580640)();

// stores a pointer to member
void FUN_142b1ebe0()
{
    DAT_146580640 = &PmfOwner::FUN_142260ad0;
}
}   // namespace f4m_142b1ebe0

// @f4 0x142b1ec10
namespace f4m_142b1ec10 {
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
    void FUN_142260e10();
};

extern void (PmfOwner::*DAT_146580650)();

// stores a pointer to member
void FUN_142b1ec10()
{
    DAT_146580650 = &PmfOwner::FUN_142260e10;
}
}   // namespace f4m_142b1ec10

// @f4 0x142b1ec40
namespace f4m_142b1ec40 {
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
    void FUN_14225f300();
};

extern void (PmfOwner::*DAT_146580630)();

// stores a pointer to member
void FUN_142b1ec40()
{
    DAT_146580630 = &PmfOwner::FUN_14225f300;
}
}   // namespace f4m_142b1ec40

// @f4 0x142b1ec70
namespace f4m_142b1ec70 {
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
    void FUN_14225dca0();
};

extern void (PmfOwner::*DAT_146580660)();

// stores a pointer to member
void FUN_142b1ec70()
{
    DAT_146580660 = &PmfOwner::FUN_14225dca0;
}
}   // namespace f4m_142b1ec70

// @f4 0x142b1eca0
namespace f4m_142b1eca0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_14225b050();
};

extern void (Handler::*DAT_146580690)();

void FUN_142b1eca0()
{
    DAT_146580690 = &Handler::FUN_14225b050;
}
}   // namespace f4m_142b1eca0

// @f4 0x142b1ecd0
namespace f4m_142b1ecd0 {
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
    void FUN_14225f1c0();
};

extern void (PmfOwner::*DAT_1465806b0)();

// stores a pointer to member
void FUN_142b1ecd0()
{
    DAT_1465806b0 = &PmfOwner::FUN_14225f1c0;
}
}   // namespace f4m_142b1ecd0

// @f4 0x142b1ed00
namespace f4m_142b1ed00 {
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
    void FUN_142260f40();
};

extern void (PmfOwner::*DAT_1465806d0)();

// stores a pointer to member
void FUN_142b1ed00()
{
    DAT_1465806d0 = &PmfOwner::FUN_142260f40;
}
}   // namespace f4m_142b1ed00

// @f4 0x142b1ed30
namespace f4m_142b1ed30 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_1422635d0();
};

extern void (Handler::*DAT_1465806f0)();

void FUN_142b1ed30()
{
    DAT_1465806f0 = &Handler::FUN_1422635d0;
}
}   // namespace f4m_142b1ed30

// @f4 0x142b1ed60
namespace f4m_142b1ed60 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142264650();
};

extern void (Handler::*DAT_146580710)();

void FUN_142b1ed60()
{
    DAT_146580710 = &Handler::FUN_142264650;
}
}   // namespace f4m_142b1ed60

// @f4 0x142b1ed90
namespace f4m_142b1ed90 {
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
    void FUN_142258f30();
};

extern void (PmfOwner::*DAT_146580670)();

// stores a pointer to member
void FUN_142b1ed90()
{
    DAT_146580670 = &PmfOwner::FUN_142258f30;
}
}   // namespace f4m_142b1ed90

// @f4 0x142b1edc0
namespace f4m_142b1edc0 {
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
    void FUN_142264a20();
};

extern void (PmfOwner::*DAT_146580730)();

// stores a pointer to member
void FUN_142b1edc0()
{
    DAT_146580730 = &PmfOwner::FUN_142264a20;
}
}   // namespace f4m_142b1edc0

// @f4 0x142b1edf0
namespace f4m_142b1edf0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142264bc0();
};

extern void (Handler::*DAT_146580750)();

void FUN_142b1edf0()
{
    DAT_146580750 = &Handler::FUN_142264bc0;
}
}   // namespace f4m_142b1edf0

// @f4 0x142b1ee20
namespace f4m_142b1ee20 {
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
    void FUN_14225af30();
};

extern void (PmfOwner::*DAT_146580790)();

// stores a pointer to member
void FUN_142b1ee20()
{
    DAT_146580790 = &PmfOwner::FUN_14225af30;
}
}   // namespace f4m_142b1ee20

// @f4 0x142b1ee50
namespace f4m_142b1ee50 {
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
    void FUN_14225ddd0();
};

extern void (PmfOwner::*DAT_1465807a0)();

// stores a pointer to member
void FUN_142b1ee50()
{
    DAT_1465807a0 = &PmfOwner::FUN_14225ddd0;
}
}   // namespace f4m_142b1ee50

// @f4 0x142b1ee80
namespace f4m_142b1ee80 {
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
    void FUN_14225e6d0();
};

extern void (PmfOwner::*DAT_1465807b0)();

// stores a pointer to member
void FUN_142b1ee80()
{
    DAT_1465807b0 = &PmfOwner::FUN_14225e6d0;
}
}   // namespace f4m_142b1ee80

// @f4 0x142b1eeb0
namespace f4m_142b1eeb0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142263640();
};

extern void (Handler::*DAT_1465807d0)();

void FUN_142b1eeb0()
{
    DAT_1465807d0 = &Handler::FUN_142263640;
}
}   // namespace f4m_142b1eeb0

// @f4 0x142b1eee0
namespace f4m_142b1eee0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void FUN_142264be0();
};

extern void (Handler::*DAT_1465807f0)();

void FUN_142b1eee0()
{
    DAT_1465807f0 = &Handler::FUN_142264be0;
}
}   // namespace f4m_142b1eee0

// @f4 0x142b1ef10
namespace f4m_142b1ef10 {
struct StaticDispatchReceiver_142b1ef10State {};
struct StaticDispatchReceiver_142b1ef10Target {};
class StaticDispatchReceiver_142b1ef10 : public StaticDispatchReceiver_142b1ef10State, public StaticDispatchReceiver_142b1ef10Target {
public:
    void FUN_1422576e0(void* event);
};

extern void (StaticDispatchReceiver_142b1ef10::*DAT_146580770)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ef10() {
    DAT_146580770 = &StaticDispatchReceiver_142b1ef10::FUN_1422576e0;
}
}   // namespace f4m_142b1ef10

// @f4 0x142b1ef40
namespace f4m_142b1ef40 {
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
    void FUN_142263b10();
};

extern void (PmfOwner::*DAT_146580820)();

// stores a pointer to member
void FUN_142b1ef40()
{
    DAT_146580820 = &PmfOwner::FUN_142263b10;
}
}   // namespace f4m_142b1ef40

// @f4 0x142b1ef70
namespace f4m_142b1ef70 {
struct StaticDispatchReceiver_142b1ef70State {};
struct StaticDispatchReceiver_142b1ef70Target {};
class StaticDispatchReceiver_142b1ef70 : public StaticDispatchReceiver_142b1ef70State, public StaticDispatchReceiver_142b1ef70Target {
public:
    void FUN_142263bb0(void* event);
};

extern void (StaticDispatchReceiver_142b1ef70::*DAT_146580b90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1ef70() {
    DAT_146580b90 = &StaticDispatchReceiver_142b1ef70::FUN_142263bb0;
}
}   // namespace f4m_142b1ef70

// @f4 0x142b1efa0
namespace f4m_142b1efa0 {
struct StaticDispatchReceiver_142b1efa0State {};
struct StaticDispatchReceiver_142b1efa0Target {};
class StaticDispatchReceiver_142b1efa0 : public StaticDispatchReceiver_142b1efa0State, public StaticDispatchReceiver_142b1efa0Target {
public:
    void FUN_142257200(void* event);
};

extern void (StaticDispatchReceiver_142b1efa0::*DAT_146580870)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b1efa0() {
    DAT_146580870 = &StaticDispatchReceiver_142b1efa0::FUN_142257200;
}
}   // namespace f4m_142b1efa0

// @f4 0x142b1efd0
namespace f4m_142b1efd0 {
void FUN_142258ce0();

// One entry of the startup handler table: a function and its argument.
struct HandlerEntry {
    void (*function)();
    uint32_t argument;
};

extern HandlerEntry DAT_146580880;

void FUN_142b1efd0()
{
    HandlerEntry entry;
    entry.argument = 0;
    entry.function = &FUN_142258ce0;
    DAT_146580880 = entry;
}
}   // namespace f4m_142b1efd0
