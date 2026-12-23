// src/f4staging/f4blk_140e00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"

// @f4 0x140e07830
namespace f4m_140e07830 {
// Reasoned: runs the virtual at 0x828 (with 0) when the 4-bit state at bit 17 (0x130) is 8.
class FUN_140e07830_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void Unk0EF();
    virtual void Unk0F0();
    virtual void Unk0F1();
    virtual void Unk0F2();
    virtual void Unk0F3();
    virtual void Unk0F4();
    virtual void Unk0F5();
    virtual void Unk0F6();
    virtual void Unk0F7();
    virtual void Unk0F8();
    virtual void Unk0F9();
    virtual void Unk0FA();
    virtual void Unk0FB();
    virtual void Unk0FC();
    virtual void Unk0FD();
    virtual void Unk0FE();
    virtual void Unk0FF();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();    virtual void Update(void* arg); // 0x828

    void FUN_140e07830();

    uint8_t  unk08[0x128];
    uint32_t unkLow : 17;
    uint32_t state  : 4;
    uint32_t unkHigh : 11;
};

void FUN_140e07830_Object::FUN_140e07830()
{
    if (state == 8)
        Update(NULL);
}
}   // namespace f4m_140e07830

// @f4 0x140e07860
namespace f4m_140e07860 {
float ReadOptionalFloatAt8Offset438(const float* const* apProcess);   // AIProcess::GetBleedoutMaxHealth (shared symbol name)
class AIProcess;
class Actor {
public:
    void SetEssentialDown(bool abDown);
    bool IsBleedoutBlocked() const { return ((uiBoolFlags >> 5) & 1) != 0; }
protected:
    void HandleBleedoutHealthModification(float afOriginalHealth, float afDelta);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    AIProcess* currentProcess;   // 300
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t uiBoolFlags;        // 43c
};

// src: PC_PDB_2019 0x140e07860
void Actor::HandleBleedoutHealthModification(float afOriginalHealth, float afDelta) {
    float fBleedoutMax = 0.0f;
    if (afDelta > 0.0f) {
        if (currentProcess)
            fBleedoutMax = ReadOptionalFloatAt8Offset438(reinterpret_cast<const float* const*>(currentProcess));
        if (afOriginalHealth + afDelta >= fBleedoutMax && !IsBleedoutBlocked())
            SetEssentialDown(false);
    }
}
}   // namespace f4m_140e07860

// @f4 0x140e078f0
namespace f4m_140e078f0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e79460(Part* part);

// Passes the part on when there is one.
void FUN_140e078f0(Owner* owner)
{
    if (owner->part)
        FUN_140e79460(owner->part);
}
}   // namespace f4m_140e078f0

// @f4 0x140e07910
namespace f4m_140e07910 {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetBleedoutRate (reasoned: same member as its siblings)  // src: modding community (Buffout 4 PDB)
    float FUN_140e79440();
};

// src: RTTI
class Actor {
public:
    float GetBleedoutRate();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetBleedoutRate()
{
    if (aIProcess) {
        return aIProcess->FUN_140e79440();
    }
    return 0.0f;
}
}   // namespace f4m_140e07910

// @f4 0x140e07930
namespace f4m_140e07930 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e794e0(Part* part);

// Passes the part on when there is one.
void FUN_140e07930(Owner* owner)
{
    if (owner->part)
        FUN_140e794e0(owner->part);
}
}   // namespace f4m_140e07930

