// src/f4staging/f4blk_140d90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140d981e0
namespace f4m_140d981e0 {
// Actor, virtual function slot 105: fills in the cell it is handed and gives it back. The cell's
// first field is left empty and its second is set from the dword this kind of actor carries at
// +0x2EC; nothing here says what that dword counts, so both fields are named by where they sit.
// src: RTTI (Actor, virtual function slot 105)
// The slot number was checked rather than taken: the vtable at 0x142d3f3b8 carries a complete
// object locator whose type descriptor reads ".?AVActor@@", and the entry 105 slots later is this
// address itself, not a jump thunk. A second vtable elsewhere in the image also holds this address,
// so a class built on Actor reaches the same entry without overriding it; that table's own anchor
// was not resolved.
// The cell written here: a pointer-width slot and a count beside it. Sizes are what the writes
// say - the first is cleared as eight bytes, the second is stored as four.
struct ValueCell
{
    void* field_00;      // +0x00: left empty
    uint32_t field_08;   // +0x08: the actor's dword
};

// Only the two things this function touches: the dword it reads and the slot it answers from.
struct Actor
{
    uint8_t unknown00[0x2EC];   // +0x00
    uint32_t field_2EC;         // +0x2EC

    ValueCell* FUN_140d981e0(ValueCell* value);
};

// Starts the cell over: empty pointer, then the value this actor carries. The cell is what the
// caller asked to be filled, so it is what comes back.
ValueCell* Actor::FUN_140d981e0(ValueCell* value)
{
    memset(&value->field_00, 0, sizeof(value->field_00));
    value->field_08 = field_2EC;
    return value;
}
}   // namespace f4m_140d981e0

// @f4 0x140d98200
namespace f4m_140d98200 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword2D8To0And2DCTo4And2E0To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[182];
    dest[1] = src[183];
    dest[2] = src[184];
    return dest;
}
}   // namespace f4m_140d98200

// @f4 0x140d98230
namespace f4m_140d98230 {
void FUN_140d754c0();

void FUN_140d98230(void)
{
    FUN_140d754c0();
    return;
}
}   // namespace f4m_140d98230

// @f4 0x140d98240
namespace f4m_140d98240 {
struct FlagObject_140d98240 {
    uint8_t unk00[0x1a0];                    
    uint32_t flags;                          
};

struct TargetObject_140d98240 {
    uint8_t unk00[0x334];                    
    float value;                             
};

struct SelfObject_140d98240 {
    uint8_t unk00[0xc0];                     
    float offset;                            
    uint8_t unkC4[0x6c];                     
    uint32_t flags;                          
    uint8_t unk134[0x1cc];                   
    void* holder;                            
    uint8_t unk308[0x110];                   
    FlagObject_140d98240* flagObject;        
};

TargetObject_140d98240* FUN_140e72d50(void* holder);

float FUN_140d98240(SelfObject_140d98240* self)
{
    void* holder = self->holder;
    if (holder != 0) {
        TargetObject_140d98240* target = FUN_140e72d50(holder);
        if (target != 0) {
            uint32_t flags = (self->flags >> 14) & 7;
            if (flags == 0 || flags == 5) {
                FlagObject_140d98240* flagObject = self->flagObject;
                bool blocked = false;
                if (flagObject != 0)
                    blocked = (flagObject->flags >> 9) & 1;
                if (!blocked)
                    return target->value + self->offset;
            }
        }
    }
    float zero = _mm_cvtss_f32(_mm_setzero_ps());
    return zero + self->offset;
}
}   // namespace f4m_140d98240

// @f4 0x140d984a0
namespace f4m_140d984a0 {
struct Object;

struct Object
{
	char pad00[0xc0];
	float fc0;
};

void FUN_140d982c0(Object*, float);

void FUN_140d984a0(Object* apThis, float afArg1)
{
	FUN_140d982c0(apThis, afArg1 + apThis->fc0);
}
}   // namespace f4m_140d984a0

// @f4 0x140d984c0
namespace f4m_140d984c0 {
float FUN_140d984c0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xc4);
}
}   // namespace f4m_140d984c0

// @f4 0x140d98c60
namespace f4m_140d98c60 {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct Physics {
    uint8_t pad00[0x300];
    uint32_t flags;
};

struct Inner {
    void** vtable;
};

struct Reference {
    void** vtable;
    uint8_t pad08[0xb0];
    TESObjectCELL* cell;
    uint8_t padc0[0x70];
    uint32_t flags130;
    uint8_t pad134[0x1cc];
    Physics* physics;
    uint8_t pad308[0x134];
    uint32_t flags43c;
};

extern void* DAT_1458ceb30;

void FUN_1403f7a80(Reference* self);
void* FUN_140ca3110(void* manager);
void FUN_140ca3f50(void* manager, Reference* self, void* value, bool flag);
Physics* FUN_140e72d50(Physics* physics);
void FUN_140dfca20(Reference* self);
void FUN_140d7a370(Reference* self);
Inner* FUN_140e78eb0(Physics* physics);

void FUN_140d98c60(Reference* self, bool enable)
{
    if (enable) {
        FUN_1403f7a80(self);
        ((void (*)(Reference*, int))self->vtable[261])(self, 7);
        if (FUN_140ca3110(DAT_1458ceb30) == self) {
            void* manager = DAT_1458ceb30;
            void* value = ((void* (*)(Reference*))self->vtable[92])(self);
            FUN_140ca3f50(manager, self, value, true);
        }
        if (self->physics) {
            Physics* p = FUN_140e72d50(self->physics);
            if (p)
                p->flags |= 0x8000000;
        }
        FUN_140dfca20(self);
    } else if ((self->flags130 & 0x1e0000) == 0xe0000) {
        ((void (*)(Reference*, int))self->vtable[261])(self, 0);
        FUN_140d7a370(self);
        self->flags43c &= 0xffffffbf;
        if (self->physics) {
            Physics* p = FUN_140e72d50(self->physics);
            if (p)
                p->flags &= 0xf7ffffff;
        }
        if (self->cell) {
            bhkWorld* world = self->cell->GetHavokWorld();
            if (world && self->physics) {
                Inner* inner = FUN_140e78eb0(self->physics);
                if (inner)
                    ((void (*)(Inner*, bhkWorld*))inner->vtable[46])(inner, world);
            }
        }
    }
}
}   // namespace f4m_140d98c60

// @f4 0x140d98d90
namespace f4m_140d98d90 {
struct Obj {
    char m_pad[0x378];
    int m_value;
};

void FUN_140d98d90(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140d98d90

// @f4 0x140d98da0
namespace f4m_140d98da0 {
void FUN_140d5be80(char*, char*);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d98da0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[140](arg0);
    if (result2 != 0) {
        char* value3 = DAT_145ac64f0;
        FUN_140d5be80(value3, arg0);
    }
}
}   // namespace f4m_140d98da0
