// src/f4staging/f4blk_142b20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b23020
namespace f4m_142b23020 {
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
    void FUN_1422cfbb0();
};

extern void (PmfOwner::*DAT_1465816e0)();

// stores a pointer to member
void FUN_142b23020()
{
    DAT_1465816e0 = &PmfOwner::FUN_1422cfbb0;
}
}   // namespace f4m_142b23020

// @f4 0x142b23050
namespace f4m_142b23050 {
struct CallbackBaseFirst142b23050 { int firstBase; };
struct CallbackBaseSecond142b23050 { int secondBase; };
class CallbackOwner142b23050 : public CallbackBaseFirst142b23050, public CallbackBaseSecond142b23050 {
public:
    void FUN_1422cfb00();
};
extern void (CallbackOwner142b23050::*DAT_1465816f0)();

void FUN_142b23050()
{
    DAT_1465816f0 = &CallbackOwner142b23050::FUN_1422cfb00;
}
}   // namespace f4m_142b23050

// @f4 0x142b23080
namespace f4m_142b23080 {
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
    void FUN_1422bd7e0();
};

extern void (PmfOwner::*DAT_146581730)();

// stores a pointer to member
void FUN_142b23080()
{
    DAT_146581730 = &PmfOwner::FUN_1422bd7e0;
}
}   // namespace f4m_142b23080

// @f4 0x142b230b0
namespace f4m_142b230b0 {
struct CallbackBaseFirst142b230b0 { int firstBase; };
struct CallbackBaseSecond142b230b0 { int secondBase; };
class CallbackOwner142b230b0 : public CallbackBaseFirst142b230b0, public CallbackBaseSecond142b230b0 {
public:
    void FUN_1422be1c0();
};
extern void (CallbackOwner142b230b0::*DAT_146581800)();

void FUN_142b230b0()
{
    DAT_146581800 = &CallbackOwner142b230b0::FUN_1422be1c0;
}
}   // namespace f4m_142b230b0

// @f4 0x142b230e0
namespace f4m_142b230e0 {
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
    void FUN_1422cfbd0();
};

extern void (PmfOwner::*DAT_146581400)();

// stores a pointer to member
void FUN_142b230e0()
{
    DAT_146581400 = &PmfOwner::FUN_1422cfbd0;
}
}   // namespace f4m_142b230e0

// @f4 0x142b23110
namespace f4m_142b23110 {
struct CallbackBaseFirst142b23110 { int firstBase; };
struct CallbackBaseSecond142b23110 { int secondBase; };
class CallbackOwner142b23110 : public CallbackBaseFirst142b23110, public CallbackBaseSecond142b23110 {
public:
    void FUN_1422cfb10();
};
extern void (CallbackOwner142b23110::*DAT_146581410)();

void FUN_142b23110()
{
    DAT_146581410 = &CallbackOwner142b23110::FUN_1422cfb10;
}
}   // namespace f4m_142b23110

// @f4 0x142b23140
namespace f4m_142b23140 {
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
    void FUN_1422bd830();
};

extern void (PmfOwner::*DAT_146581450)();

// stores a pointer to member
void FUN_142b23140()
{
    DAT_146581450 = &PmfOwner::FUN_1422bd830;
}
}   // namespace f4m_142b23140

// @f4 0x142b23170
namespace f4m_142b23170 {
struct CallbackBaseFirst142b23170 { int firstBase; };
struct CallbackBaseSecond142b23170 { int secondBase; };
class CallbackOwner142b23170 : public CallbackBaseFirst142b23170, public CallbackBaseSecond142b23170 {
public:
    void FUN_1422be1d0();
};
extern void (CallbackOwner142b23170::*DAT_146581520)();

void FUN_142b23170()
{
    DAT_146581520 = &CallbackOwner142b23170::FUN_1422be1d0;
}
}   // namespace f4m_142b23170

// @f4 0x142b231a0
namespace f4m_142b231a0 {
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
    void FUN_1422cfbf0();
};

extern void (PmfOwner::*DAT_146581290)();

// stores a pointer to member
void FUN_142b231a0()
{
    DAT_146581290 = &PmfOwner::FUN_1422cfbf0;
}
}   // namespace f4m_142b231a0

// @f4 0x142b231d0
namespace f4m_142b231d0 {
struct CallbackBaseFirst142b231d0 { int firstBase; };
struct CallbackBaseSecond142b231d0 { int secondBase; };
class CallbackOwner142b231d0 : public CallbackBaseFirst142b231d0, public CallbackBaseSecond142b231d0 {
public:
    void FUN_1422cfb20();
};
extern void (CallbackOwner142b231d0::*DAT_1465812a0)();

void FUN_142b231d0()
{
    DAT_1465812a0 = &CallbackOwner142b231d0::FUN_1422cfb20;
}
}   // namespace f4m_142b231d0

