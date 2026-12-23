// src/f4staging/f4blk_140c50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140c50000
namespace f4m_140c50000 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c50000(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x10)))[30]((arg0 + 0x10));
}
}   // namespace f4m_140c50000

// @f4 0x140c50020
namespace f4m_140c50020 {
void FUN_140c4e610();
extern char* DAT_1458cf080;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c50020(char* arg0)
{
    char* value1 = DAT_1458cf080;
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x100D));
    if (value2 == 0) {
        FUN_140c4e610();
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x58));
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
            *reinterpret_cast<char**>((arg0 + 0x58)) = 0;
        }
    }
}
}   // namespace f4m_140c50020

// @f4 0x140c50070
namespace f4m_140c50070 {
class ActiveEffect;

// src: RTTI (slot 21 of ActiveEffect's vtable, shared with 16 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c50070(ActiveEffect* object)
{
}
}   // namespace f4m_140c50070

// @f4 0x140c50150
namespace f4m_140c50150 {
// Whether the effect may finish: when none of the flag bits 0x60 is set, when bit 15 is set, or when the object at
// +0x48 passes FUN_1400779a0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The object at +0x48 of an active effect (its type is not named by an allowed source)
class ActiveEffectObject048
{
public:
    bool FUN_1400779a0() const;
};

// src: RTTI (ActiveEffect); fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsBitClear(uint32_t bit) const { return (~(unknown084 >> bit) & 1) != 0; }
    bool FUN_140c50150() const;

    unsigned char unknown008[0x40];
    ActiveEffectObject048* unknown048;   // 048
    unsigned char unknown050[0x34];
    uint32_t unknown084;                 // 084 (flags)
};

bool ActiveEffect::FUN_140c50150() const
{
    if (!(unknown084 & 0x60) || !IsBitClear(15) || unknown048->FUN_1400779a0())
        return true;
    return false;
}
}   // namespace f4m_140c50150

// @f4 0x140c50830
namespace f4m_140c50830 {
class BSSoundHandle {
public:
    unsigned instance;
    bool assumeSuccess;
    unsigned char state;
    BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
class BSISoundDescriptor {};
class BGSSoundDescriptorForm { public: char base[0x20]; BSISoundDescriptor descriptor; };
class Actor { public: BSSoundHandle PlayASound(const BGSSoundDescriptorForm &, bool); };
class MagicTarget {
public:
    struct Table { void *base[2]; TESObjectREFR *(*GetTargetStatsObject)(MagicTarget *); } *table;
};
class MagicItem {
public:
    struct Table { void *base[0x67]; int (*GetSpellType)(MagicItem *); } *table;
};
class EffectSetting { public: char base[0x70]; unsigned flags; };
class EffectItem { public: char data[0x10]; EffectSetting *pEffectSetting; };
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
extern BGSSoundDescriptorForm *FUN_14006fdd0(const EffectSetting *, int);
extern Actor *FUN_140c6cc60(MagicTarget *);
extern BSAudio &FUN_141ac9a70();
extern float FUN_141accf10(const BSAudioManager *, const NiPoint3 &);
extern bool FUN_141aca5d0(BSAudioManager *, BSSoundHandle &, const BSISoundDescriptor &, float, unsigned, void *);
extern bool FUN_141ac8680(BSSoundHandle *, const NiPoint3 &);
extern bool FUN_141ac8040(BSSoundHandle *);
extern unsigned FUN_141ac81f0(const BSSoundHandle *);
extern bool FUN_141ac8110(BSSoundHandle *);
extern bool FUN_141ac88c0(BSSoundHandle *, bool);
class ActiveEffect {
    char base[0x30];
    BSSoundHandle PersistentSound;
    unsigned hCaster;
    void *spSourceNode;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
    EffectSetting *GetBaseObject() const { return pEffect->pEffectSetting; }
protected:
    void StartSound();
};

// src: PC_PDB_2019 0x140c50830
void ActiveEffect::StartSound() {
    BGSSoundDescriptorForm *sound = FUN_14006fdd0(GetBaseObject(), 5);
    if (sound && pTarget && pSpell->table->GetSpellType(pSpell) != 4) {
        BSSoundHandle soundHandle;
        Actor *actor = FUN_140c6cc60(pTarget);
        bool persistent = (GetBaseObject()->flags & 0x1000) != 0;
        if (actor) {
            soundHandle = actor->PlayASound(*sound, true);
        } else if (TESObjectREFR *target = pTarget->table->GetTargetStatsObject(pTarget)) {
            const NiPoint3 &position = target->data.Location;
            float distance = FUN_141accf10(&FUN_141ac9a70(), position);
            FUN_141aca5d0(&FUN_141ac9a70(), soundHandle, sound->descriptor, distance, 0x10, 0);
            FUN_141ac8680(&soundHandle, position);
            FUN_141ac8040(&soundHandle);
        }
        if (persistent) {
            if (FUN_141ac81f0(&PersistentSound) & 0xff) {
                FUN_141ac8110(&PersistentSound);
                FUN_141ac88c0(&PersistentSound, true);
            }
            PersistentSound = soundHandle;
        }
    }
}
}   // namespace f4m_140c50830

// @f4 0x140c50990
namespace f4m_140c50990 {
class EffectHandle {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void* GetPrimary();
    virtual void* GetSecondary();
};

class Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetTarget();

