// src/f4staging/f4blk_142ab0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142ab8000
namespace f4m_142ab8000 {
extern float DAT_1437b50e8;
extern float DAT_145ad7414;

// Derives one global setting from another at startup.
void FUN_142ab8000()
{
    DAT_145ad7414 = 1.0f / DAT_1437b50e8;
}
}   // namespace f4m_142ab8000

// @f4 0x142ab8020
namespace f4m_142ab8020 {
extern float DAT_145ad740c;
extern float DAT_145ad7410;

void FUN_142ab8020()
{
    DAT_145ad7410 = DAT_145ad740c;
}
}   // namespace f4m_142ab8020

// @f4 0x142ab8040
namespace f4m_142ab8040 {
extern float DAT_145ad7400;
extern float DAT_145ad7404;

void FUN_142ab8040()
{
    DAT_145ad7404 = DAT_145ad7400;
}
}   // namespace f4m_142ab8040

// @f4 0x142ab8060
namespace f4m_142ab8060 {
extern float DAT_145ad7400;
extern float DAT_145ad7408;

void FUN_142ab8060()
{
    DAT_145ad7408 = DAT_145ad7400;
}
}   // namespace f4m_142ab8060

// @f4 0x142ab8080
namespace f4m_142ab8080 {
struct GlobalObject;
extern GlobalObject DAT_145ad7430;
void FUN_141016e50(GlobalObject* object);
void FUN_142bea120();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab8080()
{
    FUN_141016e50(&DAT_145ad7430);
    return FUN_142936bcc(FUN_142bea120);
}
}   // namespace f4m_142ab8080

// @f4 0x142ab80a0
namespace f4m_142ab80a0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7420;
void FUN_141016f40(GlobalObject* object);
void FUN_142bea130();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab80a0()
{
    FUN_141016f40(&DAT_145ad7420);
    return FUN_142936bcc(FUN_142bea130);
}
}   // namespace f4m_142ab80a0

// @f4 0x142ab80c0
namespace f4m_142ab80c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7438;
void FUN_141017030(GlobalObject* object);
void FUN_142bea140();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab80c0()
{
    FUN_141017030(&DAT_145ad7438);
    return FUN_142936bcc(FUN_142bea140);
}
}   // namespace f4m_142ab80c0

// @f4 0x142ab80e0
namespace f4m_142ab80e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7428;
void FUN_141017120(GlobalObject* object);
void FUN_142bea150();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab80e0()
{
    FUN_141017120(&DAT_145ad7428);
    return FUN_142936bcc(FUN_142bea150);
}
}   // namespace f4m_142ab80e0

// @f4 0x142ab8100
namespace f4m_142ab8100 {
struct GlobalObject;
extern GlobalObject DAT_145ad7440;
void FUN_141017210(GlobalObject* object);
void FUN_142bea160();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab8100()
{
    FUN_141017210(&DAT_145ad7440);
    return FUN_142936bcc(FUN_142bea160);
}
}   // namespace f4m_142ab8100

// @f4 0x142ab8120
namespace f4m_142ab8120 {
struct GlobalObject;
extern GlobalObject DAT_145ad7448;
void FUN_141017300(GlobalObject* object);
void FUN_142bea170();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab8120()
{
    FUN_141017300(&DAT_145ad7448);
    return FUN_142936bcc(FUN_142bea170);
}
}   // namespace f4m_142ab8120

// @f4 0x142ab8140
namespace f4m_142ab8140 {
extern float DAT_145ad7414;
extern float DAT_145ad74b0;
extern float DAT_145ad74b4;
extern float DAT_145ad74b8;

void FUN_142ab8140()
{
	DAT_145ad74b0 = DAT_145ad7414;
	DAT_145ad74b4 = DAT_145ad7414;
	DAT_145ad74b8 = DAT_145ad7414;
}
}   // namespace f4m_142ab8140

