// src/f4staging/f4blk_142b10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b17000
namespace f4m_142b17000 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421768b0();
};

extern void (Handler::*DAT_14657ddd0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17000()
{
    DAT_14657ddd0 = &Handler::FUN_1421768b0;
}
}   // namespace f4m_142b17000

// @f4 0x142b17030
namespace f4m_142b17030 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142177380();
};

extern void (Handler::*DAT_14657dde0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17030()
{
    DAT_14657dde0 = &Handler::FUN_142177380;
}
}   // namespace f4m_142b17030

// @f4 0x142b17060
namespace f4m_142b17060 {
struct InstanceBase0
{
    void* unk00;
};

struct InstanceBase1
{
    void* unk00;
};

struct Instance : InstanceBase0, InstanceBase1
{
    void FUN_142177530(void* result);
};

extern void (Instance::*DAT_14657de00)(void* result);

// Stores the method pointer used by the native thunk.
void FUN_142b17060()
{
    DAT_14657de00 = &Instance::FUN_142177530;
}
}   // namespace f4m_142b17060

// @f4 0x142b17090
namespace f4m_142b17090 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142177c90();
};

extern void (Handler::*DAT_14657de10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17090()
{
    DAT_14657de10 = &Handler::FUN_142177c90;
}
}   // namespace f4m_142b17090

// @f4 0x142b170c0
namespace f4m_142b170c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142177d70();
};

extern void (Handler::*DAT_14657de20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b170c0()
{
    DAT_14657de20 = &Handler::FUN_142177d70;
}
}   // namespace f4m_142b170c0

// @f4 0x142b170f0
namespace f4m_142b170f0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142177e00();
};

extern void (Handler::*DAT_14657de30)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b170f0()
{
    DAT_14657de30 = &Handler::FUN_142177e00;
}
}   // namespace f4m_142b170f0

// @f4 0x142b17120
namespace f4m_142b17120 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217d4e0();
};

extern void (Handler::*DAT_14657dec0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17120()
{
    DAT_14657dec0 = &Handler::FUN_14217d4e0;
}
}   // namespace f4m_142b17120

// @f4 0x142b17150
namespace f4m_142b17150 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217ee30();
};

extern void (Handler::*DAT_14657ded0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17150()
{
    DAT_14657ded0 = &Handler::FUN_14217ee30;
}
}   // namespace f4m_142b17150

// @f4 0x142b17180
namespace f4m_142b17180 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217f4f0();
};

extern void (Handler::*DAT_14657dee0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17180()
{
    DAT_14657dee0 = &Handler::DAT_14217f4f0;
}
}   // namespace f4m_142b17180

// @f4 0x142b171b0
namespace f4m_142b171b0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142172540();
};

extern void (Handler::*DAT_14657dd10)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b171b0()
{
    DAT_14657dd10 = &Handler::FUN_142172540;
}
}   // namespace f4m_142b171b0

// @f4 0x142b171e0
namespace f4m_142b171e0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421728a0();
};

extern void (Handler::*DAT_14657dd20)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b171e0()
{
    DAT_14657dd20 = &Handler::FUN_1421728a0;
}
}   // namespace f4m_142b171e0

// @f4 0x142b17210
namespace f4m_142b17210 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142172e60();
};

extern void (Handler::*DAT_14657dd40)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17210()
{
    DAT_14657dd40 = &Handler::FUN_142172e60;
}
}   // namespace f4m_142b17210

// @f4 0x142b17240
namespace f4m_142b17240 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_1421768a0();
};

extern void (Handler::*DAT_14657df70)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17240()
{
    DAT_14657df70 = &Handler::DAT_1421768a0;
}
}   // namespace f4m_142b17240

// @f4 0x142b17270
namespace f4m_142b17270 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_14217e7f0();
};

extern void (Handler::*DAT_14657df80)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17270()
{
    DAT_14657df80 = &Handler::FUN_14217e7f0;
}
}   // namespace f4m_142b17270

// @f4 0x142b172a0
namespace f4m_142b172a0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void DAT_14217f500();
};