// @f4 0x142b23200
namespace f4m_142b23200 {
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
    void FUN_1422bd880();
};

extern void (PmfOwner::*DAT_1465812e0)();

// stores a pointer to member
void FUN_142b23200()
{
    DAT_1465812e0 = &PmfOwner::FUN_1422bd880;
}
}   // namespace f4m_142b23200

// @f4 0x142b23230
namespace f4m_142b23230 {
struct CallbackBaseFirst142b23230 { int firstBase; };
struct CallbackBaseSecond142b23230 { int secondBase; };
class CallbackOwner142b23230 : public CallbackBaseFirst142b23230, public CallbackBaseSecond142b23230 {
public:
    void FUN_1422be1e0();
};
extern void (CallbackOwner142b23230::*DAT_1465813b0)();

void FUN_142b23230()
{
    DAT_1465813b0 = &CallbackOwner142b23230::FUN_1422be1e0;
}
}   // namespace f4m_142b23230

// @f4 0x142b23260
namespace f4m_142b23260 {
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
    void FUN_1422cfc10();
};

extern void (PmfOwner::*DAT_146581570)();

// stores a pointer to member
void FUN_142b23260()
{
    DAT_146581570 = &PmfOwner::FUN_1422cfc10;
}
}   // namespace f4m_142b23260

// @f4 0x142b23290
namespace f4m_142b23290 {
struct CallbackBaseFirst142b23290 { int firstBase; };
struct CallbackBaseSecond142b23290 { int secondBase; };
class CallbackOwner142b23290 : public CallbackBaseFirst142b23290, public CallbackBaseSecond142b23290 {
public:
    void FUN_1422cfb30();
};
extern void (CallbackOwner142b23290::*DAT_146581580)();

void FUN_142b23290()
{
    DAT_146581580 = &CallbackOwner142b23290::FUN_1422cfb30;
}
}   // namespace f4m_142b23290

// @f4 0x142b232c0
namespace f4m_142b232c0 {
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
    void FUN_1422bd8d0();
};

extern void (PmfOwner::*DAT_1465815c0)();

// stores a pointer to member
void FUN_142b232c0()
{
    DAT_1465815c0 = &PmfOwner::FUN_1422bd8d0;
}
}   // namespace f4m_142b232c0

// @f4 0x142b232f0
namespace f4m_142b232f0 {
struct CallbackBaseFirst142b232f0 { int firstBase; };
struct CallbackBaseSecond142b232f0 { int secondBase; };
class CallbackOwner142b232f0 : public CallbackBaseFirst142b232f0, public CallbackBaseSecond142b232f0 {
public:
    void FUN_1422be1f0();
};
extern void (CallbackOwner142b232f0::*DAT_146581690)();

void FUN_142b232f0()
{
    DAT_146581690 = &CallbackOwner142b232f0::FUN_1422be1f0;
}
}   // namespace f4m_142b232f0

// @f4 0x142b23320
namespace f4m_142b23320 {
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
    void FUN_1422bd410();
};

extern void (PmfOwner::*DAT_1465818b0)();

// stores a pointer to member
void FUN_142b23320()
{
    DAT_1465818b0 = &PmfOwner::FUN_1422bd410;
}
}   // namespace f4m_142b23320

// @f4 0x142b23350
namespace f4m_142b23350 {
struct CallbackBaseFirst142b23350 { int firstBase; };
struct CallbackBaseSecond142b23350 { int secondBase; };
class CallbackOwner142b23350 : public CallbackBaseFirst142b23350, public CallbackBaseSecond142b23350 {
public:
    void FUN_1422bd5a0();
};
extern void (CallbackOwner142b23350::*DAT_1465818c0)();

void FUN_142b23350()
{
    DAT_1465818c0 = &CallbackOwner142b23350::FUN_1422bd5a0;
}
}   // namespace f4m_142b23350

// @f4 0x142b23380
namespace f4m_142b23380 {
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
    void FUN_1422bdaa0();
};

extern void (PmfOwner::*DAT_1465818d0)();

// stores a pointer to member
void FUN_142b23380()
{
    DAT_1465818d0 = &PmfOwner::FUN_1422bdaa0;
}
}   // namespace f4m_142b23380

// @f4 0x142b233b0
namespace f4m_142b233b0 {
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
    void FUN_1422bdb90();
};

extern void (PmfOwner::*DAT_1465818e0)();

// stores a pointer to member
void FUN_142b233b0()
{
    DAT_1465818e0 = &PmfOwner::FUN_1422bdb90;
}
}   // namespace f4m_142b233b0

// @f4 0x142b233e0
namespace f4m_142b233e0 {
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
    void FUN_1422be020();
};