// @f4 0x142ab8170
namespace f4m_142ab8170 {
extern float DAT_1437b50e8;
extern float DAT_145ad74a0;
extern float DAT_145ad74a4;
extern float DAT_145ad74a8;

void FUN_142ab8170()
{
	DAT_145ad74a0 = DAT_1437b50e8;
	DAT_145ad74a4 = DAT_1437b50e8;
	DAT_145ad74a8 = DAT_1437b50e8;
}
}   // namespace f4m_142ab8170

// @f4 0x142ab81a0
namespace f4m_142ab81a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea180();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab81a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea180);
}
}   // namespace f4m_142ab81a0

// @f4 0x142ab81d0
namespace f4m_142ab81d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab81d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab81d0

// @f4 0x142ab81e0
namespace f4m_142ab81e0 {
void FUN_142936bcc(void (*)());
void FUN_142bea1e0();

void FUN_142ab81e0()
{
    FUN_142936bcc(FUN_142bea1e0);
}
}   // namespace f4m_142ab81e0

// @f4 0x142ab81f0
namespace f4m_142ab81f0 {
void FUN_142936bcc(void (*)());
void FUN_142bea1f0();

void FUN_142ab81f0()
{
    FUN_142936bcc(FUN_142bea1f0);
}
}   // namespace f4m_142ab81f0

// @f4 0x142ab8200
namespace f4m_142ab8200 {
void FUN_142936bcc(void (*)());
void FUN_142bea200();

void FUN_142ab8200()
{
    FUN_142936bcc(FUN_142bea200);
}
}   // namespace f4m_142ab8200

// @f4 0x142ab8210
namespace f4m_142ab8210 {
void FUN_142936bcc(void (*)());
void FUN_142bea210();

void FUN_142ab8210()
{
    FUN_142936bcc(FUN_142bea210);
}
}   // namespace f4m_142ab8210

// @f4 0x142ab8220
namespace f4m_142ab8220 {
void FUN_142936bcc(void (*)());
void FUN_142bea220();

void FUN_142ab8220()
{
    FUN_142936bcc(FUN_142bea220);
}
}   // namespace f4m_142ab8220

// @f4 0x142ab8230
namespace f4m_142ab8230 {
void FUN_142936bcc(void (*)());
void FUN_142bea230();

void FUN_142ab8230()
{
    FUN_142936bcc(FUN_142bea230);
}
}   // namespace f4m_142ab8230

// @f4 0x142ab8240
namespace f4m_142ab8240 {
struct GlobalObject;
extern GlobalObject DAT_1438cd008;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bea240();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab8240()
{
    FUN_141b41ca0(&DAT_1438cd008);
    return FUN_142936bcc(FUN_142bea240);
}
}   // namespace f4m_142ab8240

// @f4 0x142ab8260
namespace f4m_142ab8260 {
struct GlobalObject;
extern GlobalObject DAT_1458cd050;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bea250();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142ab8260()
{
    FUN_141b41ca0(&DAT_1458cd050);
    return FUN_142936bcc(FUN_142bea250);
}
}   // namespace f4m_142ab8260

// @f4 0x142ab8280
namespace f4m_142ab8280 {
extern float DAT_145ad7540;
extern float DAT_145ad754c;

// Derives one global setting from another at startup.
void FUN_142ab8280()
{
    DAT_145ad754c = DAT_145ad7540 * 15.0f;
}
}   // namespace f4m_142ab8280

// @f4 0x142ab82a0
namespace f4m_142ab82a0 {
extern float DAT_1437b7bf4;
extern float DAT_145ad7540;

void FUN_142ab82a0()
{
    DAT_145ad7540 = DAT_1437b7bf4;
}
}   // namespace f4m_142ab82a0

// @f4 0x142ab82c0
namespace f4m_142ab82c0 {
extern float DAT_145ad7540;
extern float DAT_145ad7554;

// Derives one global setting from another at startup.
void FUN_142ab82c0()
{
    DAT_145ad7554 = DAT_145ad7540 * 360.0f;
}
}   // namespace f4m_142ab82c0