    uint64_t unk08;
    EffectHandle handle;
};

bool FUN_140ea3fe0(Owner* owner);
void FUN_140c7d790(EffectHandle* handle, void* target);
void FUN_140d59100(void* manager, Owner* owner);
extern void* DAT_145ac64f0;

// When the handle holds something and the owner is ready, rebinds the handle to the owner's target and notifies the manager.
void FUN_140c50990(Owner* owner) {
    if (owner->handle.GetPrimary() || owner->handle.GetSecondary()) {
        if (FUN_140ea3fe0(owner)) {
            FUN_140c7d790(&owner->handle, owner->GetTarget());
            FUN_140d59100(DAT_145ac64f0, owner);
        }
    }
}
}   // namespace f4m_140c50990

// @f4 0x140c50c20
namespace f4m_140c50c20 {
class ActiveEffect;

bool FUN_140c50c20(const ActiveEffect*)
{
    return true;
}
}   // namespace f4m_140c50c20

// @f4 0x140c50c30
namespace f4m_140c50c30 {
float FUN_140c50c30()
{
    return 1.0f;
}
}   // namespace f4m_140c50c30

// @f4 0x140c50d70
namespace f4m_140c50d70 {
void* FUN_140405e50(void*);

bool FUN_140c50d70(void* object)
{
    if (object != 0) {
        if (FUN_140405e50(object) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c50d70

// @f4 0x140c50da0
namespace f4m_140c50da0 {
extern "C" float FUN_14006d1d0(void* self);
extern "C" void FUN_140c4e780(void* self, float a, uint32_t b);
extern "C" void FUN_140023870(void* a, void* b);

struct Cls_140c50da0 {
    void** vtbl;
    uint8_t unk08[0x30];
    uint32_t unk38;
    uint8_t unk3c[0x14];
    void* unk50;
    void* unk58;
    uint8_t unk60[0x20];
    float unk80;
};

struct RefCounted_140c50da0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140c50da0(Cls_140c50da0* self, float a, void* r8, void* r9)
{
    float f = FUN_14006d1d0(self->unk50);
    self->unk80 = f;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(r9, self);
    }
    FUN_140c4e780(self, a, 0);
    void* rdi = r8;
    if (rdi == nullptr) {
        uint32_t v = self->unk38;
        void* out = nullptr;
        uint32_t key = v;
        FUN_140023870(&key, &out);
        rdi = out;
        if (rdi != nullptr) {
            RefCounted_140c50da0* rc = reinterpret_cast<RefCounted_140c50da0*>(reinterpret_cast<uint8_t*>(rdi) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
            }
        }
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(self, rdi, self->unk58);
    void** vtbl3 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(self, self->unk58);
}
}   // namespace f4m_140c50da0

// @f4 0x140c50e80
namespace f4m_140c50e80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c50e80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c50e80

// @f4 0x140c50f00
namespace f4m_140c50f00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c50f00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c50f00

// @f4 0x140c50f80
namespace f4m_140c50f80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c50f80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c50f80