extern void (PmfOwner::*DAT_146581960)();

// stores a pointer to member
void FUN_142b233e0()
{
    DAT_146581960 = &PmfOwner::FUN_1422be020;
}
}   // namespace f4m_142b233e0

// @f4 0x142b23410
namespace f4m_142b23410 {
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
    void FUN_1422be200();
};

extern void (PmfOwner::*DAT_146581980)();

// stores a pointer to member
void FUN_142b23410()
{
    DAT_146581980 = &PmfOwner::FUN_1422be200;
}
}   // namespace f4m_142b23410

// @f4 0x142b23440
namespace f4m_142b23440 {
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
    void FUN_1422bd640();
};

extern void (PmfOwner::*DAT_146581990)();

// stores a pointer to member
void FUN_142b23440()
{
    DAT_146581990 = &PmfOwner::FUN_1422bd640;
}
}   // namespace f4m_142b23440

// @f4 0x142b23470
namespace f4m_142b23470 {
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
    void FUN_1422bd920();
};

extern void (PmfOwner::*DAT_1465819a0)();

// stores a pointer to member
void FUN_142b23470()
{
    DAT_1465819a0 = &PmfOwner::FUN_1422bd920;
}
}   // namespace f4m_142b23470

// @f4 0x142b234a0
namespace f4m_142b234a0 {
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
    void FUN_1422be0c0();
};

extern void (PmfOwner::*DAT_1465818f0)();

// stores a pointer to member
void FUN_142b234a0()
{
    DAT_1465818f0 = &PmfOwner::FUN_1422be0c0;
}
}   // namespace f4m_142b234a0

// @f4 0x142b234d0
namespace f4m_142b234d0 {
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
    void FUN_1422be660();
};

extern void (PmfOwner::*DAT_146581900)();

// stores a pointer to member
void FUN_142b234d0()
{
    DAT_146581900 = &PmfOwner::FUN_1422be660;
}
}   // namespace f4m_142b234d0

// @f4 0x142b23500
namespace f4m_142b23500 {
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
    void FUN_1422bd370();
};

extern void (PmfOwner::*DAT_146581910)();

// stores a pointer to member
void FUN_142b23500()
{
    DAT_146581910 = &PmfOwner::FUN_1422bd370;
}
}   // namespace f4m_142b23500

// @f4 0x142b23530
namespace f4m_142b23530 {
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
    void FUN_1422bd500();
};

extern void (PmfOwner::*DAT_146581920)();

// stores a pointer to member
void FUN_142b23530()
{
    DAT_146581920 = &PmfOwner::FUN_1422bd500;
}
}   // namespace f4m_142b23530

// @f4 0x142b23560
namespace f4m_142b23560 {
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
    void FUN_1422bd440();
};

extern void (PmfOwner::*DAT_146581740)();

// stores a pointer to member
void FUN_142b23560()
{
    DAT_146581740 = &PmfOwner::FUN_1422bd440;
}
}   // namespace f4m_142b23560

// @f4 0x142b23590
namespace f4m_142b23590 {
struct StaticDispatchReceiver_142b23590State {};
struct StaticDispatchReceiver_142b23590Target {};
class StaticDispatchReceiver_142b23590 : public StaticDispatchReceiver_142b23590State, public StaticDispatchReceiver_142b23590Target {
public:
    void FUN_1422bd5c0(void* event);
};

extern void (StaticDispatchReceiver_142b23590::*DAT_146581750)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b23590() {
    DAT_146581750 = &StaticDispatchReceiver_142b23590::FUN_1422bd5c0;
}
}   // namespace f4m_142b23590

// @f4 0x142b235c0
namespace f4m_142b235c0 {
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
    void FUN_1422bdac0();
};

extern void (PmfOwner::*DAT_146581760)();

// stores a pointer to member
void FUN_142b235c0()
{
    DAT_146581760 = &PmfOwner::FUN_1422bdac0;
}
}   // namespace f4m_142b235c0

// @f4 0x142b235f0
namespace f4m_142b235f0 {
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
    void FUN_1422bdc20();
};

extern void (PmfOwner::*DAT_146581770)();

// stores a pointer to member
void FUN_142b235f0()
{
    DAT_146581770 = &PmfOwner::FUN_1422bdc20;
}
}   // namespace f4m_142b235f0

// @f4 0x142b23620
namespace f4m_142b23620 {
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
    void FUN_1422be040();
};

extern void (PmfOwner::*DAT_1465817f0)();

// stores a pointer to member
void FUN_142b23620()
{
    DAT_1465817f0 = &PmfOwner::FUN_1422be040;
}
}   // namespace f4m_142b23620

// @f4 0x142b23650
namespace f4m_142b23650 {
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
    void FUN_1422be220();
};