extern void (Handler::*DAT_14657df90)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b172a0()
{
    DAT_14657df90 = &Handler::DAT_14217f500;
}
}   // namespace f4m_142b172a0

// @f4 0x142b172d0
namespace f4m_142b172d0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142171c50();
};

extern void (Handler::*DAT_14657dfc0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b172d0()
{
    DAT_14657dfc0 = &Handler::FUN_142171c50;
}
}   // namespace f4m_142b172d0

// @f4 0x142b17300
namespace f4m_142b17300 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142172620();
};

extern void (Handler::*DAT_14657dfe0)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17300()
{
    DAT_14657dfe0 = &Handler::FUN_142172620;
}
}   // namespace f4m_142b17300

// @f4 0x142b17330
namespace f4m_142b17330 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421a71c0();
};

extern void (Handler::*DAT_14657df50)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17330()
{
    DAT_14657df50 = &Handler::FUN_1421a71c0;
}
}   // namespace f4m_142b17330

// @f4 0x142b17360
namespace f4m_142b17360 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175910();
};

extern void (Handler::*DAT_14657e040)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17360()
{
    DAT_14657e040 = &Handler::FUN_142175910;
}
}   // namespace f4m_142b17360

// @f4 0x142b17390
namespace f4m_142b17390 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_142175b60();
};

extern void (Handler::*DAT_14657e050)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b17390()
{
    DAT_14657e050 = &Handler::FUN_142175b60;
}
}   // namespace f4m_142b17390

// @f4 0x142b173c0
namespace f4m_142b173c0 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void FUN_1421774a0();
};

extern void (Handler::*DAT_14657e060)();

// Static initialiser: stores a pointer to a member function into a global.
void FUN_142b173c0()
{
    DAT_14657e060 = &Handler::FUN_1421774a0;
}
}   // namespace f4m_142b173c0

// @f4 0x142b173f0
namespace f4m_142b173f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142177da0();
};

extern void (MemberOwner::*DAT_14657e070)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b173f0()
{
	DAT_14657e070 = &MemberOwner::FUN_142177da0;
}
}   // namespace f4m_142b173f0

// @f4 0x142b17420
namespace f4m_142b17420 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142177e60();
};

extern void (MemberOwner::*DAT_14657e080)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17420()
{
	DAT_14657e080 = &MemberOwner::FUN_142177e60;
}
}   // namespace f4m_142b17420

// @f4 0x142b17450
namespace f4m_142b17450 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_14217d5c0();
};

extern void (MemberOwner::*DAT_14657e0a0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17450()
{
	DAT_14657e0a0 = &MemberOwner::FUN_14217d5c0;
}
}   // namespace f4m_142b17450

// @f4 0x142b17480
namespace f4m_142b17480 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_14217eef0();
};

extern void (MemberOwner::*DAT_14657e0b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17480()
{
	DAT_14657e0b0 = &MemberOwner::FUN_14217eef0;
}
}   // namespace f4m_142b17480

// @f4 0x142b174b0
namespace f4m_142b174b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421724a0();
};

extern void (MemberOwner::*DAT_14657e0e0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b174b0()
{
	DAT_14657e0e0 = &MemberOwner::FUN_1421724a0;
}
}   // namespace f4m_142b174b0

// @f4 0x142b174e0
namespace f4m_142b174e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142176140();
};

extern void (MemberOwner::*DAT_14657e0f0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b174e0()
{
	DAT_14657e0f0 = &MemberOwner::FUN_142176140;
}
}   // namespace f4m_142b174e0

// @f4 0x142b17510
namespace f4m_142b17510 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142177d00();
};

extern void (MemberOwner::*DAT_14657e120)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17510()
{
	DAT_14657e120 = &MemberOwner::FUN_142177d00;
}
}   // namespace f4m_142b17510

// @f4 0x142b17540
namespace f4m_142b17540 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421768f0();
};

extern void (MemberOwner::*DAT_14657e140)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17540()
{
	DAT_14657e140 = &MemberOwner::FUN_1421768f0;
}
}   // namespace f4m_142b17540

// @f4 0x142b17570
namespace f4m_142b17570 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142177ad0();
};

