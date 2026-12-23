// src/f4staging/f4blk_142b30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b32020
namespace f4m_142b32020 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7b70();
};

extern void (PmfOwner::*DAT_146591f60)();

// stores a pointer to member
void FUN_142b32020()
{
    DAT_146591f60 = &PmfOwner::FUN_1423b7b70;
}
}   // namespace f4m_142b32020

// @f4 0x142b32050
namespace f4m_142b32050 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7c00();
};

extern void (PmfOwner::*DAT_146591f80)();

// stores a pointer to member
void FUN_142b32050()
{
    DAT_146591f80 = &PmfOwner::FUN_1423b7c00;
}
}   // namespace f4m_142b32050

// @f4 0x142b32080
namespace f4m_142b32080 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7c70();
};

extern void (PmfOwner::*DAT_146591fa0)();

// stores a pointer to member
void FUN_142b32080()
{
    DAT_146591fa0 = &PmfOwner::FUN_1423b7c70;
}
}   // namespace f4m_142b32080

// @f4 0x142b320b0
namespace f4m_142b320b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7ca0();
};

extern void (PmfOwner::*DAT_146591fc0)();

// stores a pointer to member
void FUN_142b320b0()
{
    DAT_146591fc0 = &PmfOwner::FUN_1423b7ca0;
}
}   // namespace f4m_142b320b0

// @f4 0x142b320e0
namespace f4m_142b320e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7cc0();
};

extern void (PmfOwner::*DAT_146591fd0)();

// stores a pointer to member
void FUN_142b320e0()
{
    DAT_146591fd0 = &PmfOwner::FUN_1423b7cc0;
}
}   // namespace f4m_142b320e0

// @f4 0x142b32110
namespace f4m_142b32110 {
struct StaticDispatchReceiver_142b32110State {};
struct StaticDispatchReceiver_142b32110Target {};
class StaticDispatchReceiver_142b32110 : public StaticDispatchReceiver_142b32110State, public StaticDispatchReceiver_142b32110Target {
public:
    void FUN_1423b7fb0(void* event);
};

extern void (StaticDispatchReceiver_142b32110::*DAT_146591fe0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32110() {
    DAT_146591fe0 = &StaticDispatchReceiver_142b32110::FUN_1423b7fb0;
}
}   // namespace f4m_142b32110

// @f4 0x142b32140
namespace f4m_142b32140 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8340();
};

extern void (PmfOwner::*DAT_146592000)();

// stores a pointer to member
void FUN_142b32140()
{
    DAT_146592000 = &PmfOwner::FUN_1423b8340;
}
}   // namespace f4m_142b32140

// @f4 0x142b32170
namespace f4m_142b32170 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8790();
};

extern void (PmfOwner::*DAT_146592020)();

// stores a pointer to member
void FUN_142b32170()
{
    DAT_146592020 = &PmfOwner::FUN_1423b8790;
}
}   // namespace f4m_142b32170

// @f4 0x142b321a0
namespace f4m_142b321a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8620();
};

extern void (PmfOwner::*DAT_146592040)();

// stores a pointer to member
void FUN_142b321a0()
{
    DAT_146592040 = &PmfOwner::FUN_1423b8620;
}
}   // namespace f4m_142b321a0

// @f4 0x142b321d0
namespace f4m_142b321d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b87e0();
};

extern void (PmfOwner::*DAT_146592060)();

// stores a pointer to member
void FUN_142b321d0()
{
    DAT_146592060 = &PmfOwner::FUN_1423b87e0;
}
}   // namespace f4m_142b321d0

// @f4 0x142b32200
namespace f4m_142b32200 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8860();
};

extern void (PmfOwner::*DAT_146592070)();

// stores a pointer to member
void FUN_142b32200()
{
    DAT_146592070 = &PmfOwner::FUN_1423b8860;
}
}   // namespace f4m_142b32200

// @f4 0x142b32230
namespace f4m_142b32230 {
struct StaticDispatchReceiver_142b32230State {};
struct StaticDispatchReceiver_142b32230Target {};
class StaticDispatchReceiver_142b32230 : public StaticDispatchReceiver_142b32230State, public StaticDispatchReceiver_142b32230Target {
public:
    void FUN_1423b8880(void* event);
};

extern void (StaticDispatchReceiver_142b32230::*DAT_146592080)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32230() {
    DAT_146592080 = &StaticDispatchReceiver_142b32230::FUN_1423b8880;
}
}   // namespace f4m_142b32230

// @f4 0x142b32260
namespace f4m_142b32260 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b89f0();
};

extern void (PmfOwner::*DAT_1465920a0)();

// stores a pointer to member
void FUN_142b32260()
{
    DAT_1465920a0 = &PmfOwner::FUN_1423b89f0;
}
}   // namespace f4m_142b32260

