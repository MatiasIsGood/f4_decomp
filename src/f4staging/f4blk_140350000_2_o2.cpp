// src/f4staging/f4blk_140350000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140352010
namespace f4m_140352010 {
class TESBoundObject;
class TESAmmo;

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESAmmo* ammo;  // +0x68
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESAmmo* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "poAmmo" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAmmoProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->ammo = mod->value.form;
}
}   // namespace f4m_140352010

// @f4 0x140352030
namespace f4m_140352030 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESForm* ammo;  // +0x68
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "poAmmo" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammo ? data->ammo->formID : 0);
    return true;
}
}   // namespace f4m_140352030

// @f4 0x140352060
namespace f4m_140352060 {
class TESBoundObject;
class TESLevItem;

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESLevItem* npcAmmoList;  // +0x60
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESLevItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pnNPCammoList" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponNPCAmmoListProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->npcAmmoList = mod->value.form;
}
}   // namespace f4m_140352060

// @f4 0x140352080
namespace f4m_140352080 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESForm* nPCAmmoList;  // +0x60
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pnNPCammoList" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNPCAmmoListProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->nPCAmmoList ? data->nPCAmmoList->formID : 0);
    return true;
}
}   // namespace f4m_140352080

// @f4 0x1403520b0
namespace f4m_1403520b0 {
class TESBoundObject;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    BGSEquipSlot* equipSlot;  // +0x70
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSEquipSlot* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ptEquipSlot" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSlotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSlot = mod->value.form;
}
}   // namespace f4m_1403520b0

// @f4 0x1403520d0
namespace f4m_1403520d0 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    TESForm* equipSlot;  // +0x70
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ptEquipSlot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSlotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSlot ? data->equipSlot->formID : 0);
    return true;
}
}   // namespace f4m_1403520d0

// @f4 0x140352100
namespace f4m_140352100 {
class TESBoundObject;
class SpellItem;

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    SpellItem* critEffect;  // +0x78
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        SpellItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "plCritEffect" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponCritEffectProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->critEffect = mod->value.form;
}
}   // namespace f4m_140352100

// @f4 0x140352120
namespace f4m_140352120 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    TESForm* critEffect;  // +0x78
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "plCritEffect" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCritEffectProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->critEffect ? data->critEffect->formID : 0);
    return true;
}
}   // namespace f4m_140352120

// @f4 0x140352150
namespace f4m_140352150 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "elSoundLevel" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponSoundLevelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->soundLevel = mod->value.i;
}
}   // namespace f4m_140352150

// @f4 0x140352170
namespace f4m_140352170 {
class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "elSoundLevel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->soundLevel);
    return true;
}
}   // namespace f4m_140352170

// @f4 0x140352190
namespace f4m_140352190 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float soundLevelMult;  // +0xf0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fSoundLevelMult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSoundLevelMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->soundLevelMult;
    else
        baseObjectValue = 0.0f;
    data->soundLevelMult = FUN_1402fbc50(mod, data->soundLevelMult, baseObjectValue, rank);
}
}   // namespace f4m_140352190

// @f4 0x140352220
namespace f4m_140352220 {
class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float soundLevelMult;  // +0xf0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSoundLevelMult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->soundLevelMult);
    return true;
}
}   // namespace f4m_140352220

// @f4 0x140352240
namespace f4m_140352240 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t FUN_1402fbcc0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_140352240(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint8_t value1;
  int64_t value2;
  
  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint8_t *)(value2 + 0x136);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint8_t)(FUN_1402fbcc0((uint64_t)(argument2),(uint64_t)(*(uint8_t *)(argument1 + 0x136)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint8_t *)(argument1 + 0x136) = value1;
  return;
}
}   // namespace f4m_140352240

// @f4 0x1403522d0
namespace f4m_1403522d0 {
class TBO_InstanceData
{
public:
    char m_pad[0x136];
    unsigned char accuracyBonus;  // +0x136
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "cAccuracyBonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAccuracyBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->accuracyBonus);
    return true;
}
}   // namespace f4m_1403522d0

