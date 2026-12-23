// src/f4staging/f4blk_142b20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b20020
namespace f4m_142b20020 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142258fb0();
};

extern void (PmfOwner::*DAT_146580680)();

// stores a pointer to member
void FUN_142b20020()
{
    DAT_146580680 = &PmfOwner::FUN_142258fb0;
}
}   // namespace f4m_142b20020

// @f4 0x142b20050
namespace f4m_142b20050 {
struct CallbackBaseFirst142b20050 { int firstBase; };
struct CallbackBaseSecond142b20050 { int secondBase; };
class CallbackOwner142b20050 : public CallbackBaseFirst142b20050, public CallbackBaseSecond142b20050 {
public:
    void FUN_14225b090();
};
extern void (CallbackOwner142b20050::*DAT_1465806a0)();

void FUN_142b20050()
{
    DAT_1465806a0 = &CallbackOwner142b20050::FUN_14225b090;
}
}   // namespace f4m_142b20050

// @f4 0x142b20080
namespace f4m_142b20080 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14225f240();
};

extern void (PmfOwner::*DAT_1465806c0)();

// stores a pointer to member
void FUN_142b20080()
{
    DAT_1465806c0 = &PmfOwner::FUN_14225f240;
}
}   // namespace f4m_142b20080

// @f4 0x142b200b0
namespace f4m_142b200b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142260fc0();
};

extern void (PmfOwner::*DAT_1465806e0)();

// stores a pointer to member
void FUN_142b200b0()
{
    DAT_1465806e0 = &PmfOwner::FUN_142260fc0;
}
}   // namespace f4m_142b200b0

// @f4 0x142b200e0
namespace f4m_142b200e0 {
struct CallbackBaseFirst142b200e0 { int firstBase; };
struct CallbackBaseSecond142b200e0 { int secondBase; };
class CallbackOwner142b200e0 : public CallbackBaseFirst142b200e0, public CallbackBaseSecond142b200e0 {
public:
    void FUN_142263670();
};
extern void (CallbackOwner142b200e0::*DAT_146580700)();

void FUN_142b200e0()
{
    DAT_146580700 = &CallbackOwner142b200e0::FUN_142263670;
}
}   // namespace f4m_142b200e0

// @f4 0x142b20110
namespace f4m_142b20110 {
struct CallbackBaseFirst142b20110 { int firstBase; };
struct CallbackBaseSecond142b20110 { int secondBase; };
class CallbackOwner142b20110 : public CallbackBaseFirst142b20110, public CallbackBaseSecond142b20110 {
public:
    void FUN_142264690();
};
extern void (CallbackOwner142b20110::*DAT_146580720)();

void FUN_142b20110()
{
    DAT_146580720 = &CallbackOwner142b20110::FUN_142264690;
}
}   // namespace f4m_142b20110

// @f4 0x142b20140
namespace f4m_142b20140 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142264aa0();
};

extern void (PmfOwner::*DAT_146580740)();

// stores a pointer to member
void FUN_142b20140()
{
    DAT_146580740 = &PmfOwner::FUN_142264aa0;
}
}   // namespace f4m_142b20140

// @f4 0x142b20170
namespace f4m_142b20170 {
struct CallbackBaseFirst142b20170 { int firstBase; };
struct CallbackBaseSecond142b20170 { int secondBase; };
class CallbackOwner142b20170 : public CallbackBaseFirst142b20170, public CallbackBaseSecond142b20170 {
public:
    void FUN_142264c00();
};
extern void (CallbackOwner142b20170::*DAT_146580760)();

void FUN_142b20170()
{
    DAT_146580760 = &CallbackOwner142b20170::FUN_142264c00;
}
}   // namespace f4m_142b20170