extern void (PmfOwner::*DAT_146581810)();

// stores a pointer to member
void FUN_142b23650()
{
    DAT_146581810 = &PmfOwner::FUN_1422be220;
}
}   // namespace f4m_142b23650

// @f4 0x142b23680
namespace f4m_142b23680 {
struct CallbackBaseFirst142b23680 { int firstBase; };
struct CallbackBaseSecond142b23680 { int secondBase; };
class CallbackOwner142b23680 : public CallbackBaseFirst142b23680, public CallbackBaseSecond142b23680 {
public:
    void FUN_1422bd6b0();
};
extern void (CallbackOwner142b23680::*DAT_146581820)();

void FUN_142b23680()
{
    DAT_146581820 = &CallbackOwner142b23680::FUN_1422bd6b0;
}
}   // namespace f4m_142b23680

// @f4 0x142b236b0
namespace f4m_142b236b0 {
struct CallbackBaseFirst142b236b0 { int firstBase; };
struct CallbackBaseSecond142b236b0 { int secondBase; };
class CallbackOwner142b236b0 : public CallbackBaseFirst142b236b0, public CallbackBaseSecond142b236b0 {
public:
    void FUN_1422bd9a0();
};
extern void (CallbackOwner142b236b0::*DAT_146581830)();

void FUN_142b236b0()
{
    DAT_146581830 = &CallbackOwner142b236b0::FUN_1422bd9a0;
}
}   // namespace f4m_142b236b0

// @f4 0x142b236e0
namespace f4m_142b236e0 {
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
    void FUN_1422be0f0();
};

extern void (PmfOwner::*DAT_146581780)();

// stores a pointer to member
void FUN_142b236e0()
{
    DAT_146581780 = &PmfOwner::FUN_1422be0f0;
}
}   // namespace f4m_142b236e0

// @f4 0x142b23710
namespace f4m_142b23710 {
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
    void FUN_1422be6f0();
};

extern void (PmfOwner::*DAT_146581790)();

// stores a pointer to member
void FUN_142b23710()
{
    DAT_146581790 = &PmfOwner::FUN_1422be6f0;
}
}   // namespace f4m_142b23710

// @f4 0x142b23740
namespace f4m_142b23740 {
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
    void FUN_1422bd390();
};

extern void (PmfOwner::*DAT_1465817a0)();

// stores a pointer to member
void FUN_142b23740()
{
    DAT_1465817a0 = &PmfOwner::FUN_1422bd390;
}
}   // namespace f4m_142b23740

// @f4 0x142b23770
namespace f4m_142b23770 {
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
    void FUN_1422bd520();
};

extern void (PmfOwner::*DAT_1465817b0)();

// stores a pointer to member
void FUN_142b23770()
{
    DAT_1465817b0 = &PmfOwner::FUN_1422bd520;
}
}   // namespace f4m_142b23770

// @f4 0x142b237a0
namespace f4m_142b237a0 {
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
    void FUN_1422bd470();
};

extern void (PmfOwner::*DAT_146581460)();

// stores a pointer to member
void FUN_142b237a0()
{
    DAT_146581460 = &PmfOwner::FUN_1422bd470;
}
}   // namespace f4m_142b237a0

// @f4 0x142b237d0
namespace f4m_142b237d0 {
struct CallbackBaseFirst142b237d0 { int firstBase; };
struct CallbackBaseSecond142b237d0 { int secondBase; };
class CallbackOwner142b237d0 : public CallbackBaseFirst142b237d0, public CallbackBaseSecond142b237d0 {
public:
    void FUN_1422bd5e0();
};
extern void (CallbackOwner142b237d0::*DAT_146581470)();

void FUN_142b237d0()
{
    DAT_146581470 = &CallbackOwner142b237d0::FUN_1422bd5e0;
}
}   // namespace f4m_142b237d0

// @f4 0x142b23800
namespace f4m_142b23800 {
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
    void FUN_1422bdae0();
};

extern void (PmfOwner::*DAT_146581480)();

// stores a pointer to member
void FUN_142b23800()
{
    DAT_146581480 = &PmfOwner::FUN_1422bdae0;
}
}   // namespace f4m_142b23800

// @f4 0x142b23830
namespace f4m_142b23830 {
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
    void FUN_1422bdcb0();
};

extern void (PmfOwner::*DAT_146581490)();

// stores a pointer to member
void FUN_142b23830()
{
    DAT_146581490 = &PmfOwner::FUN_1422bdcb0;
}
}   // namespace f4m_142b23830

// @f4 0x142b23860
namespace f4m_142b23860 {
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
    void FUN_1422be060();
};

extern void (PmfOwner::*DAT_146581510)();