// @f4 0x1403522f0
namespace f4m_1403522f0 {
extern "C" float FUN_1402fbc50(void* a, float b, float c, uint8_t d);

struct Cls_1403522f0 {
    uint8_t unk00[0xc0];
    float unk_c0;
};

extern "C" float FUN_1403522f0(Cls_1403522f0* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x57])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x57])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0xc0);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float result = FUN_1402fbc50(a, self->unk_c0, xmm2, c);
    self->unk_c0 = result;
    return result;
}
}   // namespace f4m_1403522f0

// @f4 0x1403523a0
namespace f4m_1403523a0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float attackActionPointCost;  // +0xf4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAttackActionPointCost" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackActionPointCostProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackActionPointCost;
    else
        baseObjectValue = 0.0f;
    data->attackActionPointCost = FUN_1402fbc50(mod, data->attackActionPointCost, baseObjectValue, rank);
}
}   // namespace f4m_1403523a0

// @f4 0x140352430
namespace f4m_140352430 {
class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float attackActionPointCost;  // +0xf4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAttackActionPointCost" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackActionPointCostProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackActionPointCost);
    return true;
}
}   // namespace f4m_140352430

// @f4 0x140352450
namespace f4m_140352450 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fullPowerSeconds;  // +0xf8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fFullPowerSeconds" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponFullPowerSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->fullPowerSeconds;
    else
        baseObjectValue = 0.0f;
    data->fullPowerSeconds = FUN_1402fbc50(mod, data->fullPowerSeconds, baseObjectValue, rank);
}
}   // namespace f4m_140352450

// @f4 0x1403524e0
namespace f4m_1403524e0 {
class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fullPowerSeconds;  // +0xf8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFullPowerSeconds" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFullPowerSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->fullPowerSeconds);
    return true;
}
}   // namespace f4m_1403524e0

// @f4 0x140352500
namespace f4m_140352500 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float minPowerPerShot;  // +0xfc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fMinPowerPerShot" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponMinPowerPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->minPowerPerShot;
    else
        baseObjectValue = 0.0f;
    data->minPowerPerShot = FUN_1402fbc50(mod, data->minPowerPerShot, baseObjectValue, rank);
}
}   // namespace f4m_140352500

// @f4 0x140352590
namespace f4m_140352590 {
class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float minPowerPerShot;  // +0xfc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fMinPowerPerShot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinPowerPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minPowerPerShot);
    return true;
}
}   // namespace f4m_140352590

// @f4 0x1403525b0
namespace f4m_1403525b0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_1403525b0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 22;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_1403525b0

// @f4 0x140352600
namespace f4m_140352600 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 22 = bolt-action
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bBoltAction" weapon instance property (the string sits next to it in the property table).
bool GetWeaponBoltActionProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x400000) != 0);
    return true;
}
}   // namespace f4m_140352600

// @f4 0x140352620
namespace f4m_140352620 {
struct FlagSource;

// Holds a flag word; only the bit this function updates is named.
class FlaggedObject
{
public:
    enum
    {
        kFlagBit = 0x1000000
    };

    void FUN_140352620(FlagSource* source);

    uint8_t baseData[0x110];
    uint32_t flags;  // 0x110
};

bool FUN_1402fbdb0(FlagSource* source, bool current, bool force);

// Asks the source whether the flag should be set, given its current value, and stores the answer.
void FlaggedObject::FUN_140352620(FlagSource* source)
{
    if (FUN_1402fbdb0(source, (flags >> 24) & 1, false))
        flags |= kFlagBit;
    else
        flags &= ~kFlagBit;
}
}   // namespace f4m_140352620

// @f4 0x140352670
namespace f4m_140352670 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 24 = disable-shells
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bDisableShells" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDisableShellsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x1000000) != 0);
    return true;
}
}   // namespace f4m_140352670