// @f4 0x142b201a0
namespace f4m_142b201a0 {
struct CallbackBaseFirst142b201a0 { int firstBase; };
struct CallbackBaseSecond142b201a0 { int secondBase; };
class CallbackOwner142b201a0 : public CallbackBaseFirst142b201a0, public CallbackBaseSecond142b201a0 {
public:
    void FUN_142257700();
};
extern void (CallbackOwner142b201a0::*DAT_146580780)();

void FUN_142b201a0()
{
    DAT_146580780 = &CallbackOwner142b201a0::FUN_142257700;
}
}   // namespace f4m_142b201a0

// @f4 0x142b201d0
namespace f4m_142b201d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14225e770();
};

extern void (PmfOwner::*DAT_1465807c0)();

// stores a pointer to member
void FUN_142b201d0()
{
    DAT_1465807c0 = &PmfOwner::FUN_14225e770;
}
}   // namespace f4m_142b201d0

// @f4 0x142b20200
namespace f4m_142b20200 {
struct CallbackBaseFirst142b20200 { int firstBase; };
struct CallbackBaseSecond142b20200 { int secondBase; };
class CallbackOwner142b20200 : public CallbackBaseFirst142b20200, public CallbackBaseSecond142b20200 {
public:
    void FUN_1422636a0();
};
extern void (CallbackOwner142b20200::*DAT_1465807e0)();

void FUN_142b20200()
{
    DAT_1465807e0 = &CallbackOwner142b20200::FUN_1422636a0;
}
}   // namespace f4m_142b20200

// @f4 0x142b20230
namespace f4m_142b20230 {
struct CallbackBaseFirst142b20230 { int firstBase; };
struct CallbackBaseSecond142b20230 { int secondBase; };
class CallbackOwner142b20230 : public CallbackBaseFirst142b20230, public CallbackBaseSecond142b20230 {
public:
    void FUN_142264c30();
};
extern void (CallbackOwner142b20230::*DAT_146580800)();

void FUN_142b20230()
{
    DAT_146580800 = &CallbackOwner142b20230::FUN_142264c30;
}
}   // namespace f4m_142b20230

// @f4 0x142b20260
namespace f4m_142b20260 {
struct CallbackBaseFirst142b20260 { int firstBase; };
struct CallbackBaseSecond142b20260 { int secondBase; };
class CallbackOwner142b20260 : public CallbackBaseFirst142b20260, public CallbackBaseSecond142b20260 {
public:
    void FUN_142263b80();
};
extern void (CallbackOwner142b20260::*DAT_146580840)();

void FUN_142b20260()
{
    DAT_146580840 = &CallbackOwner142b20260::FUN_142263b80;
}
}   // namespace f4m_142b20260

// @f4 0x142b20290
namespace f4m_142b20290 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142256ca0();
};

extern void (PmfOwner::*DAT_146580860)();

// stores a pointer to member
void FUN_142b20290()
{
    DAT_146580860 = &PmfOwner::FUN_142256ca0;
}
}   // namespace f4m_142b20290

// @f4 0x142b202c0
namespace f4m_142b202c0 {
struct CallbackBaseFirst142b202c0 { int firstBase; };
struct CallbackBaseSecond142b202c0 { int secondBase; };
class CallbackOwner142b202c0 : public CallbackBaseFirst142b202c0, public CallbackBaseSecond142b202c0 {
public:
    void FUN_142258de0();
};
extern void (CallbackOwner142b202c0::*DAT_1465808a0)();

void FUN_142b202c0()
{
    DAT_1465808a0 = &CallbackOwner142b202c0::FUN_142258de0;
}
}   // namespace f4m_142b202c0

// @f4 0x142b202f0
namespace f4m_142b202f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_14225b9c0();
};

extern void (PmfOwner::*DAT_1465808c0)();

// stores a pointer to member
void FUN_142b202f0()
{
    DAT_1465808c0 = &PmfOwner::FUN_14225b9c0;
}
}   // namespace f4m_142b202f0