// @f4 0x142ab82e0
namespace f4m_142ab82e0 {
extern unsigned char DAT_145ad7558[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab82e0()
{
	FUN_1414a5bf0(DAT_145ad7558, 0);
}
}   // namespace f4m_142ab82e0

// @f4 0x142ab82f0
namespace f4m_142ab82f0 {
extern float DAT_1437b7c30;
extern float DAT_145ad7560;

// Derives one global setting from another at startup.
void FUN_142ab82f0()
{
    DAT_145ad7560 = 1.0f / DAT_1437b7c30;
}
}   // namespace f4m_142ab82f0

// @f4 0x142ab8310
namespace f4m_142ab8310 {
extern float DAT_145ad754c;
extern float DAT_145ad7550;

void FUN_142ab8310()
{
    DAT_145ad7550 = DAT_145ad754c;
}
}   // namespace f4m_142ab8310

// @f4 0x142ab8330
namespace f4m_142ab8330 {
extern float DAT_145ad754c;
extern float DAT_145ad7564;

void FUN_142ab8330()
{
    DAT_145ad7564 = DAT_145ad754c;
}
}   // namespace f4m_142ab8330

// @f4 0x142ab8350
namespace f4m_142ab8350 {
extern float DAT_145ad7540;
extern float DAT_145ad7544;

void FUN_142ab8350()
{
    DAT_145ad7544 = DAT_145ad7540;
}
}   // namespace f4m_142ab8350

// @f4 0x142ab8370
namespace f4m_142ab8370 {
extern float DAT_145ad7540;
extern float DAT_145ad7548;

void FUN_142ab8370()
{
    DAT_145ad7548 = DAT_145ad7540;
}
}   // namespace f4m_142ab8370

// @f4 0x142ab8390
namespace f4m_142ab8390 {
extern float DAT_145ad7560;
extern float DAT_145ad7580;
extern float DAT_145ad7584;
extern float DAT_145ad7588;

void FUN_142ab8390()
{
	DAT_145ad7580 = DAT_145ad7560;
	DAT_145ad7584 = DAT_145ad7560;
	DAT_145ad7588 = DAT_145ad7560;
}
}   // namespace f4m_142ab8390

// @f4 0x142ab83c0
namespace f4m_142ab83c0 {
extern float DAT_1437b7c30;
extern float DAT_145ad7570;
extern float DAT_145ad7574;
extern float DAT_145ad7578;

void FUN_142ab83c0()
{
	DAT_145ad7570 = DAT_1437b7c30;
	DAT_145ad7574 = DAT_1437b7c30;
	DAT_145ad7578 = DAT_1437b7c30;
}
}   // namespace f4m_142ab83c0

// @f4 0x142ab83f0
namespace f4m_142ab83f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea260();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab83f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea260);
}
}   // namespace f4m_142ab83f0

// @f4 0x142ab8420
namespace f4m_142ab8420 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab8420()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab8420

// @f4 0x142ab8430
namespace f4m_142ab8430 {
void FUN_142936bcc(void (*)());
void FUN_142bea2c0();

void FUN_142ab8430()
{
    FUN_142936bcc(FUN_142bea2c0);
}
}   // namespace f4m_142ab8430

// @f4 0x142ab8440
namespace f4m_142ab8440 {
void FUN_142936bcc(void (*)());
void FUN_142bea2d0();

void FUN_142ab8440()
{
    FUN_142936bcc(FUN_142bea2d0);
}
}   // namespace f4m_142ab8440

// @f4 0x142ab8450
namespace f4m_142ab8450 {
void FUN_142936bcc(void (*)());
void FUN_142bea2e0();

void FUN_142ab8450()
{
    FUN_142936bcc(FUN_142bea2e0);
}
}   // namespace f4m_142ab8450

// @f4 0x142ab8460
namespace f4m_142ab8460 {
void FUN_142936bcc(void (*)());
void FUN_142bea2f0();

void FUN_142ab8460()
{
    FUN_142936bcc(FUN_142bea2f0);
}
}   // namespace f4m_142ab8460