extern void (MemberOwner::*DAT_14657e150)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17570()
{
	DAT_14657e150 = &MemberOwner::FUN_142177ad0;
}
}   // namespace f4m_142b17570

// @f4 0x142b175a0
namespace f4m_142b175a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421729f0();
};

extern void (MemberOwner::*DAT_14657dff0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b175a0()
{
	DAT_14657dff0 = &MemberOwner::FUN_1421729f0;
}
}   // namespace f4m_142b175a0

// @f4 0x142b175d0
namespace f4m_142b175d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_142172ed0();
};

extern void (MemberOwner::*DAT_14657e010)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b175d0()
{
	DAT_14657e010 = &MemberOwner::FUN_142172ed0;
}
}   // namespace f4m_142b175d0

// @f4 0x142b17600
namespace f4m_142b17600 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6020();
};

extern void (MemberOwner::*DAT_14657da90)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17600()
{
	DAT_14657da90 = &MemberOwner::FUN_1421a6020;
}
}   // namespace f4m_142b17600

// @f4 0x142b17630
namespace f4m_142b17630 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6d70();
};

extern void (MemberOwner::*DAT_14657d940)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17630()
{
	DAT_14657d940 = &MemberOwner::FUN_1421a6d70;
}
}   // namespace f4m_142b17630

// @f4 0x142b17660
namespace f4m_142b17660 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_14217a440();
};

extern void (MemberOwner::*DAT_14657d4b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17660()
{
	DAT_14657d4b0 = &MemberOwner::FUN_14217a440;
}
}   // namespace f4m_142b17660

// @f4 0x142b17690
namespace f4m_142b17690 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a53a0();
};

extern void (MemberOwner::*DAT_14657d740)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17690()
{
	DAT_14657d740 = &MemberOwner::FUN_1421a53a0;
}
}   // namespace f4m_142b17690

// @f4 0x142b176c0
namespace f4m_142b176c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6920();
};

extern void (MemberOwner::*DAT_14657d760)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b176c0()
{
	DAT_14657d760 = &MemberOwner::FUN_1421a6920;
}
}   // namespace f4m_142b176c0

// @f4 0x142b176f0
namespace f4m_142b176f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4610();
};

extern void (MemberOwner::*DAT_14657d780)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b176f0()
{
	DAT_14657d780 = &MemberOwner::FUN_1421a4610;
}
}   // namespace f4m_142b176f0

// @f4 0x142b17720
namespace f4m_142b17720 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a58b0();
};

extern void (MemberOwner::*DAT_14657d7a0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17720()
{
	DAT_14657d7a0 = &MemberOwner::FUN_1421a58b0;
}
}   // namespace f4m_142b17720

// @f4 0x142b17750
namespace f4m_142b17750 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a68b0();
};

extern void (MemberOwner::*DAT_14657d7c0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17750()
{
	DAT_14657d7c0 = &MemberOwner::FUN_1421a68b0;
}
}   // namespace f4m_142b17750

// @f4 0x142b17780
namespace f4m_142b17780 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a7470();
};

extern void (MemberOwner::*DAT_14657d7e0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17780()
{
	DAT_14657d7e0 = &MemberOwner::FUN_1421a7470;
}
}   // namespace f4m_142b17780

// @f4 0x142b177b0
namespace f4m_142b177b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a66a0();
};

extern void (MemberOwner::*DAT_14657d800)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b177b0()
{
	DAT_14657d800 = &MemberOwner::FUN_1421a66a0;
}
}   // namespace f4m_142b177b0

// @f4 0x142b177e0
namespace f4m_142b177e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5430();
};

extern void (MemberOwner::*DAT_14657d820)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b177e0()
{
	DAT_14657d820 = &MemberOwner::FUN_1421a5430;
}
}   // namespace f4m_142b177e0

// @f4 0x142b17810
namespace f4m_142b17810 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a69c0();
};

extern void (MemberOwner::*DAT_14657d840)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17810()
{
	DAT_14657d840 = &MemberOwner::FUN_1421a69c0;
}
}   // namespace f4m_142b17810

// @f4 0x142b17840
namespace f4m_142b17840 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a46b0();
};

