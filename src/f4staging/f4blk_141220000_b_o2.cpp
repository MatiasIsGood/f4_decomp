// src/f4staging/f4blk_141220000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14122b000
namespace f4m_14122b000 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* FUN_14122b000(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b000

// @f4 0x14122b010
namespace f4m_14122b010 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void* FUN_14122b010(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b010

// @f4 0x14122b020
namespace f4m_14122b020 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_14122b020(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b020

// @f4 0x14122b030
namespace f4m_14122b030 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b030(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b030

// @f4 0x14122b040
namespace f4m_14122b040 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14122b040(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14122b040

// @f4 0x14122b050
namespace f4m_14122b050 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b050(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b050

// @f4 0x14122b060
namespace f4m_14122b060 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b060(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b060

// @f4 0x14122b070
namespace f4m_14122b070 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b070(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b070

// @f4 0x14122b080
namespace f4m_14122b080 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b080(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b080

// @f4 0x14122b090
namespace f4m_14122b090 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* FUN_14122b090(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b090

// @f4 0x14122b0a0
namespace f4m_14122b0a0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b0a0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b0a0

// @f4 0x14122b0b0
namespace f4m_14122b0b0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b0b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b0b0

// @f4 0x14122b0c0
namespace f4m_14122b0c0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_14122b0c0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b0c0

// @f4 0x14122b0d0
namespace f4m_14122b0d0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b0d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b0d0

// @f4 0x14122b0e0
namespace f4m_14122b0e0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14122b0e0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14122b0e0

// @f4 0x14122b0f0
namespace f4m_14122b0f0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b0f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b0f0

// @f4 0x14122b100
namespace f4m_14122b100 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14122b100(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b100

// @f4 0x14122b110
namespace f4m_14122b110 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* FUN_14122b110(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b110

// @f4 0x14122b120
namespace f4m_14122b120 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_14122b120(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b120

// @f4 0x14122b130
namespace f4m_14122b130 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_14122b130(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b130

// @f4 0x14122b140
namespace f4m_14122b140 {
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

void* FUN_14122b140(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b140

// @f4 0x14122b150
namespace f4m_14122b150 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* FUN_14122b150(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b150

// @f4 0x14122b160
namespace f4m_14122b160 {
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

void* FUN_14122b160(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b160

// @f4 0x14122b170
namespace f4m_14122b170 {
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

void* FUN_14122b170(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b170

// @f4 0x14122b180
namespace f4m_14122b180 {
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

void* FUN_14122b180(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b180

// @f4 0x14122b190
namespace f4m_14122b190 {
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

void* FUN_14122b190(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b190

// @f4 0x14122b1a0
namespace f4m_14122b1a0 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* FUN_14122b1a0(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b1a0

// @f4 0x14122b1b0
namespace f4m_14122b1b0 {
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

void* FUN_14122b1b0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b1b0

// @f4 0x14122b1c0
namespace f4m_14122b1c0 {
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

void* FUN_14122b1c0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b1c0

// @f4 0x14122b1d0
namespace f4m_14122b1d0 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_14122b1d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b1d0

// @f4 0x14122b1e0
namespace f4m_14122b1e0 {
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

void* FUN_14122b1e0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b1e0

// @f4 0x14122b1f0
namespace f4m_14122b1f0 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* FUN_14122b1f0(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b1f0

// @f4 0x14122b200
namespace f4m_14122b200 {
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

void* FUN_14122b200(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b200

// @f4 0x14122b210
namespace f4m_14122b210 {
// Virtual slot 17 of the covered-path combat path type: returns the pointer held at 0x78.

struct CombatCoveredPathT
{
	void* FUN_14122b210() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	void* unk78;     // 78
};

void* CombatCoveredPathT::FUN_14122b210() const
{
	return unk78;
}
}   // namespace f4m_14122b210

// @f4 0x14122b220
namespace f4m_14122b220 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void* FUN_14122b220(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b220

// @f4 0x14122b230
namespace f4m_14122b230 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_14122b230(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b230

// @f4 0x14122b240
namespace f4m_14122b240 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_14122b240(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b240

// @f4 0x14122b250
namespace f4m_14122b250 {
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

void* FUN_14122b250(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b250

// @f4 0x14122b260
namespace f4m_14122b260 {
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

void* FUN_14122b260(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b260

// @f4 0x14122b270
namespace f4m_14122b270 {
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

void* FUN_14122b270(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b270

// @f4 0x14122b280
namespace f4m_14122b280 {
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

void* FUN_14122b280(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b280

// @f4 0x14122b290
namespace f4m_14122b290 {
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

void* FUN_14122b290(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b290

// @f4 0x14122b2a0
namespace f4m_14122b2a0 {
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

void* FUN_14122b2a0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b2a0

// @f4 0x14122b2b0
namespace f4m_14122b2b0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_14122b2b0(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b2b0

// @f4 0x14122b2c0
namespace f4m_14122b2c0 {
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

void* FUN_14122b2c0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b2c0

// @f4 0x14122b2d0
namespace f4m_14122b2d0 {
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

void* FUN_14122b2d0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b2d0

// @f4 0x14122b2e0
namespace f4m_14122b2e0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_14122b2e0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14122b2e0

// @f4 0x14122b2f0
namespace f4m_14122b2f0 {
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

void* FUN_14122b2f0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b2f0

// @f4 0x14122b300
namespace f4m_14122b300 {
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

void* FUN_14122b300(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14122b300

// @f4 0x14122b310
namespace f4m_14122b310 {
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

void* FUN_14122b310(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b310

// @f4 0x14122b320
namespace f4m_14122b320 {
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

void* FUN_14122b320(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14122b320

// @f4 0x14122b330
namespace f4m_14122b330 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_14122b330(Obj* self) { return self->m_value; }
}   // namespace f4m_14122b330

// @f4 0x14122b340
namespace f4m_14122b340 {
void FUN_1412218b0();

void FUN_14122b340(void)
{
    FUN_1412218b0();
    return;
}
}   // namespace f4m_14122b340

// @f4 0x14122b350
namespace f4m_14122b350 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b350() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b350

// @f4 0x14122b390
namespace f4m_14122b390 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b390() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b390

// @f4 0x14122b3d0
namespace f4m_14122b3d0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b3d0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b3d0

// @f4 0x14122b410
namespace f4m_14122b410 {
extern uint32_t DAT_145ada984, DAT_145ada980;
extern const char DAT_142d7ac00[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t FUN_14122b410() {
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        return DAT_145ada980 = FUN_14108a550(DAT_142d7ac00);
    }
    return DAT_145ada980;
}
}   // namespace f4m_14122b410

// @f4 0x14122b450
namespace f4m_14122b450 {
extern uint32_t DAT_145ada97c, DAT_145ada978;
extern const char DAT_142d7abe8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t FUN_14122b450() {
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        return DAT_145ada978 = FUN_14108a550(DAT_142d7abe8);
    }
    return DAT_145ada978;
}
}   // namespace f4m_14122b450

// @f4 0x14122b490
namespace f4m_14122b490 {
extern uint32_t DAT_145ada974, DAT_145ada970;
extern const char DAT_142d7abc8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t FUN_14122b490() {
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        return DAT_145ada970 = FUN_14108a550(DAT_142d7abc8);
    }
    return DAT_145ada970;
}
}   // namespace f4m_14122b490

// @f4 0x14122b4d0
namespace f4m_14122b4d0 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122b4d0() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122b4d0

// @f4 0x14122b510
namespace f4m_14122b510 {
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
extern uint32_t FUN_14108a550(const char*);

uint32_t FUN_14122b510()
{
    uint32_t fl = DAT_145ada94c;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145ada94c = fl;
        uint32_t h = FUN_14108a550("CombatPathRequestMultiGoal");
        DAT_145ada948 = h;
        return h;
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122b510

// @f4 0x14122b550
namespace f4m_14122b550 {
extern uint32_t DAT_145ada96c, DAT_145ada968;
extern const char DAT_142d7abb0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t FUN_14122b550() {
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        return DAT_145ada968 = FUN_14108a550(DAT_142d7abb0);
    }
    return DAT_145ada968;
}
}   // namespace f4m_14122b550

// @f4 0x14122b590
namespace f4m_14122b590 {
extern uint32_t DAT_145ada044, DAT_145ada040;
extern const char DAT_142d74df0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t FUN_14122b590() {
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        return DAT_145ada040 = FUN_14108a550(DAT_142d74df0);
    }
    return DAT_145ada040;
}
}   // namespace f4m_14122b590

// @f4 0x14122b5d0
namespace f4m_14122b5d0 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122b5d0() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122b5d0

// @f4 0x14122b610
namespace f4m_14122b610 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122b610() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122b610

// @f4 0x14122b650
namespace f4m_14122b650 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122b650() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122b650

// @f4 0x14122b690
namespace f4m_14122b690 {
extern uint32_t DAT_145ada95c, DAT_145ada958;
extern const char DAT_142d7ab78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t FUN_14122b690() {
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        return DAT_145ada958 = FUN_14108a550(DAT_142d7ab78);
    }
    return DAT_145ada958;
}
}   // namespace f4m_14122b690

// @f4 0x14122b6d0
namespace f4m_14122b6d0 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122b6d0() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122b6d0

// @f4 0x14122b710
namespace f4m_14122b710 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122b710() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122b710

// @f4 0x14122b750
namespace f4m_14122b750 {
void FUN_1412218b0();

void FUN_14122b750(void)
{
    FUN_1412218b0();
    return;
}
}   // namespace f4m_14122b750

// @f4 0x14122b760
namespace f4m_14122b760 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b760() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b760

// @f4 0x14122b7a0
namespace f4m_14122b7a0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b7a0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b7a0

// @f4 0x14122b7e0
namespace f4m_14122b7e0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122b7e0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122b7e0

// @f4 0x14122b820
namespace f4m_14122b820 {
extern uint32_t DAT_145ada984, DAT_145ada980;
extern const char DAT_142d7ac00[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t FUN_14122b820() {
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        return DAT_145ada980 = FUN_14108a550(DAT_142d7ac00);
    }
    return DAT_145ada980;
}
}   // namespace f4m_14122b820

// @f4 0x14122b860
namespace f4m_14122b860 {
extern uint32_t DAT_145ada97c, DAT_145ada978;
extern const char DAT_142d7abe8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t FUN_14122b860() {
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        return DAT_145ada978 = FUN_14108a550(DAT_142d7abe8);
    }
    return DAT_145ada978;
}
}   // namespace f4m_14122b860

// @f4 0x14122b8a0
namespace f4m_14122b8a0 {
extern uint32_t DAT_145ada974, DAT_145ada970;
extern const char DAT_142d7abc8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t FUN_14122b8a0() {
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        return DAT_145ada970 = FUN_14108a550(DAT_142d7abc8);
    }
    return DAT_145ada970;
}
}   // namespace f4m_14122b8a0

// @f4 0x14122b8e0
namespace f4m_14122b8e0 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122b8e0() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122b8e0

// @f4 0x14122b920
namespace f4m_14122b920 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122b920() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122b920

// @f4 0x14122b960
namespace f4m_14122b960 {
extern uint32_t DAT_145ada96c, DAT_145ada968;
extern const char DAT_142d7abb0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t FUN_14122b960() {
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        return DAT_145ada968 = FUN_14108a550(DAT_142d7abb0);
    }
    return DAT_145ada968;
}
}   // namespace f4m_14122b960

// @f4 0x14122b9a0
namespace f4m_14122b9a0 {
// Cached type identifier for the CombatPathRequestRotatePath path request.
// src: RTTI (virtual function slot 20 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestRotatePath, CombatPathDestinationLocation>)
extern int DAT_145ada040;
extern uint32_t DAT_145ada044;

// Resolves a named type identifier by name.  src: call site (FUN_14108a550)
int FUN_14108a550(const char* name);

int CombatPathRequestRotatePath_GetTypeID()
{
    if ((DAT_145ada044 & 1u) == 0u) {
        DAT_145ada044 |= 1u;
        DAT_145ada040 = FUN_14108a550("CombatPathRequestRotatePath");
    }
    return DAT_145ada040;
}
}   // namespace f4m_14122b9a0

// @f4 0x14122b9e0
namespace f4m_14122b9e0 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122b9e0() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122b9e0

// @f4 0x14122ba20
namespace f4m_14122ba20 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122ba20() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122ba20

// @f4 0x14122ba60
namespace f4m_14122ba60 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122ba60() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122ba60

// @f4 0x14122baa0
namespace f4m_14122baa0 {
extern uint32_t DAT_145ada95c, DAT_145ada958;
extern const char DAT_142d7ab78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t FUN_14122baa0() {
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        return DAT_145ada958 = FUN_14108a550(DAT_142d7ab78);
    }
    return DAT_145ada958;
}
}   // namespace f4m_14122baa0

// @f4 0x14122bae0
namespace f4m_14122bae0 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122bae0() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122bae0

// @f4 0x14122bb20
namespace f4m_14122bb20 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122bb20() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122bb20

// @f4 0x14122bb60
namespace f4m_14122bb60 {
void FUN_1412218b0();

void FUN_14122bb60(void)
{
    FUN_1412218b0();
    return;
}
}   // namespace f4m_14122bb60

// @f4 0x14122bb70
namespace f4m_14122bb70 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122bb70() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122bb70

// @f4 0x14122bbb0
namespace f4m_14122bbb0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122bbb0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122bbb0

// @f4 0x14122bbf0
namespace f4m_14122bbf0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122bbf0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122bbf0

// @f4 0x14122bc30
namespace f4m_14122bc30 {
extern uint32_t DAT_145ada984, DAT_145ada980;
extern const char DAT_142d7ac00[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t FUN_14122bc30() {
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        return DAT_145ada980 = FUN_14108a550(DAT_142d7ac00);
    }
    return DAT_145ada980;
}
}   // namespace f4m_14122bc30

// @f4 0x14122bc70
namespace f4m_14122bc70 {
extern uint32_t DAT_145ada97c, DAT_145ada978;
extern const char DAT_142d7abe8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t FUN_14122bc70() {
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        return DAT_145ada978 = FUN_14108a550(DAT_142d7abe8);
    }
    return DAT_145ada978;
}
}   // namespace f4m_14122bc70

// @f4 0x14122bcb0
namespace f4m_14122bcb0 {
extern uint32_t DAT_145ada974, DAT_145ada970;
extern const char DAT_142d7abc8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t FUN_14122bcb0() {
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        return DAT_145ada970 = FUN_14108a550(DAT_142d7abc8);
    }
    return DAT_145ada970;
}
}   // namespace f4m_14122bcb0

// @f4 0x14122bcf0
namespace f4m_14122bcf0 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122bcf0() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122bcf0

// @f4 0x14122bd30
namespace f4m_14122bd30 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_14122bd30() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_14122bd30

// @f4 0x14122bd70
namespace f4m_14122bd70 {
extern uint32_t DAT_145ada96c;
extern uint32_t DAT_145ada968;
uint32_t FUN_14108a550(const char* name);

uint32_t FUN_14122bd70()
{
    const uint32_t guard = DAT_145ada96c;
    if (!(guard & 1))
    {
        DAT_145ada96c = guard | 1;
        const uint32_t requestType = FUN_14108a550("CombatPathRequestOrbit");
        DAT_145ada968 = requestType;
        return requestType;
    }
    return DAT_145ada968;
}
}   // namespace f4m_14122bd70

// @f4 0x14122bdb0
namespace f4m_14122bdb0 {
extern uint32_t DAT_145ada044, DAT_145ada040;
extern const char DAT_142d74df0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t FUN_14122bdb0() {
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        return DAT_145ada040 = FUN_14108a550(DAT_142d74df0);
    }
    return DAT_145ada040;
}
}   // namespace f4m_14122bdb0

// @f4 0x14122bdf0
namespace f4m_14122bdf0 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122bdf0() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122bdf0

// @f4 0x14122be30
namespace f4m_14122be30 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122be30() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122be30

// @f4 0x14122be70
namespace f4m_14122be70 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_14122be70() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_14122be70

// @f4 0x14122beb0
namespace f4m_14122beb0 {
extern uint32_t DAT_145ada95c, DAT_145ada958;
extern const char DAT_142d7ab78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t FUN_14122beb0() {
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        return DAT_145ada958 = FUN_14108a550(DAT_142d7ab78);
    }
    return DAT_145ada958;
}
}   // namespace f4m_14122beb0

// @f4 0x14122bef0
namespace f4m_14122bef0 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122bef0() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122bef0

// @f4 0x14122bf30
namespace f4m_14122bf30 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_14122bf30() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_14122bf30

// @f4 0x14122bf70
namespace f4m_14122bf70 {
void FUN_1412218b0();

void FUN_14122bf70(void)
{
    FUN_1412218b0();
    return;
}
}   // namespace f4m_14122bf70

// @f4 0x14122bf80
namespace f4m_14122bf80 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122bf80() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122bf80

// @f4 0x14122bfc0
namespace f4m_14122bfc0 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_14122bfc0() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_14122bfc0