// @f4 0x142ab8470
namespace f4m_142ab8470 {
extern char DAT_142d5b890;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7610;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea300();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8470() {
    FUN_141001360(&DAT_145ad7610, &DAT_142d5b890);
    DAT_145ad7610.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7610);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea300);
}
}   // namespace f4m_142ab8470

// @f4 0x142ab84f0
namespace f4m_142ab84f0 {
extern char DAT_142d5b810;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75c0;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea310();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab84f0() {
    FUN_141001360(&DAT_145ad75c0, &DAT_142d5b810);
    DAT_145ad75c0.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad75c0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea310);
}
}   // namespace f4m_142ab84f0

// @f4 0x142ab8570
namespace f4m_142ab8570 {
extern char DAT_142d5b858;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75f0;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea320();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8570() {
    FUN_141001360(&DAT_145ad75f0, &DAT_142d5b858);
    DAT_145ad75f0.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad75f0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea320);
}
}   // namespace f4m_142ab8570

// @f4 0x142ab85f0
namespace f4m_142ab85f0 {
extern char DAT_142d5b840;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75e0;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea330();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab85f0() {
    FUN_141001360(&DAT_145ad75e0, &DAT_142d5b840);
    DAT_145ad75e0.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad75e0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea330);
}
}   // namespace f4m_142ab85f0

// @f4 0x142ab8670
namespace f4m_142ab8670 {
extern char DAT_142d5b828;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75d0;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea340();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8670() {
    FUN_141001360(&DAT_145ad75d0, &DAT_142d5b828);
    DAT_145ad75d0.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad75d0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea340);
}
}   // namespace f4m_142ab8670

// @f4 0x142ab86f0
namespace f4m_142ab86f0 {
extern char DAT_142d5b8a8;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7620;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea350();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab86f0() {
    FUN_141001360(&DAT_145ad7620, &DAT_142d5b8a8);
    DAT_145ad7620.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7620);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea350);
}
}   // namespace f4m_142ab86f0

// @f4 0x142ab8770
namespace f4m_142ab8770 {
extern char DAT_142d5b8e0;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7640;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea360();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8770() {
    FUN_141001360(&DAT_145ad7640, &DAT_142d5b8e0);
    DAT_145ad7640.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7640);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea360);
}
}   // namespace f4m_142ab8770

// @f4 0x142ab87f0
namespace f4m_142ab87f0 {
class AITimer;

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public: // members
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // per-thread allocation context
extern uint8_t DAT_145ad7630[];                     // the DialogueRequestSupportTimer key
void FUN_141001360(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* FUN_14088d9d0();       // returns the key registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, void* key);
void FUN_142bea370();                               // destroys the key at exit
int FUN_142936bcc(void (*func)());

// src: STRING "DialogueRequestSupportTimer" (dynamic initializer of the combat blackboard key)
int InitDialogueRequestSupportTimerKey()
{
    FUN_141001360(DAT_145ad7630, "DialogueRequestSupportTimer");
    new (DAT_145ad7630) CombatBlackboardKey<AITimer>;
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), DAT_145ad7630);
    DAT_146a8c9c0 = savedContext;
    return FUN_142936bcc(FUN_142bea370);
}
}   // namespace f4m_142ab87f0

// @f4 0x142ab8870
namespace f4m_142ab8870 {
extern char DAT_142d5b878;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7600;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea380();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8870() {
    FUN_141001360(&DAT_145ad7600, &DAT_142d5b878);
    DAT_145ad7600.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7600);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea380);
}
}   // namespace f4m_142ab8870

// @f4 0x142ab88f0
namespace f4m_142ab88f0 {
extern float DAT_145ad759c;
extern float DAT_145ad7598;

// Derives one global setting from another at startup.
void FUN_142ab88f0()
{
    DAT_145ad7598 = DAT_145ad759c * 15.0f;
}
}   // namespace f4m_142ab88f0