// @f4 0x142b20320
namespace f4m_142b20320 {
struct CallbackBaseFirst142b20320 { int firstBase; };
struct CallbackBaseSecond142b20320 { int secondBase; };
class CallbackOwner142b20320 : public CallbackBaseFirst142b20320, public CallbackBaseSecond142b20320 {
public:
    void FUN_14225bb80();
};
extern void (CallbackOwner142b20320::*DAT_1465808e0)();

void FUN_142b20320()
{
    DAT_1465808e0 = &CallbackOwner142b20320::FUN_14225bb80;
}
}   // namespace f4m_142b20320

// @f4 0x142b20350
namespace f4m_142b20350 {
struct CallbackBaseFirst142b20350 { int firstBase; };
struct CallbackBaseSecond142b20350 { int secondBase; };
class CallbackOwner142b20350 : public CallbackBaseFirst142b20350, public CallbackBaseSecond142b20350 {
public:
    void FUN_142260830();
};
extern void (CallbackOwner142b20350::*DAT_146580960)();

void FUN_142b20350()
{
    DAT_146580960 = &CallbackOwner142b20350::FUN_142260830;
}
}   // namespace f4m_142b20350

// @f4 0x142b20380
namespace f4m_142b20380 {
struct CallbackBaseFirst142b20380 { int firstBase; };
struct CallbackBaseSecond142b20380 { int secondBase; };
class CallbackOwner142b20380 : public CallbackBaseFirst142b20380, public CallbackBaseSecond142b20380 {
public:
    void FUN_142261ce0();
};
extern void (CallbackOwner142b20380::*DAT_1465809b0)();

void FUN_142b20380()
{
    DAT_1465809b0 = &CallbackOwner142b20380::FUN_142261ce0;
}
}   // namespace f4m_142b20380

// @f4 0x142b203b0
namespace f4m_142b203b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_142262810();
};

extern void (PmfOwner::*DAT_1465809d0)();

// stores a pointer to member
void FUN_142b203b0()
{
    DAT_1465809d0 = &PmfOwner::FUN_142262810;
}
}   // namespace f4m_142b203b0

// @f4 0x142b203e0
namespace f4m_142b203e0 {
struct CallbackBaseFirst142b203e0 { int firstBase; };
struct CallbackBaseSecond142b203e0 { int secondBase; };
class CallbackOwner142b203e0 : public CallbackBaseFirst142b203e0, public CallbackBaseSecond142b203e0 {
public:
    void FUN_142263530();
};
extern void (CallbackOwner142b203e0::*DAT_1465809f0)();

void FUN_142b203e0()
{
    DAT_1465809f0 = &CallbackOwner142b203e0::FUN_142263530;
}
}   // namespace f4m_142b203e0

// @f4 0x142b20410
namespace f4m_142b20410 {
struct CallbackBaseFirst142b20410 { int firstBase; };
struct CallbackBaseSecond142b20410 { int secondBase; };
class CallbackOwner142b20410 : public CallbackBaseFirst142b20410, public CallbackBaseSecond142b20410 {
public:
    void FUN_1422636f0();
};
extern void (CallbackOwner142b20410::*DAT_146580a10)();

void FUN_142b20410()
{
    DAT_146580a10 = &CallbackOwner142b20410::FUN_1422636f0;
}
}   // namespace f4m_142b20410

// @f4 0x142b20440
namespace f4m_142b20440 {
struct CallbackBaseFirst142b20440 { int firstBase; };
struct CallbackBaseSecond142b20440 { int secondBase; };
class CallbackOwner142b20440 : public CallbackBaseFirst142b20440, public CallbackBaseSecond142b20440 {
public:
    void FUN_1422638a0();
};
extern void (CallbackOwner142b20440::*DAT_146580a30)();

void FUN_142b20440()
{
    DAT_146580a30 = &CallbackOwner142b20440::FUN_1422638a0;
}
}   // namespace f4m_142b20440