extern void (MemberOwner::*DAT_14657d860)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17840()
{
	DAT_14657d860 = &MemberOwner::FUN_1421a46b0;
}
}   // namespace f4m_142b17840

// @f4 0x142b17870
namespace f4m_142b17870 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5900();
};

extern void (MemberOwner::*DAT_14657d880)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17870()
{
	DAT_14657d880 = &MemberOwner::FUN_1421a5900;
}
}   // namespace f4m_142b17870

// @f4 0x142b178a0
namespace f4m_142b178a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6900();
};

extern void (MemberOwner::*DAT_14657d8a0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b178a0()
{
	DAT_14657d8a0 = &MemberOwner::FUN_1421a6900;
}
}   // namespace f4m_142b178a0

// @f4 0x142b178d0
namespace f4m_142b178d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a74c0();
};

extern void (MemberOwner::*DAT_14657d8c0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b178d0()
{
	DAT_14657d8c0 = &MemberOwner::FUN_1421a74c0;
}
}   // namespace f4m_142b178d0

// @f4 0x142b17900
namespace f4m_142b17900 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6750();
};

extern void (MemberOwner::*DAT_14657d8e0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17900()
{
	DAT_14657d8e0 = &MemberOwner::FUN_1421a6750;
}
}   // namespace f4m_142b17900

// @f4 0x142b17930
namespace f4m_142b17930 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a7f10();
};

extern void (MemberOwner::*DAT_14657d900)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17930()
{
	DAT_14657d900 = &MemberOwner::FUN_1421a7f10;
}
}   // namespace f4m_142b17930

// @f4 0x142b17960
namespace f4m_142b17960 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5440();
};

extern void (MemberOwner::*DAT_14657e230)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17960()
{
	DAT_14657e230 = &MemberOwner::FUN_1421a5440;
}
}   // namespace f4m_142b17960

// @f4 0x142b17990
namespace f4m_142b17990 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6030();
};

extern void (MemberOwner::*DAT_14657e240)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17990()
{
	DAT_14657e240 = &MemberOwner::FUN_1421a6030;
}
}   // namespace f4m_142b17990

// @f4 0x142b179c0
namespace f4m_142b179c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6340();
};

extern void (MemberOwner::*DAT_14657e210)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b179c0()
{
	DAT_14657e210 = &MemberOwner::FUN_1421a6340;
}
}   // namespace f4m_142b179c0

// @f4 0x142b179f0
namespace f4m_142b179f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5690();
};

extern void (MemberOwner::*DAT_14657d480)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b179f0()
{
	DAT_14657d480 = &MemberOwner::FUN_1421a5690;
}
}   // namespace f4m_142b179f0

// @f4 0x142b17a20
namespace f4m_142b17a20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a46e0();
};

extern void (MemberOwner::*DAT_14657e260)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17a20()
{
	DAT_14657e260 = &MemberOwner::FUN_1421a46e0;
}
}   // namespace f4m_142b17a20

// @f4 0x142b17a50
namespace f4m_142b17a50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a47e0();
};

extern void (MemberOwner::*DAT_14657e270)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17a50()
{
	DAT_14657e270 = &MemberOwner::FUN_1421a47e0;
}
}   // namespace f4m_142b17a50

// @f4 0x142b17a80
namespace f4m_142b17a80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4b20();
};

extern void (MemberOwner::*DAT_14657e280)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17a80()
{
	DAT_14657e280 = &MemberOwner::FUN_1421a4b20;
}
}   // namespace f4m_142b17a80

// @f4 0x142b17ab0
namespace f4m_142b17ab0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4be0();
};

extern void (MemberOwner::*DAT_14657e290)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17ab0()
{
	DAT_14657e290 = &MemberOwner::FUN_1421a4be0;
}
}   // namespace f4m_142b17ab0

// @f4 0x142b17ae0
namespace f4m_142b17ae0 {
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
    void FUN_1421a5a90();
};

typedef void (CallbackTarget::*EventCallback)();
extern EventCallback DAT_14657e2a0;

void FUN_142b17ae0()
{
    DAT_14657e2a0 = &CallbackTarget::FUN_1421a5a90;
}
}   // namespace f4m_142b17ae0