// stores a pointer to member
void FUN_142b23860()
{
    DAT_146581510 = &PmfOwner::FUN_1422be060;
}
}   // namespace f4m_142b23860

// @f4 0x142b23890
namespace f4m_142b23890 {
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
    void FUN_1422be240();
};

extern void (PmfOwner::*DAT_146581530)();

// stores a pointer to member
void FUN_142b23890()
{
    DAT_146581530 = &PmfOwner::FUN_1422be240;
}
}   // namespace f4m_142b23890

// @f4 0x142b238c0
namespace f4m_142b238c0 {
struct CallbackBaseFirst142b238c0 { int firstBase; };
struct CallbackBaseSecond142b238c0 { int secondBase; };
class CallbackOwner142b238c0 : public CallbackBaseFirst142b238c0, public CallbackBaseSecond142b238c0 {
public:
    void FUN_1422bd700();
};
extern void (CallbackOwner142b238c0::*DAT_146581540)();

void FUN_142b238c0()
{
    DAT_146581540 = &CallbackOwner142b238c0::FUN_1422bd700;
}
}   // namespace f4m_142b238c0

// @f4 0x142b238f0
namespace f4m_142b238f0 {
struct CallbackBaseFirst142b238f0 { int firstBase; };
struct CallbackBaseSecond142b238f0 { int secondBase; };
class CallbackOwner142b238f0 : public CallbackBaseFirst142b238f0, public CallbackBaseSecond142b238f0 {
public:
    void FUN_1422bd9f0();
};
extern void (CallbackOwner142b238f0::*DAT_146581550)();

void FUN_142b238f0()
{
    DAT_146581550 = &CallbackOwner142b238f0::FUN_1422bd9f0;
}
}   // namespace f4m_142b238f0

// @f4 0x142b23920
namespace f4m_142b23920 {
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
    void FUN_1422be120();
};

extern void (PmfOwner::*DAT_1465814a0)();

// stores a pointer to member
void FUN_142b23920()
{
    DAT_1465814a0 = &PmfOwner::FUN_1422be120;
}
}   // namespace f4m_142b23920

// @f4 0x142b23950
namespace f4m_142b23950 {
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
    void FUN_1422be780();
};

extern void (PmfOwner::*DAT_1465814b0)();

// stores a pointer to member
void FUN_142b23950()
{
    DAT_1465814b0 = &PmfOwner::FUN_1422be780;
}
}   // namespace f4m_142b23950

// @f4 0x142b23980
namespace f4m_142b23980 {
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
    void FUN_1422bd3b0();
};

extern void (PmfOwner::*DAT_1465814c0)();

// stores a pointer to member
void FUN_142b23980()
{
    DAT_1465814c0 = &PmfOwner::FUN_1422bd3b0;
}
}   // namespace f4m_142b23980

// @f4 0x142b239b0
namespace f4m_142b239b0 {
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
    void FUN_1422bd540();
};

extern void (PmfOwner::*DAT_1465814d0)();

// stores a pointer to member
void FUN_142b239b0()
{
    DAT_1465814d0 = &PmfOwner::FUN_1422bd540;
}
}   // namespace f4m_142b239b0

// @f4 0x142b239e0
namespace f4m_142b239e0 {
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
    void FUN_1422bd4a0();
};

extern void (PmfOwner::*DAT_1465812f0)();

// stores a pointer to member
void FUN_142b239e0()
{
    DAT_1465812f0 = &PmfOwner::FUN_1422bd4a0;
}
}   // namespace f4m_142b239e0

// @f4 0x142b23a10
namespace f4m_142b23a10 {
struct CallbackBaseFirst142b23a10 { int firstBase; };
struct CallbackBaseSecond142b23a10 { int secondBase; };
class CallbackOwner142b23a10 : public CallbackBaseFirst142b23a10, public CallbackBaseSecond142b23a10 {
public:
    void FUN_1422bd600();
};
extern void (CallbackOwner142b23a10::*DAT_146581300)();

void FUN_142b23a10()
{
    DAT_146581300 = &CallbackOwner142b23a10::FUN_1422bd600;
}
}   // namespace f4m_142b23a10

// @f4 0x142b23a40
namespace f4m_142b23a40 {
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
    void FUN_1422bdb00();
};

extern void (PmfOwner::*DAT_146581310)();

// stores a pointer to member
void FUN_142b23a40()
{
    DAT_146581310 = &PmfOwner::FUN_1422bdb00;
}
}   // namespace f4m_142b23a40

// @f4 0x142b23a70
namespace f4m_142b23a70 {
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
    void FUN_1422bdd40();
};

extern void (PmfOwner::*DAT_146581320)();

// stores a pointer to member
void FUN_142b23a70()
{
    DAT_146581320 = &PmfOwner::FUN_1422bdd40;
}
}   // namespace f4m_142b23a70

