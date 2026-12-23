// src/f4staging/f4blk_140e20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e2a1b0
namespace f4m_140e2a1b0 {
struct TimedState
{
    std::aligned_storage<0x98, 8>::type state;
    float timeRemaining;
};

extern float DAT_145b5b6d0;

void FUN_140e2a1b0(TimedState* timer)
{
    timer->timeRemaining -= DAT_145b5b6d0;
}
}   // namespace f4m_140e2a1b0

// @f4 0x140e2a1d0
namespace f4m_140e2a1d0 {
struct Self140e2a1d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float value;
};

// src: reasoned - field accessor at offset 0x98
float FUN_140e2a1d0(Self140e2a1d0* self)
{
    return self->value;
}
}   // namespace f4m_140e2a1d0

// @f4 0x140e2a1e0
namespace f4m_140e2a1e0 {
struct Self140e2a1e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float value;
};

// src: reasoned - field accessor at offset 0x98
void FUN_140e2a1e0(Self140e2a1e0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140e2a1e0

// @f4 0x140e2a1f0
namespace f4m_140e2a1f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140e2a1f0 {
public:
    char pad1[0xDE];        // Q4 debt (0x00-0xdd)
    uint8_t fde;            // +0xde flag byte

    void FUN_140e2a1f0(bool set);
};

void Cls140e2a1f0::FUN_140e2a1f0(bool set)
{
    if (set) {
        fde |= 2;
    } else {
        fde &= ~2;
    }
}
}   // namespace f4m_140e2a1f0

// @f4 0x140e2a210
namespace f4m_140e2a210 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2a210() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::FUN_140e2a210() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_140e2a210

// @f4 0x140e2a230
namespace f4m_140e2a230 {
// FUN_140e2a230: returns the 32-bit handle at +0xBC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a230 {
    Handle_140e2a230(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a230 {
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t handle;  // BC

    Handle_140e2a230 FUN_140e2a230();
};

Handle_140e2a230 Object_140e2a230::FUN_140e2a230()
{
    return Handle_140e2a230(handle);
}
}   // namespace f4m_140e2a230

// @f4 0x140e2a250
namespace f4m_140e2a250 {
uint32_t *FUN_140e2a250(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0xd8);
  return destination;
}
}   // namespace f4m_140e2a250

// @f4 0x140e2a270
namespace f4m_140e2a270 {
// FUN_140e2a270: returns the 32-bit handle at +0xB8 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a270 {
    Handle_140e2a270(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a270 {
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t handle;  // B8

    Handle_140e2a270 FUN_140e2a270();
};

Handle_140e2a270 Object_140e2a270::FUN_140e2a270()
{
    return Handle_140e2a270(handle);
}
}   // namespace f4m_140e2a270

// @f4 0x140e2a290
namespace f4m_140e2a290 {
// movzx eax, byte ptr [rcx + 0xe3]. // src: reasoned name

unsigned char FUN_140e2a290(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe3);
}
}   // namespace f4m_140e2a290

// @f4 0x140e2a2a0
namespace f4m_140e2a2a0 {
// Packed reference to a world object.  // src: PDB 1.10.155
struct TargetHandle
{
    unsigned int iBits;  // src: PDB 1.10.155
};

// AIProcess layout, only the fields this unit touches.  // src: PDB 1.10.155
struct AIProcess
{
    void* pMiddleLow;      // 0x00  // src: PDB 1.10.155
    void* pMiddleHigh;     // 0x08  // src: PDB 1.10.155
    void* pHigh;           // 0x10  // src: PDB 1.10.155
    char padding[0xA4];    // 0x18
    TargetHandle hTarget;  // 0xbc  // src: PDB 1.10.155
};

// AIProcess::SetTarget_MiddleHigh  // src: PDB 1.10.155
extern "C" void FUN_140e701e0(AIProcess* self, void* apActor, TargetHandle* handle);

// AIProcess::SetTarget  // src: PDB 1.10.155
void FUN_140e2a2a0(AIProcess* self, void* apActor, unsigned int* ahRef)
{
    if (self->pMiddleHigh != nullptr)
    {
        TargetHandle handle;
        handle.iBits = *ahRef;
        FUN_140e701e0(self, apActor, &handle);
    }
    else
    {
        self->hTarget.iBits = *ahRef;
    }
}
}   // namespace f4m_140e2a2a0