// @f4 0x142b20470
namespace f4m_142b20470 {
struct CallbackBaseFirst142b20470 { int firstBase; };
struct CallbackBaseSecond142b20470 { int secondBase; };
class CallbackOwner142b20470 : public CallbackBaseFirst142b20470, public CallbackBaseSecond142b20470 {
public:
    void FUN_142263930();
};
extern void (CallbackOwner142b20470::*DAT_146580a50)();

void FUN_142b20470()
{
    DAT_146580a50 = &CallbackOwner142b20470::FUN_142263930;
}
}   // namespace f4m_142b20470

// @f4 0x142b204a0
namespace f4m_142b204a0 {
struct CallbackBaseFirst142b204a0 { int firstBase; };
struct CallbackBaseSecond142b204a0 { int secondBase; };
class CallbackOwner142b204a0 : public CallbackBaseFirst142b204a0, public CallbackBaseSecond142b204a0 {
public:
    void FUN_142263eb0();
};
extern void (CallbackOwner142b204a0::*DAT_146580a70)();

void FUN_142b204a0()
{
    DAT_146580a70 = &CallbackOwner142b204a0::FUN_142263eb0;
}
}   // namespace f4m_142b204a0

// @f4 0x142b204d0
namespace f4m_142b204d0 {
struct CallbackBaseFirst142b204d0 { int firstBase; };
struct CallbackBaseSecond142b204d0 { int secondBase; };
class CallbackOwner142b204d0 : public CallbackBaseFirst142b204d0, public CallbackBaseSecond142b204d0 {
public:
    void FUN_142264ee0();
};
extern void (CallbackOwner142b204d0::*DAT_146580aa0)();

void FUN_142b204d0()
{
    DAT_146580aa0 = &CallbackOwner142b204d0::FUN_142264ee0;
}
}   // namespace f4m_142b204d0

// @f4 0x142b20500
namespace f4m_142b20500 {
struct CallbackBaseFirst142b20500 { int firstBase; };
struct CallbackBaseSecond142b20500 { int secondBase; };
class CallbackOwner142b20500 : public CallbackBaseFirst142b20500, public CallbackBaseSecond142b20500 {
public:
    void FUN_1422566a0();
};
extern void (CallbackOwner142b20500::*DAT_146580ab0)();

void FUN_142b20500()
{
    DAT_146580ab0 = &CallbackOwner142b20500::FUN_1422566a0;
}
}   // namespace f4m_142b20500

// @f4 0x142b20530
namespace f4m_142b20530 {
struct CallbackBaseFirst142b20530 { int firstBase; };
struct CallbackBaseSecond142b20530 { int secondBase; };
class CallbackOwner142b20530 : public CallbackBaseFirst142b20530, public CallbackBaseSecond142b20530 {
public:
    void FUN_142258da0();
};
extern void (CallbackOwner142b20530::*DAT_146580af0)();

void FUN_142b20530()
{
    DAT_146580af0 = &CallbackOwner142b20530::FUN_142258da0;
}
}   // namespace f4m_142b20530

// @f4 0x142b20560
namespace f4m_142b20560 {
struct CallbackBaseFirst142b20560 { int firstBase; };
struct CallbackBaseSecond142b20560 { int secondBase; };
class CallbackOwner142b20560 : public CallbackBaseFirst142b20560, public CallbackBaseSecond142b20560 {
public:
    void FUN_14225ded0();
};
extern void (CallbackOwner142b20560::*DAT_146580b00)();

void FUN_142b20560()
{
    DAT_146580b00 = &CallbackOwner142b20560::FUN_14225ded0;
}
}   // namespace f4m_142b20560

// @f4 0x142b20590
namespace f4m_142b20590 {
struct CallbackBaseFirst142b20590 { int firstBase; };
struct CallbackBaseSecond142b20590 { int secondBase; };
class CallbackOwner142b20590 : public CallbackBaseFirst142b20590, public CallbackBaseSecond142b20590 {
public:
    void FUN_142262150();
};
extern void (CallbackOwner142b20590::*DAT_146580b30)();

void FUN_142b20590()
{
    DAT_146580b30 = &CallbackOwner142b20590::FUN_142262150;
}
}   // namespace f4m_142b20590