// @f4 0x142b23aa0
namespace f4m_142b23aa0 {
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
    void FUN_1422be080();
};

extern void (PmfOwner::*DAT_1465813a0)();

// stores a pointer to member
void FUN_142b23aa0()
{
    DAT_1465813a0 = &PmfOwner::FUN_1422be080;
}
}   // namespace f4m_142b23aa0

// @f4 0x142b23ad0
namespace f4m_142b23ad0 {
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
    void FUN_1422be260();
};

extern void (PmfOwner::*DAT_1465813c0)();

// stores a pointer to member
void FUN_142b23ad0()
{
    DAT_1465813c0 = &PmfOwner::FUN_1422be260;
}
}   // namespace f4m_142b23ad0

// @f4 0x142b23b00
namespace f4m_142b23b00 {
struct CallbackBaseFirst142b23b00 { int firstBase; };
struct CallbackBaseSecond142b23b00 { int secondBase; };
class CallbackOwner142b23b00 : public CallbackBaseFirst142b23b00, public CallbackBaseSecond142b23b00 {
public:
    void FUN_1422bd740();
};
extern void (CallbackOwner142b23b00::*DAT_1465813d0)();

void FUN_142b23b00()
{
    DAT_1465813d0 = &CallbackOwner142b23b00::FUN_1422bd740;
}
}   // namespace f4m_142b23b00

// @f4 0x142b23b30
namespace f4m_142b23b30 {
struct CallbackBaseFirst142b23b30 { int firstBase; };
struct CallbackBaseSecond142b23b30 { int secondBase; };
class CallbackOwner142b23b30 : public CallbackBaseFirst142b23b30, public CallbackBaseSecond142b23b30 {
public:
    void FUN_1422bda40();
};
extern void (CallbackOwner142b23b30::*DAT_1465813e0)();

void FUN_142b23b30()
{
    DAT_1465813e0 = &CallbackOwner142b23b30::FUN_1422bda40;
}
}   // namespace f4m_142b23b30

// @f4 0x142b23b60
namespace f4m_142b23b60 {
struct CallbackReceiver;
struct CallbackArguments;
struct CallbackContext;

void FUN_1422be150(CallbackReceiver* receiver, bool* result, CallbackArguments* arguments, CallbackContext* context);

typedef void (*Callback)(CallbackReceiver*, bool*, CallbackArguments*, CallbackContext*);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    Callback invoke;
    CallbackState state;
};

extern CallbackBinding DAT_146581330;

void FUN_142b23b60()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = FUN_1422be150;
    DAT_146581330 = binding;
}
}   // namespace f4m_142b23b60

// @f4 0x142b23b90
namespace f4m_142b23b90 {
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
    void FUN_1422be810();
};

extern void (PmfOwner::*DAT_146581340)();

// stores a pointer to member
void FUN_142b23b90()
{
    DAT_146581340 = &PmfOwner::FUN_1422be810;
}
}   // namespace f4m_142b23b90

// @f4 0x142b23bc0
namespace f4m_142b23bc0 {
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
    void FUN_1422bd3d0();
};

extern void (PmfOwner::*DAT_146581350)();

// stores a pointer to member
void FUN_142b23bc0()
{
    DAT_146581350 = &PmfOwner::FUN_1422bd3d0;
}
}   // namespace f4m_142b23bc0

// @f4 0x142b23bf0
namespace f4m_142b23bf0 {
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
    void FUN_1422bd560();
};

extern void (PmfOwner::*DAT_146581360)();

// stores a pointer to member
void FUN_142b23bf0()
{
    DAT_146581360 = &PmfOwner::FUN_1422bd560;
}
}   // namespace f4m_142b23bf0

// @f4 0x142b23c20
namespace f4m_142b23c20 {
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
    void FUN_1422bd4d0();
};

extern void (PmfOwner::*DAT_1465815d0)();

// stores a pointer to member
void FUN_142b23c20()
{
    DAT_1465815d0 = &PmfOwner::FUN_1422bd4d0;
}
}   // namespace f4m_142b23c20

// @f4 0x142b23c50
namespace f4m_142b23c50 {
struct CallbackBaseFirst142b23c50 { int firstBase; };
struct CallbackBaseSecond142b23c50 { int secondBase; };
class CallbackOwner142b23c50 : public CallbackBaseFirst142b23c50, public CallbackBaseSecond142b23c50 {
public:
    void FUN_1422bd620();
};
extern void (CallbackOwner142b23c50::*DAT_1465815e0)();

void FUN_142b23c50()
{
    DAT_1465815e0 = &CallbackOwner142b23c50::FUN_1422bd620;
}
}   // namespace f4m_142b23c50