// @f4 0x142ab8910
namespace f4m_142ab8910 {
extern float DAT_1437b8380;
extern float DAT_145ad759c;

void FUN_142ab8910()
{
    DAT_145ad759c = DAT_1437b8380;
}
}   // namespace f4m_142ab8910

// @f4 0x142ab8930
namespace f4m_142ab8930 {
extern char DAT_142d5b968;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7680;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea390();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8930() {
    FUN_141001360(&DAT_145ad7680, &DAT_142d5b968);
    DAT_145ad7680.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7680);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea390);
}
}   // namespace f4m_142ab8930

// @f4 0x142ab89b0
namespace f4m_142ab89b0 {
extern char DAT_142d5b900;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7650;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea3a0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab89b0() {
    FUN_141001360(&DAT_145ad7650, &DAT_142d5b900);
    DAT_145ad7650.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7650);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea3a0);
}
}   // namespace f4m_142ab89b0

// @f4 0x142ab8a30
namespace f4m_142ab8a30 {
extern char DAT_142d5b920;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7660;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea3b0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8a30() {
    FUN_141001360(&DAT_145ad7660, &DAT_142d5b920);
    DAT_145ad7660.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7660);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea3b0);
}
}   // namespace f4m_142ab8a30

// @f4 0x142ab8ab0
namespace f4m_142ab8ab0 {
extern char DAT_142d5b940;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7670;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea3c0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8ab0() {
    FUN_141001360(&DAT_145ad7670, &DAT_142d5b940);
    DAT_145ad7670.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7670);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea3c0);
}
}   // namespace f4m_142ab8ab0

// @f4 0x142ab8b30
namespace f4m_142ab8b30 {
extern unsigned char DAT_145ad75a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab8b30()
{
	FUN_1414a5bf0(DAT_145ad75a8, 0);
}
}   // namespace f4m_142ab8b30

// @f4 0x142ab8c00
namespace f4m_142ab8c00 {
extern float DAT_1437b83b4;
extern float DAT_145ad75b8;

// Derives one global setting from another at startup.
void FUN_142ab8c00()
{
    DAT_145ad75b8 = 1.0f / DAT_1437b83b4;
}
}   // namespace f4m_142ab8c00

// @f4 0x142ab8c20
namespace f4m_142ab8c20 {
extern float DAT_145ad7598;
extern float DAT_145ad75b4;

void FUN_142ab8c20()
{
    DAT_145ad75b4 = DAT_145ad7598;
}
}   // namespace f4m_142ab8c20

// @f4 0x142ab8c40
namespace f4m_142ab8c40 {
extern float DAT_145ad7598;
extern float DAT_145ad75a0;

void FUN_142ab8c40()
{
    DAT_145ad75a0 = DAT_145ad7598;
}
}   // namespace f4m_142ab8c40

// @f4 0x142ab8c60
namespace f4m_142ab8c60 {
extern float DAT_145ad759c;
extern float DAT_145ad75a4;

void FUN_142ab8c60()
{
    DAT_145ad75a4 = DAT_145ad759c;
}
}   // namespace f4m_142ab8c60

// @f4 0x142ab8c80
namespace f4m_142ab8c80 {
extern float DAT_145ad759c;
extern float DAT_145ad75b0;

void FUN_142ab8c80()
{
    DAT_145ad75b0 = DAT_145ad759c;
}
}   // namespace f4m_142ab8c80

// @f4 0x142ab8ca0
namespace f4m_142ab8ca0 {
extern float DAT_145ad75b8;
extern float DAT_145ad76a0;
extern float DAT_145ad76a4;
extern float DAT_145ad76a8;

void FUN_142ab8ca0()
{
	DAT_145ad76a0 = DAT_145ad75b8;
	DAT_145ad76a4 = DAT_145ad75b8;
	DAT_145ad76a8 = DAT_145ad75b8;
}
}   // namespace f4m_142ab8ca0