// @f4 0x142b205c0
namespace f4m_142b205c0 {
struct CallbackBaseFirst142b205c0 { int firstBase; };
struct CallbackBaseSecond142b205c0 { int secondBase; };
class CallbackOwner142b205c0 : public CallbackBaseFirst142b205c0, public CallbackBaseSecond142b205c0 {
public:
    void FUN_1422630b0();
};
extern void (CallbackOwner142b205c0::*DAT_146580b60)();

void FUN_142b205c0()
{
    DAT_146580b60 = &CallbackOwner142b205c0::FUN_1422630b0;
}
}   // namespace f4m_142b205c0

// @f4 0x142b205f0
namespace f4m_142b205f0 {
struct CallbackBaseFirst142b205f0 { int firstBase; };
struct CallbackBaseSecond142b205f0 { int secondBase; };
class CallbackOwner142b205f0 : public CallbackBaseFirst142b205f0, public CallbackBaseSecond142b205f0 {
public:
    void FUN_142264f10();
};
extern void (CallbackOwner142b205f0::*DAT_146580b80)();

void FUN_142b205f0()
{
    DAT_146580b80 = &CallbackOwner142b205f0::FUN_142264f10;
}
}   // namespace f4m_142b205f0

// @f4 0x142b20620
namespace f4m_142b20620 {
struct CallbackBaseFirst142b20620 { int firstBase; };
struct CallbackBaseSecond142b20620 { int secondBase; };
class CallbackOwner142b20620 : public CallbackBaseFirst142b20620, public CallbackBaseSecond142b20620 {
public:
    void FUN_14225bc80();
};
extern void (CallbackOwner142b20620::*DAT_146580910)();

void FUN_142b20620()
{
    DAT_146580910 = &CallbackOwner142b20620::FUN_14225bc80;
}
}   // namespace f4m_142b20620

// @f4 0x142b20650
namespace f4m_142b20650 {
struct CallbackBaseFirst142b20650 { int firstBase; };
struct CallbackBaseSecond142b20650 { int secondBase; };
class CallbackOwner142b20650 : public CallbackBaseFirst142b20650, public CallbackBaseSecond142b20650 {
public:
    void FUN_14225e080();
};
extern void (CallbackOwner142b20650::*DAT_146580940)();

void FUN_142b20650()
{
    DAT_146580940 = &CallbackOwner142b20650::FUN_14225e080;
}
}   // namespace f4m_142b20650

// @f4 0x142b20680
namespace f4m_142b20680 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142257a80();
};

extern void (Handler::*DAT_14657f990)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20680()
{
    DAT_14657f990 = &Handler::FUN_142257a80;
}
}   // namespace f4m_142b20680

// @f4 0x142b206b0
namespace f4m_142b206b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225ce10();
};

extern void (Handler::*DAT_14657fa30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b206b0()
{
    DAT_14657fa30 = &Handler::FUN_14225ce10;
}
}   // namespace f4m_142b206b0

// @f4 0x142b206e0
namespace f4m_142b206e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225cd70();
};

extern void (Handler::*DAT_14657fa40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b206e0()
{
    DAT_14657fa40 = &Handler::FUN_14225cd70;
}
}   // namespace f4m_142b206e0

// @f4 0x142b20710
namespace f4m_142b20710 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142260620();
};

extern void (Handler::*DAT_14657faa0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20710()
{
    DAT_14657faa0 = &Handler::FUN_142260620;
}
}   // namespace f4m_142b20710

// @f4 0x142b20740
namespace f4m_142b20740 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142261010();
};

extern void (Handler::*DAT_14657fac0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20740()
{
    DAT_14657fac0 = &Handler::FUN_142261010;
}
}   // namespace f4m_142b20740

// @f4 0x142b20770
namespace f4m_142b20770 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142261480();
};

extern void (Handler::*DAT_14657fad0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20770()
{
    DAT_14657fad0 = &Handler::FUN_142261480;
}
}   // namespace f4m_142b20770