// @f4 0x142b32290
namespace f4m_142b32290 {
struct StaticDispatchReceiver_142b32290State {};
struct StaticDispatchReceiver_142b32290Target {};
class StaticDispatchReceiver_142b32290 : public StaticDispatchReceiver_142b32290State, public StaticDispatchReceiver_142b32290Target {
public:
    void FUN_1423b8bf0(void* event);
};

extern void (StaticDispatchReceiver_142b32290::*DAT_1465920c0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32290() {
    DAT_1465920c0 = &StaticDispatchReceiver_142b32290::FUN_1423b8bf0;
}
}   // namespace f4m_142b32290

// @f4 0x142b322c0
namespace f4m_142b322c0 {
struct StaticDispatchReceiver_142b322c0State {};
struct StaticDispatchReceiver_142b322c0Target {};
class StaticDispatchReceiver_142b322c0 : public StaticDispatchReceiver_142b322c0State, public StaticDispatchReceiver_142b322c0Target {
public:
    void FUN_1423b8c70(void* event);
};

extern void (StaticDispatchReceiver_142b322c0::*DAT_1465920e0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b322c0() {
    DAT_1465920e0 = &StaticDispatchReceiver_142b322c0::FUN_1423b8c70;
}
}   // namespace f4m_142b322c0

// @f4 0x142b322f0
namespace f4m_142b322f0 {
struct StaticDispatchReceiver_142b322f0State {};
struct StaticDispatchReceiver_142b322f0Target {};
class StaticDispatchReceiver_142b322f0 : public StaticDispatchReceiver_142b322f0State, public StaticDispatchReceiver_142b322f0Target {
public:
    void FUN_1423b3730(void* event);
};

extern void (StaticDispatchReceiver_142b322f0::*DAT_146591d90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b322f0() {
    DAT_146591d90 = &StaticDispatchReceiver_142b322f0::FUN_1423b3730;
}
}   // namespace f4m_142b322f0

// @f4 0x142b32320
namespace f4m_142b32320 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b3790();
};

extern void (PmfOwner::*DAT_146591db0)();

// stores a pointer to member
void FUN_142b32320()
{
    DAT_146591db0 = &PmfOwner::FUN_1423b3790;
}
}   // namespace f4m_142b32320

// @f4 0x142b32350
namespace f4m_142b32350 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b37f0();
};

extern void (PmfOwner::*DAT_146591dc0)();

// stores a pointer to member
void FUN_142b32350()
{
    DAT_146591dc0 = &PmfOwner::FUN_1423b37f0;
}
}   // namespace f4m_142b32350

// @f4 0x142b32380
namespace f4m_142b32380 {
struct StaticDispatchReceiver_142b32380State {};
struct StaticDispatchReceiver_142b32380Target {};
class StaticDispatchReceiver_142b32380 : public StaticDispatchReceiver_142b32380State, public StaticDispatchReceiver_142b32380Target {
public:
    void FUN_1423b36e0(void* event);
};

extern void (StaticDispatchReceiver_142b32380::*DAT_146592230)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32380() {
    DAT_146592230 = &StaticDispatchReceiver_142b32380::FUN_1423b36e0;
}
}   // namespace f4m_142b32380

// @f4 0x142b323b0
namespace f4m_142b323b0 {
struct StaticDispatchReceiver_142b323b0State {};
struct StaticDispatchReceiver_142b323b0Target {};
class StaticDispatchReceiver_142b323b0 : public StaticDispatchReceiver_142b323b0State, public StaticDispatchReceiver_142b323b0Target {
public:
    void FUN_1423b3700(void* event);
};

extern void (StaticDispatchReceiver_142b323b0::*DAT_146592250)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b323b0() {
    DAT_146592250 = &StaticDispatchReceiver_142b323b0::FUN_1423b3700;
}
}   // namespace f4m_142b323b0

// @f4 0x142b323e0
namespace f4m_142b323e0 {
struct StaticDispatchReceiver_142b323e0State {};
struct StaticDispatchReceiver_142b323e0Target {};
class StaticDispatchReceiver_142b323e0 : public StaticDispatchReceiver_142b323e0State, public StaticDispatchReceiver_142b323e0Target {
public:
    void FUN_1423b37c0(void* event);
};

extern void (StaticDispatchReceiver_142b323e0::*DAT_146592270)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b323e0() {
    DAT_146592270 = &StaticDispatchReceiver_142b323e0::FUN_1423b37c0;
}
}   // namespace f4m_142b323e0

// @f4 0x142b32410
namespace f4m_142b32410 {
struct StaticDispatchReceiver_142b32410State {};
struct StaticDispatchReceiver_142b32410Target {};
class StaticDispatchReceiver_142b32410 : public StaticDispatchReceiver_142b32410State, public StaticDispatchReceiver_142b32410Target {
public:
    void FUN_1423b3840(void* event);
};

extern void (StaticDispatchReceiver_142b32410::*DAT_146592290)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32410() {
    DAT_146592290 = &StaticDispatchReceiver_142b32410::FUN_1423b3840;
}
}   // namespace f4m_142b32410

// @f4 0x142b32440
namespace f4m_142b32440 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4170();
};

extern void (PmfOwner::*DAT_1465922b0)();