// @f4 0x142b17b10
namespace f4m_142b17b10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5a60();
};

extern void (MemberOwner::*DAT_14657e2b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17b10()
{
	DAT_14657e2b0 = &MemberOwner::FUN_1421a5a60;
}
}   // namespace f4m_142b17b10

// @f4 0x142b17b40
namespace f4m_142b17b40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6df0();
};

extern void (MemberOwner::*DAT_14657e2d0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17b40()
{
	DAT_14657e2d0 = &MemberOwner::FUN_1421a6df0;
}
}   // namespace f4m_142b17b40

// @f4 0x142b17b70
namespace f4m_142b17b70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5ad0();
};

extern void (MemberOwner::*DAT_14657e300)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17b70()
{
	DAT_14657e300 = &MemberOwner::FUN_1421a5ad0;
}
}   // namespace f4m_142b17b70

// @f4 0x142b17ba0
namespace f4m_142b17ba0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5560();
};

extern void (MemberOwner::*DAT_14657e340)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17ba0()
{
	DAT_14657e340 = &MemberOwner::FUN_1421a5560;
}
}   // namespace f4m_142b17ba0

// @f4 0x142b17bd0
namespace f4m_142b17bd0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a44a0();
};

extern void (MemberOwner::*DAT_14657e370)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17bd0()
{
	DAT_14657e370 = &MemberOwner::FUN_1421a44a0;
}
}   // namespace f4m_142b17bd0

// @f4 0x142b17c00
namespace f4m_142b17c00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a44c0();
};

extern void (MemberOwner::*DAT_14657e380)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17c00()
{
	DAT_14657e380 = &MemberOwner::FUN_1421a44c0;
}
}   // namespace f4m_142b17c00

// @f4 0x142b17c30
namespace f4m_142b17c30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4ae0();
};

extern void (MemberOwner::*DAT_14657e390)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17c30()
{
	DAT_14657e390 = &MemberOwner::FUN_1421a4ae0;
}
}   // namespace f4m_142b17c30

// @f4 0x142b17c60
namespace f4m_142b17c60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4e30();
};

extern void (MemberOwner::*DAT_14657e3a0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17c60()
{
	DAT_14657e3a0 = &MemberOwner::FUN_1421a4e30;
}
}   // namespace f4m_142b17c60

// @f4 0x142b17c90
namespace f4m_142b17c90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a55d0();
};

extern void (MemberOwner::*DAT_14657e3b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17c90()
{
	DAT_14657e3b0 = &MemberOwner::FUN_1421a55d0;
}
}   // namespace f4m_142b17c90

// @f4 0x142b17cc0
namespace f4m_142b17cc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a56e0();
};

extern void (MemberOwner::*DAT_14657e3c0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17cc0()
{
	DAT_14657e3c0 = &MemberOwner::FUN_1421a56e0;
}
}   // namespace f4m_142b17cc0

// @f4 0x142b17cf0
namespace f4m_142b17cf0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5750();
};

extern void (MemberOwner::*DAT_14657e3d0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17cf0()
{
	DAT_14657e3d0 = &MemberOwner::FUN_1421a5750;
}
}   // namespace f4m_142b17cf0

// @f4 0x142b17d20
namespace f4m_142b17d20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a8550();
};

extern void (MemberOwner::*DAT_14657e410)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17d20()
{
	DAT_14657e410 = &MemberOwner::FUN_1421a8550;
}
}   // namespace f4m_142b17d20

// @f4 0x142b17d50
namespace f4m_142b17d50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a3ea0();
};

extern void (MemberOwner::*DAT_14657d970)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17d50()
{
	DAT_14657d970 = &MemberOwner::FUN_1421a3ea0;
}
}   // namespace f4m_142b17d50

// @f4 0x142b17d80
namespace f4m_142b17d80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4340();
};

extern void (MemberOwner::*DAT_14657d980)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17d80()
{
	DAT_14657d980 = &MemberOwner::FUN_1421a4340;
}
}   // namespace f4m_142b17d80

// @f4 0x142b17db0
namespace f4m_142b17db0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4460();
};

