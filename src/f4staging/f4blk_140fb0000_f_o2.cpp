// src/f4staging/f4blk_140fb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fbf360
namespace f4m_140fbf360 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	char pad98[0x4];
	unsigned int u9c;
	char pada0[0x4];
	unsigned __int64 ua4;
	unsigned int uac;
	char padb0[0x14];
	unsigned int uc4;
};
#pragma pack(pop)



void FUN_140fbf360(Object* apThis)
{
	apThis->uc4 = apThis->uc4 & 0xfffffe07;
	apThis->u90 = 0;
	apThis->u9c = 0;
	apThis->ua4 = 0;
	apThis->uac = 0;
}
}   // namespace f4m_140fbf360

// @f4 0x140fbfc00
namespace f4m_140fbfc00 {
// src: PC_PDB_2019 0x140fbfc00
class ActorValueInfo;
class TESForm {
public:
    char header[0x1a];
    unsigned char type;
};
struct DamageType : TESForm {
    char alignment[5];
    ActorValueInfo* resistance;
};
struct DamageValue { DamageType* type; unsigned value; };
struct Damages : BSTArrayHeapAllocator, BSTArrayBase {};
struct InstanceData { char properties[0xb0]; Damages* damages; };
struct Weapon {
    struct Methods { void* slots[87]; InstanceData* (*GetInstanceData)(Weapon*); };
    Methods* methods;
};
class TESObjectREFR {
public:
    char refState[0xe0];
    TESForm* baseForm;
};
class BGSDestructibleObjectForm {
public:
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm*);
};
class TaskQueueInterface {
public:
    void FUN_140d592a0(TESObjectREFR*, float, const ActorValueInfo*, bool);
};
extern TaskQueueInterface* DAT_145ac64f0;
class HitData {
    char hitState[0x58];
    Weapon* weapon;
    InstanceData* instance;
public:
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier);
};
void HitData::ApplyTypedDamageToDestructibleRef(TESObjectREFR* target, float multiplier) {
    BGSDestructibleObjectForm* destruction = target ? BGSDestructibleObjectForm::GetDestructionForm(target->baseForm) : 0;
    InstanceData* data = instance ? instance : weapon ? weapon->methods->GetInstanceData(weapon) : 0;
    if (destruction && data && data->damages) {
        Damages* values = data->damages;
        DamageValue* it = 0;
        if (values->size) it = static_cast<DamageValue*>(values->data);
        DamageValue* end = values->size ? static_cast<DamageValue*>(values->data) + values->size : 0;
        for (; it != end; ++it) {
            DamageType* type = it->type;
            unsigned value = it->value;
            if (type && value && type->type == 12)
                DAT_145ac64f0->FUN_140d592a0(target, value * multiplier, type->resistance, false);
        }
    }
}
}   // namespace f4m_140fbfc00

// @f4 0x140fbfd40
namespace f4m_140fbfd40 {
struct FUN_140fbfd40_Object
{
    uint8_t unk00[0x78];
    void* target;
};

extern "C" void FUN_1402bfcd0(void* rcx);

extern "C" void FUN_140fbfd40(void* rcx)
{
    FUN_140fbfd40_Object* self = (FUN_140fbfd40_Object*)rcx;
    void* target = self->target;

    if (target != nullptr)
    {
        self->target = nullptr;
        FUN_1402bfcd0(target);
    }
}
}   // namespace f4m_140fbfd40

// @f4 0x140fbfd70
namespace f4m_140fbfd70 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(const NiObjectPointer& other) {
        NiRefObject* old = object;
        NiRefObject* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

struct ObjectSlot {
    uint8_t unk00[0x50];
    NiObjectPointer object;

    void FUN_140fbfd70(const NiObjectPointer& incoming);
};

// Replaces the slot's object.
void ObjectSlot::FUN_140fbfd70(const NiObjectPointer& incoming) {
    object = incoming;
}
}   // namespace f4m_140fbfd70