// stores a pointer to member
void FUN_142b32440()
{
    DAT_1465922b0 = &PmfOwner::FUN_1423b4170;
}
}   // namespace f4m_142b32440

// @f4 0x142b32470
namespace f4m_142b32470 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b31c0();
};

extern void (PmfOwner::*DAT_146592210)();

// stores a pointer to member
void FUN_142b32470()
{
    DAT_146592210 = &PmfOwner::FUN_1423b31c0;
}
}   // namespace f4m_142b32470

// @f4 0x142b324a0
namespace f4m_142b324a0 {
struct StaticDispatchReceiver_142b324a0State {};
struct StaticDispatchReceiver_142b324a0Target {};
class StaticDispatchReceiver_142b324a0 : public StaticDispatchReceiver_142b324a0State, public StaticDispatchReceiver_142b324a0Target {
public:
    void FUN_1423b68f0(void* event);
};

extern void (StaticDispatchReceiver_142b324a0::*DAT_146592310)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b324a0() {
    DAT_146592310 = &StaticDispatchReceiver_142b324a0::FUN_1423b68f0;
}
}   // namespace f4m_142b324a0

// @f4 0x142b324d0
namespace f4m_142b324d0 {
struct StaticDispatchReceiver_142b324d0State {};
struct StaticDispatchReceiver_142b324d0Target {};
class StaticDispatchReceiver_142b324d0 : public StaticDispatchReceiver_142b324d0State, public StaticDispatchReceiver_142b324d0Target {
public:
    void FUN_1423b6920(void* event);
};

extern void (StaticDispatchReceiver_142b324d0::*DAT_146592330)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b324d0() {
    DAT_146592330 = &StaticDispatchReceiver_142b324d0::FUN_1423b6920;
}
}   // namespace f4m_142b324d0

// @f4 0x142b32500
namespace f4m_142b32500 {
struct StaticDispatchReceiver_142b32500State {};
struct StaticDispatchReceiver_142b32500Target {};
class StaticDispatchReceiver_142b32500 : public StaticDispatchReceiver_142b32500State, public StaticDispatchReceiver_142b32500Target {
public:
    void FUN_1423b6950(void* event);
};

extern void (StaticDispatchReceiver_142b32500::*DAT_146592350)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32500() {
    DAT_146592350 = &StaticDispatchReceiver_142b32500::FUN_1423b6950;
}
}   // namespace f4m_142b32500

// @f4 0x142b32530
namespace f4m_142b32530 {
struct StaticDispatchReceiver_142b32530State {};
struct StaticDispatchReceiver_142b32530Target {};
class StaticDispatchReceiver_142b32530 : public StaticDispatchReceiver_142b32530State, public StaticDispatchReceiver_142b32530Target {
public:
    void FUN_1423b69b0(void* event);
};

extern void (StaticDispatchReceiver_142b32530::*DAT_146592370)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32530() {
    DAT_146592370 = &StaticDispatchReceiver_142b32530::FUN_1423b69b0;
}
}   // namespace f4m_142b32530

// @f4 0x142b32560
namespace f4m_142b32560 {
struct StaticDispatchReceiver_142b32560State {};
struct StaticDispatchReceiver_142b32560Target {};
class StaticDispatchReceiver_142b32560 : public StaticDispatchReceiver_142b32560State, public StaticDispatchReceiver_142b32560Target {
public:
    void FUN_1423b7b40(void* event);
};

extern void (StaticDispatchReceiver_142b32560::*DAT_146592390)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32560() {
    DAT_146592390 = &StaticDispatchReceiver_142b32560::FUN_1423b7b40;
}
}   // namespace f4m_142b32560

// @f4 0x142b32590
namespace f4m_142b32590 {
struct StaticDispatchReceiver_142b32590State {};
struct StaticDispatchReceiver_142b32590Target {};
class StaticDispatchReceiver_142b32590 : public StaticDispatchReceiver_142b32590State, public StaticDispatchReceiver_142b32590Target {
public:
    void FUN_1423b8010(void* event);
};

extern void (StaticDispatchReceiver_142b32590::*DAT_1465923b0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32590() {
    DAT_1465923b0 = &StaticDispatchReceiver_142b32590::FUN_1423b8010;
}
}   // namespace f4m_142b32590

// @f4 0x142b325c0
namespace f4m_142b325c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8520();
};

extern void (PmfOwner::*DAT_1465923d0)();

// stores a pointer to member
void FUN_142b325c0()
{
    DAT_1465923d0 = &PmfOwner::FUN_1423b8520;
}
}   // namespace f4m_142b325c0

// @f4 0x142b325f0
namespace f4m_142b325f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b85b0();
};

extern void (PmfOwner::*DAT_1465923f0)();

// stores a pointer to member
void FUN_142b325f0()
{
    DAT_1465923f0 = &PmfOwner::FUN_1423b85b0;
}
}   // namespace f4m_142b325f0

