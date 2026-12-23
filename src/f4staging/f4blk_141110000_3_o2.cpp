// src/f4staging/f4blk_141110000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141113920
namespace f4m_141113920 {
void *FUN_141115550();

int FUN_141113920() {
  char *result = static_cast<char *>(FUN_141115550());
  uint32_t value = *reinterpret_cast<const uint32_t *>(result + 0x18);
  return (value + 3) & 0xfffffffc;
}
}   // namespace f4m_141113920

// @f4 0x141113940
namespace f4m_141113940 {
void FUN_1411127e0();

void FUN_141113940(void)
{
    FUN_1411127e0();
    return;
}
}   // namespace f4m_141113940

// @f4 0x141113950
namespace f4m_141113950 {
void FUN_141112870();

void FUN_141113950(void)
{
    FUN_141112870();
    return;
}
}   // namespace f4m_141113950

// @f4 0x141113960
namespace f4m_141113960 {
void FUN_141112900();

void FUN_141113960(void)
{
    FUN_141112900();
    return;
}
}   // namespace f4m_141113960

// @f4 0x141113970
namespace f4m_141113970 {
void FUN_1411129b0();

void FUN_141113970(void)
{
    FUN_1411129b0();
    return;
}
}   // namespace f4m_141113970

// @f4 0x141113980
namespace f4m_141113980 {
// FUN_141113980: the first entry in [a_begin, a_end) whose pointer at +0x30 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141113980 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141113980(const Entry_141113980* a_it, const Entry_141113980* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141113980* FUN_141113980(Entry_141113980* a_begin, Entry_141113980* a_end)
{
    while (IsEmpty_141113980(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141113980

// @f4 0x1411139a0
namespace f4m_1411139a0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1411139a0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 392;
    }
    return nullptr;
}
}   // namespace f4m_1411139a0

// @f4 0x141113a10
namespace f4m_141113a10 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141113a10(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 336;
    }
    return nullptr;
}
}   // namespace f4m_141113a10

// @f4 0x141113a80
namespace f4m_141113a80 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141113a80(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 304;
    }
    return nullptr;
}
}   // namespace f4m_141113a80

// @f4 0x141113af0
namespace f4m_141113af0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141113af0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 248;
    }
    return nullptr;
}
}   // namespace f4m_141113af0

// @f4 0x141113b60
namespace f4m_141113b60 {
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

uint32_t FUN_141112700(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_141113b60(SomeObject* object, uint32_t kind)
{
    if (FUN_141112700(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_141113b60

// @f4 0x141113ba0
namespace f4m_141113ba0 {
int FUN_141112700(void* a1);

void* FUN_141113ba0(void* a1, int a2)
{
    int result = FUN_141112700(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_141113ba0

// @f4 0x141113be0
namespace f4m_141113be0 {
int FUN_141112700(void* a1);

void* FUN_141113be0(void* a1, int a2)
{
    int result = FUN_141112700(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_141113be0

// @f4 0x141113c20
namespace f4m_141113c20 {
int FUN_141112700(void* a1);

void* FUN_141113c20(void* a1, int a2)
{
    int result = FUN_141112700(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141113c20

// @f4 0x141113c60
namespace f4m_141113c60 {
void FUN_140872020();

void FUN_141113c60(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141113c60

// @f4 0x141113c70
namespace f4m_141113c70 {
void FUN_1408720a0();

void FUN_141113c70(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_141113c70

// @f4 0x141113c80
namespace f4m_141113c80 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_141113c80() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141113c80

// @f4 0x141113cc0
namespace f4m_141113cc0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_141113cc0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141113cc0

// @f4 0x141113d10
namespace f4m_141113d10 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141113d10(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141113d10

// @f4 0x141113d20
namespace f4m_141113d20 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_141113d20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141113d20

// @f4 0x141113d30
namespace f4m_141113d30 {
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

void* FUN_141113d30(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141113d30

// @f4 0x141113d40
namespace f4m_141113d40 {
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

void* FUN_141113d40(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141113d40

// @f4 0x141113d50
namespace f4m_141113d50 {
// Returns the pointer the given wait handle holds.
void* FUN_141113d50(void* const* handle)
{
    return *handle;
}
}   // namespace f4m_141113d50

// @f4 0x141113d60
namespace f4m_141113d60 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141113d60(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141113d60

// @f4 0x141113d70
namespace f4m_141113d70 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_141113d70(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141113d70

// @f4 0x141113d80
namespace f4m_141113d80 {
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

void* FUN_141113d80(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141113d80

// @f4 0x141113d90
namespace f4m_141113d90 {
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

void* FUN_141113d90(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141113d90

// @f4 0x141113da0
namespace f4m_141113da0 {
void FUN_141112700();

void FUN_141113da0(void)
{
    FUN_141112700();
    return;
}
}   // namespace f4m_141113da0

// @f4 0x141113db0
namespace f4m_141113db0 {
void FUN_141112700();

void FUN_141113db0(void)
{
    FUN_141112700();
    return;
}
}   // namespace f4m_141113db0

// @f4 0x141113dc0
namespace f4m_141113dc0 {
void FUN_141112700();

void FUN_141113dc0(void)
{
    FUN_141112700();
    return;
}
}   // namespace f4m_141113dc0

// @f4 0x141113dd0
namespace f4m_141113dd0 {
void FUN_141112700();

void FUN_141113dd0(void)
{
    FUN_141112700();
    return;
}
}   // namespace f4m_141113dd0

// @f4 0x141113de0
namespace f4m_141113de0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_141113de0(uint8_t* obj, uint32_t id)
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
        return obj + 616;
    }
    return nullptr;
}
}   // namespace f4m_141113de0

// @f4 0x141113e60
namespace f4m_141113e60 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_141113e60(uint8_t* obj, uint32_t id)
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
        return obj + 616;
    }
    return nullptr;
}
}   // namespace f4m_141113e60

// @f4 0x141113ee0
namespace f4m_141113ee0 {
extern int DAT_145ad9210;
extern unsigned char DAT_145ad9208[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec150();

void* FUN_141113ee0()
{
    if ((DAT_145ad9210 & 1) == 0)
    {
        DAT_145ad9210 = DAT_145ad9210 | 1;
        FUN_141b41d40(DAT_145ad9208, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec150);
    }
    return DAT_145ad9208;
}
}   // namespace f4m_141113ee0

// @f4 0x141113f40
namespace f4m_141113f40 {
extern int DAT_145ad91f0;
extern unsigned char DAT_145ad91e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec160();

void* FUN_141113f40()
{
    if ((DAT_145ad91f0 & 1) == 0)
    {
        DAT_145ad91f0 = DAT_145ad91f0 | 1;
        FUN_141b41d40(DAT_145ad91e8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec160);
    }
    return DAT_145ad91e8;
}
}   // namespace f4m_141113f40

// @f4 0x141113fa0
namespace f4m_141113fa0 {
struct FixedString;
void FUN_141b41d40(FixedString* name, const char* text);
void FUN_142bec170();
int FUN_142936bcc(void (*cleanup)());

struct FixedString
{
    const char* text;
    explicit FixedString(const char* value)
    {
        FUN_141b41d40(this, value);
    }
};

extern FixedString DAT_145ad91f8;
extern uint32_t DAT_145ad9200;

const FixedString* FUN_141113fa0()
{
    if (!(DAT_145ad9200 & 1))
    {
        DAT_145ad9200 |= 1;
        DAT_145ad91f8.FixedString::FixedString("CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec170);
    }
    return &DAT_145ad91f8;
}
}   // namespace f4m_141113fa0