// @f4 0x140e2a2e0
namespace f4m_140e2a2e0 {
struct Self140e2a2e0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    void* f78; void* f80; void* f88; void* f90; void* f98;
    void* fa0; void* fa8; void* fb0; void* fb8; void* fc0;
    void* fc8; void* fd0;
    int value;
};

// src: reasoned — copies a 32-bit value into the field at 0xd8
void FUN_140e2a2e0(Self140e2a2e0* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_140e2a2e0

// @f4 0x140e2a2f0
namespace f4m_140e2a2f0 {
// src: reasoned - copy int from arg2 into 0xb8
void FUN_140e2a2f0(void* self, void* other)
{
    *(int*)((char*)self + 0xb8) = *(int*)other;
}
}   // namespace f4m_140e2a2f0

// @f4 0x140e2a300
namespace f4m_140e2a300 {
struct Obj {
    char m_pad[0xe3];
    unsigned char m_value;
};

void FUN_140e2a300(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a300

// @f4 0x140e2a310
namespace f4m_140e2a310 {
// The object whose 64-bit link selects the slow path and whose 0xbc field is assigned.
struct TargetState {
    void* unused0;
    void* link;
    uint8_t reserved[0xac];
    uint32_t value;
};

extern "C" {
extern uint32_t DAT_1438cce04;
void FUN_140e70310(TargetState* state);
}

// FUN_140e2a310: 24 bytes.
void FUN_140e2a310(TargetState* state) {
    if (state->link != nullptr) {
        FUN_140e70310(state);
    } else {
        state->value = DAT_1438cce04;
    }
}
}   // namespace f4m_140e2a310

// @f4 0x140e2a330
namespace f4m_140e2a330 {
struct Obj {
    char m_pad[0xe4];
    unsigned char m_value;
};

void FUN_140e2a330(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a330

// @f4 0x140e2a340
namespace f4m_140e2a340 {
// movzx eax, byte ptr [rcx + 0xe4]. // src: reasoned name

unsigned char FUN_140e2a340(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe4);
}
}   // namespace f4m_140e2a340

// @f4 0x140e2a350
namespace f4m_140e2a350 {
struct Obj {
    char m_pad[0xe5];
    unsigned char m_value;
};

void FUN_140e2a350(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140e2a350

// @f4 0x140e2a360
namespace f4m_140e2a360 {
// movzx eax, byte ptr [rcx + 0xe5]. // src: reasoned name

unsigned char FUN_140e2a360(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xe5);
}
}   // namespace f4m_140e2a360

// @f4 0x140e2a370
namespace f4m_140e2a370 {
struct Holder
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
    uint64_t unk58;
    int32_t value60;
};

// Reads the value kept at 0x60.
int32_t FUN_140e2a370(const Holder* holder)
{
    return holder->value60;
}
}   // namespace f4m_140e2a370

// @f4 0x140e2a380
namespace f4m_140e2a380 {
// Stand-in view of the object whose dword at 0x60 this stores.
struct HolderState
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
    uint64_t unk58;
    uint32_t value60;
};

// Stores the value at 0x60.
void FUN_140e2a380(HolderState* holder, uint32_t value)
{
    holder->value60 = value;
}
}   // namespace f4m_140e2a380

// @f4 0x140e2a390
namespace f4m_140e2a390 {
// src: PC_PDB_2019 0x140e2a390

class BSFixedString;
class NiAVObject;
struct BSTDefaultScatterTable;

class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0;

template <class K, class V, class T>
class BSTHashMap {
public:
    uint8_t unk00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;

    uint32_t size() const { return uiSize - uiFree; }
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap140e2a390;

class ExtraDataList {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap() const;
    void SetBoneScaleMap(BoneScaleMap140e2a390* apMap);
};

class TESNPC {
public:
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap140e2a390*& arpMap, const NiPoint3* apWeight) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;

    uint8_t unk008[0x100 - 0x008];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
    void GetWeight(NiPoint3& arWeight) const;
};

class AIProcess {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const;
};

// The actor's bone scale map; when asked, rebuilds it from the NPC's weight and stores the new map (or none).
BoneScaleMap140e2a390* AIProcess::GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const
{
    BoneScaleMap140e2a390* pMap = 0;
    BoneScaleMap140e2a390* pOld = arActor.pExtraList->GetBoneScaleMap();
    pMap = pOld;
    if (!abRecreate)
        return pOld;
    {
        TESNPC* pNPC = arActor.GetNPC();
        if (pNPC) {
            NiPoint3 kWeight(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
            arActor.GetWeight(kWeight);
            if (!apAlternate3D)
                apAlternate3D = arActor.TESObjectREFR::Get3D();
            pNPC->FillBoneScaleMap(apAlternate3D, pMap, &kWeight);
            BoneScaleMap140e2a390* pNew = pMap;
            if (pOld != pNew) {
                if (!pNew || pNew->size() == 0)
                    pNew = 0;
                arActor.pExtraList->SetBoneScaleMap(pNew);
            } else {
                return pNew;
            }
        }
    }
    return pMap;
}
}   // namespace f4m_140e2a390

// @f4 0x140e2a4d0
namespace f4m_140e2a4d0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2a4d0() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_140e2a4d0() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_140e2a4d0

// @f4 0x140e2a4f0
namespace f4m_140e2a4f0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x4;
    } else {
        fields[222] &= ~0x4;
    }
}
}   // namespace f4m_140e2a4f0

// @f4 0x140e2a510
namespace f4m_140e2a510 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void FUN_140e2a510(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140e2a510

// @f4 0x140e2a520
namespace f4m_140e2a520 {
struct Object;

struct Object
{
	char pad00[0xb0];
	float fb0;
	float fb4;
};

extern float DAT_145ac7a08;

void FUN_140e2a520(Object* apThis, float afArg1)
{
	float v0 = DAT_145ac7a08;
	apThis->fb4 = afArg1;
	apThis->fb0 = v0;
}
}   // namespace f4m_140e2a520

// @f4 0x140e2a540
namespace f4m_140e2a540 {
extern "C" {
    extern float DAT_145ac7a08;
}

struct Target_140e2a540 {
    uint8_t unk00[0xb0];
    float value;
    float threshold;
};

extern "C" bool FUN_140e2a540(Target_140e2a540* self)
{
    float base = DAT_145ac7a08;
    float diff = base - self->value;
    return diff >= self->threshold;
}
}   // namespace f4m_140e2a540

// @f4 0x140e2a570
namespace f4m_140e2a570 {
struct Info_140e2a570 {
    char pad00[0xc0];
    int row;                    // 0xc0
};

extern int* DAT_143797790[];

struct Owner_140e2a570 {
    char pad00[0x20];
    Info_140e2a570* info;       // 0x20
    char pad28[0xc];
    int column;                 // 0x34

    bool FUN_140e2a570();
};

Info_140e2a570* FUN_140e72b90(Owner_140e2a570* self) throw();
int FUN_140e72cd0(Owner_140e2a570* self) throw();

bool Owner_140e2a570::FUN_140e2a570()
{
    Info_140e2a570* current = FUN_140e72b90(this);
    if (!current)
        current = info;
    bool result = false;
    if (current) {
        int row = current->row;
        int col;
        if (FUN_140e72b90(this))
            col = FUN_140e72cd0(this);
        else
            col = column;
        if (DAT_143797790[row][col] == 0x37)
            result = true;
    }
    else
        result = true;
    return result;
}
}   // namespace f4m_140e2a570

// @f4 0x140e2a5f0
namespace f4m_140e2a5f0 {
uint64_t FUN_14071a0a0(uint64_t, uint64_t);
void FUN_140e219a0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1400949e0(uint64_t);
void FUN_140e37870(uint64_t, uint64_t);
void FUN_14089ec60(uint64_t, uint64_t);

void FUN_140e2a5f0(int64_t argument1,int64_t argument2,int64_t argument3)

{
  uint64_t value1;
  
  value1 = 0;
  if (argument2 != 0) {
    value1 = FUN_14071a0a0((uint64_t)(argument2),(uint64_t)(argument3));
  }
  FUN_140e219a0((uint64_t)(argument1 + 0x18),(uint64_t)(argument2),(uint64_t)(value1),(uint64_t)(argument3));
  FUN_1400949e0((uint64_t)(*(uint64_t *)(argument3 + 0x100)));
  FUN_140e37870((uint64_t)(argument1),(uint64_t)(0));
  if (*(int64_t *)(argument3 + 0x328) != 0) {
    FUN_14089ec60((uint64_t)(*(int64_t *)(argument3 + 0x328)),(uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_140e2a5f0

// @f4 0x140e2a670
namespace f4m_140e2a670 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_140e217d0(void*);

void FUN_140e2a670(Object* apArg1)
{
    FUN_140e217d0(&apArg1->m18);
}
}   // namespace f4m_140e2a670

// @f4 0x140e2a680
namespace f4m_140e2a680 {
// Stand-in view of the object whose dword at 0x34 this stores.
struct HolderFields34
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t value34;
};

// Stores the value at 0x34.
void FUN_140e2a680(HolderFields34* holder, uint32_t value)
{
    holder->value34 = value;
}
}   // namespace f4m_140e2a680

// @f4 0x140e2a690
namespace f4m_140e2a690 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int FUN_140e2a690(const UnknownRecord* record)
{
    return record->unk34;
}
}   // namespace f4m_140e2a690

// @f4 0x140e2a6a0
namespace f4m_140e2a6a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
void FUN_140e2a6a0(UnknownRecord* record, int value)
{
    record->unk34 += value;
}
}   // namespace f4m_140e2a6a0

// @f4 0x140e2a6b0
namespace f4m_140e2a6b0 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned __int64 FUN_140e72bb0();
unsigned __int64 FUN_140e72d10(Object*);

unsigned __int64 FUN_140e2a6b0(Object* apThis)
{
	unsigned __int64 r0 = FUN_140e72bb0();
	if (r0)
	{
	return FUN_140e72d10(apThis);

	}
	return apThis->u28;
}
}   // namespace f4m_140e2a6b0

// @f4 0x140e2a6e0
namespace f4m_140e2a6e0 {
extern "C" {
    void* FUN_140e72b90(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    void* unk_field_3;
};

void* FUN_140e2a6e0(TargetObject* self) {
    void* result = FUN_140e72b90(self);
    if (result == nullptr) {
        result = *(void**)((uint8_t*)self + 0x20);
    }
    return result;
}
}   // namespace f4m_140e2a6e0

// @f4 0x140e2a710
namespace f4m_140e2a710 {
extern "C" {
    void* FUN_140e72bb0(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    void* unk_field_3;
};

void* FUN_140e2a710(TargetObject* self) {
    void* result = FUN_140e72bb0(self);
    if (result == nullptr) {
        result = *(void**)((uint8_t*)self + 0x20);
    }
    return result;
}
}   // namespace f4m_140e2a710

// @f4 0x140e2a740
namespace f4m_140e2a740 {
struct Object;

struct Object
{
	char pad00[0x34];
	unsigned int u34;
};

unsigned __int64 FUN_140e72b90();
unsigned int FUN_140e72cd0(Object*);

unsigned int FUN_140e2a740(Object* apThis)
{
	unsigned __int64 r0 = FUN_140e72b90();
	if (r0)
	{
	return FUN_140e72cd0(apThis);

	}
	return apThis->u34;
}
}   // namespace f4m_140e2a740

// @f4 0x140e2a800
namespace f4m_140e2a800 {
class AIProcess;
class Actor;
enum PACKAGE_PROCEDURE_TYPE {};
class Procedure;
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
class AIProcess {
public:
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor * apActor, int ainumb);
    TESPackage * GetCommandPackage() const;
    void PackageDone(Actor *, TESPackage *);
private:
    void SetAnimationActiveFlag(bool);
public:
    int GetRunOnceProcedureIndex() const;
};
class Procedure {
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE);
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool IsScriptPackage();
    bool IsInterruptPackage();
};

extern uint8_t* DAT_143797790;

int64_t FUN_140e72b90(uint8_t *);
uint64_t FUN_140e72bb0(uint8_t *);

uint8_t FUN_140e72cf0(uint8_t *, int);

// src: PC_PDB_2019 0x140e2a800
void AIProcess::AddToProcedureIndexRunning(Actor * apActor, int ainumb)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    bool v1;
    int v2;
    int v3;
    uint8_t *this_00;
    int64_t v4;
    uint8_t *v5;

    this_00 = (uint8_t *)FUN_140e72bb0(self);
    if (this_00 == (uint8_t *)0x0) {
        this_00 = *(uint8_t **)(self + 0x20);
    }
    if (*(int64_t *)(self + 8) != 0) {
        ((AIProcess *)(self))->SetAnimationActiveFlag(false);
    }
    v4 = FUN_140e72bb0(self);
    if (v4 != 0) {
        FUN_140e72cf0(self,ainumb);
    }
    else {
        *(int *)(self + 0x34) = *(int *)(self + 0x34) + ainumb;
    }
    v4 = FUN_140e72b90(self);
    if (v4 != 0) {
        v2 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
    }
    else {
        v2 = *(int *)(self + 0x34);
    }
    if (v2 < 0) {
        ((AIProcess *)(self))->SetProcedureIndexRunning(0);
    }
    if (this_00 != (uint8_t *)0x0) {
        v2 = Procedure::GetProcedureCount((PACKAGE_PROCEDURE_TYPE)(*(uint32_t *)(this_00 + 0xc0)));
        v4 = FUN_140e72b90(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (v3 >= v2) {
            ((AIProcess *)(self))->SetProcedureIndexRunning(v2 + -1);
        }
        v2 = *(int *)(this_00 + 0xc0);
        v4 = FUN_140e72b90(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (*(int *)((&DAT_143797790)[v2] + (int64_t)v3 * 4) == 0x37) {
            v1 = ((TESPackage *)(this_00))->IsScriptPackage();
            if (v1) {
                ((TESObjectREFR *)((uint8_t *)a1))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
            }
            v5 = ((uint8_t *)(((AIProcess *)(self))->GetCommandPackage()));
            if (this_00 != v5) {
                if (((uint8_t)self[0xde] & 0x20) != 0) {
                    return;
                }
                v1 = ((TESPackage *)(this_00))->IsInterruptPackage();
                if (v1) {
                    return;
                }
            }
            ((AIProcess *)(self))->PackageDone((Actor *)(a1), (TESPackage *)(this_00));
            self[0xde] = (uint8_t)((uint8_t)self[0xde] | 0x20);
        }
    }
    return;
}
}   // namespace f4m_140e2a800

// @f4 0x140e2a970
namespace f4m_140e2a970 {
struct Info_140e2a970 {
    char pad[0xc0];
    int row;
};

struct Obj_140e2a970 {
    char pad0[0x20];
    Info_140e2a970* info;
    char pad1[0x34 - 0x28];
    int col;
};

extern int* DAT_143797790[];

Info_140e2a970* FUN_140e72b90(Obj_140e2a970* self);
int FUN_140e72cd0(Obj_140e2a970* self);

int FUN_140e2a970(Obj_140e2a970* self)
{
    Info_140e2a970* info = FUN_140e72b90(self);
    if (!info) info = self->info;
    int result = -1;
    if (info) {
        int row = info->row;
        int col = FUN_140e72b90(self) ? FUN_140e72cd0(self) : self->col;
        result = DAT_143797790[row][col];
    }
    return result;
}
}   // namespace f4m_140e2a970

// @f4 0x140e2a9e0
namespace f4m_140e2a9e0 {
struct LinkNode {
    uint64_t unk00;
    uint64_t next;
    uint64_t owner;
};

extern "C" void FUN_140e4ea40(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d, bool flag);
extern "C" void FUN_140e7e530(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);
extern "C" void FUN_140e2ee10(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);

void FUN_140e2a9e0(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d, bool flag) {
    if (a->owner != 0) {
        FUN_140e4ea40(a, b, c, d, flag);
        return;
    }
    if (a->next != 0) {
        FUN_140e7e530(a, b, c, d);
        return;
    }
    FUN_140e2ee10(a, b, c, d);
}
}   // namespace f4m_140e2a9e0

// @f4 0x140e2aa10
namespace f4m_140e2aa10 {
// Reasoned: two paths depending on whether the object at 0x08 is set.
struct FUN_140e2aa10_Owner
{
    void FUN_140e7ec20();
    void FUN_140e2f020();
    void FUN_140e2aa10();

    uint64_t unk00;
    void*    object; // 0x08
};

void FUN_140e2aa10_Owner::FUN_140e2aa10()
{
    if (object)
        FUN_140e7ec20();
    else
        FUN_140e2f020();
}
}   // namespace f4m_140e2aa10

// @f4 0x140e2aa30
namespace f4m_140e2aa30 {
struct Object;
class Type1_20;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x8];
	Type1_20* p20;
};

class Type1_20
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
	virtual unsigned char V74(unsigned __int64, unsigned int, float, unsigned char);
};

void FUN_140e503b0();
void FUN_140e7f1b0();
void FUN_140d892e0(unsigned __int64, unsigned int);

void FUN_140e2aa30(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u10)
	{
	FUN_140e503b0();
	return;
	}
	if (apThis->u8)
	{
	FUN_140e7f1b0();
	return;
	}
	unsigned char r2 = apThis->p20->V74(auiArg1, 0, -1.0f, 0);
	if ((unsigned char)r2)
	{
	FUN_140d892e0(auiArg1, 0);
	return;
	}
}
}   // namespace f4m_140e2aa30