// @f4 0x142b32620
namespace f4m_142b32620 {
struct StaticDispatchReceiver_142b32620State {};
struct StaticDispatchReceiver_142b32620Target {};
class StaticDispatchReceiver_142b32620 : public StaticDispatchReceiver_142b32620State, public StaticDispatchReceiver_142b32620Target {
public:
    void FUN_1423b8b50(void* event);
};

extern void (StaticDispatchReceiver_142b32620::*DAT_146592410)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32620() {
    DAT_146592410 = &StaticDispatchReceiver_142b32620::FUN_1423b8b50;
}
}   // namespace f4m_142b32620

// @f4 0x142b32650
namespace f4m_142b32650 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8b80();
};

extern void (PmfOwner::*DAT_146592430)();

// stores a pointer to member
void FUN_142b32650()
{
    DAT_146592430 = &PmfOwner::FUN_1423b8b80;
}
}   // namespace f4m_142b32650

// @f4 0x142b32680
namespace f4m_142b32680 {
struct StaticDispatchReceiver_142b32680State {};
struct StaticDispatchReceiver_142b32680Target {};
class StaticDispatchReceiver_142b32680 : public StaticDispatchReceiver_142b32680State, public StaticDispatchReceiver_142b32680Target {
public:
    void FUN_1423b6890(void* event);
};

extern void (StaticDispatchReceiver_142b32680::*DAT_1465922d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32680() {
    DAT_1465922d0 = &StaticDispatchReceiver_142b32680::FUN_1423b6890;
}
}   // namespace f4m_142b32680

// @f4 0x142b326b0
namespace f4m_142b326b0 {
struct StaticDispatchReceiver_142b326b0State {};
struct StaticDispatchReceiver_142b326b0Target {};
class StaticDispatchReceiver_142b326b0 : public StaticDispatchReceiver_142b326b0State, public StaticDispatchReceiver_142b326b0Target {
public:
    void FUN_1423b68c0(void* event);
};

extern void (StaticDispatchReceiver_142b326b0::*DAT_1465922f0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b326b0() {
    DAT_1465922f0 = &StaticDispatchReceiver_142b326b0::FUN_1423b68c0;
}
}   // namespace f4m_142b326b0

// @f4 0x142b326e0
namespace f4m_142b326e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b3810();
};

extern void (PmfOwner::*DAT_146592450)();

// stores a pointer to member
void FUN_142b326e0()
{
    DAT_146592450 = &PmfOwner::FUN_1423b3810;
}
}   // namespace f4m_142b326e0

// @f4 0x142b32710
namespace f4m_142b32710 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7320();
};

extern void (PmfOwner::*DAT_146591c50)();

// stores a pointer to member
void FUN_142b32710()
{
    DAT_146591c50 = &PmfOwner::FUN_1423b7320;
}
}   // namespace f4m_142b32710

// @f4 0x142b32740
namespace f4m_142b32740 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b3bd0();
};

extern void (PmfOwner::*DAT_146591c40)();

// stores a pointer to member
void FUN_142b32740()
{
    DAT_146591c40 = &PmfOwner::FUN_1423b3bd0;
}
}   // namespace f4m_142b32740

// @f4 0x142b32770
namespace f4m_142b32770 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b6720();
};

extern void (PmfOwner::*DAT_146591c30)();

// stores a pointer to member
void FUN_142b32770()
{
    DAT_146591c30 = &PmfOwner::FUN_1423b6720;
}
}   // namespace f4m_142b32770

// @f4 0x142b327a0
namespace f4m_142b327a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4ee0();
};

extern void (PmfOwner::*DAT_146591c90)();

// stores a pointer to member
void FUN_142b327a0()
{
    DAT_146591c90 = &PmfOwner::FUN_1423b4ee0;
}
}   // namespace f4m_142b327a0

// @f4 0x142b327d0
namespace f4m_142b327d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b6b80();
};

extern void (PmfOwner::*DAT_146591ca0)();

// stores a pointer to member
void FUN_142b327d0()
{
    DAT_146591ca0 = &PmfOwner::FUN_1423b6b80;
}
}   // namespace f4m_142b327d0

// @f4 0x142b32800
namespace f4m_142b32800 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8900();
};

extern void (PmfOwner::*DAT_146591cc0)();

// stores a pointer to member
void FUN_142b32800()
{
    DAT_146591cc0 = &PmfOwner::FUN_1423b8900;
}
}   // namespace f4m_142b32800

// @f4 0x142b32830
namespace f4m_142b32830 {
struct StaticDispatchReceiver_142b32830State {};
struct StaticDispatchReceiver_142b32830Target {};
class StaticDispatchReceiver_142b32830 : public StaticDispatchReceiver_142b32830State, public StaticDispatchReceiver_142b32830Target {
public:
    void FUN_1423b3250(void* event);
};

extern void (StaticDispatchReceiver_142b32830::*DAT_146591ce0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32830() {
    DAT_146591ce0 = &StaticDispatchReceiver_142b32830::FUN_1423b3250;
}
}   // namespace f4m_142b32830

// @f4 0x142b32860
namespace f4m_142b32860 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b3300();
};

extern void (PmfOwner::*DAT_146591d00)();