// @f4 0x142b207a0
namespace f4m_142b207a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142262c50();
};

extern void (Handler::*DAT_14657faf0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b207a0()
{
    DAT_14657faf0 = &Handler::FUN_142262c50;
}
}   // namespace f4m_142b207a0

// @f4 0x142b207d0
namespace f4m_142b207d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263200();
};

extern void (Handler::*DAT_14657fb20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b207d0()
{
    DAT_14657fb20 = &Handler::FUN_142263200;
}
}   // namespace f4m_142b207d0

// @f4 0x142b20800
namespace f4m_142b20800 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263340();
};

extern void (Handler::*DAT_14657fb30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20800()
{
    DAT_14657fb30 = &Handler::FUN_142263340;
}
}   // namespace f4m_142b20800

// @f4 0x142b20830
namespace f4m_142b20830 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142264260();
};

extern void (Handler::*DAT_14657fb40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20830()
{
    DAT_14657fb40 = &Handler::FUN_142264260;
}
}   // namespace f4m_142b20830

// @f4 0x142b20860
namespace f4m_142b20860 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225b0f0();
};

extern void (Handler::*DAT_14657f9f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20860()
{
    DAT_14657f9f0 = &Handler::FUN_14225b0f0;
}
}   // namespace f4m_142b20860

// @f4 0x142b20890
namespace f4m_142b20890 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225bd00();
};

extern void (Handler::*DAT_14657fa10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20890()
{
    DAT_14657fa10 = &Handler::FUN_14225bd00;
}
}   // namespace f4m_142b20890

// @f4 0x142b208c0
namespace f4m_142b208c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422566d0();
};

extern void (Handler::*DAT_14657ffb0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b208c0()
{
    DAT_14657ffb0 = &Handler::FUN_1422566d0;
}
}   // namespace f4m_142b208c0

// @f4 0x142b208f0
namespace f4m_142b208f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142262160();
};

extern void (Handler::*DAT_146580040)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b208f0()
{
    DAT_146580040 = &Handler::FUN_142262160;
}
}   // namespace f4m_142b208f0

// @f4 0x142b20920
namespace f4m_142b20920 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142262fb0();
};

extern void (Handler::*DAT_146580050)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20920()
{
    DAT_146580050 = &Handler::FUN_142262fb0;
}
}   // namespace f4m_142b20920

// @f4 0x142b20950
namespace f4m_142b20950 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263bc0();
};

extern void (Handler::*DAT_146580060)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20950()
{
    DAT_146580060 = &Handler::FUN_142263bc0;
}
}   // namespace f4m_142b20950

// @f4 0x142b20980
namespace f4m_142b20980 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263c70();
};

extern void (Handler::*DAT_146580070)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20980()
{
    DAT_146580070 = &Handler::FUN_142263c70;
}
}   // namespace f4m_142b20980

// @f4 0x142b209b0
namespace f4m_142b209b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142261ed0();
};

extern void (Handler::*DAT_146580020)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b209b0()
{
    DAT_146580020 = &Handler::FUN_142261ed0;
}
}   // namespace f4m_142b209b0

// @f4 0x142b209e0
namespace f4m_142b209e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142257350();
};

extern void (Handler::*DAT_1465800b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b209e0()
{
    DAT_1465800b0 = &Handler::FUN_142257350;
}
}   // namespace f4m_142b209e0

// @f4 0x142b20a10
namespace f4m_142b20a10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422573b0();
};

extern void (Handler::*DAT_1465800c0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20a10()
{
    DAT_1465800c0 = &Handler::FUN_1422573b0;
}
}   // namespace f4m_142b20a10

// @f4 0x142b20a40
namespace f4m_142b20a40 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142260900();
};

extern void (Handler::*DAT_1465801a0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20a40()
{
    DAT_1465801a0 = &Handler::FUN_142260900;
}
}   // namespace f4m_142b20a40

// @f4 0x142b20a70
namespace f4m_142b20a70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225a710();
};