// @f4 0x140e2aaa0
namespace f4m_140e2aaa0 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TESTopicInfo;
class DialogueResponse;
class BGSSoundOutput;
class BGSSoundCategory;
class TESQuest;
class TESTopic;
enum TOPIC_INFO_RESULT_SCRIPT { BeginScript, EndScript };
class DialogueItem {
public:
  struct Responses : BSTArrayHeapAllocator, BSTArrayBase {
  } lResponses;
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  TESQuest *pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  DialogueItem(DialogueItem &&);
  ~DialogueItem();
  bool FirstResponse();
  DialogueResponse *GetCurrentResponse() const;
  void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
  void RunStartSceneOnEndResult();
};
class TESTopic : public TESForm {
public:
  bool InitDialogueItem(DialogueItem &, TESObjectREFR *, TESObjectREFR *,
                        TESTopicInfo *, TESTopic *,
                        BSSimpleList<DialogueItem *> *);
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  char dialogueState[0x440 - 0x380];
  unsigned uiMoreFlags;
  static void SayToCallBack(void *, bool);
  static void DialogueConversationCallBack(void *, bool);
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  char processState[0xd0 - 0x18];
  unsigned CurrentSpeakingTopicID;
  bool IsPCapLineFired() const;
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool);
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
extern unsigned DAT_1438cce04;
extern void FUN_14047f6e0(TESObjectREFR *, TESTopic *);
extern void FUN_14047f6b0(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *);
// src: PC_PDB_2019 0x140e2aaa0
bool AIProcess::ProcessGreet(Actor *apActor, TESTopic *apGreetTopic,
                             TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                             bool abStop, bool abQue,
                             bool abSayCallBack) throw() {
  bool result = true;
  if (apGreetTopic || apGreetTopicInfo)
    apActor->uiMoreFlags &= ~0x40u;
  if (pHigh) {
    if (IsPCapLineFired())
      result = ProcessGreet_High(apActor, apGreetTopic, apGreetTopicInfo,
                                 abForceSub, abStop, abQue, abSayCallBack);
  } else {
    MemoryContextScope context(0x72);
    ObjectRefHandle targetHandle(apActor->hDialogueItemTarget);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(targetHandle, spref);
    NiPointer<Actor> spdiatarget;
    if (spref)
      spdiatarget.Set(spref->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr)
                                               : 0);
    if (apGreetTopic) {
      DialogueItem voice;
      CurrentSpeakingTopicID = apGreetTopic->iFormID;
      if (apGreetTopic->InitDialogueItem(voice, apActor, spdiatarget.ptr,
                                         apGreetTopicInfo, 0, 0)) {
        voice.FirstResponse();
        if (voice.GetCurrentResponse()) {
          voice.RunResult(BeginScript, false);
          if (abSayCallBack) {
            FUN_14047f6e0(apActor, apGreetTopic);
            FUN_14047f6b0(apActor,
                          new DialogueItem(static_cast<DialogueItem &&>(voice)),
                          0, 0);
            Actor::SayToCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          } else {
            voice.RunResult(EndScript, false);
            voice.RunStartSceneOnEndResult();
            apActor->hDialogueItemTarget.value = DAT_1438cce04;
          }
        }
      } else
        result = false;
    }
    Actor::DialogueConversationCallBack(
        reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)), true);
    apActor->UpdateSoundCallBack(true);
  }
  return result;
}
}   // namespace f4m_140e2aaa0