// stores a pointer to member
void FUN_142b32860()
{
    DAT_146591d00 = &PmfOwner::FUN_1423b3300;
}
}   // namespace f4m_142b32860

// @f4 0x142b32890
namespace f4m_142b32890 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b34a0();
};

extern void (PmfOwner::*DAT_146591d20)();

// stores a pointer to member
void FUN_142b32890()
{
    DAT_146591d20 = &PmfOwner::FUN_1423b34a0;
}
}   // namespace f4m_142b32890

// @f4 0x142b328c0
namespace f4m_142b328c0 {
struct StaticDispatchReceiver_142b328c0State {};
struct StaticDispatchReceiver_142b328c0Target {};
class StaticDispatchReceiver_142b328c0 : public StaticDispatchReceiver_142b328c0State, public StaticDispatchReceiver_142b328c0Target {
public:
    void FUN_1423b36d0(void* event);
};

extern void (StaticDispatchReceiver_142b328c0::*DAT_146591d40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b328c0() {
    DAT_146591d40 = &StaticDispatchReceiver_142b328c0::FUN_1423b36d0;
}
}   // namespace f4m_142b328c0

// @f4 0x142b328f0
namespace f4m_142b328f0 {
struct StaticDispatchReceiver_142b328f0State {};
struct StaticDispatchReceiver_142b328f0Target {};
class StaticDispatchReceiver_142b328f0 : public StaticDispatchReceiver_142b328f0State, public StaticDispatchReceiver_142b328f0Target {
public:
    void FUN_1423b36a0(void* event);
};

extern void (StaticDispatchReceiver_142b328f0::*DAT_146591d60)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b328f0() {
    DAT_146591d60 = &StaticDispatchReceiver_142b328f0::FUN_1423b36a0;
}
}   // namespace f4m_142b328f0

// @f4 0x142b32920
namespace f4m_142b32920 {
struct StaticDispatchReceiver_142b32920State {};
struct StaticDispatchReceiver_142b32920Target {};
class StaticDispatchReceiver_142b32920 : public StaticDispatchReceiver_142b32920State, public StaticDispatchReceiver_142b32920Target {
public:
    void FUN_1423b3890(void* event);
};

extern void (StaticDispatchReceiver_142b32920::*DAT_146591de0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32920() {
    DAT_146591de0 = &StaticDispatchReceiver_142b32920::FUN_1423b3890;
}
}   // namespace f4m_142b32920

// @f4 0x142b32950
namespace f4m_142b32950 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b39d0();
};

extern void (PmfOwner::*DAT_146591e10)();

// stores a pointer to member
void FUN_142b32950()
{
    DAT_146591e10 = &PmfOwner::FUN_1423b39d0;
}
}   // namespace f4m_142b32950

// @f4 0x142b32980
namespace f4m_142b32980 {
struct StaticDispatchReceiver_142b32980State {};
struct StaticDispatchReceiver_142b32980Target {};
class StaticDispatchReceiver_142b32980 : public StaticDispatchReceiver_142b32980State, public StaticDispatchReceiver_142b32980Target {
public:
    void FUN_1423b3b30(void* event);
};

extern void (StaticDispatchReceiver_142b32980::*DAT_146591e30)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32980() {
    DAT_146591e30 = &StaticDispatchReceiver_142b32980::FUN_1423b3b30;
}
}   // namespace f4m_142b32980