extern void (Handler::*DAT_146580150)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20a70()
{
    DAT_146580150 = &Handler::FUN_14225a710;
}
}   // namespace f4m_142b20a70

// @f4 0x142b20aa0
namespace f4m_142b20aa0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225f790();
};

extern void (Handler::*DAT_146580170)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20aa0()
{
    DAT_146580170 = &Handler::FUN_14225f790;
}
}   // namespace f4m_142b20aa0

// @f4 0x142b20ad0
namespace f4m_142b20ad0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225f7d0();
};

extern void (Handler::*DAT_146580180)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20ad0()
{
    DAT_146580180 = &Handler::FUN_14225f7d0;
}
}   // namespace f4m_142b20ad0

// @f4 0x142b20b00
namespace f4m_142b20b00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225fbd0();
};

extern void (Handler::*DAT_146580190)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20b00()
{
    DAT_146580190 = &Handler::FUN_14225fbd0;
}
}   // namespace f4m_142b20b00

// @f4 0x142b20b30
namespace f4m_142b20b30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225fc70();
};

extern void (Handler::*DAT_1465801f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20b30()
{
    DAT_1465801f0 = &Handler::FUN_14225fc70;
}
}   // namespace f4m_142b20b30

// @f4 0x142b20b60
namespace f4m_142b20b60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422609c0();
};

extern void (Handler::*DAT_146580200)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20b60()
{
    DAT_146580200 = &Handler::FUN_1422609c0;
}
}   // namespace f4m_142b20b60

// @f4 0x142b20b90
namespace f4m_142b20b90 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142264ca0();
};

extern void (Handler::*DAT_146580210)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20b90()
{
    DAT_146580210 = &Handler::FUN_142264ca0;
}
}   // namespace f4m_142b20b90

// @f4 0x142b20bc0
namespace f4m_142b20bc0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142264cf0();
};

extern void (Handler::*DAT_146580220)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20bc0()
{
    DAT_146580220 = &Handler::FUN_142264cf0;
}
}   // namespace f4m_142b20bc0

// @f4 0x142b20bf0
namespace f4m_142b20bf0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225fcc0();
};

extern void (Handler::*DAT_146580320)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20bf0()
{
    DAT_146580320 = &Handler::FUN_14225fcc0;
}
}   // namespace f4m_142b20bf0

// @f4 0x142b20c20
namespace f4m_142b20c20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225fea0();
};

extern void (Handler::*DAT_146580330)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20c20()
{
    DAT_146580330 = &Handler::FUN_14225fea0;
}
}   // namespace f4m_142b20c20

// @f4 0x142b20c50
namespace f4m_142b20c50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422568f0();
};

extern void (Handler::*DAT_1465805a0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20c50()
{
    DAT_1465805a0 = &Handler::FUN_1422568f0;
}
}   // namespace f4m_142b20c50

// @f4 0x142b20c80
namespace f4m_142b20c80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225d970();
};

extern void (Handler::*DAT_1465805b0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20c80()
{
    DAT_1465805b0 = &Handler::FUN_14225d970;
}
}   // namespace f4m_142b20c80

// @f4 0x142b20cb0
namespace f4m_142b20cb0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225daf0();
};

extern void (Handler::*DAT_1465805c0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20cb0()
{
    DAT_1465805c0 = &Handler::FUN_14225daf0;
}
}   // namespace f4m_142b20cb0

// @f4 0x142b20ce0
namespace f4m_142b20ce0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263960();
};

extern void (Handler::*DAT_146580810)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20ce0()
{
    DAT_146580810 = &Handler::FUN_142263960;
}
}   // namespace f4m_142b20ce0

// @f4 0x142b20d10
namespace f4m_142b20d10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_142256870();
};

extern void (Handler::*DAT_146580ac0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20d10()
{
    DAT_146580ac0 = &Handler::DAT_142256870;
}
}   // namespace f4m_142b20d10

// @f4 0x142b20d40
namespace f4m_142b20d40 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422571d0();
};