// @f4 0x140fbfdb0
namespace f4m_140fbfdb0 {
struct Counted_142568a00 {
    volatile long refCount;
};

void FUN_1402bfcd0(Counted_142568a00* object);  // drops one reference

// Assigns a reference-counted pointer to the member at +0x78: takes a reference on the new pointee and drops the old one.
void FUN_140fbfdb0(char* object, Counted_142568a00* const* source)
{
    Counted_142568a00* incoming = *source;
    Counted_142568a00* old = *reinterpret_cast<Counted_142568a00**>(object + 0x78);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted_142568a00**>(object + 0x78) = incoming;
        FUN_1402bfcd0(old);
    }
}
}   // namespace f4m_140fbfdb0

// @f4 0x140fbfde0
namespace f4m_140fbfde0 {
// src: PC_PDB_2019 0x140fbfde0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1402f7c20(uint8_t*, uint8_t*);
uint8_t* FUN_141d95ff0(uint8_t*, uint8_t*);
void FUN_1401553b0(uint8_t*, uint8_t*);
void FUN_1402bfcd0(uint8_t*);

void FUN_140fbfde0(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    FUN_141d95ff0(self, a1);
    *(uint32_t*)(self + 0x40) = *(uint32_t*)(a1 + 0x40);
    *(uint32_t*)(self + 0x44) = *(uint32_t*)(a1 + 0x44);
    *(uint32_t*)(self + 0x48) = *(uint32_t*)(a1 + 0x48);
    t0 = ((uint64_t*)(self + 0x50))[0];
    t1 = *(uint64_t*)(a1 + 0x50);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x50) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    FUN_1402f7c20((self + 0x58), (a1 + 0x58));
    *(uint64_t*)(self + 0x68) = *(uint64_t*)(a1 + 0x68);
    *(uint64_t*)(self + 0x70) = *(uint64_t*)(a1 + 0x70);
    t3 = *(uint64_t*)(a1 + 0x78);
    t4 = ((uint64_t*)(self + 0x78))[0];
    if ((t3 != t4)) {
        if ((t3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t3);
            v1 = t3;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x78) = v1;
        FUN_1402bfcd0((uint8_t*)t4);
    }
    *(uint64_t*)(self + 0x80) = *(uint64_t*)(a1 + 0x80);
    FUN_1401553b0((self + 0x88), (uint8_t*)*(uint64_t*)(a1 + 0x88));
    *(uint32_t*)(self + 0x90) = *(uint32_t*)(a1 + 0x90);
    *(uint32_t*)(self + 0x94) = *(uint32_t*)(a1 + 0x94);
    *(uint32_t*)(self + 0x98) = *(uint32_t*)(a1 + 0x98);
    *(uint32_t*)(self + 0x9c) = *(uint32_t*)(a1 + 0x9c);
    *(uint32_t*)(self + 0xa0) = *(uint32_t*)(a1 + 0xa0);
    *(uint32_t*)(self + 0xa4) = *(uint32_t*)(a1 + 0xa4);
    *(uint32_t*)(self + 0xa8) = *(uint32_t*)(a1 + 0xa8);
    *(uint32_t*)(self + 0xac) = *(uint32_t*)(a1 + 0xac);
    *(uint32_t*)(self + 0xb0) = *(uint32_t*)(a1 + 0xb0);
    *(uint32_t*)(self + 0xb4) = *(uint32_t*)(a1 + 0xb4);
    *(uint32_t*)(self + 0xb8) = *(uint32_t*)(a1 + 0xb8);
    *(uint32_t*)(self + 0xbc) = *(uint32_t*)(a1 + 0xbc);
    *(uint32_t*)(self + 0xc0) = *(uint32_t*)(a1 + 0xc0);
    *(uint32_t*)(self + 0xc4) = *(uint32_t*)(a1 + 0xc4);
    *(uint32_t*)(self + 0xc8) = *(uint32_t*)(a1 + 0xc8);
    *(uint32_t*)(self + 0xcc) = *(uint32_t*)(a1 + 0xcc);
    *(uint32_t*)(self + 0xd0) = *(uint32_t*)(a1 + 0xd0);
}
}   // namespace f4m_140fbfde0