// @f4 0x142b329b0
namespace f4m_142b329b0 {
struct StaticDispatchReceiver_142b329b0State {};
struct StaticDispatchReceiver_142b329b0Target {};
class StaticDispatchReceiver_142b329b0 : public StaticDispatchReceiver_142b329b0State, public StaticDispatchReceiver_142b329b0Target {
public:
    void FUN_1423b3bb0(void* event);
};

extern void (StaticDispatchReceiver_142b329b0::*DAT_146591e50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b329b0() {
    DAT_146591e50 = &StaticDispatchReceiver_142b329b0::FUN_1423b3bb0;
}
}   // namespace f4m_142b329b0

// @f4 0x142b329e0
namespace f4m_142b329e0 {
struct StaticDispatchReceiver_142b329e0State {};
struct StaticDispatchReceiver_142b329e0Target {};
class StaticDispatchReceiver_142b329e0 : public StaticDispatchReceiver_142b329e0State, public StaticDispatchReceiver_142b329e0Target {
public:
    void FUN_1423b66f0(void* event);
};

extern void (StaticDispatchReceiver_142b329e0::*DAT_146591e70)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b329e0() {
    DAT_146591e70 = &StaticDispatchReceiver_142b329e0::FUN_1423b66f0;
}
}   // namespace f4m_142b329e0

// @f4 0x142b32a10
namespace f4m_142b32a10 {
struct StaticDispatchReceiver_142b32a10State {};
struct StaticDispatchReceiver_142b32a10Target {};
class StaticDispatchReceiver_142b32a10 : public StaticDispatchReceiver_142b32a10State, public StaticDispatchReceiver_142b32a10Target {
public:
    void FUN_1423b6870(void* event);
};

extern void (StaticDispatchReceiver_142b32a10::*DAT_146591e90)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32a10() {
    DAT_146591e90 = &StaticDispatchReceiver_142b32a10::FUN_1423b6870;
}
}   // namespace f4m_142b32a10

// @f4 0x142b32a40
namespace f4m_142b32a40 {
struct StaticDispatchReceiver_142b32a40State {};
struct StaticDispatchReceiver_142b32a40Target {};
class StaticDispatchReceiver_142b32a40 : public StaticDispatchReceiver_142b32a40State, public StaticDispatchReceiver_142b32a40Target {
public:
    void FUN_1423b6a00(void* event);
};

extern void (StaticDispatchReceiver_142b32a40::*DAT_146591ec0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32a40() {
    DAT_146591ec0 = &StaticDispatchReceiver_142b32a40::FUN_1423b6a00;
}
}   // namespace f4m_142b32a40

// @f4 0x142b32a70
namespace f4m_142b32a70 {
struct StaticDispatchReceiver_142b32a70State {};
struct StaticDispatchReceiver_142b32a70Target {};
class StaticDispatchReceiver_142b32a70 : public StaticDispatchReceiver_142b32a70State, public StaticDispatchReceiver_142b32a70Target {
public:
    void FUN_1423b6ab0(void* event);
};

extern void (StaticDispatchReceiver_142b32a70::*DAT_146591f00)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32a70() {
    DAT_146591f00 = &StaticDispatchReceiver_142b32a70::FUN_1423b6ab0;
}
}   // namespace f4m_142b32a70

// @f4 0x142b32aa0
namespace f4m_142b32aa0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b6af0();
};

extern void (PmfOwner::*DAT_146591f20)();

// stores a pointer to member
void FUN_142b32aa0()
{
    DAT_146591f20 = &PmfOwner::FUN_1423b6af0;
}
}   // namespace f4m_142b32aa0

// @f4 0x142b32ad0
namespace f4m_142b32ad0 {
struct StaticDispatchReceiver_142b32ad0State {};
struct StaticDispatchReceiver_142b32ad0Target {};
class StaticDispatchReceiver_142b32ad0 : public StaticDispatchReceiver_142b32ad0State, public StaticDispatchReceiver_142b32ad0Target {
public:
    void FUN_1423b7b20(void* event);
};

extern void (StaticDispatchReceiver_142b32ad0::*DAT_146591f50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32ad0() {
    DAT_146591f50 = &StaticDispatchReceiver_142b32ad0::FUN_1423b7b20;
}
}   // namespace f4m_142b32ad0

// @f4 0x142b32b00
namespace f4m_142b32b00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7bb0();
};

extern void (PmfOwner::*DAT_146591f70)();

// stores a pointer to member
void FUN_142b32b00()
{
    DAT_146591f70 = &PmfOwner::FUN_1423b7bb0;
}
}   // namespace f4m_142b32b00

// @f4 0x142b32b30
namespace f4m_142b32b30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7c30();
};

extern void (PmfOwner::*DAT_146591f90)();

// stores a pointer to member
void FUN_142b32b30()
{
    DAT_146591f90 = &PmfOwner::FUN_1423b7c30;
}
}   // namespace f4m_142b32b30

// @f4 0x142b32b60
namespace f4m_142b32b60 {
struct StaticDispatchReceiver_142b32b60State {};
struct StaticDispatchReceiver_142b32b60Target {};
class StaticDispatchReceiver_142b32b60 : public StaticDispatchReceiver_142b32b60State, public StaticDispatchReceiver_142b32b60Target {
public:
    void FUN_1423b7c90(void* event);
};

extern void (StaticDispatchReceiver_142b32b60::*DAT_146591fb0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32b60() {
    DAT_146591fb0 = &StaticDispatchReceiver_142b32b60::FUN_1423b7c90;
}
}   // namespace f4m_142b32b60

// @f4 0x142b32b90
namespace f4m_142b32b90 {
struct StaticDispatchReceiver_142b32b90State {};
struct StaticDispatchReceiver_142b32b90Target {};
class StaticDispatchReceiver_142b32b90 : public StaticDispatchReceiver_142b32b90State, public StaticDispatchReceiver_142b32b90Target {
public:
    void FUN_1423b7fe0(void* event);
};

extern void (StaticDispatchReceiver_142b32b90::*DAT_146591ff0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32b90() {
    DAT_146591ff0 = &StaticDispatchReceiver_142b32b90::FUN_1423b7fe0;
}
}   // namespace f4m_142b32b90

// @f4 0x142b32bc0
namespace f4m_142b32bc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b83b0();
};

extern void (PmfOwner::*DAT_146592010)();

// stores a pointer to member
void FUN_142b32bc0()
{
    DAT_146592010 = &PmfOwner::FUN_1423b83b0;
}
}   // namespace f4m_142b32bc0

// @f4 0x142b32bf0
namespace f4m_142b32bf0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8800();
};