// @f4 0x142ab8cd0
namespace f4m_142ab8cd0 {
extern float DAT_1437b83b4;
extern float DAT_145ad7690;
extern float DAT_145ad7694;
extern float DAT_145ad7698;

void FUN_142ab8cd0()
{
	DAT_145ad7690 = DAT_1437b83b4;
	DAT_145ad7694 = DAT_1437b83b4;
	DAT_145ad7698 = DAT_1437b83b4;
}
}   // namespace f4m_142ab8cd0

// @f4 0x142ab8d00
namespace f4m_142ab8d00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bea450();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab8d00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bea450);
}
}   // namespace f4m_142ab8d00

// @f4 0x142ab8d30
namespace f4m_142ab8d30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab8d30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab8d30

// @f4 0x142ab8d40
namespace f4m_142ab8d40 {
void FUN_142936bcc(void (*)());
void FUN_142bea4b0();

void FUN_142ab8d40()
{
    FUN_142936bcc(FUN_142bea4b0);
}
}   // namespace f4m_142ab8d40

// @f4 0x142ab8d50
namespace f4m_142ab8d50 {
void FUN_142936bcc(void (*)());
void FUN_142bea4c0();

void FUN_142ab8d50()
{
    FUN_142936bcc(FUN_142bea4c0);
}
}   // namespace f4m_142ab8d50

// @f4 0x142ab8d60
namespace f4m_142ab8d60 {
void FUN_142936bcc(void (*)());
void FUN_142bea4d0();

void FUN_142ab8d60()
{
    FUN_142936bcc(FUN_142bea4d0);
}
}   // namespace f4m_142ab8d60

// @f4 0x142ab8d70
namespace f4m_142ab8d70 {
void FUN_142936bcc(void (*)());
void FUN_142bea4e0();

void FUN_142ab8d70()
{
    FUN_142936bcc(FUN_142bea4e0);
}
}   // namespace f4m_142ab8d70

// @f4 0x142ab8d80
namespace f4m_142ab8d80 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145ad739c;

void FUN_142ab8d80() {
    const uint32_t nextId = DAT_145a594e0;
    DAT_145ad739c = nextId;
    DAT_145a594e0 = nextId + 1;
}
}   // namespace f4m_142ab8d80

// @f4 0x142ab8da0
namespace f4m_142ab8da0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad73a0;

extern "C" uint32_t FUN_142ab8da0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad73a0 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab8da0

// @f4 0x142ab8dc0
namespace f4m_142ab8dc0 {
extern char DAT_142d5bc78;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad76d8;
extern char DAT_142d5bc38;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea4f0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142ab8dc0() {
    FUN_141001360(&DAT_145ad76d8, &DAT_142d5bc78);
    DAT_145ad76d8.vtable = &DAT_142d5bc38;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad76d8);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea4f0);
}
}   // namespace f4m_142ab8dc0

// @f4 0x142ab8e40
namespace f4m_142ab8e40 {
extern float DAT_145ad76b0;
extern float DAT_145ad76bc;

// Derives one global setting from another at startup.
void FUN_142ab8e40()
{
    DAT_145ad76bc = DAT_145ad76b0 * 15.0f;
}
}   // namespace f4m_142ab8e40

// @f4 0x142ab8e60
namespace f4m_142ab8e60 {
extern float DAT_145ad76b0;
extern float DAT_145ad76f0;

// Derives one global setting from another at startup.
void FUN_142ab8e60()
{
    DAT_145ad76f0 = DAT_145ad76b0 * 180.0f;
}
}   // namespace f4m_142ab8e60

// @f4 0x142ab8e80
namespace f4m_142ab8e80 {
extern float DAT_1437b846c;
extern float DAT_145ad76b0;

void FUN_142ab8e80()
{
    DAT_145ad76b0 = DAT_1437b846c;
}
}   // namespace f4m_142ab8e80