// @f4 0x140352690
namespace f4m_140352690 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "esStaggerValue" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponStaggerValueProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->staggerValue = mod->value.i;
}
}   // namespace f4m_140352690

// @f4 0x1403526b0
namespace f4m_1403526b0 {
class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "esStaggerValue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponStaggerValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->staggerValue);
    return true;
}
}   // namespace f4m_1403526b0

// @f4 0x1403526d0
namespace f4m_1403526d0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float colorRemappingIndex;  // +0x100
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcolorremappingindex" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponColorRemappingIndexProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->colorRemappingIndex;
    else
        baseObjectValue = 0.0f;
    data->colorRemappingIndex = FUN_1402fbc50(mod, data->colorRemappingIndex, baseObjectValue, rank);
}
}   // namespace f4m_1403526d0

// @f4 0x140352760
namespace f4m_140352760 {
class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float colorRemappingIndex;  // +0x100
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcolorremappingindex" weapon instance property (the string sits next to it in the property table).
bool GetWeaponColorRemappingIndexProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->colorRemappingIndex);
    return true;
}
}   // namespace f4m_140352760

// @f4 0x1403529f0
namespace f4m_1403529f0 {
// src: reasoned name unknown; kept as the placeholder.

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

// A form: its id, its type and (for leveled lists) the list at +0x68.
struct Form1403529f0 {
    uint8_t unk00[0x14];
    uint32_t uiFormID;
    uint8_t unk18[2];
    uint8_t ucFormType;
    uint8_t unk1b[0x68 - 0x1b];
    TESLeveledList LeveledList;
};

struct FormEntry1403529f0 {
    void* pKey;
    Form1403529f0* pForm;
};

// Skips one form id: stops at that form, or at a leveled list that contains it.
struct ExcludeFilter1403529f0 {
    const uint32_t* puiExcludedID;

    uint32_t FUN_1403529f0(FormEntry1403529f0* apEntry);
};

uint32_t ExcludeFilter1403529f0::FUN_1403529f0(FormEntry1403529f0* apEntry)
{
    Form1403529f0* pForm = apEntry->pForm;
    uint32_t uiExcluded = *puiExcludedID;
    if (pForm->uiFormID != uiExcluded && (pForm->ucFormType != 0x38 || !pForm->LeveledList.HasObject(uiExcluded)))
        return 1;
    return 0;
}
}   // namespace f4m_1403529f0

// @f4 0x140352a50
namespace f4m_140352a50 {
uint64_t FUN_1403564d0(uint64_t, uint64_t);
uint64_t FUN_140355450(uint64_t, uint64_t);

bool FUN_140352a50(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = value101;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value251;
    const uint64_t callResult421 = FUN_1403564d0(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult421) != 1)) {
        localState2 = reinterpret_cast<uintptr_t>(&localState1);
        FUN_140355450(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState2));
    }
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value851 = *reinterpret_cast<const uint8_t*>(value751);
    return value851 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140352a50

// @f4 0x140352ae0
namespace f4m_140352ae0 {
// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member, method, parameter, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration ENUM_FORM_ID: the enumerator the code uses)
enum ENUM_FORM_ID
{
    LVLI_ID = 0x38
};

class TESForm;

// src: PDB 1.10.155 (class TESForm: iFormID at 0x14, cFormType at 0x1a, the size, 0x20)
class TESForm
{
public:
    unsigned char unknown000[0x14];
    unsigned int iFormID;             // 0x14
    unsigned char unknown018[0x2];
    unsigned char cFormType;          // 0x1a
    unsigned char unknown01B[0x5];
};

// src: PDB 1.10.155 (class TESBoundObject: the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESLeveledList: the base gap, the size, 0x30; HasObject is at the shared-map address)
// src: PC_PDB_2019 0x140359dc0 (HasObject)
class TESLeveledList
{
public:
    unsigned char unknown000[0x30];