extern void (Handler::*DAT_146580ae0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20d40()
{
    DAT_146580ae0 = &Handler::DAT_1422571d0;
}
}   // namespace f4m_142b20d40

// @f4 0x142b20d70
namespace f4m_142b20d70 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1422630a0();
};

extern void (Handler::*DAT_146580b50)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20d70()
{
    DAT_146580b50 = &Handler::DAT_1422630a0;
}
}   // namespace f4m_142b20d70

// @f4 0x142b20da0
namespace f4m_142b20da0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_142263d20();
};

extern void (Handler::*DAT_146580b70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20da0()
{
    DAT_146580b70 = &Handler::DAT_142263d20;
}
}   // namespace f4m_142b20da0

// @f4 0x142b20dd0
namespace f4m_142b20dd0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142263160();
};

extern void (Handler::*DAT_14657fb00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20dd0()
{
    DAT_14657fb00 = &Handler::FUN_142263160;
}
}   // namespace f4m_142b20dd0

// @f4 0x142b20e00
namespace f4m_142b20e00 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422630c0();
};

extern void (Handler::*DAT_14657fb10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20e00()
{
    DAT_14657fb10 = &Handler::FUN_1422630c0;
}
}   // namespace f4m_142b20e00

// @f4 0x142b20e30
namespace f4m_142b20e30 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225b6b0();
};

extern void (Handler::*DAT_14657fa00)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20e30()
{
    DAT_14657fa00 = &Handler::FUN_14225b6b0;
}
}   // namespace f4m_142b20e30

// @f4 0x142b20e60
namespace f4m_142b20e60 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225c6a0();
};

extern void (Handler::*DAT_14657fa20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20e60()
{
    DAT_14657fa20 = &Handler::FUN_14225c6a0;
}
}   // namespace f4m_142b20e60

// @f4 0x142b20e90
namespace f4m_142b20e90 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14225eba0();
};

extern void (Handler::*DAT_14657ff10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20e90()
{
    DAT_14657ff10 = &Handler::FUN_14225eba0;
}
}   // namespace f4m_142b20e90

// @f4 0x142b20ec0
namespace f4m_142b20ec0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142259410();
};

extern void (Handler::*DAT_1465800f0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20ec0()
{
    DAT_1465800f0 = &Handler::FUN_142259410;
}
}   // namespace f4m_142b20ec0

// @f4 0x142b20ef0
namespace f4m_142b20ef0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142259a00();
};

extern void (Handler::*DAT_146580120)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20ef0()
{
    DAT_146580120 = &Handler::FUN_142259a00;
}
}   // namespace f4m_142b20ef0

// @f4 0x142b20f20
namespace f4m_142b20f20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_142263ac0();
};

extern void (Handler::*DAT_146580830)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20f20()
{
    DAT_146580830 = &Handler::DAT_142263ac0;
}
}   // namespace f4m_142b20f20

// @f4 0x142b20f50
namespace f4m_142b20f50 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142262250();
};

extern void (Handler::*DAT_146580b40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20f50()
{
    DAT_146580b40 = &Handler::FUN_142262250;
}
}   // namespace f4m_142b20f50

// @f4 0x142b20f80
namespace f4m_142b20f80 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142256ee0();
};

extern void (Handler::*DAT_14657f970)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20f80()
{
    DAT_14657f970 = &Handler::FUN_142256ee0;
}
}   // namespace f4m_142b20f80

// @f4 0x142b20fb0
namespace f4m_142b20fb0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142258b70();
};

extern void (Handler::*DAT_1465800e0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20fb0()
{
    DAT_1465800e0 = &Handler::FUN_142258b70;
}
}   // namespace f4m_142b20fb0

// @f4 0x142b20fe0
namespace f4m_142b20fe0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1422596c0();
};

extern void (Handler::*DAT_146580100)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b20fe0()
{
    DAT_146580100 = &Handler::FUN_1422596c0;
}
}   // namespace f4m_142b20fe0