extern void (PmfOwner::*DAT_146592030)();

// stores a pointer to member
void FUN_142b32bf0()
{
    DAT_146592030 = &PmfOwner::FUN_1423b8800;
}
}   // namespace f4m_142b32bf0

// @f4 0x142b32c20
namespace f4m_142b32c20 {
struct StaticDispatchReceiver_142b32c20State {};
struct StaticDispatchReceiver_142b32c20Target {};
class StaticDispatchReceiver_142b32c20 : public StaticDispatchReceiver_142b32c20State, public StaticDispatchReceiver_142b32c20Target {
public:
    void FUN_1423b8640(void* event);
};

extern void (StaticDispatchReceiver_142b32c20::*DAT_146592050)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32c20() {
    DAT_146592050 = &StaticDispatchReceiver_142b32c20::FUN_1423b8640;
}
}   // namespace f4m_142b32c20

// @f4 0x142b32c50
namespace f4m_142b32c50 {
struct StaticDispatchReceiver_142b32c50State {};
struct StaticDispatchReceiver_142b32c50Target {};
class StaticDispatchReceiver_142b32c50 : public StaticDispatchReceiver_142b32c50State, public StaticDispatchReceiver_142b32c50Target {
public:
    void FUN_1423b88b0(void* event);
};

extern void (StaticDispatchReceiver_142b32c50::*DAT_146592090)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32c50() {
    DAT_146592090 = &StaticDispatchReceiver_142b32c50::FUN_1423b88b0;
}
}   // namespace f4m_142b32c50

// @f4 0x142b32c80
namespace f4m_142b32c80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8a80();
};

extern void (PmfOwner::*DAT_1465920b0)();

// stores a pointer to member
void FUN_142b32c80()
{
    DAT_1465920b0 = &PmfOwner::FUN_1423b8a80;
}
}   // namespace f4m_142b32c80

// @f4 0x142b32cb0
namespace f4m_142b32cb0 {
struct StaticDispatchReceiver_142b32cb0State {};
struct StaticDispatchReceiver_142b32cb0Target {};
class StaticDispatchReceiver_142b32cb0 : public StaticDispatchReceiver_142b32cb0State, public StaticDispatchReceiver_142b32cb0Target {
public:
    void FUN_1423b8c10(void* event);
};

extern void (StaticDispatchReceiver_142b32cb0::*DAT_1465920d0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32cb0() {
    DAT_1465920d0 = &StaticDispatchReceiver_142b32cb0::FUN_1423b8c10;
}
}   // namespace f4m_142b32cb0

// @f4 0x142b32ce0
namespace f4m_142b32ce0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b8c90();
};

extern void (PmfOwner::*DAT_1465920f0)();

// stores a pointer to member
void FUN_142b32ce0()
{
    DAT_1465920f0 = &PmfOwner::FUN_1423b8c90;
}
}   // namespace f4m_142b32ce0

// @f4 0x142b32d10
namespace f4m_142b32d10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b3380();
};

extern void (PmfOwner::*DAT_146592100)();

// stores a pointer to member
void FUN_142b32d10()
{
    DAT_146592100 = &PmfOwner::FUN_1423b3380;
}
}   // namespace f4m_142b32d10

// @f4 0x142b32d40
namespace f4m_142b32d40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4520();
};

extern void (PmfOwner::*DAT_146592110)();

// stores a pointer to member
void FUN_142b32d40()
{
    DAT_146592110 = &PmfOwner::FUN_1423b4520;
}
}   // namespace f4m_142b32d40

// @f4 0x142b32d70
namespace f4m_142b32d70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4780();
};

extern void (PmfOwner::*DAT_146592130)();

// stores a pointer to member
void FUN_142b32d70()
{
    DAT_146592130 = &PmfOwner::FUN_1423b4780;
}
}   // namespace f4m_142b32d70

// @f4 0x142b32da0
namespace f4m_142b32da0 {
struct StaticDispatchReceiver_142b32da0State {};
struct StaticDispatchReceiver_142b32da0Target {};
class StaticDispatchReceiver_142b32da0 : public StaticDispatchReceiver_142b32da0State, public StaticDispatchReceiver_142b32da0Target {
public:
    void FUN_1423b4800(void* event);
};

extern void (StaticDispatchReceiver_142b32da0::*DAT_146592140)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32da0() {
    DAT_146592140 = &StaticDispatchReceiver_142b32da0::FUN_1423b4800;
}
}   // namespace f4m_142b32da0

// @f4 0x142b32dd0
namespace f4m_142b32dd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4880();
};

extern void (PmfOwner::*DAT_146592160)();

// stores a pointer to member
void FUN_142b32dd0()
{
    DAT_146592160 = &PmfOwner::FUN_1423b4880;
}
}   // namespace f4m_142b32dd0

// @f4 0x142b32e00
namespace f4m_142b32e00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b48c0();
};

extern void (PmfOwner::*DAT_146592170)();

// stores a pointer to member
void FUN_142b32e00()
{
    DAT_146592170 = &PmfOwner::FUN_1423b48c0;
}
}   // namespace f4m_142b32e00