    bool HasObject(unsigned int aiFormID);
};

// src: PDB 1.10.155 (class TESLevItem: bases TESBoundObject and TESLeveledList, the leveled-list base at 0x68, the size, 0x98)
class TESLevItem : public TESBoundObject, public TESLeveledList
{
};

namespace BGSMod
{
    namespace Property
    {
        // src: PDB 1.10.155 (enumeration TYPE)
        enum TYPE
        {
            T_INT = 0,
            T_FLOAT = 1,
            T_BOOL = 2,
            T_STRING = 3,
            T_FORM = 4,
            T_ENUM = 5,
            T_PAIR = 6,
            T_COUNT = 7
        };

        // src: PDB 1.10.155 (class Mod: the constructor, members at their offsets, the size, 0x10)
        class Mod
        {
        public:
            // src: PDB 1.10.155 (union DATATYPE: the member the code uses, pform, and a gap at the union's size, 0x8)
            union DATATYPE
            {
                TESForm* pform;
                unsigned char unknown000[0x8];
            };

            Mod(unsigned int auiTarget);

            TYPE QType() const { return TYPE(eType); }
            TESForm* QForm() const { return Data.pform; }

            DATATYPE Data;            // 0x00
            unsigned int uiTarget : 11;
            unsigned int eOp : 2;
            unsigned int eType : 3;
            short sStep;              // 0x0c
        };
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside the outer lambda of WeaponUtils::HasObject: its captures in their order and its call operator)
class lambda_fb832080b2847d2d5842650945f27d49
{
public:
    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const;

    bool& bresult;
    unsigned int& aiFormID;
};

// src: PDB 1.10.155 0x140352ae0 (the lambda's call operator)
BSContainer::ForEachResult lambda_fb832080b2847d2d5842650945f27d49::operator()(const BGSMod::Property::Mod& arMod) const
{
    TESForm* pForm = arMod.QType() == BGSMod::Property::T_FORM ? arMod.QForm() : 0;
    bresult = pForm && (pForm->iFormID == aiFormID || (pForm->cFormType == LVLI_ID && static_cast<TESLevItem*>(pForm)->HasObject(aiFormID)));
    return bresult ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140352ae0

// @f4 0x140352f60
namespace f4m_140352f60 {
// Search functor: stores a_item in the result slot when it matches the key's ID (null otherwise) and returns 1 to
// keep searching while nothing has been found.

struct Item
{
	bool FUN_14034e070(uint32_t a_id);
};

struct Key
{
	uint64_t unk00;  // 00
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
	uint32_t unk10;  // 10
	uint32_t id;     // 14
};

struct FindItemFunctor
{
	uint32_t FUN_140352f60(Item* a_item);  // 1 = continue

	Item** result;  // 00
	Key* key;       // 08
};

uint32_t FindItemFunctor::FUN_140352f60(Item* a_item)
{
	*result = a_item->FUN_14034e070(key->id) ? a_item : 0;
	return *result == 0;
}
}   // namespace f4m_140352f60

// @f4 0x140352fb0
namespace f4m_140352fb0 {
void FUN_140355150(void* apThis, bool** appResult);

bool FUN_140352fb0(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_140355150(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_140352fb0

// @f4 0x140352ff0
namespace f4m_140352ff0 {
// src: PC_PDB_2019 0x140352ff0
class BGSKeyword {
public:
    enum KeywordType { WeaponType = 17 };
    bool IsType(KeywordType) const;
};
struct Visitor { unsigned char& found; };
enum VisitResult { Stop,Continue };
VisitResult FUN_140352ff0(Visitor* visit,const BGSKeyword* keyword) {
    unsigned hasType = (keyword && keyword->IsType(BGSKeyword::WeaponType)) ? 1u : 0u;
    visit->found = static_cast<unsigned char>(hasType);
    return static_cast<VisitResult>(visit->found == 0);
}
}   // namespace f4m_140352ff0