// @f4 0x140e2ad80
namespace f4m_140e2ad80 {
struct FUN_140e2ad80_Object;
void FUN_140e52110(FUN_140e2ad80_Object* object, void* a, void* b, void* c, void* e, bool d);
void FUN_140e7f820(FUN_140e2ad80_Object* object, void* a, void* b, void* c, void* e);

// Reasoned: dispatches to the handler for whichever part (0x10, else 0x08) exists.
struct FUN_140e2ad80_Object
{
    void FUN_140e2ad80(void* a, void* b, void* c, void* e, bool d);

    uint64_t unk00;
    void*    second; // 0x08
    void*    first;  // 0x10
};

void FUN_140e2ad80_Object::FUN_140e2ad80(void* a, void* b, void* c, void* e, bool d)
{
    if (first)
        FUN_140e52110(this, a, b, c, e, d);
    else if (second)
        FUN_140e7f820(this, a, b, c, e);
}
}   // namespace f4m_140e2ad80

// @f4 0x140e2adb0
namespace f4m_140e2adb0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2adb0() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_140e2adb0() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_140e2adb0

// @f4 0x140e2add0
namespace f4m_140e2add0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x8;
    } else {
        fields[222] &= ~0x8;
    }
}
}   // namespace f4m_140e2add0

// @f4 0x140e2adf0
namespace f4m_140e2adf0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2adf0() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::FUN_140e2adf0() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_140e2adf0

// @f4 0x140e2ae10
namespace f4m_140e2ae10 {
struct MemoryManager {
  void FUN_141b0f450(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void FUN_140e34810(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  FUN_140e34810(node, 0, 0);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T> __forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  void ClearAcquireList();
};
// src: PC_PDB_2019 0x140e2ae10
void AIProcess::ClearAcquireList() {
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  AcquireList *head = &ObjectList;
  while (head->m_pkNext || head->m_item) {
    ObjectstoAcquire *item = head->m_item;
    if (item) {
      delete item;
      RemoveItem(&ObjectList, item);
    }
  }
}
}   // namespace f4m_140e2ae10

// @f4 0x140e2afd0
namespace f4m_140e2afd0 {
// An object with packed flags at +0xde.  src: reasoned name
struct Flags {
    char unknown000[0xde];
    uint8_t bits;

    uint32_t FUN_140e2afd0() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_140e2afd0() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_140e2afd0

// @f4 0x140e2aff0
namespace f4m_140e2aff0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x10;
    } else {
        fields[222] &= ~0x10;
    }
}
}   // namespace f4m_140e2aff0