extern void (MemberOwner::*DAT_14657d990)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17db0()
{
	DAT_14657d990 = &MemberOwner::FUN_1421a4460;
}
}   // namespace f4m_142b17db0

// @f4 0x142b17de0
namespace f4m_142b17de0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4480();
};

extern void (MemberOwner::*DAT_14657d9b0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17de0()
{
	DAT_14657d9b0 = &MemberOwner::FUN_1421a4480;
}
}   // namespace f4m_142b17de0

// @f4 0x142b17e10
namespace f4m_142b17e10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a44e0();
};

extern void (MemberOwner::*DAT_14657d9c0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17e10()
{
	DAT_14657d9c0 = &MemberOwner::FUN_1421a44e0;
}
}   // namespace f4m_142b17e10

// @f4 0x142b17e40
namespace f4m_142b17e40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4e40();
};

extern void (MemberOwner::*DAT_14657d9d0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17e40()
{
	DAT_14657d9d0 = &MemberOwner::FUN_1421a4e40;
}
}   // namespace f4m_142b17e40

// @f4 0x142b17e70
namespace f4m_142b17e70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a4e80();
};

extern void (MemberOwner::*DAT_14657d9e0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17e70()
{
	DAT_14657d9e0 = &MemberOwner::FUN_1421a4e80;
}
}   // namespace f4m_142b17e70

// @f4 0x142b17ea0
namespace f4m_142b17ea0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a6530();
};

extern void (MemberOwner::*DAT_14657d9f0)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17ea0()
{
	DAT_14657d9f0 = &MemberOwner::FUN_1421a6530;
}
}   // namespace f4m_142b17ea0

// @f4 0x142b17ed0
namespace f4m_142b17ed0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a73b0();
};

extern void (MemberOwner::*DAT_14657da00)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17ed0()
{
	DAT_14657da00 = &MemberOwner::FUN_1421a73b0;
}
}   // namespace f4m_142b17ed0

// @f4 0x142b17f00
namespace f4m_142b17f00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a3e50();
};

extern void (MemberOwner::*DAT_14657d960)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17f00()
{
	DAT_14657d960 = &MemberOwner::FUN_1421a3e50;
}
}   // namespace f4m_142b17f00

// @f4 0x142b17f30
namespace f4m_142b17f30 {
struct MathContext;

struct __declspec(align(8)) CallbackState
{
    uint32_t index;

    CallbackState() : index(0) {}
};

struct MathCallback
{
    void (*invoke)(MathContext* context, double* result, double argument);
    CallbackState state;
};

extern MathCallback DAT_14657da10;

void FUN_1421a7d60(MathContext* context, double* result, double argument);

void FUN_142b17f30()
{
    MathCallback binding = {FUN_1421a7d60, CallbackState()};
    DAT_14657da10 = binding;
}
}   // namespace f4m_142b17f30

// @f4 0x142b17f60
namespace f4m_142b17f60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a7e70();
};

extern void (MemberOwner::*DAT_14657da20)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17f60()
{
	DAT_14657da20 = &MemberOwner::FUN_1421a7e70;
}
}   // namespace f4m_142b17f60

// @f4 0x142b17f90
namespace f4m_142b17f90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a7e90();
};

extern void (MemberOwner::*DAT_14657da30)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17f90()
{
	DAT_14657da30 = &MemberOwner::FUN_1421a7e90;
}
}   // namespace f4m_142b17f90

// @f4 0x142b17fc0
namespace f4m_142b17fc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421a5d10();
};

extern void (MemberOwner::*DAT_14657dc10)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17fc0()
{
	DAT_14657dc10 = &MemberOwner::FUN_1421a5d10;
}
}   // namespace f4m_142b17fc0

// @f4 0x142b17ff0
namespace f4m_142b17ff0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void FUN_1421740e0();
};

extern void (MemberOwner::*DAT_14657dc40)();

// Dynamic initialiser: stores a member function pointer into its global.
void FUN_142b17ff0()
{
	DAT_14657dc40 = &MemberOwner::FUN_1421740e0;
}
}   // namespace f4m_142b17ff0