// @f4 0x140e07950
namespace f4m_140e07950 {
uint64_t FUN_140e79500(uint64_t, uint64_t);

void FUN_140e07950(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value2;
    FUN_140e79500(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_140e07950

// @f4 0x140e07980
namespace f4m_140e07980 {
extern "C" void FUN_140e79520(void* self, void* out);
extern "C" uint32_t DAT_1438cce04;

struct FUN_140da2610_Struct {
    uint8_t unk000[0x300];
    void* unk300;
};

extern "C" uint32_t* FUN_140e07980(FUN_140da2610_Struct* self, uint32_t* out)
{
    void* p = self->unk300;
    if (p != nullptr) {
        FUN_140e79520(p, out);
    } else {
        *out = DAT_1438cce04;
    }
    return out;
}
}   // namespace f4m_140e07980

// @f4 0x140e07a00
namespace f4m_140e07a00 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e07a00(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e07a00

// @f4 0x140e07a30
namespace f4m_140e07a30 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e07a30(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e07a30

// @f4 0x140e07b30
namespace f4m_140e07b30 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ac70a8;
extern EventSource DAT_145ac7050;
void FUN_142bdeae0();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140e07b30()
{
	if (!(DAT_145ac70a8 & 1))
	{
		DAT_145ac70a8 |= 1;
		DAT_145ac7050.kLock.owningThread = 0;
		DAT_145ac7050.kLock.lockCount = 0;
		(void)DAT_145ac7050.kLock;
		InitArray(&DAT_145ac7050.kSinks);
		InitArray(&DAT_145ac7050.kPendingRegister);
		InitArray(&DAT_145ac7050.kPendingUnregister);
		DAT_145ac7050.ucNotifying = 0;
		FUN_142936bcc(FUN_142bdeae0);
	}
	return &DAT_145ac7050;
}
}   // namespace f4m_140e07b30

// @f4 0x140e07bd0
namespace f4m_140e07bd0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140e07bd0 {
public:
    BSTEventSource_140e07bd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac7108;
extern BSTEventSource_140e07bd0 DAT_145ac70b0;
void FUN_142bdebd0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140e07bd0* GetEventSource_140e07bd0()
{
    if (!(DAT_145ac7108 & 1)) {
        DAT_145ac7108 |= 1;
        DAT_145ac70b0.BSTEventSource_140e07bd0::BSTEventSource_140e07bd0();
        FUN_142936bcc(FUN_142bdebd0);
    }
    return &DAT_145ac70b0;
}
}   // namespace f4m_140e07bd0

// @f4 0x140e07c70
namespace f4m_140e07c70 {
// An empty tag object.
struct Tag140e07c70 {
};
// Get the target.
void* FUN_140e07bd0();
void FUN_140e0db40(void* target, const Tag140e07c70& tag);

void FUN_140e07c70()
{
    FUN_140e0db40(FUN_140e07bd0(), Tag140e07c70());
}
}   // namespace f4m_140e07c70

// @f4 0x140e07cc0
namespace f4m_140e07cc0 {
struct GameRef;
struct Owner;
struct Context;

// The world object this predicate looks at; only the two virtuals it asks about are of interest.
struct GameRef
{
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual int Unk_348();
    virtual void Unk_350();
    virtual int Unk_358();
};

// The clock the owner keeps at 0x58.
struct TimeSource
{
    virtual void Unk_000();
    virtual float Unk_008(void* entry);
};

// The object that owns the world state this predicate runs against.
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TimeSource timeSource; // 58
};

// The small record the predicate is handed.
struct Context
{
    Owner* owner;        // 00
    int32_t* id;         // 08
    void** condition;    // 10
    void** other;        // 18
};

extern Owner* DAT_1459d6fd0;
extern void* DAT_145aa4388;

int FUN_140e11740(Owner* owner, int32_t id);
void* FUN_140c73650(GameRef* object, int32_t value);
float FUN_140078da0(GameRef* object, Owner* owner);
void FUN_140eb19c0(void* list, int32_t id);
void FUN_140402290(Owner* owner, GameRef* object, void* condition, void* other);

int FUN_140e07cc0(Context* context, GameRef* object)
{
    if (!object)
        return 1;
    if (object->Unk_348() != 1)
        return 1;
    if (object->Unk_358() != 1)
        return 1;

    void* entry = FUN_140c73650(object, FUN_140e11740(context->owner, *context->id));
    if (entry)
    {
        float time = FUN_140078da0(object, context->owner);
        float whole = (float)(int)time;
        float fraction = time - whole;
        if (fraction >= 0.0f)
        {
        }
        else
        {
            whole -= 1.0f;
        }

        if (context->owner->timeSource.Unk_008(entry) >= whole)
        {
        }
        else
        {
            if (context->owner == DAT_1459d6fd0)
                FUN_140eb19c0(DAT_145aa4388, *context->id);
            return 1;
        }
    }

    FUN_140402290(context->owner, object, *context->condition, *context->other);
    return 1;
}
}   // namespace f4m_140e07cc0

// @f4 0x140e07df0
namespace f4m_140e07df0 {
// src: modding community (F4SE TESForm: formID at 0x14, formType at 0x1a)
struct TESForm
{
    uint8_t unknown000[0x14];
    uint32_t formID;
    uint8_t unknown018[0x2];
    uint8_t formType;
};

struct FormOwner
{
    uint8_t unknown000[0xe0];
    TESForm* linkedForm;
};

struct FormMatchVisitor
{
    FormOwner** owner;
    void* matches;
};

enum VisitResult
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void FUN_140e95ef0(void* matches, TESForm* form);

// Stops at the first form of type 0x5a that is the owner's linked form, and records it.
VisitResult FUN_140e07df0(FormMatchVisitor* visitor, TESForm* form)
{
    if (form != NULL && form->formType == 0x5a)
    {
        TESForm* linked = (*visitor->owner)->linkedForm;
        if (linked != NULL && form->formID == linked->formID)
        {
            FUN_140e95ef0(visitor->matches, form);
            return kVisitStop;
        }
    }
    return kVisitContinue;
}
}   // namespace f4m_140e07df0

// @f4 0x140e07e50
namespace f4m_140e07e50 {
struct Iface_140e07e50 {
    virtual void v0();
    virtual bool v1(void* a, void* b);
};

struct Inner_140e07e50 {
    uint8_t pad00[0x50];
    Iface_140e07e50 iface;
    uint8_t pad58[0xa8];
    void* field100;
};

struct Outer_140e07e50 {
    Inner_140e07e50* inner;

    uint8_t FUN_140e07e50();
};

extern void* DAT_1459d7270;
void* FUN_14008a430(void* p);

uint8_t Outer_140e07e50::FUN_140e07e50() {
    uint8_t result = 1;
    void* g = DAT_1459d7270;
    if (g) {
        void* f = inner->field100;
        void* r = FUN_14008a430(f);
        if (inner->iface.v1(g, r)) result = 0;
    }
    return result;
}
}   // namespace f4m_140e07e50

// @f4 0x140e07ed0
namespace f4m_140e07ed0 {
class TESFile;
class TESObjectREFR;
class BGSTransform;
class BGSSoundTagSet;

// src: RTTI and the known form and bound object layouts
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void ReservedVirtual001();
    virtual void ReservedVirtual002();
    virtual void ReservedVirtual003();
    virtual void ReservedVirtual004();
    virtual void ReservedVirtual005();
    virtual void ReservedVirtual006();
    virtual void ReservedVirtual007();
    virtual void ReservedVirtual008();
    virtual void ReservedVirtual009();
    virtual void ReservedVirtual010();
    virtual void ReservedVirtual011();
    virtual void ReservedVirtual012();
    virtual void ReservedVirtual013();
    virtual void ReservedVirtual014();
    virtual void ReservedVirtual015();
    virtual void ReservedVirtual016();
    virtual void ReservedVirtual017();
    virtual void ReservedVirtual018();
    virtual void ReservedVirtual019();
    virtual void ReservedVirtual020();
    virtual void ReservedVirtual021();
    virtual void ReservedVirtual022();
    virtual void ReservedVirtual023();
    virtual void ReservedVirtual024();
    virtual void ReservedVirtual025();
    virtual void ReservedVirtual026();
    virtual void ReservedVirtual027();
    virtual void ReservedVirtual028();
    virtual void ReservedVirtual029();
    virtual void ReservedVirtual030();
    virtual void ReservedVirtual031();
    virtual void ReservedVirtual032();
    virtual void ReservedVirtual033();
    virtual void ReservedVirtual034();
    virtual void ReservedVirtual035();
    virtual void ReservedVirtual036();
    virtual void ReservedVirtual037();
    virtual void ReservedVirtual038();
    virtual void ReservedVirtual039();
    virtual void ReservedVirtual040();
    virtual void ReservedVirtual041();
    virtual void ReservedVirtual042();
    virtual void ReservedVirtual043();
    virtual void ReservedVirtual044();
    virtual void ReservedVirtual045();
    virtual void ReservedVirtual046();
    virtual void ReservedVirtual047();
    virtual void ReservedVirtual048();
    virtual void ReservedVirtual049();
    virtual void ReservedVirtual050();
    virtual void ReservedVirtual051();
    virtual void ReservedVirtual052();
    virtual void ReservedVirtual053();
    virtual void ReservedVirtual054();
    virtual void ReservedVirtual055();
    virtual void ReservedVirtual056();
    virtual void ReservedVirtual057();
    virtual void ReservedVirtual058();
    virtual void ReservedVirtual059();
    virtual void ReservedVirtual060();
    virtual void ReservedVirtual061();
    virtual void ReservedVirtual062();
    virtual void ReservedVirtual063();
    virtual void ReservedVirtual064();
    virtual void ReservedVirtual065();
    virtual void ReservedVirtual066();
    virtual void ReservedVirtual067();
    virtual void ReservedVirtual068();
    virtual void ReservedVirtual069();
    virtual void ReservedVirtual070();
    virtual void ReservedVirtual071();
    virtual void ReservedVirtual072();
    virtual void ReservedVirtual073();
    virtual void ReservedVirtual074();
    virtual void ReservedVirtual075();
    virtual void ReservedVirtual076();
    virtual void ReservedVirtual077();
    virtual void ReservedVirtual078();
    virtual void ReservedVirtual079();
    virtual void ReservedVirtual080();
    virtual void ReservedVirtual081();
    virtual void ReservedVirtual082();
    virtual void ReservedVirtual083();
    virtual void ReservedVirtual084();
    virtual void ReservedVirtual085();
    virtual void ReservedVirtual086();
    virtual void ReservedVirtual087();
    virtual void ReservedVirtual088();
    virtual void ReservedVirtual089();
    virtual void ReservedVirtual090();
    virtual void ReservedVirtual091();
    virtual void ReservedVirtual092();
    virtual void ReservedVirtual093();
    virtual void ReservedVirtual094();
    virtual void ReservedVirtual095();
    virtual void ReservedVirtual096();
    virtual void ReservedVirtual097();
    virtual void ReservedVirtual098();
    virtual void ReservedVirtual099();
    virtual void ReservedVirtual100();
    virtual void ReservedVirtual101();
    virtual void ReservedVirtual102();

private:
    struct BoundPoint
    {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct ObjectTemplateItems
    {
        void* componentTable;
        void* items;
        void* combinations;
    };

    struct PreviewTransform
    {
        void* componentTable;
        BGSTransform* transform;
    };

    struct SoundTags
    {
        void* componentTable;
        BGSSoundTagSet* tagSet;
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    __declspec(align(8)) BoundPoint boundMin;
    BoundPoint boundMax;
    ObjectTemplateItems objectTemplate;
    PreviewTransform previewTransform;
    SoundTags soundTags;
};

// src: RTTI and the full-name accessor symbols
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

private:
    const char* fullName;
};

// src: PC_PDB_2019 base layout and the disease spell type check
class MagicItem : public TESBoundObject, public TESFullName
{
public:
    enum SpellType
    {
        kDisease = 1
    };

    virtual SpellType GetSpellType() const;
};

// src: PC_PDB_2019
namespace ContractedDisease
{
struct Event
{};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& event);
};

extern TESObjectREFR* DAT_1459d6fd0;
extern SettingT<GameSettingCollection> sContractedDisease;  // src: PC_PDB_2019

int BSsprintf(char* buffer, size_t size, const char* format, ...);  // src: PC_PDB_2019

namespace SendHUDMessage
{
void ShowHUDMessage(const char* text, const char* sound, bool queue, bool playSound);  // src: PC_PDB_2019
}

BSTEventSource<ContractedDisease::Event>* FUN_140e07bd0();

// src: PC_PDB_2019 0x140e07ed0
void CombatSpellApplySuccessCallback(MagicItem& arSpell, TESObjectREFR* apTarget, unsigned int)
{
    if (arSpell.GetSpellType() == MagicItem::kDisease && apTarget && apTarget == DAT_1459d6fd0)
    {
        char strmsg[512];
        const char* prefix = sContractedDisease.uValue.str;
        const char* spellName = arSpell.GetFullName();
        BSsprintf(strmsg, sizeof(strmsg), "%s %s.", prefix, spellName);
        SendHUDMessage::ShowHUDMessage(strmsg, nullptr, true, true);
        FUN_140e07bd0()->Notify(ContractedDisease::Event());
    }
}
}   // namespace f4m_140e07ed0

// @f4 0x140e07f80
namespace f4m_140e07f80 {
struct Vtbl_140e07f80 {
    uint8_t unk00[0x600];
    bool (*fn600)(void*, int);
};

struct Obj_140e07f80 {
    Vtbl_140e07f80* vtable;
};

extern "C" bool FUN_140d71fa0(void* self, bool flag);
extern "C" void FUN_140d7a370(void* self);

extern "C" void FUN_140e07f80(Obj_140e07f80* self)
{
    if (!FUN_140d71fa0(self, true)) {
        return;
    }
    if (self->vtable->fn600(self, 0)) {
        return;
    }
    FUN_140d7a370(self);
}
}   // namespace f4m_140e07f80

// @f4 0x140e07fd0
namespace f4m_140e07fd0 {
uint64_t FUN_1402f7c20(uint64_t, uint64_t, uint32_t);

bool FUN_140e07fd0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value61 + 0x38);
    if (!((value131 - 1) > 5)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_1402f7c20(value261, arg2, (value131 - 1));
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value341);
    return value391 == static_cast<uint64_t>(0);
}
}   // namespace f4m_140e07fd0