// @f4 0x142b32e30
namespace f4m_142b32e30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4930();
};

extern void (PmfOwner::*DAT_146592180)();

// stores a pointer to member
void FUN_142b32e30()
{
    DAT_146592180 = &PmfOwner::FUN_1423b4930;
}
}   // namespace f4m_142b32e30

// @f4 0x142b32e60
namespace f4m_142b32e60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4c40();
};

extern void (PmfOwner::*DAT_146592190)();

// stores a pointer to member
void FUN_142b32e60()
{
    DAT_146592190 = &PmfOwner::FUN_1423b4c40;
}
}   // namespace f4m_142b32e60

// @f4 0x142b32e90
namespace f4m_142b32e90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4c80();
};

extern void (PmfOwner::*DAT_1465921a0)();

// stores a pointer to member
void FUN_142b32e90()
{
    DAT_1465921a0 = &PmfOwner::FUN_1423b4c80;
}
}   // namespace f4m_142b32e90

// @f4 0x142b32ec0
namespace f4m_142b32ec0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b4dd0();
};

extern void (PmfOwner::*DAT_1465921b0)();

// stores a pointer to member
void FUN_142b32ec0()
{
    DAT_1465921b0 = &PmfOwner::FUN_1423b4dd0;
}
}   // namespace f4m_142b32ec0

// @f4 0x142b32ef0
namespace f4m_142b32ef0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void FUN_1423b7500();
};

extern void (PmfOwner::*DAT_1465921d0)();

// stores a pointer to member
void FUN_142b32ef0()
{
    DAT_1465921d0 = &PmfOwner::FUN_1423b7500;
}
}   // namespace f4m_142b32ef0

// @f4 0x142b32f20
namespace f4m_142b32f20 {
struct StaticDispatchReceiver_142b32f20State {};
struct StaticDispatchReceiver_142b32f20Target {};
class StaticDispatchReceiver_142b32f20 : public StaticDispatchReceiver_142b32f20State, public StaticDispatchReceiver_142b32f20Target {
public:
    void FUN_1423b3780(void* event);
};

extern void (StaticDispatchReceiver_142b32f20::*DAT_146591d80)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32f20() {
    DAT_146591d80 = &StaticDispatchReceiver_142b32f20::FUN_1423b3780;
}
}   // namespace f4m_142b32f20

// @f4 0x142b32f50
namespace f4m_142b32f50 {
struct StaticDispatchReceiver_142b32f50State {};
struct StaticDispatchReceiver_142b32f50Target {};
class StaticDispatchReceiver_142b32f50 : public StaticDispatchReceiver_142b32f50State, public StaticDispatchReceiver_142b32f50Target {
public:
    void FUN_1423b3750(void* event);
};

extern void (StaticDispatchReceiver_142b32f50::*DAT_146591da0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32f50() {
    DAT_146591da0 = &StaticDispatchReceiver_142b32f50::FUN_1423b3750;
}
}   // namespace f4m_142b32f50

// @f4 0x142b32f80
namespace f4m_142b32f80 {
struct StaticDispatchReceiver_142b32f80State {};
struct StaticDispatchReceiver_142b32f80Target {};
class StaticDispatchReceiver_142b32f80 : public StaticDispatchReceiver_142b32f80State, public StaticDispatchReceiver_142b32f80Target {
public:
    void FUN_1423b3220(void* event);
};

extern void (StaticDispatchReceiver_142b32f80::*DAT_146592220)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32f80() {
    DAT_146592220 = &StaticDispatchReceiver_142b32f80::FUN_1423b3220;
}
}   // namespace f4m_142b32f80

// @f4 0x142b32fb0
namespace f4m_142b32fb0 {
struct StaticDispatchReceiver_142b32fb0State {};
struct StaticDispatchReceiver_142b32fb0Target {};
class StaticDispatchReceiver_142b32fb0 : public StaticDispatchReceiver_142b32fb0State, public StaticDispatchReceiver_142b32fb0Target {
public:
    void FUN_1423b36f0(void* event);
};

extern void (StaticDispatchReceiver_142b32fb0::*DAT_146592240)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32fb0() {
    DAT_146592240 = &StaticDispatchReceiver_142b32fb0::FUN_1423b36f0;
}
}   // namespace f4m_142b32fb0

// @f4 0x142b32fe0
namespace f4m_142b32fe0 {
struct StaticDispatchReceiver_142b32fe0State {};
struct StaticDispatchReceiver_142b32fe0Target {};
class StaticDispatchReceiver_142b32fe0 : public StaticDispatchReceiver_142b32fe0State, public StaticDispatchReceiver_142b32fe0Target {
public:
    void FUN_1423b3720(void* event);
};

extern void (StaticDispatchReceiver_142b32fe0::*DAT_146592260)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void FUN_142b32fe0() {
    DAT_146592260 = &StaticDispatchReceiver_142b32fe0::FUN_1423b3720;
}
}   // namespace f4m_142b32fe0