// @f4 0x142b23c80
namespace f4m_142b23c80 {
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
    void FUN_1422bdb20();
};

extern void (PmfOwner::*DAT_1465815f0)();

// stores a pointer to member
void FUN_142b23c80()
{
    DAT_1465815f0 = &PmfOwner::FUN_1422bdb20;
}
}   // namespace f4m_142b23c80

// @f4 0x142b23cb0
namespace f4m_142b23cb0 {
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
    void FUN_1422bdde0();
};

extern void (PmfOwner::*DAT_146581600)();

// stores a pointer to member
void FUN_142b23cb0()
{
    DAT_146581600 = &PmfOwner::FUN_1422bdde0;
}
}   // namespace f4m_142b23cb0

// @f4 0x142b23ce0
namespace f4m_142b23ce0 {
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
    void FUN_1422be0a0();
};

extern void (PmfOwner::*DAT_146581680)();

// stores a pointer to member
void FUN_142b23ce0()
{
    DAT_146581680 = &PmfOwner::FUN_1422be0a0;
}
}   // namespace f4m_142b23ce0

// @f4 0x142b23d10
namespace f4m_142b23d10 {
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
    void FUN_1422be280();
};

extern void (PmfOwner::*DAT_1465816a0)();

// stores a pointer to member
void FUN_142b23d10()
{
    DAT_1465816a0 = &PmfOwner::FUN_1422be280;
}
}   // namespace f4m_142b23d10

// @f4 0x142b23d40
namespace f4m_142b23d40 {
struct CallbackBaseFirst142b23d40 { int firstBase; };
struct CallbackBaseSecond142b23d40 { int secondBase; };
class CallbackOwner142b23d40 : public CallbackBaseFirst142b23d40, public CallbackBaseSecond142b23d40 {
public:
    void FUN_1422bd750();
};
extern void (CallbackOwner142b23d40::*DAT_1465816b0)();

void FUN_142b23d40()
{
    DAT_1465816b0 = &CallbackOwner142b23d40::FUN_1422bd750;
}
}   // namespace f4m_142b23d40

// @f4 0x142b23d70
namespace f4m_142b23d70 {
struct CallbackBaseFirst142b23d70 { int firstBase; };
struct CallbackBaseSecond142b23d70 { int secondBase; };
class CallbackOwner142b23d70 : public CallbackBaseFirst142b23d70, public CallbackBaseSecond142b23d70 {
public:
    void FUN_1422bda50();
};
extern void (CallbackOwner142b23d70::*DAT_1465816c0)();

void FUN_142b23d70()
{
    DAT_1465816c0 = &CallbackOwner142b23d70::FUN_1422bda50;
}
}   // namespace f4m_142b23d70

// @f4 0x142b23da0
namespace f4m_142b23da0 {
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
    void FUN_1422be180();
};

extern void (PmfOwner::*DAT_146581610)();

// stores a pointer to member
void FUN_142b23da0()
{
    DAT_146581610 = &PmfOwner::FUN_1422be180;
}
}   // namespace f4m_142b23da0

// @f4 0x142b23dd0
namespace f4m_142b23dd0 {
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
    void FUN_1422be8b0();
};

extern void (PmfOwner::*DAT_146581620)();

// stores a pointer to member
void FUN_142b23dd0()
{
    DAT_146581620 = &PmfOwner::FUN_1422be8b0;
}
}   // namespace f4m_142b23dd0

// @f4 0x142b23e00
namespace f4m_142b23e00 {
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
    void FUN_1422bd3f0();
};

extern void (PmfOwner::*DAT_146581630)();

// stores a pointer to member
void FUN_142b23e00()
{
    DAT_146581630 = &PmfOwner::FUN_1422bd3f0;
}
}   // namespace f4m_142b23e00

// @f4 0x142b23e30
namespace f4m_142b23e30 {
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
    void FUN_1422bd580();
};

extern void (PmfOwner::*DAT_146581640)();

// stores a pointer to member
void FUN_142b23e30()
{
    DAT_146581640 = &PmfOwner::FUN_1422bd580;
}
}   // namespace f4m_142b23e30

