// src/f4staging/f4blk_140330000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140333020
namespace f4m_140333020 {
struct FUN_140333020_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x30 as a kind-3 result.
struct FUN_140333020_Object
{
    bool FUN_140333020(FUN_140333020_Result* result) const;

    uint8_t unk00[0x30];
    void*   value; // 0x30
};

bool FUN_140333020_Object::FUN_140333020(FUN_140333020_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace f4m_140333020

// @f4 0x140333040
namespace f4m_140333040 {
class Arg2;
struct Object;
struct Result0;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual Result0* V87();
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void FUN_140155580(void*, unsigned __int64, Arg2*, unsigned __int64, unsigned char);

void FUN_140333040(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned char auiArg3)
{
	Result0* r0 = apArg2->V87();
	FUN_140155580(&apThis->k38, auiArg1, apArg2, r0->u38, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_140333040

// @f4 0x1403330a0
namespace f4m_1403330a0 {
struct FUN_1403330a0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x38 as a kind-3 result.
struct FUN_1403330a0_Object
{
    bool FUN_1403330a0(FUN_1403330a0_Result* result) const;

    uint8_t unk00[0x38];
    void*   value; // 0x38
};

bool FUN_1403330a0_Object::FUN_1403330a0(FUN_1403330a0_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace f4m_1403330a0

// @f4 0x1403330c0
namespace f4m_1403330c0 {
void FUN_140073ab0();

void FUN_1403330c0(void)
{
    FUN_140073ab0();
    return;
}
}   // namespace f4m_1403330c0

// @f4 0x1403330d0
namespace f4m_1403330d0 {
void FUN_1402d6cf0();

void FUN_1403330d0(void)
{
    FUN_1402d6cf0();
    return;
}
}   // namespace f4m_1403330d0

// @f4 0x1403330e0
namespace f4m_1403330e0 {
void FUN_140138fc0();

void FUN_1403330e0(void)
{
    FUN_140138fc0();
    return;
}
}   // namespace f4m_1403330e0

// @f4 0x1403330f0
namespace f4m_1403330f0 {
void FUN_140139080();

void FUN_1403330f0(void)
{
    FUN_140139080();
    return;
}
}   // namespace f4m_1403330f0

// @f4 0x140333100
namespace f4m_140333100 {
extern "C" float FUN_1402fbc50(void* a, float b, float c, uint8_t d);

struct Cls_140333100 {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" void FUN_140333100(Cls_140333100* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0x40);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unk40;
    float result = FUN_1402fbc50(a, xmm1, xmm2, c);
    self->unk40 = result;
}
}   // namespace f4m_140333100

// @f4 0x140333180
namespace f4m_140333180 {
struct FUN_140333180_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x40 as a kind-0 result.
struct FUN_140333180_Object
{
    bool FUN_140333180(FUN_140333180_Result* result) const;

    uint8_t unk00[0x40];
    float   value; // 0x40
};

bool FUN_140333180_Object::FUN_140333180(FUN_140333180_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_140333180

// @f4 0x1403331a0
namespace f4m_1403331a0 {
struct LinkedHandleOwner {
    uint8_t unknown00[0x48];
    uint32_t handle;
};

class LinkedHandleSource
{
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual LinkedHandleOwner* GetLinkedOwner();  // slot 87
};

uint32_t FUN_1402fbcc0(void* table, uint32_t oldHandle, uint32_t newHandle, bool flag);

// src: reasoned name (replaces the owner's handle with the one the source links to, or none)
void UpdateLinkedHandle(LinkedHandleOwner* owner, void* table, LinkedHandleSource* source, bool flag)
{
    uint32_t newHandle = source && source->GetLinkedOwner() ? source->GetLinkedOwner()->handle : 0;
    owner->handle = FUN_1402fbcc0(table, owner->handle, newHandle, flag);
}
}   // namespace f4m_1403331a0

// @f4 0x140333220
namespace f4m_140333220 {
struct FUN_140333220_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x48 as a kind-1 result.
struct FUN_140333220_Object
{
    bool FUN_140333220(FUN_140333220_Result* result) const;

    uint8_t  unk00[0x48];
    uint32_t value; // 0x48
};

bool FUN_140333220_Object::FUN_140333220(FUN_140333220_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_140333220

// @f4 0x140333240
namespace f4m_140333240 {
struct ValueData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint32_t unknown48;
    int32_t value;
};

struct ValueSource
{
    typedef ValueData* (*GetData)(ValueSource*);
    GetData* virtualFunctions;

    ValueData* GetValueData() { return virtualFunctions[87](this); }
};

struct ValueModifier;
int32_t FUN_1402fbcc0(const ValueModifier* modifier, int32_t value, int32_t sourceValue,
    uint8_t rank);

void FUN_140333240(ValueData* target, const ValueModifier* modifier, ValueSource* source,
    uint8_t rank)
{
    int32_t sourceValue = source && source->GetValueData() ? source->GetValueData()->value : 0;
    target->value = FUN_1402fbcc0(modifier, target->value, sourceValue, rank);
}
}   // namespace f4m_140333240

// @f4 0x1403332c0
namespace f4m_1403332c0 {
struct FUN_1403332c0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x4c as a kind-1 result.
struct FUN_1403332c0_Object
{
    bool FUN_1403332c0(FUN_1403332c0_Result* result) const;

    uint8_t  unk00[0x4c];
    uint32_t value; // 0x4c
};

bool FUN_1403332c0_Object::FUN_1403332c0(FUN_1403332c0_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_1403332c0

// @f4 0x1403332e0
namespace f4m_1403332e0 {
struct Data_1403332e0
{
    char pad00[0x54];
    uint16_t value;                 // 0x54
};

class Source_1403332e0
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual Data_1403332e0* GetData();      // 0x2b8
};

uint16_t FUN_1402fbcc0(void* a, uint32_t current, uint32_t other, uint32_t flag);

struct Holder_1403332e0
{
    char pad00[0x54];
    uint16_t value;                 // 0x54

    void FUN_1403332e0(void* a, Source_1403332e0* source, uint8_t flag);
};

void Holder_1403332e0::FUN_1403332e0(void* a, Source_1403332e0* source, uint8_t flag)
{
    uint16_t other;
    if (source && source->GetData())
        other = source->GetData()->value;
    else
        other = 0;
    value = FUN_1402fbcc0(a, value, other, flag);
}
}   // namespace f4m_1403332e0

// @f4 0x140333360
namespace f4m_140333360 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceStruct
{
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" uint8_t FUN_140333360(SourceStruct* self, TargetStruct* out)
{
    uint16_t val = self->unk54;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace f4m_140333360

// @f4 0x140333380
namespace f4m_140333380 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t FUN_1402fbcc0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_140333380(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint16_t value1;
  int64_t value2;
  
  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint16_t *)(value2 + 0x56);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint16_t)(FUN_1402fbcc0((uint64_t)(argument2),(uint64_t)(*(uint16_t *)(argument1 + 0x56)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint16_t *)(argument1 + 0x56) = value1;
  return;
}
}   // namespace f4m_140333380

// @f4 0x140333400
namespace f4m_140333400 {
struct TargetData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceData
{
    uint8_t unk00[0x56];
    uint16_t unk56;
};

extern "C" uint8_t FUN_140333400(SourceData* self, TargetData* out)
{
    uint16_t val = self->unk56;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace f4m_140333400

// @f4 0x140333420
namespace f4m_140333420 {
// Blends one float property of the owner with the same property of the render source's loaded data.
struct LoadedData {
    char unk00[0x44];
    float alpha;               // 0x44
};

// Virtual interface of the render source: only the getter at vtable offset 0x2b8 is used here.
struct RenderSource {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual LoadedData* getData();
};

struct AlphaTarget {
    char unk00[0x44];
    float alpha;               // 0x44

    void FUN_140333420(void* target, RenderSource* source, bool clamp);
};

float FUN_1402fbc50(void* target, float current, float limit, bool clamp);

void AlphaTarget::FUN_140333420(void* target, RenderSource* source, bool clamp)
{
    this->alpha = FUN_1402fbc50(target, this->alpha,
                                (source != 0 && source->getData() != 0) ? source->getData()->alpha : 0.0f,
                                clamp);
}
}   // namespace f4m_140333420

// @f4 0x1403334a0
namespace f4m_1403334a0 {
struct FUN_1403334a0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x44 as a kind-0 result.
struct FUN_1403334a0_Object
{
    bool FUN_1403334a0(FUN_1403334a0_Result* result) const;

    uint8_t unk00[0x44];
    float   value; // 0x44
};

bool FUN_1403334a0_Object::FUN_1403334a0(FUN_1403334a0_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_1403334a0

// @f4 0x1403334c0
namespace f4m_1403334c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403334c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403334c0

// @f4 0x1403334d0
namespace f4m_1403334d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403334d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403334d0

// @f4 0x140333550
namespace f4m_140333550 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140333550(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140333550

// @f4 0x1403335d0
namespace f4m_1403335d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403335d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403335d0

// @f4 0x140333660
namespace f4m_140333660 {
struct ObjectTarget
{
    void* unknown000;
};

struct Object
{
    ObjectTarget* unknown000;
    ObjectTarget* unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Indexed
{
    uint8_t unknown000[8];
    uint32_t index;
};

typedef void (*DispatchHandler)(void*, Indexed*, void*, void*);

struct HandlerEntry
{
    DispatchHandler handler;
    uint8_t unknown008[0x28];
};

extern HandlerEntry DAT_1436e42c0[];

int FUN_140333660(Object* object, Source* source, Indexed* indexed, void* context)
{
    if (source == NULL || source->unknown0c2 == 0 || source->unknown0c2 == 0x1d)
    {
        uint32_t selector = indexed->index & 0x7ff;
        if (selector < 0xe)
        {
            DispatchHandler handler = DAT_1436e42c0[selector].handler;
            if (handler != NULL)
            {
                handler(object->unknown000->unknown000, indexed, object->unknown008->unknown000, context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140333660

// @f4 0x1403336f0
namespace f4m_1403336f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403336f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403336f0

// @f4 0x140333740
namespace f4m_140333740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140333740(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140333740

// @f4 0x1403337c0
namespace f4m_1403337c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403337c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403337c0

// @f4 0x1403337e0
namespace f4m_1403337e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1403337e0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403337e0

// @f4 0x140333830
namespace f4m_140333830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140333830(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140333830

// @f4 0x140333880
namespace f4m_140333880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140333880(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140333880

// @f4 0x140333910
namespace f4m_140333910 {
struct ConditionEntry {
    uint64_t unk00;
    uint32_t flags;
};

struct TESForm {
    uint8_t unk00[0xc2];
    uint8_t subType;
};

typedef void (*ConditionHandler)(void* first, ConditionEntry* entry, void* second, uint8_t flag);

struct HandlerInfo {
    ConditionHandler handler;
    uint8_t unk08[0x28];
};

extern HandlerInfo DAT_1436e42c0[];

struct HandlerArgs {
    void** first;
    void** second;
};

struct ConditionVisitor {
    int32_t* mode;
    bool* sawFirst;
    bool* sawSecond;
    HandlerArgs* args;
    TESForm** form;
    uint8_t* flag;
};

// Records which group the entry is in and runs its handler when it matches the mode.
uint32_t FUN_140333910(ConditionVisitor* visitor, ConditionEntry* entry) {
    if (*visitor->mode != 3) {
        uint32_t group = (entry->flags >> 11) & 3;
        if (group == 1) {
            *visitor->sawFirst = true;
        } else if (group == 2) {
            *visitor->sawSecond = true;
        }
    }
    int32_t mode = *visitor->mode;
    if (mode == 3 || static_cast<int32_t>((entry->flags >> 11) & 3) == mode) {
        uint8_t flag = *visitor->flag;
        TESForm* form = *visitor->form;
        HandlerArgs* args = visitor->args;
        if (!form || form->subType == 0 || form->subType == 0x1d) {
            uint32_t index = entry->flags & 0x7ff;
            if (index < 14) {
                ConditionHandler handler = DAT_1436e42c0[index].handler;
                if (handler) {
                    handler(*args->first, entry, *args->second, flag);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140333910

// @f4 0x1403339e0
namespace f4m_1403339e0 {
namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BGSMod { namespace Attachment {
    class Mod {
    public:
        char QPriority() const { return reinterpret_cast<const char*>(this)[0xc5]; }
    };
} }

template<class T>
class BSScrapArray : protected BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
    bool Insert(unsigned int i, const T& item) {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), data, QAllocSize(), i, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + i) T(item);
        return true;
    }
};

// src: PC_PDB_2019 0x1403339e0 (TESObjectARMO priority-collecting lambda)
struct ArmorModPriorityCollector {
    BSScrapArray<char>& priorities;
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const;
};

BSContainer::ForEachResult ArmorModPriorityCollector::operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const
{
    const char priority = mod.QPriority();
    unsigned int i = 0;
    while (i < priorities.size) {
        char existing = priorities[i];
        if (existing == priority)
            i = UINT32_MAX;
        else if (existing > priority)
            break;
        else
            ++i;
    }
    if (i != UINT32_MAX)
        priorities.Insert(i, priority);
    return BSContainer::Continue;
}
}   // namespace f4m_1403339e0

// @f4 0x140333ab0
namespace f4m_140333ab0 {
extern "C" void FUN_140334880(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t FUN_140333ab0(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    FUN_140334880(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_140333ab0

// @f4 0x140333ba0
namespace f4m_140333ba0 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void FUN_140334880(WorkSection* section, void* context);

int FUN_140333ba0(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    FUN_140334880(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140333ba0

// @f4 0x140333c40
namespace f4m_140333c40 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* FUN_14003ca20(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int FUN_1403339e0(TESForm_140333c40* form, uint8_t value);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->FUN_1403339e0(form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int FUN_140333c40(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::FUN_140333c40(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140333c40

// @f4 0x140333cc0
namespace f4m_140333cc0 {
void* FUN_14003ca20(uint32_t value);
int FUN_140333ba0(void* object, void* found, uint32_t* source);

int FUN_140333cc0(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_140333ba0(*object, found, source);
    return 1;
}
}   // namespace f4m_140333cc0

// @f4 0x140333d90
namespace f4m_140333d90 {
extern "C" int FUN_1402fbcc0(void* object, uint32_t value, uint32_t other, bool flag);

// src: reasoned name — recomputes a 16-bit coordinate from the object grid state.
void FUN_140333d90(void* object, uint16_t* value, uint16_t* other, bool flag)
{
    *value = (uint16_t)FUN_1402fbcc0(object, *value, *other, flag);
}
}   // namespace f4m_140333d90

// @f4 0x140333db0
namespace f4m_140333db0 {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int FUN_1402fbcc0(unsigned __int64, unsigned int, unsigned int);

void FUN_140333db0(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned int r0 = FUN_1402fbcc0(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace f4m_140333db0

// @f4 0x140333dd0
namespace f4m_140333dd0 {
float FUN_1402fbc50(uint64_t, float, float);

float FUN_140333dd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg3);
    const float value2 = *reinterpret_cast<const float*>(arg2);
    const float callResult1 = FUN_1402fbc50(arg1, value2, value1);
    *reinterpret_cast<float*>(arg2) = callResult1;
    return callResult1;
}
}   // namespace f4m_140333dd0

// @f4 0x140333e50
namespace f4m_140333e50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333e50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140333e50Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333e50Iterator {
public:
    explicit Unknown140333e50Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333e50Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333e50Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333e50Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333e50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333e50Item* T;

    Unknown140333e50Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333e50Iterator<const T>(first);
    }
    Unknown140333e50Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333e50Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_140335a50(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140333e50(const Unknown140333e50Array* source, Unknown140333e50Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_140335a50(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333e50

// @f4 0x140333fe0
namespace f4m_140333fe0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333fe0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140333fe0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333fe0Iterator {
public:
    explicit Unknown140333fe0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333fe0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333fe0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333fe0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333fe0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333fe0Item* T;

    Unknown140333fe0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333fe0Iterator<const T>(first);
    }
    Unknown140333fe0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333fe0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_140335ae0(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_140333fe0(const Unknown140333fe0Array* source, Unknown140333fe0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_140335ae0(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333fe0
