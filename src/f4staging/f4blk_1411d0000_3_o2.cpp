// src/f4staging/f4blk_1411d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSFixedString.h"

// @f4 0x1411d3040
namespace f4m_1411d3040 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411d3040(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_1411d3040

// @f4 0x1411d30b0
namespace f4m_1411d30b0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int FUN_14108a550(const char*);

void* FUN_1411d30b0(void* a1, int a2)
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 = DAT_145a5ce34 | 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }

    if (DAT_145a5ce30 != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace f4m_1411d30b0

// @f4 0x1411d3120
namespace f4m_1411d3120 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t FUN_1411d1ba0(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_1411d3120(SomeObject* object, uint32_t kind)
{
    if (FUN_1411d1ba0(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_1411d3120

// @f4 0x1411d3160
namespace f4m_1411d3160 {
int FUN_1411d1ba0(void* a1);

void* FUN_1411d3160(void* a1, int a2)
{
    int result = FUN_1411d1ba0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411d3160

// @f4 0x1411d31a0
namespace f4m_1411d31a0 {
int FUN_1411d1ba0(void* a1);

void* FUN_1411d31a0(void* a1, int a2)
{
    int result = FUN_1411d1ba0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1411d31a0

// @f4 0x1411d31e0
namespace f4m_1411d31e0 {
int FUN_1411d1ba0(void* a1);

void* FUN_1411d31e0(void* a1, int a2)
{
    int result = FUN_1411d1ba0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1411d31e0

// @f4 0x1411d3220
namespace f4m_1411d3220 {
void FUN_140872020();

void FUN_1411d3220(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1411d3220

// @f4 0x1411d3230
namespace f4m_1411d3230 {
void FUN_1408720a0();

void FUN_1411d3230(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1411d3230

// @f4 0x1411d3240
namespace f4m_1411d3240 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_1411d3240() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1411d3240

// @f4 0x1411d3280
namespace f4m_1411d3280 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1411d3280() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1411d3280

// @f4 0x1411d32d0
namespace f4m_1411d32d0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411d32d0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411d32d0

// @f4 0x1411d32e0
namespace f4m_1411d32e0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411d32e0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411d32e0

// @f4 0x1411d32f0
namespace f4m_1411d32f0 {
struct UnkObject {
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
    void* unk78;
};

void* FUN_1411d32f0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411d32f0

// @f4 0x1411d3300
namespace f4m_1411d3300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1411d3300(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411d3300

// @f4 0x1411d3310
namespace f4m_1411d3310 {
__int64 FUN_1411d3310(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411d3310

// @f4 0x1411d3320
namespace f4m_1411d3320 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411d3320(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411d3320

// @f4 0x1411d3330
namespace f4m_1411d3330 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411d3330(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411d3330

// @f4 0x1411d3340
namespace f4m_1411d3340 {
struct UnkObject {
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
    void* unk78;
};

void* FUN_1411d3340(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411d3340

// @f4 0x1411d3350
namespace f4m_1411d3350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1411d3350(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411d3350

// @f4 0x1411d3360
namespace f4m_1411d3360 {
void FUN_1411d1ba0();

void FUN_1411d3360(void)
{
    FUN_1411d1ba0();
    return;
}
}   // namespace f4m_1411d3360

// @f4 0x1411d3370
namespace f4m_1411d3370 {
void FUN_1411d1ba0();

void FUN_1411d3370(void)
{
    FUN_1411d1ba0();
    return;
}
}   // namespace f4m_1411d3370

// @f4 0x1411d3380
namespace f4m_1411d3380 {
void FUN_1411d1ba0();

void FUN_1411d3380(void)
{
    FUN_1411d1ba0();
    return;
}
}   // namespace f4m_1411d3380

// @f4 0x1411d3390
namespace f4m_1411d3390 {
void FUN_1411d1ba0();

void FUN_1411d3390(void)
{
    FUN_1411d1ba0();
    return;
}
}   // namespace f4m_1411d3390

// @f4 0x1411d33a0
namespace f4m_1411d33a0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_1411d33a0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_1411d33a0

// @f4 0x1411d3420
namespace f4m_1411d3420 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_1411d3420(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_1411d3420

// @f4 0x1411d34d0
namespace f4m_1411d34d0 {
class CombatBehaviorContextCover
{
public:
    float FUN_1411d34d0() const;

    uint64_t unk00, unk08, unk10;
    float startTime;        // 0x18
};
extern float DAT_145ac7a08;     // the current combat time

// Time since the start time stored in the context.
float CombatBehaviorContextCover::FUN_1411d34d0() const
{
    return DAT_145ac7a08 - startTime;
}
}   // namespace f4m_1411d34d0

// @f4 0x1411d34e0
namespace f4m_1411d34e0 {
extern int DAT_145ada460;
extern unsigned char DAT_145ada458[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed580();

void* FUN_1411d34e0()
{
    if ((DAT_145ada460 & 1) == 0)
    {
        DAT_145ada460 = DAT_145ada460 | 1;
        FUN_141b41d40(DAT_145ada458, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed580);
    }
    return DAT_145ada458;
}
}   // namespace f4m_1411d34e0

// @f4 0x1411d3540
namespace f4m_1411d3540 {
extern int DAT_145ada470;
extern unsigned char DAT_145ada468[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed590();

void* FUN_1411d3540()
{
    if ((DAT_145ada470 & 1) == 0)
    {
        DAT_145ada470 = DAT_145ada470 | 1;
        FUN_141b41d40(DAT_145ada468, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed590);
    }
    return DAT_145ada468;
}
}   // namespace f4m_1411d3540

// @f4 0x1411d35a0
namespace f4m_1411d35a0 {
extern int DAT_145ada450;
extern unsigned char DAT_145ada448[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5a0();

void* FUN_1411d35a0()
{
    if ((DAT_145ada450 & 1) == 0)
    {
        DAT_145ada450 = DAT_145ada450 | 1;
        FUN_141b41d40(DAT_145ada448, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed5a0);
    }
    return DAT_145ada448;
}
}   // namespace f4m_1411d35a0

// @f4 0x1411d3600
namespace f4m_1411d3600 {
extern int DAT_145ada3b0;
extern unsigned char DAT_145ada3a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5b0();

void* FUN_1411d3600()
{
    if ((DAT_145ada3b0 & 1) == 0)
    {
        DAT_145ada3b0 = DAT_145ada3b0 | 1;
        FUN_141b41d40(DAT_145ada3a8, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bed5b0);
    }
    return DAT_145ada3a8;
}
}   // namespace f4m_1411d3600

// @f4 0x1411d3660
namespace f4m_1411d3660 {
extern int DAT_145ada380;
extern unsigned char DAT_145ada378[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5c0();

void* FUN_1411d3660()
{
    if ((DAT_145ada380 & 1) == 0)
    {
        DAT_145ada380 = DAT_145ada380 | 1;
        FUN_141b41d40(DAT_145ada378, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5c0);
    }
    return DAT_145ada378;
}
}   // namespace f4m_1411d3660

// @f4 0x1411d36c0
namespace f4m_1411d36c0 {
extern int DAT_145ada3e0;
extern unsigned char DAT_145ada3d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5d0();

void* FUN_1411d36c0()
{
    if ((DAT_145ada3e0 & 1) == 0)
    {
        DAT_145ada3e0 = DAT_145ada3e0 | 1;
        FUN_141b41d40(DAT_145ada3d8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5d0);
    }
    return DAT_145ada3d8;
}
}   // namespace f4m_1411d36c0

// @f4 0x1411d3720
namespace f4m_1411d3720 {
extern int DAT_145ada390;
extern unsigned char DAT_145ada388[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5e0();

void* FUN_1411d3720()
{
    if ((DAT_145ada390 & 1) == 0)
    {
        DAT_145ada390 = DAT_145ada390 | 1;
        FUN_141b41d40(DAT_145ada388, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5e0);
    }
    return DAT_145ada388;
}
}   // namespace f4m_1411d3720

// @f4 0x1411d3780
namespace f4m_1411d3780 {
extern int DAT_145ada3a0;
extern unsigned char DAT_145ada398[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed5f0();

void* FUN_1411d3780()
{
    if ((DAT_145ada3a0 & 1) == 0)
    {
        DAT_145ada3a0 = DAT_145ada3a0 | 1;
        FUN_141b41d40(DAT_145ada398, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed5f0);
    }
    return DAT_145ada398;
}
}   // namespace f4m_1411d3780

// @f4 0x1411d37e0
namespace f4m_1411d37e0 {
extern int DAT_145ada3d0;
extern unsigned char DAT_145ada3c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed600();

void* FUN_1411d37e0()
{
    if ((DAT_145ada3d0 & 1) == 0)
    {
        DAT_145ada3d0 = DAT_145ada3d0 | 1;
        FUN_141b41d40(DAT_145ada3c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed600);
    }
    return DAT_145ada3c8;
}
}   // namespace f4m_1411d37e0

// @f4 0x1411d3840
namespace f4m_1411d3840 {
extern int DAT_145ada440;
extern unsigned char DAT_145ada438[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed610();

void* FUN_1411d3840()
{
    if ((DAT_145ada440 & 1) == 0)
    {
        DAT_145ada440 = DAT_145ada440 | 1;
        FUN_141b41d40(DAT_145ada438, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed610);
    }
    return DAT_145ada438;
}
}   // namespace f4m_1411d3840

// @f4 0x1411d38a0
namespace f4m_1411d38a0 {
extern int DAT_145ada430;
extern unsigned char DAT_145ada428[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed620();

void* FUN_1411d38a0()
{
    if ((DAT_145ada430 & 1) == 0)
    {
        DAT_145ada430 = DAT_145ada430 | 1;
        FUN_141b41d40(DAT_145ada428, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed620);
    }
    return DAT_145ada428;
}
}   // namespace f4m_1411d38a0

// @f4 0x1411d3900
namespace f4m_1411d3900 {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void FUN_141b41d40(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString DAT_145ada408;
extern "C" uint32_t DAT_145ada410;
extern "C" char DAT_142bed630;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* FUN_1411d3900()
{
    if ((DAT_145ada410 & 1) == 0) {
        DAT_145ada410 |= 1;
        FUN_141b41d40(&DAT_145ada408, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bed630));
    }
    return &DAT_145ada408;
}
}   // namespace f4m_1411d3900

// @f4 0x1411d3960
namespace f4m_1411d3960 {
extern int DAT_145ada400;
extern unsigned char DAT_145ada3f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed640();

void* FUN_1411d3960()
{
    if ((DAT_145ada400 & 1) == 0)
    {
        DAT_145ada400 = DAT_145ada400 | 1;
        FUN_141b41d40(DAT_145ada3f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed640);
    }
    return DAT_145ada3f8;
}
}   // namespace f4m_1411d3960

// @f4 0x1411d39c0
namespace f4m_1411d39c0 {
extern int DAT_145ada3f0;
extern unsigned char DAT_145ada3e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed650();

void* FUN_1411d39c0()
{
    if ((DAT_145ada3f0 & 1) == 0)
    {
        DAT_145ada3f0 = DAT_145ada3f0 | 1;
        FUN_141b41d40(DAT_145ada3e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed650);
    }
    return DAT_145ada3e8;
}
}   // namespace f4m_1411d39c0

// @f4 0x1411d3a20
namespace f4m_1411d3a20 {
extern int DAT_145ada420;
extern unsigned char DAT_145ada418[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed660();

void* FUN_1411d3a20()
{
    if ((DAT_145ada420 & 1) == 0)
    {
        DAT_145ada420 = DAT_145ada420 | 1;
        FUN_141b41d40(DAT_145ada418, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed660);
    }
    return DAT_145ada418;
}
}   // namespace f4m_1411d3a20

// @f4 0x1411d3a80
namespace f4m_1411d3a80 {
extern int DAT_145ada350;
extern unsigned char DAT_145ada348[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed670();

void* FUN_1411d3a80()
{
    if ((DAT_145ada350 & 1) == 0)
    {
        DAT_145ada350 = DAT_145ada350 | 1;
        FUN_141b41d40(DAT_145ada348, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed670);
    }
    return DAT_145ada348;
}
}   // namespace f4m_1411d3a80

// @f4 0x1411d3ae0
namespace f4m_1411d3ae0 {
extern int DAT_145ada3c0;
extern unsigned char DAT_145ada3b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed680();

void* FUN_1411d3ae0()
{
    if ((DAT_145ada3c0 & 1) == 0)
    {
        DAT_145ada3c0 = DAT_145ada3c0 | 1;
        FUN_141b41d40(DAT_145ada3b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed680);
    }
    return DAT_145ada3b8;
}
}   // namespace f4m_1411d3ae0

// @f4 0x1411d3b40
namespace f4m_1411d3b40 {
extern int DAT_145ada360;
extern unsigned char DAT_145ada358[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed690();

void* FUN_1411d3b40()
{
    if ((DAT_145ada360 & 1) == 0)
    {
        DAT_145ada360 = DAT_145ada360 | 1;
        FUN_141b41d40(DAT_145ada358, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed690);
    }
    return DAT_145ada358;
}
}   // namespace f4m_1411d3b40

// @f4 0x1411d3ba0
namespace f4m_1411d3ba0 {
extern int DAT_145ada370;
extern unsigned char DAT_145ada368[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed6a0();

void* FUN_1411d3ba0()
{
    if ((DAT_145ada370 & 1) == 0)
    {
        DAT_145ada370 = DAT_145ada370 | 1;
        FUN_141b41d40(DAT_145ada368, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed6a0);
    }
    return DAT_145ada368;
}
}   // namespace f4m_1411d3ba0

// @f4 0x1411d3c00
namespace f4m_1411d3c00 {
void FUN_1411d1f00();

void FUN_1411d3c00(void)
{
    FUN_1411d1f00();
    return;
}
}   // namespace f4m_1411d3c00

// @f4 0x1411d3c10
namespace f4m_1411d3c10 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1411d3c10
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace f4m_1411d3c10

// @f4 0x1411d3c70
namespace f4m_1411d3c70 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1411d3c70
template<>
float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace f4m_1411d3c70

// @f4 0x1411d3eb0
namespace f4m_1411d3eb0 {
extern "C" void FUN_1410c3b40(void* self);
extern "C" void FUN_140d06e20(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void FUN_1411d3eb0(void* self, void* dst)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1410c3b40(p + 4);
    FUN_140d06e20(dst, p + 8, 4, 4);
}
}   // namespace f4m_1411d3eb0

// @f4 0x1411d3fe0
namespace f4m_1411d3fe0 {
void FUN_14086c050(void*, int);

void FUN_1411d3fe0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d3fe0