// @f4 0x142b23e60
namespace f4m_142b23e60 {
extern void* DAT_143866658;
extern void* DAT_1438710a8;
extern void* DAT_1438710d8;
extern void* DAT_143871108;
extern void* DAT_143871138;
extern void* DAT_143871168;
extern void* DAT_143871198;
extern void* DAT_1438711c8;
extern void* DAT_1438711f8;
extern void* DAT_143871228;
extern void* DAT_143871258;
extern void* DAT_143871288;
extern void* DAT_1438712b8;
extern void* DAT_1438712e8;
extern void* DAT_143871318;
extern void* DAT_143871348;
extern void* DAT_143871378;
extern void* DAT_1438713a8;
extern void* DAT_1438713d8;
extern void* DAT_143871408;

void* FUN_142b23e60()
{
    DAT_1438710a8 = DAT_143866658;
    DAT_1438710d8 = DAT_143866658;
    DAT_143871108 = DAT_143866658;
    DAT_143871138 = DAT_143866658;
    DAT_143871168 = DAT_143866658;
    DAT_143871198 = DAT_143866658;
    DAT_1438711c8 = DAT_143866658;
    DAT_1438711f8 = DAT_143866658;
    DAT_143871228 = DAT_143866658;
    DAT_143871258 = DAT_143866658;
    DAT_143871288 = DAT_143866658;
    DAT_1438712b8 = DAT_143866658;
    DAT_1438712e8 = DAT_143866658;
    DAT_143871318 = DAT_143866658;
    DAT_143871348 = DAT_143866658;
    DAT_143871378 = DAT_143866658;
    DAT_1438713a8 = DAT_143866658;
    DAT_1438713d8 = DAT_143866658;
    DAT_143871408 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b23e60

// @f4 0x142b23ef0
namespace f4m_142b23ef0 {
extern void* DAT_143866658;
extern void* DAT_143870c58;
extern void* DAT_143870c88;
extern void* DAT_143870cb8;
extern void* DAT_143870ce8;
extern void* DAT_143870d18;
extern void* DAT_143870d48;
extern void* DAT_143870d78;
extern void* DAT_143870da8;
extern void* DAT_143870dd8;
extern void* DAT_143870e08;
extern void* DAT_143870e38;
extern void* DAT_143870e68;
extern void* DAT_143870e98;
extern void* DAT_143870ec8;
extern void* DAT_143870ef8;
extern void* DAT_143870f28;
extern void* DAT_143870f58;
extern void* DAT_143870f88;
extern void* DAT_143870fb8;

void* FUN_142b23ef0()
{
    DAT_143870c58 = DAT_143866658;
    DAT_143870c88 = DAT_143866658;
    DAT_143870cb8 = DAT_143866658;
    DAT_143870ce8 = DAT_143866658;
    DAT_143870d18 = DAT_143866658;
    DAT_143870d48 = DAT_143866658;
    DAT_143870d78 = DAT_143866658;
    DAT_143870da8 = DAT_143866658;
    DAT_143870dd8 = DAT_143866658;
    DAT_143870e08 = DAT_143866658;
    DAT_143870e38 = DAT_143866658;
    DAT_143870e68 = DAT_143866658;
    DAT_143870e98 = DAT_143866658;
    DAT_143870ec8 = DAT_143866658;
    DAT_143870ef8 = DAT_143866658;
    DAT_143870f28 = DAT_143866658;
    DAT_143870f58 = DAT_143866658;
    DAT_143870f88 = DAT_143866658;
    DAT_143870fb8 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b23ef0

// @f4 0x142b23f80
namespace f4m_142b23f80 {
extern void* DAT_143866658;
extern void* DAT_1438703b8;
extern void* DAT_1438703e8;
extern void* DAT_143870418;
extern void* DAT_143870448;
extern void* DAT_143870478;
extern void* DAT_1438704a8;
extern void* DAT_1438704d8;
extern void* DAT_143870508;
extern void* DAT_143870538;
extern void* DAT_143870568;
extern void* DAT_143870598;
extern void* DAT_1438705c8;
extern void* DAT_1438705f8;
extern void* DAT_143870628;
extern void* DAT_143870658;
extern void* DAT_143870688;
extern void* DAT_1438706b8;
extern void* DAT_1438706e8;
extern void* DAT_143870718;

void* FUN_142b23f80()
{
    DAT_1438703b8 = DAT_143866658;
    DAT_1438703e8 = DAT_143866658;
    DAT_143870418 = DAT_143866658;
    DAT_143870448 = DAT_143866658;
    DAT_143870478 = DAT_143866658;
    DAT_1438704a8 = DAT_143866658;
    DAT_1438704d8 = DAT_143866658;
    DAT_143870508 = DAT_143866658;
    DAT_143870538 = DAT_143866658;
    DAT_143870568 = DAT_143866658;
    DAT_143870598 = DAT_143866658;
    DAT_1438705c8 = DAT_143866658;
    DAT_1438705f8 = DAT_143866658;
    DAT_143870628 = DAT_143866658;
    DAT_143870658 = DAT_143866658;
    DAT_143870688 = DAT_143866658;
    DAT_1438706b8 = DAT_143866658;
    DAT_1438706e8 = DAT_143866658;
    DAT_143870718 = DAT_143866658;
    return DAT_143866658;
}
}   // namespace f4m_142b23f80