// @f4 0x142ab8ea0
namespace f4m_142ab8ea0 {
extern float DAT_145ad76b0;
extern float DAT_145ad76f4;

// Derives one global setting from another at startup.
void FUN_142ab8ea0()
{
    DAT_145ad76f4 = DAT_145ad76b0 * 360.0f;
}
}   // namespace f4m_142ab8ea0

// @f4 0x142ab8ec0
namespace f4m_142ab8ec0 {
extern unsigned char DAT_145ad76c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab8ec0()
{
	FUN_1414a5bf0(DAT_145ad76c8, 0);
}
}   // namespace f4m_142ab8ec0

// @f4 0x142ab8ed0
namespace f4m_142ab8ed0 {
extern float DAT_1437b84a0;
extern float DAT_145ad76d0;

// Derives one global setting from another at startup.
void FUN_142ab8ed0()
{
    DAT_145ad76d0 = 1.0f / DAT_1437b84a0;
}
}   // namespace f4m_142ab8ed0

// @f4 0x142ab8ef0
namespace f4m_142ab8ef0 {
extern float DAT_145ad76bc;
extern float DAT_145ad76c0;

void FUN_142ab8ef0()
{
    DAT_145ad76c0 = DAT_145ad76bc;
}
}   // namespace f4m_142ab8ef0

// @f4 0x142ab8f10
namespace f4m_142ab8f10 {
extern float DAT_145ad76bc;
extern float DAT_145ad76c4;

void FUN_142ab8f10()
{
    DAT_145ad76c4 = DAT_145ad76bc;
}
}   // namespace f4m_142ab8f10

// @f4 0x142ab8f30
namespace f4m_142ab8f30 {
extern float DAT_145ad76b0;
extern float DAT_145ad76b4;

void FUN_142ab8f30()
{
    DAT_145ad76b4 = DAT_145ad76b0;
}
}   // namespace f4m_142ab8f30

// @f4 0x142ab8f50
namespace f4m_142ab8f50 {
extern float DAT_145ad76b0;
extern float DAT_145ad76b8;

void FUN_142ab8f50()
{
    DAT_145ad76b8 = DAT_145ad76b0;
}
}   // namespace f4m_142ab8f50

// @f4 0x142ab8f70
namespace f4m_142ab8f70 {
struct CombatClusterRegistration;

extern CombatClusterRegistration DAT_145ad76e8;
void DAT_142bea500();

void FUN_141037c60(CombatClusterRegistration* registration);
int FUN_142936bcc(void (*cleanup)());

void FUN_142ab8f70()
{
    FUN_141037c60(&DAT_145ad76e8);
    FUN_142936bcc(&DAT_142bea500);
}
}   // namespace f4m_142ab8f70

// @f4 0x142ab8f90
namespace f4m_142ab8f90 {
extern unsigned short DAT_145ad76d4;
unsigned short FUN_14108a550(const char*);

void FUN_142ab8f90()
{
    DAT_145ad76d4 = FUN_14108a550("Combat Cluster Shape");
}
}   // namespace f4m_142ab8f90

// @f4 0x142ab8fb0
namespace f4m_142ab8fb0 {
extern float DAT_145ad76d0;
extern float DAT_145ad7710;
extern float DAT_145ad7714;
extern float DAT_145ad7718;

void FUN_142ab8fb0()
{
	DAT_145ad7710 = DAT_145ad76d0;
	DAT_145ad7714 = DAT_145ad76d0;
	DAT_145ad7718 = DAT_145ad76d0;
}
}   // namespace f4m_142ab8fb0

// @f4 0x142ab8fe0
namespace f4m_142ab8fe0 {
extern float DAT_1437b84a0;
extern float DAT_145ad7700;
extern float DAT_145ad7704;
extern float DAT_145ad7708;

void FUN_142ab8fe0()
{
	DAT_145ad7700 = DAT_1437b84a0;
	DAT_145ad7704 = DAT_1437b84a0;
	DAT_145ad7708 = DAT_1437b84a0;
}
}   // namespace f4m_142ab8fe0
